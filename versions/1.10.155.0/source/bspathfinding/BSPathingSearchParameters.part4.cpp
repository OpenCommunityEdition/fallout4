#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "Setting.h"

// @f4 0x142562410
// BSPathingSearchParameters::BSPathingSearchParameters   bspathingsearchparameters.cpp:39
namespace f4m_142562420 {
// The two floats and the word below come from shared game data; the trailing
// word is a fixed discriminator value of eight.
extern float DAT_1438ad448;
extern float DAT_1438ad460;
extern uint16_t DAT_1438ad430;

struct InitRecord {
    float first;
    float second;
    uint16_t tag;
    uint16_t discriminator;
};

InitRecord* BSPathingSearchParameters_ctor(InitRecord* record) {
    record->first = DAT_1438ad448;
    record->second = DAT_1438ad460;
    record->tag = DAT_1438ad430;
    record->discriminator = 8;
    return record;
}
}   // namespace f4m_142562420

// @f4 0x142562450
// BSPathingSearchParameters::Write   bspathingsearchparameters.cpp:45
namespace f4m_142562460 {
struct Cls_142562460 {
    float f00;
    float f04;
    uint16_t u08;
    uint16_t u0a;
};

extern "C" void BSPathingSearchParameters_Write(Cls_142562460* self, void* obj)
{
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Fn8)(void*, float);
    reinterpret_cast<Fn8>(vtable[1])(obj, self->f00);
    vtable = *reinterpret_cast<void***>(obj);
    reinterpret_cast<Fn8>(vtable[1])(obj, self->f04);
    vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Fn30)(void*, uint16_t);
    reinterpret_cast<Fn30>(vtable[6])(obj, self->u08);
    vtable = *reinterpret_cast<void***>(obj);
    reinterpret_cast<Fn30>(vtable[6])(obj, self->u0a);
}
}   // namespace f4m_142562460

// @f4 0x1425624b0
// BSPathingSearchParameters::Read   bspathingsearchparameters.cpp:56
namespace f4m_1425624c0 {
struct Cls_1425624c0 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
};

extern "C" void BSPathingSearchParameters_Read(Cls_1425624c0* self, void* reader)
{
    void** vtable = *reinterpret_cast<void***>(reader);
    typedef void (*Fn8)(void*, void*);
    typedef void (*Fn30)(void*, void*);
    reinterpret_cast<Fn8>(vtable[1])(reader, self);
    vtable = *reinterpret_cast<void***>(reader);
    reinterpret_cast<Fn8>(vtable[1])(reader, &self->unk04);
    vtable = *reinterpret_cast<void***>(reader);
    reinterpret_cast<Fn30>(vtable[6])(reader, &self->unk08);
    vtable = *reinterpret_cast<void***>(reader);
    reinterpret_cast<Fn30>(vtable[6])(reader, &self->unk0a);
}
}   // namespace f4m_1425624c0
