#include "havok/common/base/container/string/hkstringbuf.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpnarrowphasetask.h"
#include "havok/physics/physics/dynamics/simulation/multithreaded/hknpprepare2ndroundnarrowphasetask.h"

void hknpPrepare2ndRoundNarrowPhaseTask::setOutputTasks(hknpNarrowPhaseTask *apHknpNarrowPhaseTask,
                                                        hknpNarrowPhaseTask *apHknpNarrowPhaseTask2) {
    m_2ndRoundNarrowPhaseTask = apHknpNarrowPhaseTask;
}

void hknpPrepare2ndRoundNarrowPhaseTask::getName(hkStringBuf &arStringBuf, hkStringBuf *apStringBuf) const {
    arStringBuf = "Prepare Narrow Phase 2";
}
