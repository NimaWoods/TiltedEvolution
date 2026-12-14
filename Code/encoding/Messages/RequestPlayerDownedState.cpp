#include <Messages/RequestPlayerDownedState.h>

void RequestPlayerDownedState::SerializeRaw(TiltedPhoques::Buffer::Writer& aWriter) const noexcept
{
    Serialization::WriteBool(aWriter, Downed);
}

void RequestPlayerDownedState::DeserializeRaw(TiltedPhoques::Buffer::Reader& aReader) noexcept
{
    ClientMessage::DeserializeRaw(aReader);

    Downed = Serialization::ReadBool(aReader);
}
