#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141ab94f0
// hkxAnimatedFloat::getClassType   hkxanimatedfloat.h:29
namespace f4m_141ab9500 {
extern unsigned char hkxAnimatedFloatClass_f[];

void* hkxAnimatedFloat_getClassType()
{
    return hkxAnimatedFloatClass_f;
}
}   // namespace f4m_141ab9500
