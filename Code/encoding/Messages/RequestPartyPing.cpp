#include <Messages/RequestPartyPing.h>

void RequestPartyPing::SerializeRaw(TiltedPhoques::Buffer::Writer& aWriter) const noexcept
{
    Position.Serialize(aWriter);
    WorldSpaceFormID.Serialize(aWriter);
    CellFormID.Serialize(aWriter);
}

void RequestPartyPing::DeserializeRaw(TiltedPhoques::Buffer::Reader& aReader) noexcept
{
    ClientMessage::DeserializeRaw(aReader);

    Position.Deserialize(aReader);
    WorldSpaceFormID.Deserialize(aReader);
    CellFormID.Deserialize(aReader);
}
