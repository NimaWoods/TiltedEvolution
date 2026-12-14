#include <Services/PingService.h>

#include <World.h>

#include <Events/UpdateEvent.h>
#include <Events/DisconnectedEvent.h>

#include <Messages/RequestPartyPing.h>
#include <Messages/NotifyPartyPing.h>

#include <Services/PartyService.h>
#include <Services/OverlayService.h>

#include <Components.h>
#include <Actor.h>
#include <PlayerCharacter.h>
#include <Forms/TESObjectCELL.h>
#include <Forms/TESWorldSpace.h>

#include <Systems/ModSystem.h>
#include <Structs/GameId.h>
#include <Utils.h>

#include <cmath>
#include <cstdio>

namespace
{
//! F2/F3/F4/F6/F7/F8 are taken by the overlay and the debug service, F5/F9 by quicksave/quickload,
//! F12 by Steam. F10 is free.
constexpr int kPingKey = VK_F10;

constexpr auto cPingLifetime = 10.0;
constexpr auto cPushInterval = 0.1;
constexpr auto cPingCooldown = 1.0;

//! Skyrim measures an actor's yaw counter-clockwise around +Z starting at +Y (north), so the angle of a
//! point relative to where the player looks is worldAngle + yaw. Flip the sign if the markers end up
//! mirrored in game.
constexpr float cYawSign = 1.0f;

constexpr float cPi = 3.14159265358979f;

float NormalizeRadians(float aRadians) noexcept
{
    while (aRadians > cPi)
        aRadians -= 2.0f * cPi;
    while (aRadians < -cPi)
        aRadians += 2.0f * cPi;

    return aRadians;
}
} // namespace

PingService::PingService(World& aWorld, entt::dispatcher& aDispatcher, TransportService& aTransport) noexcept
    : m_world(aWorld)
    , m_transport(aTransport)
{
    m_updateConnection = aDispatcher.sink<UpdateEvent>().connect<&PingService::OnUpdate>(this);
    m_disconnectConnection = aDispatcher.sink<DisconnectedEvent>().connect<&PingService::OnDisconnected>(this);
    m_partyPingConnection = aDispatcher.sink<NotifyPartyPing>().connect<&PingService::OnNotifyPartyPing>(this);
}

void PingService::OnUpdate(const UpdateEvent& acEvent) noexcept
{
    m_currentTime += acEvent.Delta;

    if (!m_transport.IsOnline())
        return;

    if ((GetAsyncKeyState(kPingKey) & 0x01) != 0 && m_currentTime - m_lastPingTime > cPingCooldown)
    {
        m_lastPingTime = m_currentTime;
        SendPing();
    }

    if (m_currentTime - m_lastPushTime < cPushInterval)
        return;

    m_lastPushTime = m_currentTime;
    PushMarkers();
}

void PingService::OnDisconnected(const DisconnectedEvent& acEvent) noexcept
{
    m_pings.clear();
}

void PingService::OnNotifyPartyPing(const NotifyPartyPing& acMessage) noexcept
{
    // A party member pinging from another world is of no use to us, dropping it also keeps the
    // overlay free of markers that point at nothing.
    if (!IsInLocalWorld(acMessage.WorldSpaceFormID, acMessage.CellFormID))
        return;

    Ping ping{};
    ping.SenderId = acMessage.SenderId;
    ping.Position = acMessage.Position;
    ping.ExpiryTime = m_currentTime + cPingLifetime;

    m_pings.push_back(ping);
}

void PingService::SendPing() noexcept
{
    PlayerCharacter* pPlayer = PlayerCharacter::Get();
    if (!pPlayer)
        return;

    RequestPartyPing request{};
    request.Position.x = pPlayer->position.x;
    request.Position.y = pPlayer->position.y;
    request.Position.z = pPlayer->position.z;
    request.WorldSpaceFormID = GameId{};
    request.CellFormID = GameId{};

    if (TESWorldSpace* pWorldSpace = pPlayer->GetWorldSpace())
        m_world.GetModSystem().GetServerModId(pWorldSpace->formID, request.WorldSpaceFormID);

    if (TESObjectCELL* pCell = pPlayer->GetParentCellEx())
        m_world.GetModSystem().GetServerModId(pCell->formID, request.CellFormID);

    if (!m_transport.Send(request))
        spdlog::error("{}: failed to send the ping request", __FUNCTION__);
}

void PingService::PushMarkers() noexcept
{
    PlayerCharacter* pPlayer = PlayerCharacter::Get();
    if (!pPlayer)
        return;

    const float playerX = pPlayer->position.x;
    const float playerY = pPlayer->position.y;
    const float playerYaw = pPlayer->rotation.z;

    // Markers are pushed as one compact string to keep the UI bridge free of object handling:
    // kind:senderId:bearingInDegrees:distanceInUnits separated by semicolons.
    std::string payload;

    auto appendMarker = [&](const uint32_t aKind, const uint32_t aId, const float aDeltaX, const float aDeltaY) noexcept
    {
        const float distance = std::sqrt(aDeltaX * aDeltaX + aDeltaY * aDeltaY);
        const float worldAngle = std::atan2(aDeltaX, aDeltaY);
        const float bearing = NormalizeRadians(worldAngle + cYawSign * playerYaw) * (180.0f / cPi);

        char buffer[64];
        std::snprintf(buffer, sizeof(buffer), "%u:%u:%.1f:%.1f;", aKind, aId, bearing, distance);
        payload += buffer;
    };

    for (auto it = m_pings.begin(); it != m_pings.end();)
    {
        if (it->ExpiryTime <= m_currentTime)
        {
            it = m_pings.erase(it);
            continue;
        }

        appendMarker(1, it->SenderId, it->Position.x - playerX, it->Position.y - playerY);
        ++it;
    }

    if (m_world.GetPartyService().IsInParty())
    {
        for (const uint32_t cPlayerId : m_world.GetPartyService().GetPartyMembers())
        {
            if (cPlayerId == m_transport.GetLocalPlayerId())
                continue;

            const Actor* pActor = Utils::GetByServerId<Actor>(cPlayerId);
            if (!pActor)
                continue;

            appendMarker(0, cPlayerId, pActor->position.x - playerX, pActor->position.y - playerY);
        }
    }

    if (payload == m_lastPayload)
        return;

    // Only log the transitions, the payload itself changes every time the player turns.
    if (m_lastPayload.empty() && !payload.empty())
        spdlog::info("{}: sending compass markers", __FUNCTION__);
    else if (!m_lastPayload.empty() && payload.empty())
        spdlog::info("{}: clearing compass markers", __FUNCTION__);

    m_world.GetOverlayService().SetCompassMarkers(payload);
    m_lastPayload = payload;
}

bool PingService::IsInLocalWorld(const GameId& acWorldSpaceFormId, const GameId& acCellFormId) noexcept
{
    PlayerCharacter* pPlayer = PlayerCharacter::Get();
    if (!pPlayer)
        return false;

    const uint32_t cWorldSpaceId = m_world.GetModSystem().GetGameId(acWorldSpaceFormId);

    if (cWorldSpaceId != 0)
    {
        const TESWorldSpace* pWorldSpace = pPlayer->GetWorldSpace();
        return pWorldSpace && pWorldSpace->formID == cWorldSpaceId;
    }

    const uint32_t cCellId = m_world.GetModSystem().GetGameId(acCellFormId);
    const TESObjectCELL* pCell = pPlayer->GetParentCellEx();

    return pCell && pCell->formID == cCellId;
}
