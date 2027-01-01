// The inline functions and templates of headers that the original's compiler wrote out for hclCapsuleShapeReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclShape;
class __declspec(dllexport) hclCapsuleShape;
class __declspec(dllexport) hkVector4f;

#include "havok/cloth/cloth/collide/shape/capsule/hclcapsuleshape.h"
#include "havok/cloth/cloth/collide/shape/hclshape.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/cloth/cloth/collide/shape/hclshape.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template hkEnum<hclShapeType, int>::hkEnum();
template void hkEnum<hclShapeType, int>::operator=(hclShapeType);

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
#endif
