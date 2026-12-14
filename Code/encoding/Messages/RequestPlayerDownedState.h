#pragma once

#include "Message.h"

/**
 * @brief Sent by a downed player so the party knows who can be revived.
 */
struct RequestPlayerDownedState final : ClientMessage
{
    static constexpr ClientOpcode Opcode = kRequestPlayerDownedState;

    RequestPlayerDownedState() : ClientMessage(Opcode)
    {
    }

    virtual ~RequestPlayerDownedState() = default;

    void SerializeRaw(TiltedPhoques::Buffer::Writer& aWriter) const noexcept override;
    void DeserializeRaw(TiltedPhoques::Buffer::Reader& aReader) noexcept override;

    bool operator==(const RequestPlayerDownedState& acRhs) const noexcept
    {
        return GetOpcode() == acRhs.GetOpcode() && Downed == acRhs.Downed;
    }

    bool Downed{};
};
