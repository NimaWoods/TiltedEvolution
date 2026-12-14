#pragma once

#include "Message.h"
#include <Structs/Vector3_NetQuantize.h>
#include <Structs/GameId.h>

/**
 * @brief Relays a party member's ping to the rest of the party.
 */
struct NotifyPartyPing final : ServerMessage
{
    static constexpr ServerOpcode Opcode = kNotifyPartyPing;

    NotifyPartyPing() : ServerMessage(Opcode)
    {
    }

    void SerializeRaw(TiltedPhoques::Buffer::Writer& aWriter) const noexcept override;
    void DeserializeRaw(TiltedPhoques::Buffer::Reader& aReader) noexcept override;

    bool operator==(const NotifyPartyPing& acRhs) const noexcept
    {
        return GetOpcode() == acRhs.GetOpcode() && SenderId == acRhs.SenderId && Position == acRhs.Position &&
               WorldSpaceFormID == acRhs.WorldSpaceFormID && CellFormID == acRhs.CellFormID;
    }

    uint32_t SenderId{};
    Vector3_NetQuantize Position;
    //! Parent worldspace of the ping, zero when the ping was placed in an interior.
    GameId WorldSpaceFormID;
    //! Parent cell of the ping, only meaningful for interiors.
    GameId CellFormID;
};
