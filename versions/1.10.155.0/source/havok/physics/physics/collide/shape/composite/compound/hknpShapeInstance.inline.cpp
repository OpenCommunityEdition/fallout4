// The inline functions and templates of headers that the original's compiler wrote out for hknpShapeInstance.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMatrix3f;
class __declspec(dllexport) hkVector4fComparison;

#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template void hkRefPtr<hknpShape const>::operator=(hknpShape const *);

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
#endif
