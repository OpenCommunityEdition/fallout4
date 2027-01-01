// The inline functions and templates of headers that the original's compiler wrote out for hkbFootIkModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbFootIkModifier;

#include <xmmintrin.h>
#include "havok/behavior/behavior/modifier/footik/hkbfootikmodifier.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
template void hkArrayUtil::destruct<hkbFootIkModifier::InternalLegData>(hkbFootIkModifier::InternalLegData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbFootIkModifier::Leg>(hkbFootIkModifier::Leg *, int, hkTrait::TraitBool<0>);
template hkArray<hkbFootIkModifier::InternalLegData, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbFootIkModifier::Leg, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbFootIkModifier::Leg, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbFootIkModifier::InternalLegData>::hkArrayBase();
template hkArrayBase<hkbFootIkModifier::Leg>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbFootIkModifier::Leg>::hkArrayBase();
template hkEnum<hkbFootIkModifier::AlignMode, signed char>::hkEnum(hkbFootIkModifier::AlignMode);
template hkEnum<hkbFootIkModifier::AlignMode, signed char>::hkEnum();
template hkArray<hkbFootIkModifier::InternalLegData, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbFootIkModifier::Leg, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbFootIkModifier::InternalLegData>::~hkArrayBase();
template hkArrayBase<hkbFootIkModifier::Leg>::~hkArrayBase();
template hkArray<hkbFootIkModifier::Leg, hkContainerHeapAllocator> & hkArray<hkbFootIkModifier::Leg, hkContainerHeapAllocator>::operator=(hkArray<hkbFootIkModifier::Leg, hkContainerHeapAllocator> const &);
template hkBool hkEnum<hkbFootIkModifier::AlignMode, signed char>::operator==(hkbFootIkModifier::AlignMode) const;
template hkbFootIkModifier::InternalLegData & hkArrayBase<hkbFootIkModifier::InternalLegData>::operator[](int);
template hkbFootIkModifier::Leg & hkArrayBase<hkbFootIkModifier::Leg>::operator[](int);
template hkbFootIkModifier::Leg const & hkArrayBase<hkbFootIkModifier::Leg>::operator[](int) const;
template void hkArrayBase<hkbFootIkModifier::InternalLegData>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbFootIkModifier::Leg>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkbFootIkModifier::InternalLegData>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkbFootIkModifier::Leg>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkbFootIkModifier::InternalLegData>::clear();
template void hkArrayBase<hkbFootIkModifier::Leg>::clear();
template void hkArray<hkbFootIkModifier::InternalLegData, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbFootIkModifier::Leg, hkContainerHeapAllocator>::clearAndDeallocate();
template hkArrayBase<hkbFootIkModifier::Leg> & hkArrayBase<hkbFootIkModifier::Leg>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkbFootIkModifier::Leg> const &, hkTrait::TraitBool<0>);
template int hkArrayBase<hkbFootIkModifier::InternalLegData>::getCapacity() const;
template int hkArrayBase<hkbFootIkModifier::Leg>::getCapacity() const;
template int hkArrayBase<hkbFootIkModifier::InternalLegData>::getSize() const;
template int hkArrayBase<hkbFootIkModifier::Leg>::getSize() const;
