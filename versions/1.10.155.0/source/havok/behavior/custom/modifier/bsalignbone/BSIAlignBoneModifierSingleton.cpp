#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x141720f00
// BSIAlignBoneModifierSingleton::BSIAlignBoneModifierSingleton   bsialignbonemodifiersingleton.cpp:23
namespace f4m_141720f10 {
struct DispatchObject141720f10 { const void* dispatch; };
extern const char DAT_142dc26d0[];

DispatchObject141720f10* BSIAlignBoneModifierSingleton_ctor(DispatchObject141720f10* self)
{
    self->dispatch = DAT_142dc26d0;
    return self;
}
}   // namespace f4m_141720f10

// @f4 0x141720f20
// BSIAlignBoneModifierSingleton::~BSIAlignBoneModifierSingleton   bsialignbonemodifiersingleton.cpp:30
namespace f4m_141720f30 {
struct C141720f30 {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char DAT_142dc26d0;

void BSIAlignBoneModifierSingleton_dtor(C141720f30* self)
{
    self->vptr = &DAT_142dc26d0;
}
}   // namespace f4m_141720f30

// @f4 0x141720f30
// BSIAlignBoneModifierSingleton::`scalar deleting destructor'
namespace f4m_141720f40 {
void BSIAlignBoneModifierSingleton_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* BSIAlignBoneModifierSingleton_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSIAlignBoneModifierSingleton_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141720f40
