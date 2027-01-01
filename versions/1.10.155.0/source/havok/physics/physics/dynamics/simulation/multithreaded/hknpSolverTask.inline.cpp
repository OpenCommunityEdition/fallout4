// The inline functions and templates of headers that the original's compiler wrote out for hknpSolverTask.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpIdxRange;
class __declspec(dllexport) hknpSolverStepInfo;
class __declspec(dllexport) hknpSolverTask;
class __declspec(dllexport) hknpMotionPropertiesLibrary;
class __declspec(dllexport) hknpConstraintManager;
struct __declspec(dllexport) hknpSpaceSplitterData;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/internal/dynamics/solver/scheduler/hknpsolverscheduler.h"
#include "havok/physics/physics/dynamics/constraint/hknpconstraintmanager.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpsolvertask.h"
#include "havok/physics/physics/dynamics/simulation/spacesplitter/hknpspacesplitter.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverstepinfo.h"
#include "havok/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/thread/task/hktaskgraph.h"
#include "havok/source/common/base/thread/task/hktaskqueue.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraint.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintmanager.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"
#include "havok/source/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.h"
#include "havok/source/physics/physics/dynamics/simulation/deactivation/hknpdeactivationstate.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/source/physics/physics/dynamics/world/grid/hknpgrid.h"

template void hkArrayUtil::construct<hknpIdxRange>(hknpIdxRange *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpIdxRange>(hknpIdxRange *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpSolverSchedulerTask>(hknpSolverSchedulerTask *, int, hkTrait::TraitBool<0>);
template unsigned int * hkAllocateChunk<unsigned int>(int, int);
template hknpSpaceSplitterData * hkAllocateChunk<hknpSpaceSplitterData>(int, int);
template hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> * hkAllocateStack<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>(int, char const *);
template void hkDeallocateChunk<unsigned int>(unsigned int *, int, int);
template void hkDeallocateChunk<hknpSpaceSplitterData>(hknpSpaceSplitterData *, int, int);
template void hkDeallocateStack<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>(hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> *, int);
template hkArray<hknpIdxRange, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpSolverSchedulerTask, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpIdxRange>::hkArrayBase();
template hkArrayBase<hknpSolverSchedulerTask>::hkArrayBase();
template hkHandle<unsigned char, 255, hkTaskQueue::GraphIdDiscriminant>::hkHandle();
template hkLocalArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::hkLocalArray(int);
template hknpGrid<hknpIdxRange>::hknpGrid();
template hkArray<hknpIdxRange, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpSolverSchedulerTask, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpIdxRange>::~hkArrayBase();
template hkArrayBase<hknpSolverSchedulerTask>::~hkArrayBase();
template hkLocalArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::~hkLocalArray();
template void hkPadSpu<hknpDeactivationState *>::operator=(hknpDeactivationState *);
template void hkPadSpu<hknpGrid<hknpIdxRange> *>::operator=(hknpGrid<hknpIdxRange> *);
template void hkPadSpu<hknpCsAbstractJacGrid *>::operator=(hknpCsAbstractJacGrid *);
template void hkPadSpu<hknpDeactivationStepInfo *>::operator=(hknpDeactivationStepInfo *);
template void hkPadSpu<hknpSolverStepInfo *>::operator=(hknpSolverStepInfo *);
template void hkPadSpu<hknpBodyId const *>::operator=(hknpBodyId const *);
template void hkPadSpu<hknpConstraint const *>::operator=(hknpConstraint const *);
template void hkArrayBase<hknpIdxRange>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpSolverSchedulerTask>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hknpIdxRange>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hknpSolverSchedulerTask>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::_setSize(hkMemoryAllocator &, int, hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> const &);
template void hkArrayBase<hknpIdxRange>::_setSize(hkMemoryAllocator &, int);
template hknpIdxRange * hkArrayBase<hknpIdxRange>::begin();
template hknpMotionId * hkArrayBase<hknpMotionId>::begin();
template void hkArrayBase<hknpIdxRange>::clear();
template void hkArrayBase<hknpSolverSchedulerTask>::clear();
template void hkArray<hknpIdxRange, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpSolverSchedulerTask, hkContainerHeapAllocator>::clearAndDeallocate();
template void hknpGrid<hknpIdxRange>::clearGrid();
template int hkArrayBase<hknpIdxRange>::getCapacity() const;
template int hkArrayBase<hknpSolverSchedulerTask>::getCapacity() const;
template hkResult hkArray<hknpSolverSchedulerTask, hkContainerHeapAllocator>::reserve(int);
template void hkArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator>::setSize(int, hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> const &);
template void hkArray<hknpIdxRange, hkContainerHeapAllocator>::setSize(int);
template void hknpGrid<hknpIdxRange>::setSize(int);
template hkBool hkLocalArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::wasReallocated() const;

template void hkArrayUtil::constructWithCopy<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>(hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> *, int, hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>(hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> *, int, hkTrait::TraitBool<1>);
template hkArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::hkArrayBase();
template hkArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::~hkArrayBase();
template void hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::clear();
template void hkArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::getCapacity() const;
