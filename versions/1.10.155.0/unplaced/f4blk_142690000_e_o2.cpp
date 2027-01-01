#include "f4_common.h"
#include <new>
#include <vector>
#include <intrin.h>


// 1.10.163: 0x14269e070
namespace f4m_14269e070 {
void FUN_14269e070(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_14269e070

// 1.10.163: 0x14269e080
namespace f4m_14269e080 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_14269e080(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_14269e080

// 1.10.163: 0x14269e090
namespace f4m_14269e090 {
struct Object_14269e090
{
    uint32_t* FUN_14269e090(uint64_t index);

    uint8_t unk00[0x20];
    uint32_t items[1]; // 0x20
};

// The address of the item at the index.
uint32_t* Object_14269e090::FUN_14269e090(uint64_t index)
{
    return &items[index];
}
}   // namespace f4m_14269e090

// 1.10.163: 0x14269e0a0
namespace f4m_14269e0a0 {
struct Object_14269e0a0
{
    uint32_t* FUN_14269e0a0(uint64_t index);

    uint8_t unk00[0x20];
    uint32_t items[1]; // 0x20
};

// The address of the item at the index.
uint32_t* Object_14269e0a0::FUN_14269e0a0(uint64_t index)
{
    return &items[index];
}
}   // namespace f4m_14269e0a0

// 1.10.163: 0x14269e0b0
namespace f4m_14269e0b0 {
struct FUN_14269e0b0_Target
{
    void* ptr00;
    void* ptr08;
    uintptr_t unk10;
};

extern "C" uintptr_t FUN_14269e0b0(FUN_14269e0b0_Target* self)
{
    void* ptr00 = self->ptr00;
    void* ptr08 = self->ptr08;

    if (ptr00 != ptr08)
    {
        return self->unk10 - reinterpret_cast<uintptr_t>(ptr00);
    }

    return 0x20;
}
}   // namespace f4m_14269e0b0

// 1.10.163: 0x14269e0d0
namespace f4m_14269e0d0 {
// Three positions in an array of uint32_t.  src: reasoned name
struct Span {
    uint32_t* first;
    uint32_t* second;
    uint32_t* third;

    int64_t FUN_14269e0d0() const;
};

// The count from first to third, or 32 when the span is empty.
int64_t Span::FUN_14269e0d0() const
{
    return first != second ? third - first : 32;
}
}   // namespace f4m_14269e0d0

// 1.10.163: 0x14269e0f0
namespace f4m_14269e0f0 {
struct StandInStruct {
    void* first;
    void* second;

};

void* FUN_14269e0f0(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace f4m_14269e0f0

// 1.10.163: 0x14269e100
namespace f4m_14269e100 {
struct Buf_14269e100
{
    uint32_t* data;       // 0x00
    uint32_t* inlineData; // 0x08
    char pad[8];
    int64_t index;        // 0x18
    uint32_t* FUN_14269e100();
};

uint32_t* Buf_14269e100::FUN_14269e100()
{
    if (data != inlineData)
        return data + index;
    return (uint32_t*)this + (index + 8);
}
}   // namespace f4m_14269e100

// 1.10.163: 0x14269e120
namespace f4m_14269e120 {
struct TargetStruct
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void FUN_14269e120(TargetStruct* self)
{
    void* val = self->unk00;
    self->unk18 = 0;
    if (val != self->unk08)
    {
        self->unk08 = val;
    }
}
}   // namespace f4m_14269e120

// 1.10.163: 0x14269e140
namespace f4m_14269e140 {
struct Object_14269e140
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_14269e140(const Object_14269e140* object)
{
    return object->value;
}
}   // namespace f4m_14269e140

// 1.10.163: 0x14269ee10
namespace f4m_14269ee10 {
int FUN_14259b790(__int64, __int64, __int64);

static inline const uint64_t& min_id(const uint64_t& a, const uint64_t& b)
{
    return b < a ? b : a;
}

__int64 FUN_14269ee10(__int64 first, __int64 last, __int64 key)
{
    __int64 cursor;
    unsigned int r;
    __int64 nodekey2;
    __int64 keyValue2;
    __int64 result;
    __int64 node = first;
    if (first != last) {
        cursor = first + 16;
        do {
            if (*(uint64_t*)cursor == *(uint64_t*)((char*)key + 8)) {
                uint64_t keyValue = *(uint64_t*)((char*)key + 8);
                uint64_t nodekey = *(uint64_t*)cursor;
                auto t1 = *(__int64*)((char*)cursor - 8);
                r = FUN_14259b790(t1, *(__int64*)key, min_id(nodekey, keyValue));
                if ((uint64_t)r <= 0) {
                    nodekey2 = *(__int64*)cursor;
                    keyValue2 = *(__int64*)((char*)key + 8);
                    if (nodekey2 != keyValue2) {
                        r = (unsigned __int64)nodekey2 > (unsigned __int64)keyValue2 ? 1 : -1;
                    }
                    if (r == 0) {
                        result = node;
                        return result;
                    }
                }
            }
            node += 72;
            cursor += 72;
        } while (node != last);
        result = node;
        return result;
    }
    else {
    return first;
}
}
}   // namespace f4m_14269ee10
