#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include "NiExtraData.h"
#include "NiPoint3.h"
#include <stdint.h>


// 1.10.163: 0x1428a2be0
namespace f4m_1428a2be0 {
// Rounds the pointer up to 8 bytes; null stays null.
void* FUN_1428a2be0(char* pointer)
{
    if (!pointer) {
        return 0;
    }
    return reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
}
}   // namespace f4m_1428a2be0

// 1.10.163: 0x1428a2c00
namespace f4m_1428a2c00 {
extern "C" uintptr_t FUN_1428a2c00(void* self)
{
    if (self == nullptr)
    {
        return 0;
    }

    uintptr_t addr = reinterpret_cast<uintptr_t>(self) + 7;
    addr &= ~0x7;

    return addr;
}
}   // namespace f4m_1428a2c00

// 1.10.163: 0x1428a2c20
namespace f4m_1428a2c20 {
struct TargetObject {
    void* vtable;
    uint32_t unk08;
};

void FUN_1428a2c20(TargetObject* self, void* out_ptr, int32_t index) {
    uint32_t base_val = self->unk08;
    void* vtable_ptr = self->vtable;
    void* target_array = (void*)((uintptr_t)base_val + ((uintptr_t)index * 8));
    void* final_ptr = *(void**)((uint8_t*)target_array + (uintptr_t)vtable_ptr);
    *(void**)out_ptr = final_ptr;
}
}   // namespace f4m_1428a2c20

// 1.10.163: 0x1428a2c40
namespace f4m_1428a2c40 {
struct Record_1428a2c40 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};
struct Object_1428a2c40 {
    char* base;       // 00
    uint32_t offset;  // 08
};

// Copies record index of the table at base+offset.
void FUN_1428a2c40(Object_1428a2c40* object, Record_1428a2c40* out, int index)
{
    const Record_1428a2c40* records = reinterpret_cast<const Record_1428a2c40*>(object->base + object->offset);
    out->a = records[index].a;
    out->b = records[index].b;
    out->c = records[index].c;
    out->d = records[index].d;
}
}   // namespace f4m_1428a2c40

// 1.10.163: 0x1428a2c70
namespace f4m_1428a2c70 {
struct Record_1428a2c70 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
    uint32_t e;
    uint32_t f;
};
struct Object_1428a2c70 {
    char* base;       // 00
    uint32_t offset;  // 08
};

// Copies the 24-byte record index of the table at base+offset.
void FUN_1428a2c70(Object_1428a2c70* object, Record_1428a2c70* out, int index)
{
    const Record_1428a2c70* records = reinterpret_cast<const Record_1428a2c70*>(object->base + object->offset);
    out->a = records[index].a;
    out->b = records[index].b;
    out->c = records[index].c;
    out->d = records[index].d;
    out->e = records[index].e;
    out->f = records[index].f;
}
}   // namespace f4m_1428a2c70

// 1.10.163: 0x1428a2cb0
namespace f4m_1428a2cb0 {
struct Element_1428a2cb0
{
    uint32_t unk00;   
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
    uint32_t unk10;   
};

struct Container_1428a2cb0
{
    Element_1428a2cb0* data;   
    uint32_t unk08;            
};

void FUN_1428a2cb0(Container_1428a2cb0* container, Element_1428a2cb0* out, int index)
{
    Element_1428a2cb0* base = (Element_1428a2cb0*)((uint8_t*)container->data + container->unk08);
    *out = base[index];
}
}   // namespace f4m_1428a2cb0

// 1.10.163: 0x1428a2cf0
namespace f4m_1428a2cf0 {
struct Element_1428a2cf0
{
    uint32_t unk00;   
    uint32_t unk04;   
    uint32_t unk08;   
    uint32_t unk0c;   
    uint32_t unk10;   
};

struct Container_1428a2cf0
{
    Element_1428a2cf0* data;   
    uint32_t unk08;            
};

void FUN_1428a2cf0(Container_1428a2cf0* container, Element_1428a2cf0* out, int index)
{
    Element_1428a2cf0* base = (Element_1428a2cf0*)((uint8_t*)container->data + container->unk08);
    *out = base[index];
}
}   // namespace f4m_1428a2cf0

// 1.10.163: 0x1428a2d30
namespace f4m_1428a2d30 {
// Reasoned: a buffer of 32-bit values starting at an offset (0x08) into the data (0x00); reads value i.
struct FUN_1428a2d30_Buffer
{
    void FUN_1428a2d30(uint32_t* out, int32_t index) const;

    uint8_t* data;   // 0x00
    uint32_t offset; // 0x08
};

void FUN_1428a2d30_Buffer::FUN_1428a2d30(uint32_t* out, int32_t index) const
{
    *out = *reinterpret_cast<const uint32_t*>(data + (offset + (int64_t)index * 4));
}
}   // namespace f4m_1428a2d30

