#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/task/hktask.h"

class hkStringBuf;
class hknpMultithreadedSimulation;
class hknpSimulationContext;

class hknpPrepareNarrowPhaseTask : public hkTask {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpPrepareNarrowPhaseTask);
    hknpPrepareNarrowPhaseTask(hknpSimulationContext &, hknpMultithreadedSimulation *);
    virtual void process();
    virtual void getName(hkStringBuf &, hkStringBuf *) const;
protected:
    hknpSimulationContext &m_simulationContext;
    hknpMultithreadedSimulation *m_simulation;
};
