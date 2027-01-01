// The inline functions and templates of headers that the original's compiler wrote out for hknpSolverScheduler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpSolverSchedulerTask;
struct __declspec(dllexport) hknpSolverSchedulerTaskData;
class __declspec(dllexport) hkTask;
namespace hkBlockStreamBase { class __declspec(dllexport) LinkedRange; }
class __declspec(dllexport) hknpCsJacGridSchedulerInfo;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/task/hktask.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/internal/dynamics/solver/scheduler/hknpsolverscheduler.h"
#include "havok/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverutil.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/thread/task/hktask.h"
#include "havok/source/common/base/thread/task/hktaskgraph.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/source/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkhandle.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void hkArrayUtil::construct<hknpSolverSchedulerTask>(hknpSolverSchedulerTask *, int, hkTrait::TraitBool<0>);
template hkTaskGraph::Dependency * hkAllocateStack<hkTaskGraph::Dependency>(int, char const *);
template void hkDeallocateStack<hkTaskGraph::Dependency>(hkTaskGraph::Dependency *, int);
template hkArray<unsigned char, hkContainerHeapAllocator>::hkArray(int);
template hkEnum<hknpSolverSchedulerTaskData::ProcessType, unsigned char>::hkEnum(hknpSolverSchedulerTaskData::ProcessType);
template hkEnum<hknpSolverSchedulerTaskData::ProcessType, unsigned char>::hkEnum();
template hkLocalArray<hkTaskGraph::Dependency>::hkLocalArray(int);
template hkLocalArray<hkTaskGraph::Dependency>::~hkLocalArray();
template hkTaskGraph::Dependency & hkArrayBase<hkTaskGraph::Dependency>::operator[](int);
template hknpSolverSchedulerTask & hkArrayBase<hknpSolverSchedulerTask>::operator[](int);
template struct EmitConversion<hkEnum<hknpSolverSchedulerTaskData::ProcessType, unsigned char>, hknpSolverSchedulerTaskData::ProcessType>;
template struct EmitConversion<hkPadSpu<hknpGrid<hknpIdxRange> *>, hknpGrid<hknpIdxRange> *>;
template struct EmitConversion<hkPadSpu<hknpDeactivationStepInfo *>, hknpDeactivationStepInfo *>;
template hknpSolverSchedulerTask & hkArrayBase<hknpSolverSchedulerTask>::_expandOne(hkMemoryAllocator &);
template unsigned int hkFlags<hknpCsJacGridSchedulerInfo::FlagBits, int>::anyIsSet(int) const;
template hknpSolverSchedulerTask & hkArray<hknpSolverSchedulerTask, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hknpSolverSchedulerTask>::getSize() const;
template hkBool hkLocalArray<hkTaskGraph::Dependency>::wasReallocated() const;

template hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> & hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::operator[](int);
template int hkArrayBase<hkTaskGraph::Dependency>::getSize() const;
template unsigned short hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>::value() const;
