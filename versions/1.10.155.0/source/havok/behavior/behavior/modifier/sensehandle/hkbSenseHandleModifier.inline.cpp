// The inline functions and templates of headers that the original's compiler wrote out for hkbSenseHandleModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbSenseHandleModifier;

#include <xmmintrin.h>
#include "havok/behavior/behavior/modifier/sensehandle/hkbsensehandlemodifier.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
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
template void hkArrayUtil::destruct<hkbSenseHandleModifier::Range>(hkbSenseHandleModifier::Range *, int, hkTrait::TraitBool<0>);
template hkArray<hkbSenseHandleModifier::Range, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbSenseHandleModifier::Range, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbSenseHandleModifier::Range>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbSenseHandleModifier::Range>::hkArrayBase();
template hkEnum<hkbSenseHandleModifier::SensingMode, signed char>::hkEnum(hkbSenseHandleModifier::SensingMode);
template hkEnum<hkbSenseHandleModifier::SensingMode, signed char>::hkEnum();
template hkArray<hkbSenseHandleModifier::Range, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbSenseHandleModifier::Range>::~hkArrayBase();
template hkBool hkEnum<hkbSenseHandleModifier::SensingMode, signed char>::operator==(hkbSenseHandleModifier::SensingMode) const;
template hkbSenseHandleModifier::Range & hkArrayBase<hkbSenseHandleModifier::Range>::operator[](int);
template hkbSenseHandleModifier::Range const & hkArrayBase<hkbSenseHandleModifier::Range>::operator[](int) const;
template struct EmitConversion<hkEnum<hkbSenseHandleModifier::SensingMode, signed char>, hkbSenseHandleModifier::SensingMode>;
template void hkArrayBase<hkbSenseHandleModifier::Range>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkbSenseHandleModifier::Range>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkbSenseHandleModifier::Range>::clear();
template void hkArray<hkbSenseHandleModifier::Range, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbSenseHandleModifier::Range>::getCapacity() const;
template int hkArrayBase<hkbSenseHandleModifier::Range>::getSize() const;
