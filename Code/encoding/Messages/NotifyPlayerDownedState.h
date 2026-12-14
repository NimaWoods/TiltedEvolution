#pragma once

#include "Message.h"

/**
 * @brief Tells the party that a player went down or got back up.
 */
struct NotifyPlayerDownedState final : ServerMessage
{
    static constexpr ServerOpcode Opcode = kNotifyPlayerDownedState;

    NotifyPlayerDownedState() : ServerMessage(Opcode)
    {
    }

    void SerializeRaw(TiltedPhoques::Buffer::Writer& aWriter) const noexcept override;
    void DeserializeRaw(TiltedPhoques::Buffer::Reader& aReader) noexcept override;

    bool operator==(const NotifyPlayerDownedState& acRhs) const noexcept
    {
        return GetOpcode() == acRhs.GetOpcode() && PlayerId == acRhs.PlayerId && Downed == acRhs.Downed;
    }

    uint32_t PlayerId{};
    bool Downed{};
};
