// The inline functions and templates of headers that the original's compiler wrote out for hkaNpRagdollPenetrationDetector.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaNpRagdollPenetrationDetector;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/physicsbridge/penetration/hkanpragdollpenetrationdetector.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::constructWithCopy<hkaNpRagdollPenetrationDetector::BonePenetration>(hkaNpRagdollPenetrationDetector::BonePenetration *, int, hkaNpRagdollPenetrationDetector::BonePenetration const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkaNpRagdollPenetrationDetector::BonePenetrationStatus>(hkaNpRagdollPenetrationDetector::BonePenetrationStatus *, int, hkaNpRagdollPenetrationDetector::BonePenetrationStatus const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkaNpRagdollPenetrationDetector::BonePenetrationStatus>(hkaNpRagdollPenetrationDetector::BonePenetrationStatus *, int, hkTrait::TraitBool<0>);
template hkaNpRagdollPenetrationDetector::BonePenetration const * hkAddByteOffsetConst<hkaNpRagdollPenetrationDetector::BonePenetration>(hkaNpRagdollPenetrationDetector::BonePenetration const *, __int64);
template hkaNpRagdollPenetrationDetector::BonePenetrationStatus const * hkAddByteOffsetConst<hkaNpRagdollPenetrationDetector::BonePenetrationStatus>(hkaNpRagdollPenetrationDetector::BonePenetrationStatus const *, __int64);
template hkArray<hkaNpRagdollPenetrationDetector::BonePenetrationStatus, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetrationStatus>::hkArrayBase();
template hkArray<hkaNpRagdollPenetrationDetector::BonePenetrationStatus, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetrationStatus>::~hkArrayBase();
template hkaNpRagdollPenetrationDetector::BonePenetrationStatus & hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetrationStatus>::operator[](int);
template void hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetrationStatus>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetration>::_pushBack(hkMemoryAllocator &, hkaNpRagdollPenetrationDetector::BonePenetration const &);
template hkResult hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetrationStatus>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetrationStatus>::_setSize(hkMemoryAllocator &, int, hkaNpRagdollPenetrationDetector::BonePenetrationStatus const &);
template void hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetrationStatus>::clear();
template void hkArray<hkaNpRagdollPenetrationDetector::BonePenetrationStatus, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetrationStatus>::getCapacity() const;
template int hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetrationStatus>::getSize() const;
template void hkArray<hkaNpRagdollPenetrationDetector::BonePenetration, hkContainerHeapAllocator>::pushBack(hkaNpRagdollPenetrationDetector::BonePenetration const &);
template void hkArray<hkaNpRagdollPenetrationDetector::BonePenetrationStatus, hkContainerHeapAllocator>::setSize(int, hkaNpRagdollPenetrationDetector::BonePenetrationStatus const &);
