#include "f4_common.h"
#include <stdexcept>


// 1.10.163: 0x1426b10b0
namespace f4m_1426b10b0 {
struct Element_1426b10b0 {
    char data[0x4a0];
};
void FUN_1426aa550(Element_1426b10b0* element);

// Destroys the element (when there is one).
inline void Destroy_1426b10b0(Element_1426b10b0* element)
{
    if (element) {
        FUN_1426aa550(element);
    }
}

// Destroys the elements of [first, last).
void FUN_1426b10b0(void* allocator, Element_1426b10b0* first, Element_1426b10b0* last)
{
    for (; first != last; ++first) {
        Destroy_1426b10b0(first);
    }
}
}   // namespace f4m_1426b10b0

// 1.10.163: 0x1426b1100
namespace f4m_1426b1100 {
size_t FUN_1426b1100(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 1264);
    const size_t maxSize = 0x33d91d2a2067b2ULL;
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
}   // namespace f4m_1426b1100

// 1.10.163: 0x1426b1160
namespace f4m_1426b1160 {
size_t FUN_1426b1160(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 376);
    const size_t maxSize = 0xae4c415c9882b9ULL;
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
}   // namespace f4m_1426b1160

// 1.10.163: 0x1426b11c0
namespace f4m_1426b11c0 {
size_t FUN_1426b11c0(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 448);
    const size_t maxSize = 0x92492492492492ULL;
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
}   // namespace f4m_1426b11c0

// 1.10.163: 0x1426b1220
namespace f4m_1426b1220 {
size_t FUN_1426b1220(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 1808);
    const size_t maxSize = 0x243f6f0243f6f0ULL;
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
}   // namespace f4m_1426b1220

// 1.10.163: 0x1426b1280
namespace f4m_1426b1280 {
size_t FUN_1426b1280(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 72);
    const size_t maxSize = 0x38e38e38e38e38eULL;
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
}   // namespace f4m_1426b1280

// 1.10.163: 0x1426b12e0
namespace f4m_1426b12e0 {
size_t FUN_1426b12e0(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 1184);
    const size_t maxSize = 0x3759f22983759fULL;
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
}   // namespace f4m_1426b12e0

// 1.10.163: 0x1426b1340
namespace f4m_1426b1340 {
struct LargeRecord
{
    unsigned char storage[49120];
};

struct LargeRecordVector
{
    LargeRecord* first;
    LargeRecord* last;
    LargeRecord* limit;

    size_t FUN_1426b1340(size_t required) const;
};

size_t LargeRecordVector::FUN_1426b1340(size_t required) const
{
    size_t capacity = limit - first;
    const size_t maxCapacity = size_t(-1) / sizeof(LargeRecord);
    capacity = maxCapacity - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < required)
        capacity = required;
    return capacity;
}
}   // namespace f4m_1426b1340

// 1.10.163: 0x1426b13a0
namespace f4m_1426b13a0 {
struct Element_1426b13a0 {
    char data[0x200];
};
struct Vector_1426b13a0 {
    Element_1426b13a0* first;
    Element_1426b13a0* last;
    Element_1426b13a0* end;
};

// The capacity to grow to for count 512-byte elements (half again, at least count).
size_t FUN_1426b13a0(const Vector_1426b13a0* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0x7FFFFFFFFFFFFF - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}
}   // namespace f4m_1426b13a0

// 1.10.163: 0x1426b13e0
namespace f4m_1426b13e0 {
struct Element_1426b48f0 {
    char data[0x330];
};
struct Vector_1426b48f0 {
    Element_1426b48f0* first;
    Element_1426b48f0* last;
    Element_1426b48f0* end;
};

// The capacity to grow to for count 0x330-byte elements (half again, at least count).
size_t FUN_1426b13e0(Vector_1426b48f0* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0x50505050505050 - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}
}   // namespace f4m_1426b13e0

