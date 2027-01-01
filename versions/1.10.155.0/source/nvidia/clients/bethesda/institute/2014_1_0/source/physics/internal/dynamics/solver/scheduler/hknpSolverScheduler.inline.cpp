// The inline functions and templates of headers that the original's compiler wrote out for hknpSolverScheduler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkTask;
struct __declspec(dllexport) hknpSolverSchedulerTaskData;

#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/internal/dynamics/solver/scheduler/hknpsolverscheduler.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/thread/task/hktask.h"
#include "havok/source/common/base/thread/task/hktaskgraph.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"

template hkTaskGraph::Dependency * hkAllocateStack<hkTaskGraph::Dependency>(int, char const *);
template void hkDeallocateStack<hkTaskGraph::Dependency>(hkTaskGraph::Dependency *, int);
template hkEnum<hknpSolverSchedulerTaskData::ProcessType, unsigned char>::hkEnum(hknpSolverSchedulerTaskData::ProcessType);
template hkEnum<hknpSolverSchedulerTaskData::ProcessType, unsigned char>::hkEnum<hknpSolverSchedulerTaskData::ProcessType, unsigned char>();
template hkLocalArray<hkTaskGraph::Dependency>::hkLocalArray(int);
template hkLocalArray<hkTaskGraph::Dependency>::~hkLocalArray<hkTaskGraph::Dependency>();
template hkTaskGraph::Dependency & hkArrayBase<hkTaskGraph::Dependency>::operator[](int);
template unsigned int hkFlags<hknpCsJacGridSchedulerInfo::FlagBits, int>::anyIsSet(int) const;
template int hkArrayBase<hknpSolverSchedulerTask>::getSize() const;
template hkBool hkLocalArray<hkTaskGraph::Dependency>::wasReallocated() const;
