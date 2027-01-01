#include "f4_common.h"
#include <stdexcept>
#include <vector>
#include <cstdint>
#include <new>
#include <stdarg.h>
#include <memory>


// 1.10.163: 0x1426966d0
namespace f4m_1426966d0 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_1426966d0(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_1426966d0

// 1.10.163: 0x142696830
namespace f4m_142696830 {
void FUN_142696830(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_142696830

// 1.10.163: 0x142696840
namespace f4m_142696840 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_142696840(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_142696840

// 1.10.163: 0x142696850
namespace f4m_142696850 {
struct Entry
{
    unsigned char payload[0xc0];
};

struct EntryArrayHeader
{
    unsigned char metadata[0x20];

    Entry* FUN_142696850(size_t index);
};

Entry* EntryArrayHeader::FUN_142696850(size_t index)
{
    Entry* entries = reinterpret_cast<Entry*>(this + 1);
    return entries + index;
}
}   // namespace f4m_142696850

// 1.10.163: 0x142696860
namespace f4m_142696860 {
struct _Vec_142696860 {
    void* first;
    void* last;
    void* end;
};

struct _Elem_142696860 {
    _Vec_142696860 a;
    uint8_t pad18[0x48];
    _Vec_142696860 b;
    uint8_t pad_tail[0x48];
};

extern "C" {
extern void (* const DAT_1465a34c0)(void*);
}

static __forceinline void ClearVec_142696860(_Vec_142696860* v) {
    if (v->first) {
        DAT_1465a34c0(v->first);
        v->first = 0;
        v->last = 0;
        v->end = 0;
    }
}

static __forceinline void DestroyElem_142696860(_Elem_142696860* e) {
    if (e) {
        ClearVec_142696860(&e->b);
        ClearVec_142696860(&e->a);
    }
}

// Destroys vector pairs across [0x60] stride 0xc0.
// src: reasoned name
void DestroyRange_142696860(void* unused, _Elem_142696860* first, _Elem_142696860* last) {
    for (; first != last; ++first) {
        DestroyElem_142696860(first);
    }
}
}   // namespace f4m_142696860

// 1.10.163: 0x142696900
namespace f4m_142696900 {
size_t FUN_142696900(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 192);
    const size_t maxSize = 0x155555555555555ULL;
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
}   // namespace f4m_142696900

// 1.10.163: 0x142696960
namespace f4m_142696960 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_142696960(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_142696960

// 1.10.163: 0x142696980
namespace f4m_142696980 {
// Does nothing (an empty override or callback).
void FUN_142696980()
{
}
}   // namespace f4m_142696980

// 1.10.163: 0x142696d90
namespace f4m_142696d90 {
extern "C" void (__fastcall *DAT_1465a34c0)(void* ptr);

struct _Vec_142696d90 {
    void* ptr;
    void* end;
    void* cap;
};

struct _Pair_142696d90 {
    _Vec_142696d90 a;
    uint8_t pad18[0x48];
    _Vec_142696d90 b;
};

// Releases both vector buffers in the pair if non-null and zeroes their bounds.
// src: reasoned name
void FreePair_142696d90(void* unused, _Pair_142696d90* p) {
    if (p) {
        if (p->b.ptr) {
            DAT_1465a34c0(p->b.ptr);
            p->b.ptr = 0;
            p->b.end = 0;
            p->b.cap = 0;
        }
        if (p->a.ptr) {
            DAT_1465a34c0(p->a.ptr);
            p->a.ptr = 0;
            p->a.end = 0;
            p->a.cap = 0;
        }
    }
}
}   // namespace f4m_142696d90
