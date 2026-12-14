#include <Messages/NotifyPlayerDownedState.h>

void NotifyPlayerDownedState::SerializeRaw(TiltedPhoques::Buffer::Writer& aWriter) const noexcept
{
    Serialization::WriteVarInt(aWriter, PlayerId);
    Serialization::WriteBool(aWriter, Downed);
}

void NotifyPlayerDownedState::DeserializeRaw(TiltedPhoques::Buffer::Reader& aReader) noexcept
{
    ServerMessage::DeserializeRaw(aReader);

    PlayerId = Serialization::ReadVarInt(aReader) & 0xFFFFFFFF;
    Downed = Serialization::ReadBool(aReader);
}
