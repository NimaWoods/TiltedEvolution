#pragma once

#include "Message.h"

/**
 * @brief Tells the downed player that they have been revived, and everyone else who did it.
 */
struct NotifyPlayerRevive final : ServerMessage
{
    static constexpr ServerOpcode Opcode = kNotifyPlayerRevive;

    NotifyPlayerRevive() : ServerMessage(Opcode)
    {
    }

    void SerializeRaw(TiltedPhoques::Buffer::Writer& aWriter) const noexcept override;
    void DeserializeRaw(TiltedPhoques::Buffer::Reader& aReader) noexcept override;

    bool operator==(const NotifyPlayerRevive& acRhs) const noexcept
    {
        return GetOpcode() == acRhs.GetOpcode() && PlayerId == acRhs.PlayerId && ReviverId == acRhs.ReviverId;
    }

    //! Player id of the player that has been revived.
    uint32_t PlayerId{};
    //! Player id of the player that did the reviving.
    uint32_t ReviverId{};
};
