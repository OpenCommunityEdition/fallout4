#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141739860
// BSIDirectAtModifierSingleton::BSIDirectAtModifierSingleton   bsidirectatmodifiersingleton.cpp:22
namespace f4m_141739870 {
struct DispatchObject141739870 { const void* dispatch; };
extern const char DAT_142dc2c48[];

DispatchObject141739870* BSIDirectAtModifierSingleton_ctor(DispatchObject141739870* self)
{
    self->dispatch = DAT_142dc2c48;
    return self;
}
}   // namespace f4m_141739870

// @f4 0x141739880
// BSIDirectAtModifierSingleton::~BSIDirectAtModifierSingleton   bsidirectatmodifiersingleton.cpp:27
namespace f4m_141739890 {
struct C141739890 {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char DAT_142dc2c48;

void BSIDirectAtModifierSingleton_dtor(C141739890* self)
{
    self->vptr = &DAT_142dc2c48;
}
}   // namespace f4m_141739890

// @f4 0x141739890
// BSIDirectAtModifierSingleton::`scalar deleting destructor'
namespace f4m_1417398a0 {
void BSIDirectAtModifierSingleton_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* BSIDirectAtModifierSingleton_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSIDirectAtModifierSingleton_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1417398a0
