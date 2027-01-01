#include "f4_common.h"
#include <cstdint>
#include <xmemory>
#include <memory>
#include <new>
#include <vector>
#include <stdexcept>
#include <stdint.h>


// 1.10.163: 0x14260f240
namespace f4m_14260f240 {
struct Target
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

struct Object
{
    uint8_t unknown000[0x22648];
    Target* unknown22648;
};

void FUN_14260f240(Object* object, uint64_t value)
{
    object->unknown22648->unknown008 = value;
}
}   // namespace f4m_14260f240

// 1.10.163: 0x14260f3a0
namespace f4m_14260f3a0 {
// Setter for the pointer at +0x22660.
// src: reasoned name unknown; kept as the placeholder.

struct Object14260f3a0 {
    uint8_t unk00[0x22660];
    void* unk22660;

    void FUN_14260f3a0(void* value);
};

void Object14260f3a0::FUN_14260f3a0(void* value)
{
    unk22660 = value;
}
}   // namespace f4m_14260f3a0

// 1.10.163: 0x14260f3b0
namespace f4m_14260f3b0 {
namespace bnet {
class BaseHttpRequest;

void FUN_14260f3b0(BaseHttpRequest*)
{
}
}
}   // namespace f4m_14260f3b0

// 1.10.163: 0x14260f3c0
namespace f4m_14260f3c0 {
uintptr_t FUN_14260f3c0(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}
}   // namespace f4m_14260f3c0

// 1.10.163: 0x14260f3d0
namespace f4m_14260f3d0 {
uintptr_t FUN_14260f3d0(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}
}   // namespace f4m_14260f3d0

// 1.10.163: 0x14260f3e0
namespace f4m_14260f3e0 {
struct Entry_14269be20 {
    char data[0x2040];
};
struct Object_14269be20 {
    char pad00[0x20];
    Entry_14269be20 entries[1];  // 20
};

// Returns entry index of the array at +0x20 (0x2040-byte entries).
Entry_14269be20* FUN_14260f3e0(Object_14269be20* object, size_t index)
{
    return &object->entries[index];
}
}   // namespace f4m_14260f3e0

// 1.10.163: 0x14260f3f0
namespace f4m_14260f3f0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_14260f3f0(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;

    src->unk00 = 0;
    src->unk08 = 0;
    src->unk10 = 0;
}
}   // namespace f4m_14260f3f0

// 1.10.163: 0x14260f420
namespace f4m_14260f420 {
// Does nothing (an empty override or callback).
void FUN_14260f420()
{
}
}   // namespace f4m_14260f420

// 1.10.163: 0x14260f430
namespace f4m_14260f430 {
// Does nothing (an empty override or callback).
void FUN_14260f430()
{
}
}   // namespace f4m_14260f430

// 1.10.163: 0x14260f440
namespace f4m_14260f440 {
// Does nothing (an empty override or callback).
void FUN_14260f440()
{
}
}   // namespace f4m_14260f440

// 1.10.163: 0x14260f450
namespace f4m_14260f450 {
// Does nothing (an empty override or callback).
void FUN_14260f450()
{
}
}   // namespace f4m_14260f450

// 1.10.163: 0x14260f460
namespace f4m_14260f460 {
struct _Vec_14260f460 {
    void* first;
    void* last;
    void* end;
};

struct _Elem_14260f460 {
    _Vec_14260f460 a;
    uint8_t pad18[0x68];
    _Vec_14260f460 b;
    uint8_t pad_tail[0x1fa8];
};

extern "C" {
extern void (* const DAT_1465a34c0)(void*);
}

static __forceinline void ClearVec_14260f460(_Vec_14260f460* v) {
    if (v->first) {
        DAT_1465a34c0(v->first);
        v->first = 0;
        v->last = 0;
        v->end = 0;
    }
}

static __forceinline void DestroyElem_14260f460(_Elem_14260f460* e) {
    if (e) {
        ClearVec_14260f460(&e->b);
        ClearVec_14260f460(&e->a);
    }
}

// Destroys vector pairs across [0x80] stride 0x2040.
// src: reasoned name
void DestroyRange_14260f460(void* unused, _Elem_14260f460* first, _Elem_14260f460* last) {
    for (; first != last; ++first) {
        DestroyElem_14260f460(first);
    }
}
}   // namespace f4m_14260f460

// 1.10.163: 0x14260f560
namespace f4m_14260f560 {
size_t FUN_14260f560(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 8256);
    const size_t maxSize = 0x7f01fc07f01fcULL;
    if (maxSize - cap / 2 < cap) {
        cap = 0;
    } else {
        cap += cap / 2;
    }
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace f4m_14260f560

// 1.10.163: 0x14260f5c0
namespace f4m_14260f5c0 {
struct Buffer
{
    uint16_t* begin;
    uint8_t unknown008[0x8];
    uint16_t* end;
};

uint64_t FUN_14260f5c0(const Buffer* buffer, uint64_t value)
{
    uint64_t capacity = buffer->end - buffer->begin;
    uint64_t half = capacity >> 1;
    uint64_t limit = 0x7fffffffffffffffULL - half;
    if (limit < capacity)
        capacity = 0;
    else
        capacity += half;
    if (capacity < value)
        capacity = value;
    return capacity;
}
}   // namespace f4m_14260f5c0

// 1.10.163: 0x14260f600
namespace f4m_14260f600 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_14260f600(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_14260f600

// 1.10.163: 0x14260f620
namespace f4m_14260f620 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_14260f620(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_14260f620

// 1.10.163: 0x14260f640
namespace f4m_14260f640 {
// FUN_14260f640: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result_14260f640 {
    Result_14260f640(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object_14260f640 {
    uint64_t unk00;  // 00

    Result_14260f640 FUN_14260f640(void* a_value);
};

Result_14260f640 Object_14260f640::FUN_14260f640(void* a_value)
{
    return Result_14260f640(a_value);
}
}   // namespace f4m_14260f640

// 1.10.163: 0x14260f650
namespace f4m_14260f650 {
// Does nothing (an empty override or callback).
void FUN_14260f650()
{
}
}   // namespace f4m_14260f650

// 1.10.163: 0x14260f660
namespace f4m_14260f660 {
// Does nothing (an empty override or callback).
void FUN_14260f660()
{
}
}   // namespace f4m_14260f660

// 1.10.163: 0x14260f670
namespace f4m_14260f670 {
// Does nothing (an empty override or callback).
void FUN_14260f670()
{
}
}   // namespace f4m_14260f670
