#include "f4_common.h"
#include "hknpSolverInfo.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f927a0
// hknpDestructionShapeProperties::hknpDestructionShapeProperties   hknpdestructionshapeproperties.cpp:28
namespace f4m_141f927b0 {
struct DispatchObject141f927b0 { const void* dispatch; };
extern const char DAT_142ea96b8[];

DispatchObject141f927b0* hknpDestructionShapeProperties_ctor(DispatchObject141f927b0* self)
{
    self->dispatch = DAT_142ea96b8;
    return self;
}
}   // namespace f4m_141f927b0

// @f4 0x141f927c0
// hknpDestructionShapeProperties::~hknpDestructionShapeProperties   hknpdestructionshapeproperties.cpp:34
namespace f4m_141f927d0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142c4a7c0[];
}

void hknpDestructionShapeProperties_dtor(void* self)
{
    *(void**)self = DAT_142c4a7c0;
}
}   // namespace f4m_141f927d0
