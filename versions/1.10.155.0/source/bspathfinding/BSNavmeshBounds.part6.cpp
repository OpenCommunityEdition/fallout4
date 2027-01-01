#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include "BSSpinLock.h"
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x142513fa0
// BSPathingStream::Trait<BSNavmeshBounds::NavMeshBoundsTriangle>::Write   bspathingstream.h:64
namespace f4m_142513fb0 {
struct Stream_142513fb0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void WriteUInt16(uint16_t value);
};

// Sends each of the three 16-bit values through the stream's seventh virtual function; answers true.
bool BSPathingStream_Trait_Write(Stream_142513fb0* stream, const uint16_t* values)
{
    stream->WriteUInt16(values[0]);
    stream->WriteUInt16(values[1]);
    stream->WriteUInt16(values[2]);
    return true;
}
}   // namespace f4m_142513fb0
