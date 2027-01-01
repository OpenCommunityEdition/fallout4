#include "f4_common.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <string.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141cfdee0
// BSPSysSubTexModifier::BSPSysSubTexModifier   bspsyssubtexmodifier.cpp:36
namespace f4m_141cfdef0 {
extern "C" void* BSFixedString_ctor(void* self, const char* str);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void NiPSysModifier_ctor_2(void* self, void* name, uint32_t flags);
extern "C" uint8_t DAT_142e34678[];

struct Cls_141cfdef0 {
    void* vftable;
    uint8_t unk08[0x28];
    float unk30;
    float unk34;
    float unk38;
    float unk3c;
    float unk40;
    float unk44;
    float unk48;
};

extern "C" Cls_141cfdef0* BSPSysSubTexModifier_ctor(Cls_141cfdef0* self, const char* name, float a, float b,
                                        float c, float d, float e, float f, float g)
{
    uint8_t buf[8];
    void* str = BSFixedString_ctor(buf, name);
    NiPSysModifier_ctor_2(self, str, 0xbb8);
    BSFixedString_dtor(buf);
    self->vftable = DAT_142e34678;
    self->unk30 = a;
    self->unk34 = b;
    self->unk38 = c;
    self->unk3c = d;
    self->unk40 = e;
    self->unk44 = f;
    self->unk48 = g;
    return self;
}
}   // namespace f4m_141cfdef0

// @f4 0x142af5990
// `dynamic initializer for 'BSPSysSubTexModifier::ms_RTTI''   bspsyssubtexmodifier.cpp:21
namespace f4m_142af59a0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPSysSubTexModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysSubTexModifier type by name.  src: STRING "BSPSysSubTexModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSPSysSubTexModifier_ms_RTTI, "BSPSysSubTexModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace f4m_142af59a0
