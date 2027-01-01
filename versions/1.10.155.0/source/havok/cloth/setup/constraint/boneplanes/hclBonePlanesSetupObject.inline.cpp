// The inline functions and templates of headers that the original's compiler wrote out for hclBonePlanesSetupObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hclBonePlanesConstraintSet;
class __declspec(dllexport) hkVector4f;
#endif

#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/cloth/cloth/constraint/boneplanes/hclboneplanesconstraintset.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template void hkArrayUtil::constructWithCopy<hclBonePlanesConstraintSet::BonePlane>(hclBonePlanesConstraintSet::BonePlane *, int, hclBonePlanesConstraintSet::BonePlane const &, hkTrait::TraitBool<0>);
template hclBonePlanesConstraintSet::BonePlane const * hkAddByteOffsetConst<hclBonePlanesConstraintSet::BonePlane>(hclBonePlanesConstraintSet::BonePlane const *, __int64);
template void hkArrayBase<hclBonePlanesConstraintSet::BonePlane>::_pushBack(hkMemoryAllocator &, hclBonePlanesConstraintSet::BonePlane const &);
template void hkArray<hclBonePlanesConstraintSet::BonePlane, hkContainerHeapAllocator>::pushBack(hclBonePlanesConstraintSet::BonePlane const &);
#endif
