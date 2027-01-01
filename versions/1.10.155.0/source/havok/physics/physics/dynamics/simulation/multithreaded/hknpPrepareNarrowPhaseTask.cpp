#include "havok/common/base/container/string/hkstringbuf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/physics/dynamics/simulation/hknpsimulationcontext.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpmultithreadedsimulation.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknppreparenarrowphasetask.h"
#include "havok/source/common/base/thread/task/hktask.h"

hknpPrepareNarrowPhaseTask::hknpPrepareNarrowPhaseTask(hknpSimulationContext &arHknpSimulationContext,
                                                       hknpMultithreadedSimulation *apHknpMultithreadedSimulation) :
                                                       m_simulationContext(arHknpSimulationContext),
                                                       m_simulation(apHknpMultithreadedSimulation) {}

void hknpPrepareNarrowPhaseTask::getName(hkStringBuf &arStringBuf, hkStringBuf *apStringBuf) const {
    arStringBuf = "Prepare Narrow Phase 1";
}
