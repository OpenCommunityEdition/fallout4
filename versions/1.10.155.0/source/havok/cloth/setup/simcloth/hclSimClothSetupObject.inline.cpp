// The inline functions and templates of headers that the original's compiler wrote out for hclSimClothSetupObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclSimClothPose;
class __declspec(dllexport) hclAntiPinchConstraintSet;
class __declspec(dllexport) hclSimClothData;
class __declspec(dllexport) hclVertexSelectionInput;

#include <xmmintrin.h>
#include "havok/cloth/cloth/constraint/antipinch/hclantipinchconstraintset.h"
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothdata.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothpose.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;



template bool * hkMemoryAllocator::_bufAlloc<bool>(int &);










template hclAntiPinchConstraintSet::PerParticle const * hkAddByteOffsetConst<hclAntiPinchConstraintSet::PerParticle>(hclAntiPinchConstraintSet::PerParticle const *, __int64);


template hkArray<hclConstraintSet *, hkContainerHeapAllocator>::hkArray();


template hkArray<hkArray<hclAntiPinchConstraintSet::PerParticle, hkContainerHeapAllocator>, hkContainerHeapAllocator>::hkArray();

template hkArrayBase<hclConstraintSet *>::hkArrayBase();


template hkArrayBase<hkArray<hclAntiPinchConstraintSet::PerParticle, hkContainerHeapAllocator>>::hkArrayBase();
template hkArray<hclConstraintSet *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkArray<hclAntiPinchConstraintSet::PerParticle, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclConstraintSet *>::~hkArrayBase();
template hkArrayBase<hkArray<hclAntiPinchConstraintSet::PerParticle, hkContainerHeapAllocator>>::~hkArrayBase();
template void hkArrayBase<hclAntiPinchConstraintSet::PerParticle>::operator delete(void *, unsigned __int64);
template hkArray<hclAntiPinchConstraintSet::PerParticle, hkContainerHeapAllocator> & hkArray<hclAntiPinchConstraintSet::PerParticle, hkContainerHeapAllocator>::operator=(hkArray<hclAntiPinchConstraintSet::PerParticle, hkContainerHeapAllocator> const &);

template hclConstraintSet *& hkArrayBase<hclConstraintSet *>::operator[](int);




template hkArray<hclAntiPinchConstraintSet::PerParticle, hkContainerHeapAllocator> & hkArrayBase<hkArray<hclAntiPinchConstraintSet::PerParticle, hkContainerHeapAllocator>>::operator[](int);


template void hkArrayBase<hclConstraintSet *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkArray<hclAntiPinchConstraintSet::PerParticle, hkContainerHeapAllocator>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclConstraintSet const *>::_pushBack(hkMemoryAllocator &, hclConstraintSet const *const &);

template void hkArrayBase<hclSimClothPose const *>::_pushBack(hkMemoryAllocator &, hclSimClothPose const *const &);

template void hkArrayBase<hclAntiPinchConstraintSet::PerParticle>::_pushBack(hkMemoryAllocator &, hclAntiPinchConstraintSet::PerParticle const &);
template hkResult hkArrayBase<hclAntiPinchConstraintSet::PerParticle>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkArray<hclAntiPinchConstraintSet::PerParticle, hkContainerHeapAllocator>>::_reserve(hkMemoryAllocator &, int);

template void hkArrayBase<hkArray<hclAntiPinchConstraintSet::PerParticle, hkContainerHeapAllocator>>::_setSize(hkMemoryAllocator &, int);
template hclAntiPinchConstraintSet::PerParticle * hkArrayBase<hclAntiPinchConstraintSet::PerParticle>::begin();
template void hkArrayBase<hclConstraintSet *>::clear();
template void hkArrayBase<hkArray<hclAntiPinchConstraintSet::PerParticle, hkContainerHeapAllocator>>::clear();
template void hkArray<hclConstraintSet *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkArray<hclAntiPinchConstraintSet::PerParticle, hkContainerHeapAllocator>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hclAntiPinchConstraintSet::PerParticle>::copy(hclAntiPinchConstraintSet::PerParticle *, hclAntiPinchConstraintSet::PerParticle const *, int);
template hkArrayBase<hclAntiPinchConstraintSet::PerParticle> & hkArrayBase<hclAntiPinchConstraintSet::PerParticle>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hclAntiPinchConstraintSet::PerParticle> const &, hkTrait::TraitBool<0>);
template int hkArrayBase<hkArray<hclAntiPinchConstraintSet::PerParticle, hkContainerHeapAllocator>>::getCapacity() const;
template int hkArrayBase<hclConstraintSet *>::getSize() const;




template void hkArray<hclConstraintSet const *, hkContainerHeapAllocator>::pushBack(hclConstraintSet const *const &);

template void hkArray<hclSimClothPose const *, hkContainerHeapAllocator>::pushBack(hclSimClothPose const *const &);

template void hkArray<hclAntiPinchConstraintSet::PerParticle, hkContainerHeapAllocator>::pushBack(hclAntiPinchConstraintSet::PerParticle const &);
template void hkArray<hkArray<hclAntiPinchConstraintSet::PerParticle, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int);

