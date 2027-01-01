#include "f4_common.h"
#include <stdexcept>
#include <vector>
#include <new>
#include <string.h>


// 1.10.163: 0x142672010
namespace f4m_142672010 {
// Does nothing (an empty override or callback).
void FUN_142672010()
{
}
}   // namespace f4m_142672010

// 1.10.163: 0x1426721b0
namespace f4m_1426721b0 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_1426721b0 {
    uint64_t raw[0x518 / 8];
};

struct Vec_1426721b0 {
    Elem_1426721b0* first;
    Elem_1426721b0* last;
    Elem_1426721b0* end;

    void FUN_1426721b0();
};

void FUN_142670eb0(Elem_1426721b0* p);

// src: reasoned name (destroy and free element range)
void Vec_1426721b0::FUN_1426721b0() {
    Elem_1426721b0* p = first;
    if (p) {
        for (Elem_1426721b0* q = last; p != q; ++p) {
            if (p) {
                FUN_142670eb0(p);
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_1426721b0

// 1.10.163: 0x142672a60
namespace f4m_142672a60 {
// src: reasoned
struct RangeBuf {
    volatile uint64_t pBegin, pCur; uint64_t pEnd, pCap;
    volatile uint8_t bFlag;
    void Init() { pBegin = 0; pCur = 0; pEnd = 0; pCap = 0; bFlag = 0; pCur = pBegin; }
};
// src: reasoned
struct Small { uint64_t v; uint8_t f; void Init() { v = 0; f = 0; } };
// src: reasoned
struct Quad { uint64_t a, b, c, d; void Init() { a = 0; b = 0; c = 0; d = 0; } };
// src: reasoned
struct Triple { uint64_t a, b, c; void Init() { a = 0; b = 0; c = 0; } };
// src: reasoned
struct Head { uint64_t a; uint32_t b; void Init() { a = (uint64_t)-1; b = 0xf; } };
struct Holder {
    char pad0[0x8];
    RangeBuf m0;
    char pad1[0x30];
    RangeBuf m1;
    char pad2[0xc8];
    RangeBuf m2;
    char pad3[0x38];
    RangeBuf m3;
    char pad4[0x38];
    RangeBuf m4;
    char pad5[0x38];
    RangeBuf m5;
    char pad6[0x30];
    RangeBuf m6;
    char pad7[0x50];
    Small m7;
    char pad8[0x100];
    Quad m8;
    char pad9[0x20];
    Quad m9;
};
Holder* FUN_142672a60(Holder* self) {
    self->m0.Init();
    self->m1.Init();
    self->m2.Init();
    self->m3.Init();
    self->m4.Init();
    self->m5.Init();
    self->m6.Init();
    self->m7.Init();
    self->m8.Init();
    self->m9.Init();
    return self;
}
}   // namespace f4m_142672a60

// 1.10.163: 0x142672be0
namespace f4m_142672be0 {
struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint8_t unknown028;
};

Object* FUN_142672be0(Object* object)
{
    memset(&object->unknown008, 0, 0x21);
    object->unknown010 = object->unknown008;
    return object;
}
}   // namespace f4m_142672be0

// 1.10.163: 0x142672c10
namespace f4m_142672c10 {
struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint8_t unknown028;
};

Object* FUN_142672c10(Object* object)
{
    memset(&object->unknown008, 0, 0x21);
    object->unknown010 = object->unknown008;
    return object;
}
}   // namespace f4m_142672c10

// 1.10.163: 0x142672c40
namespace f4m_142672c40 {
struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint8_t unknown028;
};

Object* FUN_142672c40(Object* object)
{
    memset(&object->unknown008, 0, 0x21);
    object->unknown010 = object->unknown008;
    return object;
}
}   // namespace f4m_142672c40
