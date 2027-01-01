// The inline functions and templates of headers that the original's compiler wrote out for hkpStaticCompoundShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace hkcdStaticTree { class __declspec(dllexport) DefaultTreeStorage6; }
class __declspec(dllexport) hkVector4f;
class __declspec(dllexport) hkQsTransformf;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/internal/math/hkvector4utilinternal.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictree.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
hkSimdFloat32 (*phkVector4UtilInternal_surfaceArea)(const hkAabb &) = &hkVector4UtilInternal::surfaceArea;
unsigned int (*phkMath_max2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::max2<unsigned int, unsigned int>;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template void hkArray<unsigned int, hkContainerHeapAllocator>::append<unsigned int>(hkArrayBase<unsigned int> const &);
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::copyTo<hkcdDynamicTree::DefaultTree48Storage>(hkcdDynamicTree::DefaultTree48Storage &) const;
template unsigned int hkPointerMapCast<unsigned int, unsigned __int64>::LoadCast(unsigned __int64);
template unsigned __int64 hkPointerMapCast<unsigned int, unsigned __int64>::StoreCast(unsigned int);
