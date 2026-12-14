#include <Messages/NotifyPlayerRevive.h>

void NotifyPlayerRevive::SerializeRaw(TiltedPhoques::Buffer::Writer& aWriter) const noexcept
{
    Serialization::WriteVarInt(aWriter, PlayerId);
    Serialization::WriteVarInt(aWriter, ReviverId);
}

void NotifyPlayerRevive::DeserializeRaw(TiltedPhoques::Buffer::Reader& aReader) noexcept
{
    ServerMessage::DeserializeRaw(aReader);

    PlayerId = Serialization::ReadVarInt(aReader) & 0xFFFFFFFF;
    ReviverId = Serialization::ReadVarInt(aReader) & 0xFFFFFFFF;
}
