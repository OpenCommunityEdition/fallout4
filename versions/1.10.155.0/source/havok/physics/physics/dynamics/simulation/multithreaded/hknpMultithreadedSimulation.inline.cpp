// The inline functions and templates of headers that the original's compiler wrote out for hknpMultithreadedSimulation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpBuildConstraintJacobiansTask;
class __declspec(dllexport) hknpNarrowPhaseTask;
class __declspec(dllexport) hknpPrepare2ndRoundNarrowPhaseTask;
class __declspec(dllexport) hknpPrepareConstraintsTask;
class __declspec(dllexport) hknpPrepareNarrowPhaseTask;
class __declspec(dllexport) hknpSolverTask;
class __declspec(dllexport) hknpMultithreadedSimulation;
struct __declspec(dllexport) hkTaskGraph;
class __declspec(dllexport) hknpSpaceSplitter;
class __declspec(dllexport) hknpGridSpaceSplitter;
class __declspec(dllexport) hknpSingleCellSpaceSplitter;
class __declspec(dllexport) hknpBodyManager;
class __declspec(dllexport) hknpWorld;
namespace hkBlockStreamBase { class __declspec(dllexport) Stream; }

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/container/blockstream/hkblockstreambasestream.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/monitor/hkmonitorstream.h"
#include "havok/common/base/thread/task/hktaskgraph.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/internal/dynamics/solver/scheduler/hknpsolverscheduler.h"
#include "havok/physics/physics/collide/hknpcollideshareddata.h"
#include "havok/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualitylibrary.h"
#include "havok/physics/physics/dynamics/simulation/hknpsimulationcontext.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpconstraintsetuptask.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpmultithreadedsimulation.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpnarrowphasetask.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpprepare2ndroundnarrowphasetask.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknppreparenarrowphasetask.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpsolvertask.h"
#include "havok/physics/physics/dynamics/simulation/spacesplitter/hknpspacesplitter.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverdata.h"
#include "havok/physics/physics/dynamics/world/commands/hknpinternalcommands.h"
#include "havok/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambasestream.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/thread/task/hktaskgraph.h"
#include "havok/source/common/base/types/geometry/intspaceutil/hkintspaceutil.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/internal/dynamics/solver/constraintatom/hknpconstraintatomsolversetup.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"
#include "havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/source/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotion.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaseblock.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

