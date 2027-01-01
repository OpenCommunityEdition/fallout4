// The inline functions and templates of headers that the original's compiler wrote out for hkcdStaticAabbTree.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace hkcdStaticTree { class __declspec(dllexport) DefaultTreeStorage6; }
class __declspec(dllexport) hkcdDynamicAabbTree;

#include <xmmintrin.h>
#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h"
#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/datastructures/dynamictree/hkcddynamicaabbtree.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictree.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
hkSimdFloat32 (*phkVector4UtilInternal_surfaceArea)(const hkAabb &) = &hkVector4UtilInternal::surfaceArea;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::copyTo<hkcdDynamicTree::DefaultTree48Storage>(hkcdDynamicTree::DefaultTree48Storage &) const;
