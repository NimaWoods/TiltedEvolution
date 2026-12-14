#pragma once

using TiltedPhoques::Buffer;

struct ServerSettings
{
    bool operator==(const ServerSettings& acRhs) const noexcept;
    bool operator!=(const ServerSettings& acRhs) const noexcept;

    void Serialize(TiltedPhoques::Buffer::Writer& aWriter) const noexcept;
    void Deserialize(TiltedPhoques::Buffer::Reader& aReader) noexcept;

    uint32_t Difficulty{};
    bool GreetingsEnabled{};
    bool PvpEnabled{};
    bool SyncPlayerHomes{};
    bool DeathSystemEnabled{};
    //! Seconds a downed player has to wait for a revive before respawning. Zero means they stay down until revived.
    uint32_t ReviveTimeSeconds{};
    //! When false every player loots on their own: containers keep their own contents and picked up items
    //! stay in the world for everyone else, so nobody can take loot away from somebody else.
    bool SharedLoot{true};
    bool SyncPlayerCalendar{};
    bool AutoPartyJoin{};
    bool ConsoleCommandsAllowed{true};
};
