// The inline functions and templates of headers that the original's compiler wrote out for hkcdSimdTree.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/geometry/internal/datastructures/simdtree/hkcdsimdtree.h"

template unsigned int hkVector4fComparison::allAreSet<15>() const;
template void hkArrayUtil::constructWithCopy<bool>(bool *, int, bool const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkcdDynamicSimdTree::Location>(hkcdDynamicSimdTree::Location *, int, hkTrait::TraitBool<0>);

#ifdef BETAVERSION
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
#endif
