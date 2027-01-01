// The inline functions and templates of headers that the original's compiler wrote out for hknpNarrowPhaseTask.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkCriticalSection;

#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/dynamics/simulation/hknpsimulationcontext.h"
#include "havok/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpnarrowphasetask.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverdata.h"
#include "havok/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"
#include "havok/source/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void hkArrayUtil::construct<hknpNarrowPhaseTask::ExistingPairsSubTask>(hknpNarrowPhaseTask::ExistingPairsSubTask *, int, hkTrait::TraitBool<0>);
template void hkAlgorithm::quickSort<hknpNarrowPhaseTask::ExistingPairsSubTask>(hknpNarrowPhaseTask::ExistingPairsSubTask *, int);
template void hkAlgorithm::quickSort<hknpNarrowPhaseTask::ExistingPairsSubTask, hkAlgorithm::less<hknpNarrowPhaseTask::ExistingPairsSubTask>>(hknpNarrowPhaseTask::ExistingPairsSubTask *, int, hkAlgorithm::less<hknpNarrowPhaseTask::ExistingPairsSubTask>);
template hkHandle<unsigned char, 255, hknpLinkUniqueId>::hkHandle(int);
template hkHandle<unsigned char, 255, hknpLinkUniqueId>::hkHandle();
template hkHandle<unsigned char, 255, hknpLinkUniqueId> & hkHandle<unsigned char, 255, hknpLinkUniqueId>::operator=(hkHandle<unsigned char, 255, hknpLinkUniqueId>);
template void hkPadSpu<hknpCollisionCacheStream *>::operator=(hknpCollisionCacheStream *);
template void hkPadSpu<hknpSimulationContext *>::operator=(hknpSimulationContext *);
template void hkPadSpu<hknpSolverData *>::operator=(hknpSolverData *);
template struct EmitConversion<hkPadSpu<hkBlockStreamBase::Range *>, hkBlockStreamBase::Range *>;
template struct EmitConversion<hkPadSpu<hknpCollisionCacheStream *>, hknpCollisionCacheStream *>;
template struct EmitConversion<hkPadSpu<hknpSolverData *>, hknpSolverData *>;
template hknpSimulationContext * hkPadSpu<hknpSimulationContext *>::operator->() const;
template hknpSolverData * hkPadSpu<hknpSolverData *>::operator->() const;
template unsigned int hkAlgorithm::less<hknpNarrowPhaseTask::ExistingPairsSubTask>::operator()(hknpNarrowPhaseTask::ExistingPairsSubTask const &, hknpNarrowPhaseTask::ExistingPairsSubTask const &);
template hkResult hkArrayBase<hknpNarrowPhaseTask::ExistingPairsSubTask>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hknpNarrowPhaseTask::ThreadOutput>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hknpNarrowPhaseTask::ThreadOutput>::_setSize(hkMemoryAllocator &, int);
template hknpNarrowPhaseTask::ExistingPairsSubTask * hkArrayBase<hknpNarrowPhaseTask::ExistingPairsSubTask>::begin();
template hkBlockStreamBase::Range * hkArrayBase<hkBlockStreamBase::Range>::begin();
template hknpNarrowPhaseTask::ExistingPairsSubTask * hkArrayBase<hknpNarrowPhaseTask::ExistingPairsSubTask>::expandByUnchecked(int);
template unsigned int & hkPadSpu<unsigned int>::ref() const;
template hkResult hkArray<hknpNarrowPhaseTask::ExistingPairsSubTask, hkContainerHeapAllocator>::reserve(int);
template void hknpGridEntries<hkBlockStreamBase::Range>::set(hknpGrid<hkBlockStreamBase::Range> *);
template void hkArray<hknpNarrowPhaseTask::ThreadOutput, hkContainerHeapAllocator>::setSize(int);
template unsigned char hkHandle<unsigned char, 255, hknpLinkUniqueId>::value() const;