// 1.10.163: 0x1428a2d50
namespace f4m_1428a2d50 {
// Returns the one of the two with the smaller value (the first on a tie).
const int32_t* FUN_1428a2d50(const int32_t* a, const int32_t* b)
{
    return *a <= *b ? a : b;
}
}   // namespace f4m_1428a2d50

// 1.10.163: 0x1428a2d60
namespace f4m_1428a2d60 {
void FUN_1428a2d60(unsigned __int64* destination, const unsigned __int64* source)
{
    *destination = *source;
}
}   // namespace f4m_1428a2d60

// 1.10.163: 0x1428a2d70
namespace f4m_1428a2d70 {
// src: REASONED copies the observed fields in order.
void CopyDword0To0And4To4And8To8AndCToC(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
    dest[3] = src[3];
}
}   // namespace f4m_1428a2d70

// 1.10.163: 0x1428a2d90
namespace f4m_1428a2d90 {
struct Record_1428a2d90 {
    uint32_t values[6];
};

// Copies a 24-byte record.
void FUN_1428a2d90(Record_1428a2d90* to, const Record_1428a2d90* from)
{
    *to = *from;
}
}   // namespace f4m_1428a2d90

// 1.10.163: 0x1428a2dc0
namespace f4m_1428a2dc0 {
struct Value
{
    uint32_t elements[5];
};

void FUN_1428a2dc0(Value* destination, const Value* source)
{
    *destination = *source;
}
}   // namespace f4m_1428a2dc0

// 1.10.163: 0x1428a2de0
namespace f4m_1428a2de0 {
struct Value
{
    uint32_t elements[5];
};

void FUN_1428a2de0(Value* destination, const Value* source)
{
    *destination = *source;
}
}   // namespace f4m_1428a2de0

// 1.10.163: 0x1428a2e00
namespace f4m_1428a2e00 {
void FUN_1428a2e00(uint32_t *destination, const uint32_t *source)
{
    *destination = *source;
}
}   // namespace f4m_1428a2e00

// 1.10.163: 0x1428a2e10
namespace f4m_1428a2e10 {
void* FUN_1428a2e10(void** self) { *self = NULL; return self; }
}   // namespace f4m_1428a2e10

// 1.10.163: 0x1428a2e20
namespace f4m_1428a2e20 {
struct Point3_1428a2e20
{
    float x;
    float y;
    float z;
};

struct Segment_1428a2e20
{
    Point3_1428a2e20 start;
    Point3_1428a2e20 end;
};

Segment_1428a2e20* FUN_1428a2e20(Segment_1428a2e20* segment, const Point3_1428a2e20* start, const Point3_1428a2e20* end)
{
    segment->start.x = 0.0f;
    segment->start.y = 0.0f;
    segment->start.z = 0.0f;
    segment->end.x = 0.0f;
    segment->end.y = 0.0f;
    segment->end.z = 0.0f;

    segment->start.x = start->x;
    segment->start.y = start->y;
    segment->start.z = start->z;

    segment->end.x = end->x;
    segment->end.y = end->y;
    segment->end.z = end->z;

    return segment;
}
}   // namespace f4m_1428a2e20

// 1.10.163: 0x1428a2e60
namespace f4m_1428a2e60 {
struct Bounds_1428a2e60 {
    float min[3];
    float max[3];
};

// Resets to an empty box (min at +FLT_MAX, max at -FLT_MAX).
Bounds_1428a2e60* FUN_1428a2e60(Bounds_1428a2e60* bounds)
{
    bounds->min[0] = 3.402823466e+38f;
    bounds->min[1] = 3.402823466e+38f;
    bounds->min[2] = 3.402823466e+38f;
    bounds->max[0] = -3.402823466e+38f;
    bounds->max[1] = -3.402823466e+38f;
    bounds->max[2] = -3.402823466e+38f;
    return bounds;
}
}   // namespace f4m_1428a2e60

// 1.10.163: 0x1428a2e90
namespace f4m_1428a2e90 {
struct Obj {
    void* m_value;
};

extern "C" char DAT_14309b3c0;
Obj* FUN_1428a2e90(Obj* self) { self->m_value = &DAT_14309b3c0; return self; }
}   // namespace f4m_1428a2e90

// 1.10.163: 0x1428a2ea0
namespace f4m_1428a2ea0 {
// Layout of the record written by this function: a 64-bit key at offset 0 and three 32-bit values after it.
struct Record20 {
    uint64_t key;
    uint32_t first;
    uint32_t second;
    uint32_t third;
};

// Fills the record and returns it.
Record20* FUN_1428a2ea0(Record20* out, uint64_t key, uint32_t first, uint32_t second, uint32_t third) {
    out->key = key;
    out->first = first;
    out->third = third;
    out->second = second;
    return out;
}
}   // namespace f4m_1428a2ea0

