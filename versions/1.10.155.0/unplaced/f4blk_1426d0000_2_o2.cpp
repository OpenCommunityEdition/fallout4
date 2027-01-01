#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xutility>
#include <stdexcept>
#include <new>
#include <vector>


// 1.10.163: 0x1426d2490
namespace f4m_1426d2490 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem_1426d2490 {
    uint8_t raw[0x298];
};

struct DynArray_1426d2490;
extern void FUN_1426d28c0(DynArray_1426d2490* self, size_t count);
extern void FUN_1426d3590(DynArray_1426d2490* self, const Elem_1426d2490& val);
extern void FUN_14268c940(DynArray_1426d2490* self);

struct DynArray_1426d2490 {
    Elem_1426d2490* m_first;
    Elem_1426d2490* m_last;
    Elem_1426d2490* m_end;
    size_t m_inlineSize;
    Elem_1426d2490 m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_1426d2490::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x62b2e43dafcea6ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426d28c0(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        FUN_1426d3590(this, m_inlineBuf[i]);
    }
    FUN_14268c940(this);
}
}   // namespace f4m_1426d2490

// 1.10.163: 0x1426d2570
namespace f4m_1426d2570 {
size_t FUN_1426d2570(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 1272);
    const size_t maxSize = 0x3385a29dc94203ULL;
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
}   // namespace f4m_1426d2570

// 1.10.163: 0x1426d25d0
namespace f4m_1426d25d0 {
struct Element_1426d25d0 {
    char data[0x198];
};
struct Vector_1426d25d0 {
    Element_1426d25d0* first;
    Element_1426d25d0* last;
    Element_1426d25d0* end;
};

// The capacity to grow to for count 0x198-byte elements (half again, at least count).
size_t FUN_1426d25d0(const Vector_1426d25d0* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0xA0A0A0A0A0A0A0 - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}
}   // namespace f4m_1426d25d0

// 1.10.163: 0x1426d2630
namespace f4m_1426d2630 {
struct Element_1426d2630
{
    char data[0x298];
};

struct Vector_1426d2630
{
    Element_1426d2630* first;   // 0x00
    Element_1426d2630* last;    // 0x08
    Element_1426d2630* end;     // 0x10
};

// Growth policy of a 0x298-byte element vector: capacity grows by half, capped by the maximum size,
// and is at least the requested count.
size_t FUN_1426d2630(const Vector_1426d2630* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = ((size_t)-1 / sizeof(Element_1426d2630)) - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count)
        capacity = count;
    return capacity;
}
}   // namespace f4m_1426d2630

// 1.10.163: 0x1426d2690
namespace f4m_1426d2690 {
struct Range_1426d2690 {
    uintptr_t begin;
    uintptr_t end;
};

bool FUN_1426d2690(Range_1426d2690* range, uintptr_t address) {
    if (address < range->end && range->begin <= address)
        return true;
    return false;
}
}   // namespace f4m_1426d2690

// 1.10.163: 0x1426d26b0
namespace f4m_1426d26b0 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1426d26b0(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1426d26b0

// 1.10.163: 0x1426d26d0
namespace f4m_1426d26d0 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1426d26d0(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1426d26d0

// 1.10.163: 0x1426d26f0
namespace f4m_1426d26f0 {
// Does nothing (an empty override or callback).
void FUN_1426d26f0()
{
}
}   // namespace f4m_1426d26f0

// 1.10.163: 0x1426d2700
namespace f4m_1426d2700 {
// Does nothing (an empty override or callback).
void FUN_1426d2700()
{
}
}   // namespace f4m_1426d2700

// 1.10.163: 0x1426d2710
namespace f4m_1426d2710 {
// Does nothing (an empty override or callback).
void FUN_1426d2710()
{
}
}   // namespace f4m_1426d2710
