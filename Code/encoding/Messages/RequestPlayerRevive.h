#pragma once

#include "Message.h"

/**
 * @brief Sent by a player that revives a downed party member.
 */
struct RequestPlayerRevive final : ClientMessage
{
    static constexpr ClientOpcode Opcode = kRequestPlayerRevive;

    RequestPlayerRevive() : ClientMessage(Opcode)
    {
    }

    virtual ~RequestPlayerRevive() = default;

    void SerializeRaw(TiltedPhoques::Buffer::Writer& aWriter) const noexcept override;
    void DeserializeRaw(TiltedPhoques::Buffer::Reader& aReader) noexcept override;

    bool operator==(const RequestPlayerRevive& acRhs) const noexcept
    {
        return GetOpcode() == acRhs.GetOpcode() && TargetId == acRhs.TargetId;
    }

    //! Player id of the downed party member.
    uint32_t TargetId{};
};
