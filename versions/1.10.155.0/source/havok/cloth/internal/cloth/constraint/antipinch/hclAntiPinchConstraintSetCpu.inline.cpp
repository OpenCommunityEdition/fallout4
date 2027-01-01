// The inline functions and templates of headers that the original's compiler wrote out for hclAntiPinchConstraintSetCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclAntiPinchConstraintInstanceData;

#include <xmmintrin.h>
#include "havok/cloth/cloth/constraint/antipinch/hclantipinchconstraintset.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template void hkArrayUtil::constructWithCopy<hkEnum<hclAntiPinchConstraintInstanceData::State, unsigned char>>(hkEnum<hclAntiPinchConstraintInstanceData::State, unsigned char> *, int, hkEnum<hclAntiPinchConstraintInstanceData::State, unsigned char> const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkEnum<hclAntiPinchConstraintInstanceData::State, unsigned char>>(hkEnum<hclAntiPinchConstraintInstanceData::State, unsigned char> *, int, hkTrait::TraitBool<0>);
template hkEnum<hclAntiPinchConstraintInstanceData::State, unsigned char> const * hkAddByteOffsetConst<hkEnum<hclAntiPinchConstraintInstanceData::State, unsigned char>>(hkEnum<hclAntiPinchConstraintInstanceData::State, unsigned char> const *, __int64);
template hkArray<hclAntiPinchConstraintSet::PerParticle, hkContainerHeapAllocator>::hkArray();
template hkArray<hkEnum<hclAntiPinchConstraintInstanceData::State, unsigned char>, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclAntiPinchConstraintSet::PerParticle>::hkArrayBase();
template hkArrayBase<hkEnum<hclAntiPinchConstraintInstanceData::State, unsigned char>>::hkArrayBase();
template hkEnum<hclAntiPinchConstraintInstanceData::State, unsigned char>::hkEnum(hclAntiPinchConstraintInstanceData::State);
template hkArray<hkEnum<hclAntiPinchConstraintInstanceData::State, unsigned char>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkEnum<hclAntiPinchConstraintInstanceData::State, unsigned char>>::~hkArrayBase();
template void hkEnum<hclAntiPinchConstraintInstanceData::State, unsigned char>::operator=(hclAntiPinchConstraintInstanceData::State);
template hclAntiPinchConstraintSet::PerParticle const & hkArrayBase<hclAntiPinchConstraintSet::PerParticle>::operator[](int) const;
template hkEnum<hclAntiPinchConstraintInstanceData::State, unsigned char> & hkArrayBase<hkEnum<hclAntiPinchConstraintInstanceData::State, unsigned char>>::operator[](int);
template void hkArrayBase<hkEnum<hclAntiPinchConstraintInstanceData::State, unsigned char>>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkEnum<hclAntiPinchConstraintInstanceData::State, unsigned char>>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkEnum<hclAntiPinchConstraintInstanceData::State, unsigned char>>::_setSize(hkMemoryAllocator &, int, hkEnum<hclAntiPinchConstraintInstanceData::State, unsigned char> const &);
template void hkArrayBase<hkEnum<hclAntiPinchConstraintInstanceData::State, unsigned char>>::clear();
template void hkArray<hkEnum<hclAntiPinchConstraintInstanceData::State, unsigned char>, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkEnum<hclAntiPinchConstraintInstanceData::State, unsigned char>>::getCapacity() const;
template int hkArrayBase<hclAntiPinchConstraintSet::PerParticle>::getSize() const;
template void hkArray<hkEnum<hclAntiPinchConstraintInstanceData::State, unsigned char>, hkContainerHeapAllocator>::setSize(int, hkEnum<hclAntiPinchConstraintInstanceData::State, unsigned char> const &);
