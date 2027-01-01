// The inline functions and templates of headers that the original's compiler wrote out for hclBonePlanesSetupObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclBonePlanesConstraintSet;
class __declspec(dllexport) hclVertexSelectionInput;
class __declspec(dllexport) hkVector4f;

#include <xmmintrin.h>
#include "havok/cloth/cloth/constraint/boneplanes/hclboneplanesconstraintset.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template void hkArrayUtil::constructWithCopy<hclBonePlanesConstraintSet::BonePlane>(hclBonePlanesConstraintSet::BonePlane *, int, hclBonePlanesConstraintSet::BonePlane const &, hkTrait::TraitBool<0>);



template hclBonePlanesConstraintSet::BonePlane const * hkAddByteOffsetConst<hclBonePlanesConstraintSet::BonePlane>(hclBonePlanesConstraintSet::BonePlane const *, __int64);

















template void hkArrayBase<hclBonePlanesConstraintSet::BonePlane>::_pushBack(hkMemoryAllocator &, hclBonePlanesConstraintSet::BonePlane const &);






template void hkArray<hclBonePlanesConstraintSet::BonePlane, hkContainerHeapAllocator>::pushBack(hclBonePlanesConstraintSet::BonePlane const &);




