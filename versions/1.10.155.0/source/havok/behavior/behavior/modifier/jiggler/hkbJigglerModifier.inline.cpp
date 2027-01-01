// The inline functions and templates of headers that the original's compiler wrote out for hkbJigglerModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbJigglerGroup;
class __declspec(dllexport) hkbJigglerModifier;

#include <xmmintrin.h>
#include "havok/behavior/behavior/modifier/jiggler/hkbjigglergroup.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/modifier/jiggler/hkbjigglermodifier.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template void hkArrayUtil::constructWithCopy<hkbJigglerGroup *>(hkbJigglerGroup **, int, hkbJigglerGroup *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbJigglerGroup *>(hkbJigglerGroup **, int, hkTrait::TraitBool<1>);
template hkArray<hkbJigglerGroup *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbJigglerGroup *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbJigglerGroup *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbJigglerGroup *>::hkArrayBase();
template hkEnum<hkbJigglerModifier::JiggleCoordinates, signed char>::hkEnum(hkbJigglerModifier::JiggleCoordinates);
template hkEnum<hkbJigglerModifier::JiggleCoordinates, signed char>::hkEnum();
template hkArray<hkbJigglerGroup *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbJigglerGroup *>::~hkArrayBase();
template hkbJigglerGroup *& hkArrayBase<hkbJigglerGroup *>::operator[](int);
template hkbJigglerGroup *const & hkArrayBase<hkbJigglerGroup *>::operator[](int) const;
template void hkArrayBase<hkbJigglerGroup *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbJigglerGroup *>::_pushBack(hkMemoryAllocator &, hkbJigglerGroup *const &);
template void hkArrayBase<hkQsTransformf>::_pushBack(hkMemoryAllocator &, hkQsTransformf const &);
template void hkArrayBase<hkbJigglerGroup *>::clear();
template void hkArray<hkbJigglerGroup *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbJigglerGroup *>::getCapacity() const;
template int hkArrayBase<hkbJigglerGroup *>::getSize() const;
template void hkArray<hkbJigglerGroup *, hkContainerHeapAllocator>::pushBack(hkbJigglerGroup *const &);
template void hkArray<hkQsTransformf, hkContainerHeapAllocator>::pushBack(hkQsTransformf const &);
