// The inline functions and templates of headers that the original's compiler wrote out for hknpSolverScheduler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpSolverSchedulerTaskData;
class __declspec(dllexport) hkTask;
namespace hkBlockStreamBase { class __declspec(dllexport) LinkedRange; }

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/task/hktask.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/internal/dynamics/solver/scheduler/hknpsolverscheduler.h"
#include "havok/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaserange.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/thread/task/hktask.h"
#include "havok/source/common/base/thread/task/hktaskgraph.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#ifdef BETAVERSION
#include "havok/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkhandle.h"
#endif

template hkTaskGraph::Dependency * hkAllocateStack<hkTaskGraph::Dependency>(int, char const *);
template void hkDeallocateStack<hkTaskGraph::Dependency>(hkTaskGraph::Dependency *, int);
template hkArray<unsigned char, hkContainerHeapAllocator>::hkArray(int);
template hkEnum<hknpSolverSchedulerTaskData::ProcessType, unsigned char>::hkEnum(hknpSolverSchedulerTaskData::ProcessType);
template hkEnum<hknpSolverSchedulerTaskData::ProcessType, unsigned char>::hkEnum();
template hkLocalArray<hkTaskGraph::Dependency>::hkLocalArray(int);
template hkLocalArray<hkTaskGraph::Dependency>::~hkLocalArray();
template hkTaskGraph::Dependency & hkArrayBase<hkTaskGraph::Dependency>::operator[](int);
template hknpSolverSchedulerTask & hkArrayBase<hknpSolverSchedulerTask>::operator[](int);
template unsigned int hkFlags<hknpCsJacGridSchedulerInfo::FlagBits, int>::anyIsSet(int) const;
template int hkArrayBase<hknpSolverSchedulerTask>::getSize() const;
template hkBool hkLocalArray<hkTaskGraph::Dependency>::wasReallocated() const;

#ifdef BETAVERSION
template hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> & hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::operator[](int);
template int hkArrayBase<hkTaskGraph::Dependency>::getSize() const;
template unsigned short hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>::value() const;
#endif
