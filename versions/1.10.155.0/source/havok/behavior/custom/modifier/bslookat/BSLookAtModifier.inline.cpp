// The inline functions and templates of headers that the original's compiler wrote out for BSLookAtModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSLookAtModifier;
class __declspec(dllexport) BSILookAtModifierSingleton;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/custom/modifier/bslookat/bsilookatmodifiersingleton.h"
#include "havok/source/behavior/custom/modifier/bslookat/bslookatmodifier.h"
#include "havok/source/behavior/custom/modifier/bslookat/bslookatmodifierbonedata.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template void hkArrayUtil::constructWithArray<BSLookAtModifierBoneData>(BSLookAtModifierBoneData *, int, BSLookAtModifierBoneData const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<BSLookAtModifierBoneData>(BSLookAtModifierBoneData *, int, hkTrait::TraitBool<0>);
template hkArray<BSLookAtModifierBoneData, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<BSLookAtModifierBoneData, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<BSLookAtModifierBoneData>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<BSLookAtModifierBoneData>::hkArrayBase();
template hkEnum<BSLookAtModifier::CHARACTER_TYPE, signed char>::hkEnum(BSLookAtModifier::CHARACTER_TYPE);
template hkEnum<BSLookAtModifier::CHARACTER_TYPE, signed char>::hkEnum();
template hkEnum<BSLookAtModifier::TARGET, signed char>::hkEnum(BSLookAtModifier::TARGET);
template hkEnum<BSLookAtModifier::TARGET, signed char>::hkEnum();
template hkArray<BSLookAtModifierBoneData, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<BSLookAtModifierBoneData>::~hkArrayBase();
template hkArray<BSLookAtModifierBoneData, hkContainerHeapAllocator> & hkArray<BSLookAtModifierBoneData, hkContainerHeapAllocator>::operator=(hkArray<BSLookAtModifierBoneData, hkContainerHeapAllocator> const &);
template BSLookAtModifierBoneData const & hkArrayBase<BSLookAtModifierBoneData>::operator[](int) const;
template struct EmitConversion<hkEnum<BSLookAtModifier::TARGET, signed char>, BSLookAtModifier::TARGET>;
template void hkArrayBase<BSLookAtModifierBoneData>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<BSLookAtModifierBoneData>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<BSLookAtModifierBoneData>::clear();
template void hkArray<BSLookAtModifierBoneData, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<BSLookAtModifierBoneData>::copy(BSLookAtModifierBoneData *, BSLookAtModifierBoneData const *, int);
template hkArrayBase<BSLookAtModifierBoneData> & hkArrayBase<BSLookAtModifierBoneData>::copyFromArray(hkMemoryAllocator &, hkArrayBase<BSLookAtModifierBoneData> const &, hkTrait::TraitBool<0>);
template int hkArrayBase<BSLookAtModifierBoneData>::getCapacity() const;