// 1.10.163: 0x1426b1440
namespace f4m_1426b1440 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1426b1440(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1426b1440

// 1.10.163: 0x1426b1460
namespace f4m_1426b1460 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1426b1460(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1426b1460

// 1.10.163: 0x1426b1480
namespace f4m_1426b1480 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1426b1480(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1426b1480

// 1.10.163: 0x1426b14a0
namespace f4m_1426b14a0 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1426b14a0(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1426b14a0

// 1.10.163: 0x1426b14c0
namespace f4m_1426b14c0 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1426b14c0(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1426b14c0

// 1.10.163: 0x1426b14e0
namespace f4m_1426b14e0 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1426b14e0(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1426b14e0

// 1.10.163: 0x1426b1500
namespace f4m_1426b1500 {
// FUN_1426b1500: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result_1426b1500 {
    Result_1426b1500(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object_1426b1500 {
    uint64_t unk00;  // 00

    Result_1426b1500 FUN_1426b1500(void* a_value);
};

Result_1426b1500 Object_1426b1500::FUN_1426b1500(void* a_value)
{
    return Result_1426b1500(a_value);
}
}   // namespace f4m_1426b1500

// 1.10.163: 0x1426b1510
namespace f4m_1426b1510 {
// FUN_1426b1510: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result_1426b1510 {
    Result_1426b1510(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object_1426b1510 {
    uint64_t unk00;  // 00

    Result_1426b1510 FUN_1426b1510(void* a_value);
};

Result_1426b1510 Object_1426b1510::FUN_1426b1510(void* a_value)
{
    return Result_1426b1510(a_value);
}
}   // namespace f4m_1426b1510

// 1.10.163: 0x1426b1520
namespace f4m_1426b1520 {
// FUN_1426b1520: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result_1426b1520 {
    Result_1426b1520(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object_1426b1520 {
    uint64_t unk00;  // 00

    Result_1426b1520 FUN_1426b1520(void* a_value);
};

Result_1426b1520 Object_1426b1520::FUN_1426b1520(void* a_value)
{
    return Result_1426b1520(a_value);
}
}   // namespace f4m_1426b1520

// 1.10.163: 0x1426b1530
namespace f4m_1426b1530 {
// FUN_1426b1530: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result_1426b1530 {
    Result_1426b1530(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object_1426b1530 {
    uint64_t unk00;  // 00

    Result_1426b1530 FUN_1426b1530(void* a_value);
};

Result_1426b1530 Object_1426b1530::FUN_1426b1530(void* a_value)
{
    return Result_1426b1530(a_value);
}
}   // namespace f4m_1426b1530

// 1.10.163: 0x1426b1540
namespace f4m_1426b1540 {
// FUN_1426b1540: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result_1426b1540 {
    Result_1426b1540(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object_1426b1540 {
    uint64_t unk00;  // 00

    Result_1426b1540 FUN_1426b1540(void* a_value);
};

Result_1426b1540 Object_1426b1540::FUN_1426b1540(void* a_value)
{
    return Result_1426b1540(a_value);
}
}   // namespace f4m_1426b1540

// 1.10.163: 0x1426b1550
namespace f4m_1426b1550 {
// FUN_1426b1550: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result_1426b1550 {
    Result_1426b1550(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object_1426b1550 {
    uint64_t unk00;  // 00

    Result_1426b1550 FUN_1426b1550(void* a_value);
};

Result_1426b1550 Object_1426b1550::FUN_1426b1550(void* a_value)
{
    return Result_1426b1550(a_value);
}
}   // namespace f4m_1426b1550

// 1.10.163: 0x1426b1560
namespace f4m_1426b1560 {
// Does nothing (an empty override or callback).
void FUN_1426b1560()
{
}
}   // namespace f4m_1426b1560

// 1.10.163: 0x1426b1570
namespace f4m_1426b1570 {
// Does nothing (an empty override or callback).
void FUN_1426b1570()
{
}
}   // namespace f4m_1426b1570

// 1.10.163: 0x1426b1580
namespace f4m_1426b1580 {
// Does nothing (an empty override or callback).
void FUN_1426b1580()
{
}
}   // namespace f4m_1426b1580

// 1.10.163: 0x1426b1590
namespace f4m_1426b1590 {
// Does nothing (an empty override or callback).
void FUN_1426b1590()
{
}
}   // namespace f4m_1426b1590

// 1.10.163: 0x1426b15a0
namespace f4m_1426b15a0 {
// Does nothing (an empty override or callback).
void FUN_1426b15a0()
{
}
}   // namespace f4m_1426b15a0

// 1.10.163: 0x1426b15b0
namespace f4m_1426b15b0 {
// Does nothing (an empty override or callback).
void FUN_1426b15b0()
{
}
}   // namespace f4m_1426b15b0

// 1.10.163: 0x1426b15c0
namespace f4m_1426b15c0 {
// Does nothing (an empty override or callback).
void FUN_1426b15c0()
{
}
}   // namespace f4m_1426b15c0

// 1.10.163: 0x1426b15d0
namespace f4m_1426b15d0 {
// Does nothing (an empty override or callback).
void FUN_1426b15d0()
{
}
}   // namespace f4m_1426b15d0

// 1.10.163: 0x1426b15e0
namespace f4m_1426b15e0 {
// Does nothing (an empty override or callback).
void FUN_1426b15e0()
{
}
}   // namespace f4m_1426b15e0
