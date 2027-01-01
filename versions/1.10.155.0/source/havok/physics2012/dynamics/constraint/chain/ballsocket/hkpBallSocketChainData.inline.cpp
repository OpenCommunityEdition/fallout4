// The inline functions and templates of headers that the original's compiler wrote out for hkpBallSocketChainData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpConstraintChainData;
class __declspec(dllexport) hkpVelocityAccumulatorOffset;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/constraintsolver/constraint/chain/hkpchainconstraintinfo.h"
#include "havok/physics2012/dynamics/constraint/chain/ballsocket/hkpballsocketchaindata.h"
#include "havok/physics2012/dynamics/constraint/chain/hkpconstraintchaindata.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::constructWithCopy<hkpVelocityAccumulatorOffset>(hkpVelocityAccumulatorOffset *, int, hkpVelocityAccumulatorOffset const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkpVelocityAccumulatorOffset>(hkpVelocityAccumulatorOffset *, int, hkTrait::TraitBool<0>);
template hkpVelocityAccumulatorOffset const * hkAddByteOffsetConst<hkpVelocityAccumulatorOffset>(hkpVelocityAccumulatorOffset const *, __int64);
template hkArray<hkpBallSocketChainData::ConstraintInfo, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkpBallSocketChainData::ConstraintInfo, hkContainerHeapAllocator>::hkArray();
template hkArray<hkpVelocityAccumulatorOffset, hkContainerHeapAllocator>::hkArray(hkpVelocityAccumulatorOffset *, int, int);
template hkArrayBase<hkpBallSocketChainData::ConstraintInfo>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkpBallSocketChainData::ConstraintInfo>::hkArrayBase();
template hkArrayBase<hkpVelocityAccumulatorOffset>::hkArrayBase(hkpVelocityAccumulatorOffset *, int, int);
template hkInplaceArray<hkpVelocityAccumulatorOffset, 32, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkArray<hkpBallSocketChainData::ConstraintInfo, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkpVelocityAccumulatorOffset, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkpBallSocketChainData::ConstraintInfo>::~hkArrayBase();
template hkArrayBase<hkpVelocityAccumulatorOffset>::~hkArrayBase();
template hkInplaceArray<hkpVelocityAccumulatorOffset, 32, hkContainerHeapAllocator>::~hkInplaceArray();
template void hkArrayBase<hkpBallSocketChainData::ConstraintInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpVelocityAccumulatorOffset>::_clearAndDeallocate(hkMemoryAllocator &);
template hkpBallSocketChainData::ConstraintInfo & hkArrayBase<hkpBallSocketChainData::ConstraintInfo>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkpVelocityAccumulatorOffset>::_pushBack(hkMemoryAllocator &, hkpVelocityAccumulatorOffset const &);
template hkpVelocityAccumulatorOffset * hkArrayBase<hkpVelocityAccumulatorOffset>::begin();
template void hkArrayBase<hkpBallSocketChainData::ConstraintInfo>::clear();
template void hkArrayBase<hkpVelocityAccumulatorOffset>::clear();
template void hkArray<hkpBallSocketChainData::ConstraintInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkpVelocityAccumulatorOffset, hkContainerHeapAllocator>::clearAndDeallocate();
template hkpBallSocketChainData::ConstraintInfo & hkArray<hkpBallSocketChainData::ConstraintInfo, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkpVelocityAccumulatorOffset>::getCapacity() const;
template void hkArray<hkpVelocityAccumulatorOffset, hkContainerHeapAllocator>::pushBack(hkpVelocityAccumulatorOffset const &);
template void hkArrayBase<hkpVelocityAccumulatorOffset>::pushBackUnchecked(hkpVelocityAccumulatorOffset const &);

