// The inline functions and templates of headers that the original's compiler wrote out for hkaDefaultAnimationControl.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaDefaultAnimationControl;
class __declspec(dllexport) hkaDefaultAnimationControlMapperData;

#include <xmmintrin.h>
#include "havok/animation/animation/playback/control/default/hkadefaultanimationcontrollistener.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/animation/animation/playback/control/default/hkadefaultanimationcontrol.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

int (*phkMath_hkToIntFast)(const float) = &hkMath::hkToIntFast;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
template void hkArrayUtil::destruct<hkaDefaultAnimationControlListener *>(hkaDefaultAnimationControlListener **, int, hkTrait::TraitBool<1>);
template hkArray<hkaDefaultAnimationControlListener *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkaDefaultAnimationControlListener *>::hkArrayBase();
template hkArray<hkaDefaultAnimationControlListener *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkaDefaultAnimationControlListener *>::~hkArrayBase();
template void hkRefPtr<hkaAnimationBinding const>::operator=(hkaAnimationBinding const *);
template hkaDefaultAnimationControlListener *& hkArrayBase<hkaDefaultAnimationControlListener *>::operator[](int);
template void hkArrayBase<hkaDefaultAnimationControlListener *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkaDefaultAnimationControlListener *>::clear();
template void hkArray<hkaDefaultAnimationControlListener *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkaDefaultAnimationControlListener *>::getCapacity() const;
template int hkArrayBase<hkaDefaultAnimationControlListener *>::getSize() const;

template struct EmitConversion<hkEnum<hkaAnimationBinding::BlendHint, signed char>, hkaAnimationBinding::BlendHint>;
template hkaAnimationBinding const * hkRefPtr<hkaAnimationBinding const>::operator->() const;
template short * hkArrayBase<short>::begin();