int (*phkMath_min2_int_unsigned_int)(int, unsigned int) = &hkMath::min2<int, unsigned int>;
template void hkArrayUtil::construct<hkTaskGraph::Dependency>(hkTaskGraph::Dependency *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkBlockStreamBase::Range const *>(hkBlockStreamBase::Range const **, int, hkBlockStreamBase::Range const *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hknpCsContactJacRange const *>(hknpCsContactJacRange const **, int, hknpCsContactJacRange const *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkBlockStreamBase::Range const *>(hkBlockStreamBase::Range const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpCsContactJacRange const *>(hknpCsContactJacRange const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpConstraintAtomSolverSetup::ConstraintGroup>(hknpConstraintAtomSolverSetup::ConstraintGroup *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpConstraintAtomSolverSetup::ConstraintState>(hknpConstraintAtomSolverSetup::ConstraintState *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpNarrowPhaseTask::ExistingPairsSubTask>(hknpNarrowPhaseTask::ExistingPairsSubTask *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpNarrowPhaseTask::NewPairSubTask>(hknpNarrowPhaseTask::NewPairSubTask *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpNarrowPhaseTask::ThreadOutput>(hknpNarrowPhaseTask::ThreadOutput *, int, hkTrait::TraitBool<0>);
template hkBlockStreamBase::Range const ** hkAllocateStack<hkBlockStreamBase::Range const *>(int, char const *);
template hknpCsContactJacRange const ** hkAllocateStack<hknpCsContactJacRange const *>(int, char const *);
template void hkDeallocateStack<hkBlockStreamBase::Range const *>(hkBlockStreamBase::Range const **, int);
template void hkDeallocateStack<hknpCsContactJacRange const *>(hknpCsContactJacRange const **, int);
template hkArray<hkBlockStreamBase::Range const *, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpCsContactJacRange const *, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpConstraintAtomSolverSetup::ConstraintGroup, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpNarrowPhaseTask::ExistingPairsSubTask, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpNarrowPhaseTask::NewPairSubTask, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpNarrowPhaseTask::ThreadOutput, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkBlockStreamBase::Range const *>::hkArrayBase();
template hkArrayBase<hknpCsContactJacRange const *>::hkArrayBase();
template hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintGroup>::hkArrayBase();
template hkArrayBase<hknpNarrowPhaseTask::ExistingPairsSubTask>::hkArrayBase();
template hkArrayBase<hknpNarrowPhaseTask::NewPairSubTask>::hkArrayBase();
template hkArrayBase<hknpNarrowPhaseTask::ThreadOutput>::hkArrayBase();
template hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>::hkHandle();
template hkLocalArray<hkBlockStreamBase::Range const *>::hkLocalArray(int);
template hkLocalArray<hknpCsContactJacRange const *>::hkLocalArray(int);
template hkPadSpu<unsigned int *>::hkPadSpu();
template hkPadSpu<hkBlockStreamBase::Range *>::hkPadSpu();
template hkPadSpu<hkBlockStreamAllocator *>::hkPadSpu();
template hkPadSpu<hkIntSpaceUtil *>::hkPadSpu();
template hkPadSpu<hknpBody *>::hkPadSpu();
template hkPadSpu<hknpCollisionCacheStream *>::hkPadSpu();
template hkPadSpu<hknpMotion *>::hkPadSpu();
template hkPadSpu<hknpSimulationContext *>::hkPadSpu();
template hkPadSpu<hknpSolverData *>::hkPadSpu();
template hkRefPtr<hknpBuildConstraintJacobiansTask>::hkRefPtr();
template hkRefPtr<hknpNarrowPhaseTask>::hkRefPtr();
template hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask>::hkRefPtr();
template hkRefPtr<hknpPrepareConstraintsTask>::hkRefPtr();
template hkRefPtr<hknpPrepareNarrowPhaseTask>::hkRefPtr();
template hkRefPtr<hknpSolverTask>::hkRefPtr();
template hknpGridEntries<hkBlockStreamBase::Range>::hknpGridEntries();
template hkArray<hkBlockStreamBase::Range const *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpCsContactJacRange const *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpConstraintAtomSolverSetup::ConstraintGroup, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpConstraintAtomSolverSetup::ConstraintState, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpNarrowPhaseTask::ExistingPairsSubTask, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpNarrowPhaseTask::NewPairSubTask, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpNarrowPhaseTask::ThreadOutput, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkBlockStreamBase::Range const *>::~hkArrayBase();
template hkArrayBase<hknpCsContactJacRange const *>::~hkArrayBase();
template hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintGroup>::~hkArrayBase();
template hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintState>::~hkArrayBase();
template hkArrayBase<hknpNarrowPhaseTask::ExistingPairsSubTask>::~hkArrayBase();
template hkArrayBase<hknpNarrowPhaseTask::NewPairSubTask>::~hkArrayBase();
template hkArrayBase<hknpNarrowPhaseTask::ThreadOutput>::~hkArrayBase();
template hkBlockStream<unsigned char>::~hkBlockStream();
template hkLocalArray<hkBlockStreamBase::Range const *>::~hkLocalArray();
template hkLocalArray<hknpCsContactJacRange const *>::~hkLocalArray();
template hkRefPtr<hknpBuildConstraintJacobiansTask>::~hkRefPtr();
template hkRefPtr<hknpNarrowPhaseTask>::~hkRefPtr();
template hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask>::~hkRefPtr();
template hkRefPtr<hknpPrepareConstraintsTask>::~hkRefPtr();
template hkRefPtr<hknpPrepareNarrowPhaseTask>::~hkRefPtr();
template hkRefPtr<hknpSolverTask>::~hkRefPtr();
template hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> & hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>::operator=(hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>);
template void hkPadSpu<hkBlockStreamBase::Range *>::operator=(hkBlockStreamBase::Range *);
template void hkRefPtr<hknpNarrowPhaseTask>::operator=(hknpNarrowPhaseTask *);
template void hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask>::operator=(hknpPrepare2ndRoundNarrowPhaseTask *);
template void hkRefPtr<hknpSolverTask>::operator=(hknpSolverTask *);
template hknpNarrowPhaseTask::ExistingPairsSubTask & hkArrayBase<hknpNarrowPhaseTask::ExistingPairsSubTask>::operator[](int);
template hknpNarrowPhaseTask::NewPairSubTask & hkArrayBase<hknpNarrowPhaseTask::NewPairSubTask>::operator[](int);
template hknpNarrowPhaseTask::ThreadOutput & hkArrayBase<hknpNarrowPhaseTask::ThreadOutput>::operator[](int);
template struct EmitConversion<hkRefPtr<hknpBuildConstraintJacobiansTask>, hknpBuildConstraintJacobiansTask *>;
template struct EmitConversion<hkRefPtr<hknpNarrowPhaseTask>, hknpNarrowPhaseTask *>;
template struct EmitConversion<hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask>, hknpPrepare2ndRoundNarrowPhaseTask *>;
template struct EmitConversion<hkRefPtr<hknpPrepareConstraintsTask>, hknpPrepareConstraintsTask *>;
template struct EmitConversion<hkRefPtr<hknpPrepareNarrowPhaseTask>, hknpPrepareNarrowPhaseTask *>;
template hknpNarrowPhaseTask * hkRefPtr<hknpNarrowPhaseTask>::operator->() const;
template hknpPrepare2ndRoundNarrowPhaseTask * hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask>::operator->() const;
template hknpSolverTask * hkRefPtr<hknpSolverTask>::operator->() const;
template void hkArrayBase<hkBlockStreamBase::Range const *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpCsContactJacRange const *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintGroup>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintState>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpNarrowPhaseTask::ExistingPairsSubTask>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpNarrowPhaseTask::NewPairSubTask>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpNarrowPhaseTask::ThreadOutput>::_clearAndDeallocate(hkMemoryAllocator &);
template hkTaskGraph::Dependency & hkArrayBase<hkTaskGraph::Dependency>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkBlockStreamBase::Range const *>::clear();
template void hkArrayBase<hknpCsContactJacRange const *>::clear();
template void hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintGroup>::clear();
template void hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintState>::clear();
template void hkArrayBase<hknpNarrowPhaseTask::ExistingPairsSubTask>::clear();
template void hkArrayBase<hknpNarrowPhaseTask::NewPairSubTask>::clear();
template void hkArrayBase<hknpNarrowPhaseTask::ThreadOutput>::clear();
template void hkArray<hkBlockStreamBase::Range const *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpCsContactJacRange const *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpConstraintAtomSolverSetup::ConstraintGroup, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpConstraintAtomSolverSetup::ConstraintState, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpNarrowPhaseTask::ExistingPairsSubTask, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpNarrowPhaseTask::NewPairSubTask, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpNarrowPhaseTask::ThreadOutput, hkContainerHeapAllocator>::clearAndDeallocate();
template hkTaskGraph::Dependency & hkArray<hkTaskGraph::Dependency, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkBlockStreamBase::Range const *>::getCapacity() const;
template int hkArrayBase<hknpCsContactJacRange const *>::getCapacity() const;
template int hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintGroup>::getCapacity() const;
template int hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintState>::getCapacity() const;
template int hkArrayBase<hknpNarrowPhaseTask::ExistingPairsSubTask>::getCapacity() const;
template int hkArrayBase<hknpNarrowPhaseTask::NewPairSubTask>::getCapacity() const;
template int hkArrayBase<hknpNarrowPhaseTask::ThreadOutput>::getCapacity() const;
template int hkArrayBase<hknpNarrowPhaseTask::ExistingPairsSubTask>::getSize() const;
template int hkArrayBase<hknpNarrowPhaseTask::NewPairSubTask>::getSize() const;
template int hkArrayBase<hknpNarrowPhaseTask::ThreadOutput>::getSize() const;
template hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>::invalid();
template bool hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>::isValid() const;
template void hkArrayBase<hkBlockStreamBase::Range const *>::pushBackUnchecked(hkBlockStreamBase::Range const *const &);
template void hkArrayBase<hknpCsContactJacRange const *>::pushBackUnchecked(hknpCsContactJacRange const *const &);
template void hkRefPtr<hknpBuildConstraintJacobiansTask>::setAndDontIncrementRefCount(hknpBuildConstraintJacobiansTask *);
template void hkRefPtr<hknpNarrowPhaseTask>::setAndDontIncrementRefCount(hknpNarrowPhaseTask *);
template void hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask>::setAndDontIncrementRefCount(hknpPrepare2ndRoundNarrowPhaseTask *);
template void hkRefPtr<hknpPrepareConstraintsTask>::setAndDontIncrementRefCount(hknpPrepareConstraintsTask *);
template void hkRefPtr<hknpPrepareNarrowPhaseTask>::setAndDontIncrementRefCount(hknpPrepareNarrowPhaseTask *);
template void hkRefPtr<hknpSolverTask>::setAndDontIncrementRefCount(hknpSolverTask *);
template hknpBuildConstraintJacobiansTask * hkRefPtr<hknpBuildConstraintJacobiansTask>::val() const;
template hknpNarrowPhaseTask * hkRefPtr<hknpNarrowPhaseTask>::val() const;
template hknpPrepare2ndRoundNarrowPhaseTask * hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask>::val() const;
template hknpPrepareConstraintsTask * hkRefPtr<hknpPrepareConstraintsTask>::val() const;
template hknpPrepareNarrowPhaseTask * hkRefPtr<hknpPrepareNarrowPhaseTask>::val() const;
template hkBool hkLocalArray<hkBlockStreamBase::Range const *>::wasReallocated() const;
template hkBool hkLocalArray<hknpCsContactJacRange const *>::wasReallocated() const;

template int hkArrayBase<hkBlockStreamBase::Block *>::getSize() const;
template struct Emit<unsigned int (hknpWorld::*)() const, &hknpWorld::getStepCount>;
