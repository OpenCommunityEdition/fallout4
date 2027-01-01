#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x141720f60
// BSILookAtModifierSingleton::BSILookAtModifierSingleton   bsilookatmodifiersingleton.cpp:22
namespace f4m_141720f70 {
struct DispatchObject141720f70 { const void* dispatch; };
extern const char DAT_142dc26e8[];

DispatchObject141720f70* BSILookAtModifierSingleton_ctor(DispatchObject141720f70* self)
{
    self->dispatch = DAT_142dc26e8;
    return self;
}
}   // namespace f4m_141720f70

// @f4 0x141720f80
// BSILookAtModifierSingleton::~BSILookAtModifierSingleton   bsilookatmodifiersingleton.cpp:27
namespace f4m_141720f90 {
struct C141720f90 {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char DAT_142dc26e8;

void BSILookAtModifierSingleton_dtor(C141720f90* self)
{
    self->vptr = &DAT_142dc26e8;
}
}   // namespace f4m_141720f90

// @f4 0x141720f90
// BSILookAtModifierSingleton::`scalar deleting destructor'
namespace f4m_141720fa0 {
void BSILookAtModifierSingleton_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* BSILookAtModifierSingleton_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSILookAtModifierSingleton_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141720fa0
