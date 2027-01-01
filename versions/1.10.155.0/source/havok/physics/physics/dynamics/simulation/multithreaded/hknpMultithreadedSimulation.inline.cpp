// The inline functions and templates of headers that the original's compiler wrote out for hknpMultithreadedSimulation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpconstraintsetuptask.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpprepare2ndroundnarrowphasetask.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknppreparenarrowphasetask.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpsolvertask.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverdata.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/thread/task/hktaskgraph.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#ifdef BETAVERSION
#include "havok/source/common/base/container/blockstream/hkblockstreambaseblock.h"
#endif

template void hkArrayUtil::construct<hkTaskGraph::Dependency>(hkTaskGraph::Dependency *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkBlockStreamBase::Range const *>(hkBlockStreamBase::Range const **, int, hkBlockStreamBase::Range const *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hknpCsContactJacRange const *>(hknpCsContactJacRange const **, int, hknpCsContactJacRange const *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkBlockStreamBase::Range const *>(hkBlockStreamBase::Range const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpCsContactJacRange const *>(hknpCsContactJacRange const **, int, hkTrait::TraitBool<1>);
template hkBlockStreamBase::Range const ** hkAllocateStack<hkBlockStreamBase::Range const *>(int, char const *);
template hknpCsContactJacRange const ** hkAllocateStack<hknpCsContactJacRange const *>(int, char const *);
template void hkDeallocateStack<hkBlockStreamBase::Range const *>(hkBlockStreamBase::Range const **, int);
template void hkDeallocateStack<hknpCsContactJacRange const *>(hknpCsContactJacRange const **, int);
template hkArray<hkBlockStreamBase::Range const *, hkContainerHeapAllocator>::hkArray<hkBlockStreamBase::Range const *, hkContainerHeapAllocator>();
template hkArray<hknpCsContactJacRange const *, hkContainerHeapAllocator>::hkArray<hknpCsContactJacRange const *, hkContainerHeapAllocator>();
template hkArrayBase<hkBlockStreamBase::Range const *>::hkArrayBase<hkBlockStreamBase::Range const *>();
template hkArrayBase<hknpCsContactJacRange const *>::hkArrayBase<hknpCsContactJacRange const *>();
template hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>::hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>();
template hkLocalArray<hkBlockStreamBase::Range const *>::hkLocalArray(int);
template hkLocalArray<hknpCsContactJacRange const *>::hkLocalArray(int);
template hkPadSpu<unsigned int *>::hkPadSpu<unsigned int *>();
template hkPadSpu<hkBlockStreamBase::Range *>::hkPadSpu<hkBlockStreamBase::Range *>();
template hkPadSpu<hkBlockStreamAllocator *>::hkPadSpu<hkBlockStreamAllocator *>();
template hkPadSpu<hknpSolverData *>::hkPadSpu<hknpSolverData *>();
template hkRefPtr<hknpBuildConstraintJacobiansTask>::hkRefPtr<hknpBuildConstraintJacobiansTask>();
template hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask>::hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask>();
template hkRefPtr<hknpPrepareConstraintsTask>::hkRefPtr<hknpPrepareConstraintsTask>();
template hkRefPtr<hknpPrepareNarrowPhaseTask>::hkRefPtr<hknpPrepareNarrowPhaseTask>();
template hkRefPtr<hknpSolverTask>::hkRefPtr<hknpSolverTask>();
template hkArray<hkBlockStreamBase::Range const *, hkContainerHeapAllocator>::~hkArray<hkBlockStreamBase::Range const *, hkContainerHeapAllocator>();
template hkArray<hknpCsContactJacRange const *, hkContainerHeapAllocator>::~hkArray<hknpCsContactJacRange const *, hkContainerHeapAllocator>();
template hkArrayBase<hkBlockStreamBase::Range const *>::~hkArrayBase<hkBlockStreamBase::Range const *>();
template hkArrayBase<hknpCsContactJacRange const *>::~hkArrayBase<hknpCsContactJacRange const *>();
template hkLocalArray<hkBlockStreamBase::Range const *>::~hkLocalArray<hkBlockStreamBase::Range const *>();
template hkLocalArray<hknpCsContactJacRange const *>::~hkLocalArray<hknpCsContactJacRange const *>();
template hkRefPtr<hknpBuildConstraintJacobiansTask>::~hkRefPtr<hknpBuildConstraintJacobiansTask>();
template hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask>::~hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask>();
template hkRefPtr<hknpPrepareConstraintsTask>::~hkRefPtr<hknpPrepareConstraintsTask>();
template hkRefPtr<hknpPrepareNarrowPhaseTask>::~hkRefPtr<hknpPrepareNarrowPhaseTask>();
template hkRefPtr<hknpSolverTask>::~hkRefPtr<hknpSolverTask>();
template hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> & hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>::operator=(hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>);
template void hkPadSpu<hkBlockStreamBase::Range *>::operator=(hkBlockStreamBase::Range *);
template void hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask>::operator=(hknpPrepare2ndRoundNarrowPhaseTask *);
template void hkRefPtr<hknpSolverTask>::operator=(hknpSolverTask *);
template hknpPrepare2ndRoundNarrowPhaseTask * hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask>::operator->() const;
template hknpSolverTask * hkRefPtr<hknpSolverTask>::operator->() const;
template void hkArrayBase<hkBlockStreamBase::Range const *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpCsContactJacRange const *>::_clearAndDeallocate(hkMemoryAllocator &);
template hkTaskGraph::Dependency & hkArrayBase<hkTaskGraph::Dependency>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkBlockStreamBase::Range const *>::clear();
template void hkArrayBase<hknpCsContactJacRange const *>::clear();
template void hkArray<hkBlockStreamBase::Range const *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpCsContactJacRange const *, hkContainerHeapAllocator>::clearAndDeallocate();
template hkTaskGraph::Dependency & hkArray<hkTaskGraph::Dependency, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkBlockStreamBase::Range const *>::getCapacity() const;
template int hkArrayBase<hknpCsContactJacRange const *>::getCapacity() const;
template hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>::invalid();
template bool hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>::isValid() const;
template void hkArrayBase<hkBlockStreamBase::Range const *>::pushBackUnchecked(hkBlockStreamBase::Range const *const &);
template void hkArrayBase<hknpCsContactJacRange const *>::pushBackUnchecked(hknpCsContactJacRange const *const &);
template void hkRefPtr<hknpBuildConstraintJacobiansTask>::setAndDontIncrementRefCount(hknpBuildConstraintJacobiansTask *);
template void hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask>::setAndDontIncrementRefCount(hknpPrepare2ndRoundNarrowPhaseTask *);
template void hkRefPtr<hknpPrepareConstraintsTask>::setAndDontIncrementRefCount(hknpPrepareConstraintsTask *);
template void hkRefPtr<hknpPrepareNarrowPhaseTask>::setAndDontIncrementRefCount(hknpPrepareNarrowPhaseTask *);
template void hkRefPtr<hknpSolverTask>::setAndDontIncrementRefCount(hknpSolverTask *);
template hknpBuildConstraintJacobiansTask * hkRefPtr<hknpBuildConstraintJacobiansTask>::val() const;
template hknpPrepare2ndRoundNarrowPhaseTask * hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask>::val() const;
template hknpPrepareConstraintsTask * hkRefPtr<hknpPrepareConstraintsTask>::val() const;
template hknpPrepareNarrowPhaseTask * hkRefPtr<hknpPrepareNarrowPhaseTask>::val() const;
template hkBool hkLocalArray<hkBlockStreamBase::Range const *>::wasReallocated() const;
template hkBool hkLocalArray<hknpCsContactJacRange const *>::wasReallocated() const;

#ifdef BETAVERSION
template int hkArrayBase<hkBlockStreamBase::Block *>::getSize() const;
#endif
