// The inline functions and templates of headers that the original's compiler wrote out for RagdollFurnitureListener.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpMotion;

#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotion.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template void hkFlags<void, int>::andWith(int);
template unsigned int hkFlags<void, int>::noneIsSet(int) const;

#ifdef BETAVERSION
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
#endif
