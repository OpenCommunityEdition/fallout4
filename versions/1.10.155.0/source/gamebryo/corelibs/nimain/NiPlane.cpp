#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>

// @f4 0x141baac50
// NiPlane::NiPlane   niplane.cpp:21
namespace f4m_141baac60 {
// src: PC_PDB_2019 0x141baac60
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Point
{
    float x;          // 0x00
    float y;          // 0x04
    float z;          // 0x08
    volatile int w;   // 0x0c

    Point* init();
};

Point* Point::init()
{
    x = NiPoint3_ZERO;
    y = DAT_145c08da4;
    z = DAT_145c08da8;
    w = 0;
    return this;
}
}   // namespace f4m_141baac60

// @f4 0x141baac90
// NiPlane::NiPlane   niplane.cpp:27
namespace f4m_141baaca0 {
struct Vector3 { float x,y,z; }; struct Plane { Vector3 normal; float constant; Plane(const Vector3& n,float c); };
Plane::Plane(const Vector3& n,float c):normal(n),constant(c) {}
}   // namespace f4m_141baaca0

// @f4 0x141baacb0
// NiPlane::NiPlane   niplane.cpp:33
namespace f4m_141baacc0 {
struct Vec4_141baacc0
{
    float x;
    float y;
    float z;
    float w;
};

Vec4_141baacc0* NiPlane_ctor(Vec4_141baacc0* result, const Vec4_141baacc0* a, const Vec4_141baacc0* b)
{
    result->x = a->x;
    result->y = a->y;
    result->z = a->z;
    result->w = a->x * b->x + a->y * b->y + a->z * b->z;
    return result;
}
}   // namespace f4m_141baacc0

// @f4 0x141baae40
// NiPlane::LoadBinary   niplane.cpp:53
namespace f4m_141baae50 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The file's stream sits at +0x398.  src: reasoned name
struct File {
    char unknown000[0x398];
    Stream* stream;
};

// A record with a 4-byte field at +0xc.  src: reasoned name
struct Record {
    char unknown000[0xc];
    uint32_t value;

    void NiPlane_LoadBinary(File* file);
};

void NiPoint3_LoadBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiPlane_LoadBinary(File* file)
{
    NiPoint3_LoadBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_141baae50

// @f4 0x141baae90
// NiPlane::SaveBinary   niplane.cpp:59
namespace f4m_141baaea0 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0xc.  src: reasoned name
struct Record {
    char unknown000[0xc];
    uint32_t value;

    void NiPlane_SaveBinary(File* file);
};

void NiPoint3_SaveBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::NiPlane_SaveBinary(File* file)
{
    NiPoint3_SaveBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_141baaea0
