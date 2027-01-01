// The inline functions and templates of headers that the original's compiler wrote out for hknpDynamicCompoundShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#endif

template void hkArrayUtil::construct<hkcdDynamicTree::Codec32>(hkcdDynamicTree::Codec32 *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext>(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHBin>(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHBin *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkcdDynamicTree::Codec32>(hkcdDynamicTree::Codec32 *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext>(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHBin>(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHBin *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHTask>(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHTask *, int, hkTrait::TraitBool<0>);

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
template void hkArrayUtil::constructWithArray<unsigned short>(unsigned short *, int, unsigned short const *, hkTrait::TraitBool<1>);
#endif
