#pragma once

#include "Message.h"
#include <Structs/Vector3_NetQuantize.h>
#include <Structs/GameId.h>

/**
 * @brief Marks a position for the rest of the party, like a map ping.
 */
struct RequestPartyPing final : ClientMessage
{
    static constexpr ClientOpcode Opcode = kRequestPartyPing;

    RequestPartyPing() : ClientMessage(Opcode)
    {
    }

    virtual ~RequestPartyPing() = default;

    void SerializeRaw(TiltedPhoques::Buffer::Writer& aWriter) const noexcept override;
    void DeserializeRaw(TiltedPhoques::Buffer::Reader& aReader) noexcept override;

    bool operator==(const RequestPartyPing& acRhs) const noexcept
    {
        return GetOpcode() == acRhs.GetOpcode() && Position == acRhs.Position && WorldSpaceFormID == acRhs.WorldSpaceFormID &&
               CellFormID == acRhs.CellFormID;
    }

    Vector3_NetQuantize Position;
    //! Parent worldspace of the ping, zero when the ping was placed in an interior.
    GameId WorldSpaceFormID;
    //! Parent cell of the ping, only meaningful for interiors.
    GameId CellFormID;
};
