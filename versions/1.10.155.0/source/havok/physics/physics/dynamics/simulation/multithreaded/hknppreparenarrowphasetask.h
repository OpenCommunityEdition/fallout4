#pragma once
#include "havok/source/common/base/thread/task/hktask.h"

class hkStringBuf;
class hknpMultithreadedSimulation;
class hknpSimulationContext;

class hknpPrepareNarrowPhaseTask : public hkTask {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpPrepareNarrowPhaseTask(hknpSimulationContext &, hknpMultithreadedSimulation *);
    virtual void process();
    virtual void getName(hkStringBuf &, hkStringBuf *) const;
protected:
    hknpSimulationContext & m_simulationContext;  // 0x10
    hknpMultithreadedSimulation * m_simulation;  // 0x18
};
