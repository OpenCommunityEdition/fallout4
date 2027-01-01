// The inline functions and templates of headers that the original's compiler wrote out for hknpMotionProperties.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionproperties.h"

__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
unsigned char (*phkMath_min2_unsigned_char_unsigned_char)(unsigned char, unsigned char) = &hkMath::min2<unsigned char, unsigned char>;
template hknpMotionProperties * hkAddByteOffset<hknpMotionProperties>(hknpMotionProperties *, __int64);
template void hkFlags<hknpMotionProperties::FlagsEnum, unsigned int>::orWith(unsigned int);
