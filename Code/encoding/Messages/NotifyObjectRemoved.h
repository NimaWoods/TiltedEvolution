#pragma once

#include "Message.h"
#include <Structs/GameId.h>

/**
 * @brief Tells the clients that a reference has been picked up and must disappear for them as well.
 */
struct NotifyObjectRemoved final : ServerMessage
{
    static constexpr ServerOpcode Opcode = kNotifyObjectRemoved;

    NotifyObjectRemoved() : ServerMessage(Opcode)
    {
    }

    void SerializeRaw(TiltedPhoques::Buffer::Writer& aWriter) const noexcept override;
    void DeserializeRaw(TiltedPhoques::Buffer::Reader& aReader) noexcept override;

    bool operator==(const NotifyObjectRemoved& acRhs) const noexcept
    {
        return GetOpcode() == acRhs.GetOpcode() && Id == acRhs.Id;
    }

    GameId Id;
};
