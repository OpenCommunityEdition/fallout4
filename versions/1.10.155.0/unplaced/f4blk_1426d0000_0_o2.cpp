#include "f4_common.h"
#include <new>
#include <memory>
#include <stdint.h>


// 1.10.163: 0x1426d0020
namespace f4m_1426d0020 {
struct Object_1426d0020 {
    char pad00[8];
    char* member;  // 08
};

// Returns the object that holds the member at +8 (the member sits 0x730 bytes into it).
void* FUN_1426d0020(Object_1426d0020* object)
{
    return object->member - 0x730;
}
}   // namespace f4m_1426d0020

// 1.10.163: 0x1426d0030
namespace f4m_1426d0030 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr24(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x24;
}
}   // namespace f4m_1426d0030

// 1.10.163: 0x1426d0050
namespace f4m_1426d0050 {
struct Entry_1426d0050 {
    char data[0x730];
};
struct Object_1426d0050 {
    Entry_1426d0050* begin;     // 00
    Entry_1426d0050* end;       // 08
    Entry_1426d0050* capacity;  // 10
};

// The capacity in entries, or 1 when the array is empty.
size_t FUN_1426d0050(Object_1426d0050* object)
{
    Entry_1426d0050* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 1;
}
}   // namespace f4m_1426d0050

// 1.10.163: 0x1426d0090
namespace f4m_1426d0090 {
struct FUN_1426d0090_Element
{
    uint8_t data[1840];
};

// Reasoned: vector size for 1840-byte elements.
struct FUN_1426d0090_Vector
{
    ptrdiff_t FUN_1426d0090() const;

    FUN_1426d0090_Element* begin; // 0x00
    FUN_1426d0090_Element* end;   // 0x08
    FUN_1426d0090_Element* last;  // 0x10
};

ptrdiff_t FUN_1426d0090_Vector::FUN_1426d0090() const
{
    return last - begin;
}
}   // namespace f4m_1426d0090

// 1.10.163: 0x1426d00c0
namespace f4m_1426d00c0 {
struct StandInStruct {
    void* first;
    void* second;

};

void* FUN_1426d00c0(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace f4m_1426d00c0

// 1.10.163: 0x1426d00d0
namespace f4m_1426d00d0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" uint64_t FUN_1426d00d0(TargetStruct* self)
{
    uint64_t rdx = self->unk00;
    uint64_t rax = self->unk18;

    if (rdx != self->unk08)
    {
        return (rdx + rax * 8);
    }

    return (uintptr_t)self + (rax + 4) * 8;
}
}   // namespace f4m_1426d00d0

// 1.10.163: 0x1426d00f0
namespace f4m_1426d00f0 {
extern "C" void FUN_142672d70(void* self);
extern "C" void FUN_1426d0170(void* self);

struct Cls_1426d00f0 {
    void* unk00;
    void* unk08;
    uint8_t unk10[8];
    uint64_t unk18;
    uint8_t unk20[0x730];
};

extern "C" void FUN_1426d00f0(Cls_1426d00f0* self)
{
    if (self->unk00 == self->unk08) {
        uint64_t i = 0;
        if (self->unk18 > 0) {
            uint8_t* p = self->unk20;
            do {
                FUN_142672d70(p);
                ++i;
                p += 0x730;
            } while (i < self->unk18);
            self->unk18 = 0;
            return;
        }
        self->unk18 = 0;
        return;
    }
    FUN_1426d0170(self);
    self->unk18 = 0;
}
}   // namespace f4m_1426d00f0
