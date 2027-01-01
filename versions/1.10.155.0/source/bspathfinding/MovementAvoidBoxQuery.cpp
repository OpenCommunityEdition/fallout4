#include "f4_common.h"
#include "NiPoint3.h"
#include <new>
#include "BSTArray.h"
#include <cstdint>
#include <float.h>
#include <stdint.h>

// @f4 0x14256bbb0
// MovementAvoidBoxQuery::Write   movementavoidboxquery.cpp:25
namespace f4m_14256bbc0 {
void BSPathingLocation_Write(void* object, void* target);

struct Stream_14256bbc0 {
    virtual void Unused0();
    virtual void WriteFloat(float value);
};

// Writes the object's common part (BSPathingLocation_Write), then its three floats at +0x30, +0x34 and +0x38 to the stream.
void MovementAvoidBoxQuery_Write(char* object, Stream_14256bbc0* stream)
{
    BSPathingLocation_Write(object, stream);
    stream->WriteFloat(*reinterpret_cast<float*>(object + 0x30));
    stream->WriteFloat(*reinterpret_cast<float*>(object + 0x34));
    stream->WriteFloat(*reinterpret_cast<float*>(object + 0x38));
}
}   // namespace f4m_14256bbc0

// @f4 0x14256bc00
// MovementAvoidBoxQuery::Read   movementavoidboxquery.cpp:36
namespace f4m_14256bc10 {
void BSPathingLocation_Read(void* object, void* target);

struct Stream_14256bc10 {
    virtual void Unused0();
    virtual void Transfer(void* value);
};

// Passes the object's common part (BSPathingLocation_Read), then its three 32-bit values at +0x30, +0x34 and +0x38, through
// the stream.
void MovementAvoidBoxQuery_Read(char* object, Stream_14256bc10* stream)
{
    BSPathingLocation_Read(object, stream);
    stream->Transfer(object + 0x30);
    stream->Transfer(object + 0x34);
    stream->Transfer(object + 0x38);
}
}   // namespace f4m_14256bc10
