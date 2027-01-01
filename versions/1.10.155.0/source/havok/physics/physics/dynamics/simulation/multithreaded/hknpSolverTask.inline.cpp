// The inline functions and templates of headers that the original's compiler wrote out for hknpSolverTask.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpSolverTask;
struct __declspec(dllexport) hknpIdxRange;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/internal/dynamics/solver/scheduler/hknpsolverscheduler.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpsolvertask.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverstepinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/thread/task/hktaskgraph.h"
#include "havok/source/common/base/thread/task/hktaskqueue.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/source/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.h"
#include "havok/source/physics/physics/dynamics/simulation/deactivation/hknpdeactivationstate.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/source/physics/physics/dynamics/world/grid/hknpgrid.h"

template void hkArrayUtil::destruct<hknpIdxRange>(hknpIdxRange *, int, hkTrait::TraitBool<0>);
template unsigned int * hkAllocateChunk<unsigned int>(int, int);
template hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> * hkAllocateStack<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>(int, char const *);
template void hkDeallocateChunk<unsigned int>(unsigned int *, int, int);
template void hkDeallocateStack<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>(hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> *, int);
template hkArray<hknpIdxRange, hkContainerHeapAllocator>::hkArray<hknpIdxRange, hkContainerHeapAllocator>();
template hkArray<hknpSolverSchedulerTask, hkContainerHeapAllocator>::hkArray<hknpSolverSchedulerTask, hkContainerHeapAllocator>();
template hkArrayBase<hknpIdxRange>::hkArrayBase<hknpIdxRange>();
template hkArrayBase<hknpSolverSchedulerTask>::hkArrayBase<hknpSolverSchedulerTask>();
template hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>::hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>();
template hkLocalArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::hkLocalArray(int);
template hkArray<hknpIdxRange, hkContainerHeapAllocator>::~hkArray<hknpIdxRange, hkContainerHeapAllocator>();
template hkArrayBase<hknpIdxRange>::~hkArrayBase<hknpIdxRange>();
template hkArrayBase<hknpSolverSchedulerTask>::~hkArrayBase<hknpSolverSchedulerTask>();
template hkLocalArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::~hkLocalArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>();
template void hkPadSpu<hknpDeactivationState *>::operator=(hknpDeactivationState *);
template void hkPadSpu<hknpGrid<hknpIdxRange> *>::operator=(hknpGrid<hknpIdxRange> *);
template void hkPadSpu<hknpCsAbstractJacGrid *>::operator=(hknpCsAbstractJacGrid *);
template void hkPadSpu<hknpDeactivationStepInfo *>::operator=(hknpDeactivationStepInfo *);
template void hkPadSpu<hknpSolverStepInfo *>::operator=(hknpSolverStepInfo *);
template void hkPadSpu<hknpBodyId const *>::operator=(hknpBodyId const *);
template void hkArrayBase<hknpIdxRange>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hknpIdxRange>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::_setSize(hkMemoryAllocator &, int, hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> const &);
template hknpIdxRange * hkArrayBase<hknpIdxRange>::begin();
template hknpMotionId * hkArrayBase<hknpMotionId>::begin();
template void hkArrayBase<hknpIdxRange>::clear();
template void hkArray<hknpIdxRange, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hknpIdxRange>::getCapacity() const;
template int hkArrayBase<hknpSolverSchedulerTask>::getCapacity() const;
template void hkArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator>::setSize(int, hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> const &);
template hkBool hkLocalArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::wasReallocated() const;

#ifdef BETAVERSION
template void hkArrayUtil::constructWithCopy<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>(hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> *, int, hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>(hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> *, int, hkTrait::TraitBool<1>);
template hkArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator>::hkArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator>();
template hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>();
template hkArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator>::~hkArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator>();
template hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::~hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>();
template void hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::clear();
template void hkArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::getCapacity() const;
#endif
