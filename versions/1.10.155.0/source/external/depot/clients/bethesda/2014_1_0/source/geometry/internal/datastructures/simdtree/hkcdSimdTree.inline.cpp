// The inline functions and templates of headers that the original's compiler wrote out for hkcdSimdTree.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/geometry/internal/datastructures/simdtree/hkcdsimdtree.h"

int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
template unsigned int hkVector4fComparison::allAreSet<15>() const;
template void hkArrayUtil::constructWithCopy<bool>(bool *, int, bool const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkcdDynamicSimdTree::Location>(hkcdDynamicSimdTree::Location *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<bool>(bool *, int, hkTrait::TraitBool<1>);
template int hkVector4f::getIndexOfMinComponent<4>() const;
template void hkVector4f::setHorizontalMin<4>(hkVector4f const &);
template void hkIntVector::setShiftLeft32<1>(hkIntVector const &);