// 1.10.163: 0x1428a2ec0
namespace f4m_1428a2ec0 {
struct Self1428a2ec0 {
    int value;
};

// src: reasoned - stores a dword and returns the object
Self1428a2ec0* FUN_1428a2ec0(Self1428a2ec0* self, int value)
{
    self->value = value;
    return self;
}
}   // namespace f4m_1428a2ec0

// 1.10.163: 0x1428a2ed0
namespace f4m_1428a2ed0 {
struct Integer {
    int value;
};

Integer* FUN_1428a2ed0(Integer* integer)
{
    integer->value = 0;
    return integer;
}
}   // namespace f4m_1428a2ed0

// 1.10.163: 0x1428a2ee0
namespace f4m_1428a2ee0 {
// The Umbra runtime tome generator's result object; the shared headers do not carry it yet.
namespace Umbra
{
class RuntimeTomeGenerator
{
public:
    class Result
    {
    public:
        Result();
    };
};
}

// A base whose leading member is its table pointer.

// The global tables the two parts of the object point at.
extern "C" char DAT_14309b3e8;
extern "C" char DAT_14309b400;

// Forwards to the allocator it was given.
class ForwardingAllocator
{
public:
    ForwardingAllocator(void* parent) : m_table(&DAT_14309b3e8), m_parent(parent) {}
    ~ForwardingAllocator();

    void* m_table;    // +0x00
    void* m_parent;   // +0x08
};

// Hands out memory from one buffer.
class FixedBufferAllocator
{
public:
    FixedBufferAllocator() : m_table(&DAT_14309b400), m_buffer(0), m_size(0), m_used(0) {}
    ~FixedBufferAllocator();

    void* m_table;    // +0x00
    void* m_buffer;   // +0x08
    void* m_size;     // +0x10
    uint8_t m_used;   // +0x18
};

class UmbraObject
{
public:
    UmbraObject(void* arg);

    ForwardingAllocator m_first;     // +0x00
    FixedBufferAllocator m_second;   // +0x10
    uint8_t m_30;         // 0x30
    uint8_t m_unused31[7];
    Umbra::RuntimeTomeGenerator::Result m_result;   // 0x38
};

// src: PC_PDB_2019 0x1428a2ee0
UmbraObject::UmbraObject(void* arg)
    : m_first(arg),
      m_second(),
      m_30(0),
      m_result()
{
}
}   // namespace f4m_1428a2ee0

// 1.10.163: 0x1428a2f40
namespace f4m_1428a2f40 {
extern const void* const DAT_14309b3c0[];
extern const void* const DAT_14309b3e8[];
extern const void* const DAT_14309b400[];

namespace Umbra
{
class Allocator;

class AllocatorBase
{
public:
    AllocatorBase(const void* const* vtable) : m_vtable(vtable)
    {
    }

    ~AllocatorBase()
    {
        m_vtable = DAT_14309b3c0;
    }

    const void* const* m_vtable;
};

class ForwardingAllocator : public AllocatorBase
{
public:
    ForwardingAllocator(Allocator* parent) : AllocatorBase(DAT_14309b3e8), m_parent(parent)
    {
    }

    Allocator* m_parent;
};

class FixedBufferAllocator : public AllocatorBase
{
public:
    FixedBufferAllocator(void* buffer, size_t size) : AllocatorBase(DAT_14309b400), m_buffer(buffer), m_size(size), m_initialized(false)
    {
    }

    void* m_buffer;
    size_t m_size;
    bool m_initialized;
};

class RuntimeTomeGenerator
{
public:
    class Result
    {
    public:
        Result();
        ~Result()
        {
            FUN_1428e7690(this, false);
        }

        static void FUN_1428e7690(Result* result, bool keepTome);

        void* m_data[4];
    };
};

class ImpTomeCollection
{
public:
    ImpTomeCollection(void* buffer, size_t size);

private:
    ForwardingAllocator m_allocator;
    FixedBufferAllocator m_bufferAllocator;
    bool m_ownsResult;
    RuntimeTomeGenerator::Result m_result;
};

// src: PDB 1.10.155 0x1428a2f40 (Umbra::ImpTomeCollection::ImpTomeCollection(void*, size_t))
ImpTomeCollection::ImpTomeCollection(void* buffer, size_t size)
    : m_allocator(0), m_bufferAllocator(buffer, size), m_ownsResult(false)
{
}
}
}   // namespace f4m_1428a2f40
