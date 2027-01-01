// The inline functions and templates of headers that the original's compiler wrote out for hknpMotionManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionmanager.h"
#include "havok/source/physics/physics/hknptypes.h"

template void hkArrayUtil::destruct<hknpMotionManager::CellData>(hknpMotionManager::CellData *, int, hkTrait::TraitBool<0>);
template hknpMotionId * hkAllocateStack<hknpMotionId>(int, char const *);
template void hkDeallocateStack<hknpMotionId>(hknpMotionId *, int);
template void hkAlgorithm::quickSort<hknpMotionId>(hknpMotionId *, int);
template void hkAlgorithm::quickSort<hknpMotionId, hkAlgorithm::less<hknpMotionId>>(hknpMotionId *, int, hkAlgorithm::less<hknpMotionId>);
template hkArray<hknpMotionManager::CellData, hkContainerHeapAllocator>::hkArray<hknpMotionManager::CellData, hkContainerHeapAllocator>();
template hkArray<hknpMotionId, hkContainerHeapAllocator>::hkArray<hknpMotionId, hkContainerHeapAllocator>();
template hkArrayBase<hknpMotionManager::CellData>::hkArrayBase<hknpMotionManager::CellData>();
template hkFixedArray<hknpMotionId>::hkFixedArray<hknpMotionId>();
template hkLocalBuffer<hknpMotionId>::hkLocalBuffer(int, char const *);
template hkPadSpu<hknpMotionId *>::hkPadSpu<hknpMotionId *>();
template hkArray<hknpMotionManager::CellData, hkContainerHeapAllocator>::~hkArray<hknpMotionManager::CellData, hkContainerHeapAllocator>();
template hkArray<hknpMotionId, hkContainerHeapAllocator>::~hkArray<hknpMotionId, hkContainerHeapAllocator>();
template hkArrayBase<hknpMotionManager::CellData>::~hkArrayBase<hknpMotionManager::CellData>();
template hkLocalBuffer<hknpMotionId>::~hkLocalBuffer<hknpMotionId>();
template hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> & hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant>::operator=(hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant>);
template void hkPadSpu<hknpMotionId *>::operator=(hknpMotionId *);
template hknpMotionManager::CellData & hkArrayBase<hknpMotionManager::CellData>::operator[](int);
template hknpMotionId & hkFixedArray<hknpMotionId>::operator[](int);
template hkPadSpu<hknpMotionId *>::operator hknpMotionId *() const;
template bool hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>::operator<(hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>) const;
template unsigned int hkAlgorithm::less<hknpMotionId>::operator()(hknpMotionId const &, hknpMotionId const &);
template void hkArrayBase<hknpMotionManager::CellData>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hknpMotionManager::CellData>::_reserve(hkMemoryAllocator &, int);
template hknpMotionId * hkFixedArray<hknpMotionId>::begin();
template void hkArrayBase<hknpMotionManager::CellData>::clear();
template void hkArray<hknpMotionManager::CellData, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpMotionId, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hknpMotionManager::CellData>::getCapacity() const;
template int hkArrayBase<hknpMotionManager::CellData>::getSize() const;
template hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant>::invalid();
template void hkArrayBase<hknpMotionId>::popBack(int);
template void hkArray<hknpMotionId, hkContainerHeapAllocator>::pushBack(hknpMotionId const &);
template hkResult hkArray<hknpMotionId, hkContainerHeapAllocator>::reserve(int);
template void hkArray<hknpMotionManager::CellData, hkContainerHeapAllocator>::swap(hkArray<hknpMotionManager::CellData, hkContainerHeapAllocator> &);
template hknpMotionId * hkPadSpu<hknpMotionId *>::val() const;
