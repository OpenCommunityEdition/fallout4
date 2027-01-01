// The inline functions and templates of headers that the original's compiler wrote out for hclCollideAndSolveTaskCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclShape;
class __declspec(dllexport) hclRegularContactHandler;

#include <xmmintrin.h>
#include "havok/cloth/cloth/collide/shape/hclshape.h"
#include "havok/cloth/cloth/collide/shape/taperedcapsule/hcltaperedcapsuleshape.h"
#include "havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcontacthandler.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/collide/shape/hclshape.h"
#include "havok/source/common/base/container/array/hkarray.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hkBool const * hkArrayBase<hkBool>::begin() const;
template struct Emit<unsigned int (hclTaperedCapsuleShape::BoundingVolume::*)(const hkVector4f &) const, &hclTaperedCapsuleShape::BoundingVolume::containsPoint>;
template void hkArrayBase<unsigned short>::setSizeUnchecked(int);
template void hkArrayBase<float>::setSizeUnchecked(int);
