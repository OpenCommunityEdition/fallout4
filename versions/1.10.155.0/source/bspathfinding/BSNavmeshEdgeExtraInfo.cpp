#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14255b050
// BSNavmeshEdgeExtraInfo::Write   bsnavmeshedgeextrainfo.cpp:32
namespace f4m_14255b060 {
struct Stream_14255b060 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Write(uint32_t value);
};

void BSNavmeshTriangleEdgePortal_Write(void* member, Stream_14255b060* stream);

// Writes the object's first 32-bit value to the stream (its fifth virtual function), then the member at +0x4 with
// BSNavmeshTriangleEdgePortal_Write.
void BSNavmeshEdgeExtraInfo_Write(uint32_t* object, Stream_14255b060* stream)
{
    stream->Write(object[0]);
    BSNavmeshTriangleEdgePortal_Write(object + 1, stream);
}
}   // namespace f4m_14255b060

// @f4 0x14255b090
// BSNavmeshEdgeExtraInfo::Read   bsnavmeshedgeextrainfo.cpp:41
namespace f4m_14255b0a0 {
struct Stream_14255b0a0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Read(uint32_t* value);
};

void BSNavmeshTriangleEdgePortal_Read(void* member, Stream_14255b0a0* stream);

// Reads the object's first 32-bit value from the stream (its fifth virtual function), then the member at +0x4
// (BSNavmeshTriangleEdgePortal_Read).
void BSNavmeshEdgeExtraInfo_Read(uint32_t* object, Stream_14255b0a0* stream)
{
    uint32_t value;
    stream->Read(&value);
    object[0] = value;
    BSNavmeshTriangleEdgePortal_Read(object + 1, stream);
}
}   // namespace f4m_14255b0a0

// @f4 0x14255b0e0
// BSNavmeshEdgeExtraInfo::FixupNumericID   bsnavmeshedgeextrainfo.cpp:52
namespace f4m_14255b0f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x4];
    unsigned char m4; // +0x4
};

void BSNavmeshTriangleEdgePortal_FixupNumericID(void*);

void BSNavmeshEdgeExtraInfo_FixupNumericID(Object* apArg1)
{
    BSNavmeshTriangleEdgePortal_FixupNumericID(&apArg1->m4);
}
}   // namespace f4m_14255b0f0
