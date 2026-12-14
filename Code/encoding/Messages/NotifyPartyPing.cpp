#include <Messages/NotifyPartyPing.h>

void NotifyPartyPing::SerializeRaw(TiltedPhoques::Buffer::Writer& aWriter) const noexcept
{
    Serialization::WriteVarInt(aWriter, SenderId);
    Position.Serialize(aWriter);
    WorldSpaceFormID.Serialize(aWriter);
    CellFormID.Serialize(aWriter);
}

void NotifyPartyPing::DeserializeRaw(TiltedPhoques::Buffer::Reader& aReader) noexcept
{
    ServerMessage::DeserializeRaw(aReader);

    SenderId = Serialization::ReadVarInt(aReader) & 0xFFFFFFFF;
    Position.Deserialize(aReader);
    WorldSpaceFormID.Deserialize(aReader);
    CellFormID.Deserialize(aReader);
}
