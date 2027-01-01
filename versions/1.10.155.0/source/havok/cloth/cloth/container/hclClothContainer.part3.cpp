#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141f808e0
// hclClothContainer::hclClothContainer   hclclothcontainer.cpp:20
namespace f4m_141f808f0 {
struct DispatchObject141f808f0 { const void* dispatch; };
extern const char DAT_142ea7ea8[];

DispatchObject141f808f0* hclClothContainer_ctor(DispatchObject141f808f0* self)
{
    self->dispatch = DAT_142ea7ea8;
    return self;
}
}   // namespace f4m_141f808f0
