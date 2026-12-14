#pragma once

#include "Message.h"
#include <Structs/GameId.h>

/**
 * @brief Sent when a player picks up a reference that exists in the world for everyone.
 */
struct RequestObjectRemove final : ClientMessage
{
    static constexpr ClientOpcode Opcode = kRequestObjectRemove;

    RequestObjectRemove() : ClientMessage(Opcode)
    {
    }

    virtual ~RequestObjectRemove() = default;

    void SerializeRaw(TiltedPhoques::Buffer::Writer& aWriter) const noexcept override;
    void DeserializeRaw(TiltedPhoques::Buffer::Reader& aReader) noexcept override;

    bool operator==(const RequestObjectRemove& acRhs) const noexcept
    {
        return GetOpcode() == acRhs.GetOpcode() && Id == acRhs.Id && CellId == acRhs.CellId;
    }

    GameId Id;
    //! Cell the object was picked up in, used by the server to only tell the players that can see it.
    GameId CellId;
};
