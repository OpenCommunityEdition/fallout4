// The inline functions and templates of headers that the original's compiler wrote out for hkcdDynamicAabbTree.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace hkcdDynamicTree { class __declspec(dllexport) DefaultTree48Storage; }
class __declspec(dllexport) hkAabb;
struct __declspec(dllexport) hkcdRay;

#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/geometry/internal/types/hkcdray.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template unsigned int hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::getAnscenstor(unsigned int, int) const;
template unsigned int hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::nextOptimizationNode();
template unsigned int hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::updateAabbFromChildrenAndCheckContainement(unsigned int, hkAabb const &);

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
#endif
