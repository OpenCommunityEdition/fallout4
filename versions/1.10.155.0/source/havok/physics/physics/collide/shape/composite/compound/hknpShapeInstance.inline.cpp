// The inline functions and templates of headers that the original's compiler wrote out for hknpShapeInstance.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMatrix3f;
class __declspec(dllexport) hkVector4fComparison;
struct __declspec(dllexport) hknpShapeInstance;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template void hkRefPtr<hknpShape const>::operator=(hknpShape const *);
