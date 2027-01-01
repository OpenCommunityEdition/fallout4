#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x1417398c0
// BSIPassByTargetTriggerModifierSingleton::BSIPassByTargetTriggerModifierSingleton   bsipassbytargettriggermodifiersingleton.cpp:22
namespace f4m_1417398d0 {
struct DispatchObject1417398d0 { const void* dispatch; };
extern const char DAT_142dc2c68[];

DispatchObject1417398d0* BSIPassByTargetTriggerModifierSingleton_ctor(DispatchObject1417398d0* self)
{
    self->dispatch = DAT_142dc2c68;
    return self;
}
}   // namespace f4m_1417398d0

// @f4 0x1417398e0
// BSIPassByTargetTriggerModifierSingleton::~BSIPassByTargetTriggerModifierSingleton   bsipassbytargettriggermodifiersingleton.cpp:27
namespace f4m_1417398f0 {
struct C1417398f0 {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char DAT_142dc2c68;

void BSIPassByTargetTriggerModifierSingleton_dtor(C1417398f0* self)
{
    self->vptr = &DAT_142dc2c68;
}
}   // namespace f4m_1417398f0

// @f4 0x1417398f0
// BSIPassByTargetTriggerModifierSingleton::`scalar deleting destructor'
namespace f4m_141739900 {
void BSIPassByTargetTriggerModifierSingleton_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* BSIPassByTargetTriggerModifierSingleton_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSIPassByTargetTriggerModifierSingleton_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141739900
