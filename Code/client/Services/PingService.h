#pragma once

#include <Structs/Vector3_NetQuantize.h>

#include <string>

struct World;
struct GameId;
struct TransportService;
struct UpdateEvent;
struct DisconnectedEvent;
struct NotifyPartyPing;

/**
 * @brief Shares map pings with the party and feeds the compass markers of the UI with the pings and the
 * party members around the local player.
 */
struct PingService
{
    PingService(World& aWorld, entt::dispatcher& aDispatcher, TransportService& aTransport) noexcept;
    ~PingService() noexcept = default;

    TP_NOCOPYMOVE(PingService);

protected:
    void OnUpdate(const UpdateEvent& acEvent) noexcept;
    void OnDisconnected(const DisconnectedEvent& acEvent) noexcept;
    void OnNotifyPartyPing(const NotifyPartyPing& acMessage) noexcept;

private:
    struct Ping
    {
        uint32_t SenderId{};
        Vector3_NetQuantize Position{};
        double ExpiryTime{};
    };

    void SendPing() noexcept;
    void PushMarkers() noexcept;
    [[nodiscard]] bool IsInLocalWorld(const GameId& acWorldSpaceFormId, const GameId& acCellFormId) noexcept;

    World& m_world;
    TransportService& m_transport;

    Vector<Ping> m_pings;
    //! std::string, not TiltedPhoques::String: the payload goes straight into the CEF bridge.
    std::string m_lastPayload;

    double m_currentTime{};
    double m_lastPushTime{};
    double m_lastPingTime{};

    entt::scoped_connection m_updateConnection;
    entt::scoped_connection m_disconnectConnection;
    entt::scoped_connection m_partyPingConnection;
};
