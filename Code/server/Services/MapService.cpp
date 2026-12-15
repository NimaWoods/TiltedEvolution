#include <Services/MapService.h>
#include <GameServer.h>

#include <Messages/NotifyRemoveWaypoint.h>
#include <Messages/NotifyPartyPing.h>
#include <Messages/NotifySetWaypoint.h>
#include <Messages/RequestPartyPing.h>
#include <Messages/RequestRemoveWaypoint.h>
#include <Messages/RequestSetWaypoint.h>

MapService::MapService(World& aWorld, entt::dispatcher& aDispatcher) noexcept
    : m_world(aWorld)
{
      m_playerSetWaypointConnection = 
          aDispatcher.sink<PacketEvent<RequestSetWaypoint>>().connect<&MapService::OnSetWaypointRequest>(this);
      m_playerRemoveWaypointConnection =
          aDispatcher.sink<PacketEvent<RequestRemoveWaypoint>>().connect<&MapService::OnRemoveWaypointRequest>(this);
      m_partyPingConnection =
          aDispatcher.sink<PacketEvent<RequestPartyPing>>().connect<&MapService::OnPartyPingRequest>(this);
}

void MapService::OnSetWaypointRequest(const PacketEvent<RequestSetWaypoint>& acMessage) const noexcept
{
    auto& message = acMessage.Packet;

    NotifySetWaypoint notify{};
    notify.Position = message.Position;
    notify.WorldSpaceFormID = message.WorldSpaceFormID;

    const auto& partyComponent = acMessage.pPlayer->GetParty();
    if (!partyComponent.JoinedPartyId.has_value())
        return;

    GameServer::Get()->SendToParty(notify, partyComponent, acMessage.GetSender());
}

void MapService::OnRemoveWaypointRequest(const PacketEvent<RequestRemoveWaypoint>& acMessage) const noexcept
{
    NotifyRemoveWaypoint notify{};

    const auto& partyComponent = acMessage.pPlayer->GetParty();
    if (!partyComponent.JoinedPartyId.has_value())
        return;

    GameServer::Get()->SendToParty(notify, partyComponent, acMessage.GetSender());
}

void MapService::OnPartyPingRequest(const PacketEvent<RequestPartyPing>& acMessage) const noexcept
{
    auto& message = acMessage.Packet;

    NotifyPartyPing notify{};
    notify.SenderId = acMessage.GetSender()->GetId();
    notify.Position = message.Position;
    notify.WorldSpaceFormID = message.WorldSpaceFormID;
    notify.CellFormID = message.CellFormID;

    const auto& partyComponent = acMessage.pPlayer->GetParty();
    if (!partyComponent.JoinedPartyId.has_value())
    {
        // Solo there is nobody to share the ping with, but the player that set it should still see it.
        acMessage.pPlayer->Send(notify);
        return;
    }

    // The sender keeps the ping as well, that way they see that it went through.
    GameServer::Get()->SendToParty(notify, partyComponent);
}

