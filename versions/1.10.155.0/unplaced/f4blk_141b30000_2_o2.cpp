#include "f4_common.h"
#include <stdint.h>


// 1.10.163: 0x141b32990
namespace f4m_141b32990 {
extern "C" __declspec(dllimport) unsigned int __stdcall timeGetDevCaps(void* caps, unsigned int size);

struct TimeCaps_141b32990 {
    unsigned int periodMin;
    unsigned int periodMax;
};

// src: Windows import (timeGetDevCaps); the smallest timer period, at least 1 ms. Name unknown.
unsigned int FUN_141b32990()
{
    unsigned int period = 1;
    TimeCaps_141b32990 caps;
    if (timeGetDevCaps(&caps, 8) == 0) {
        period = caps.periodMin > period ? caps.periodMin : period;
    }
    return period;
}
}   // namespace f4m_141b32990

// 1.10.163: 0x141b329e0
namespace f4m_141b329e0 {
extern "C" void* FUN_142936d38(void* dest, int value, size_t count);
extern "C" void FUN_141b35a20(void* self);
extern "C" void FUN_141b35a00(void* self);
extern "C" void FUN_141b35a10(void* self);

struct Cls_141b329e0 {
    uint8_t unk00[4];
    uint32_t field04;
    uint8_t unk08[4];
    uint8_t field0c[0x10];
    uint8_t field1c[0xc];
    uint8_t field28[0x24];
    uint8_t field4c;
};

extern "C" void FUN_141b329e0(Cls_141b329e0* self)
{
    FUN_142936d38(self, 0, 0x78);
    self->field04 = 0x80808080U;
    self->field4c = 0;
    FUN_141b35a20(&self->field0c);
    FUN_141b35a00(&self->field1c);
    FUN_141b35a10(&self->field28);
}
}   // namespace f4m_141b329e0

// 1.10.163: 0x141b32a20
namespace f4m_141b32a20 {
extern uint8_t DAT_145b5cdf0;

bool FUN_141b32a20()
{
    return DAT_145b5cdf0 != 0;
}
}   // namespace f4m_141b32a20
