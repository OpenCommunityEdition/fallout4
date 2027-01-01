#include "havok/physics2012/dynamics/world/hkpworld.h"
#include "havok/physics2012/dynamics/world/simulation/hkpsimulation.h"
#include "havok/physics2012/dynamics/world/util/hkpworldmemoryutil.h"
#include "havok/source/physics2012/dynamics/world/hkpworld.h"

hkpSimulation::~hkpSimulation() {
}

void hkpSimulation::setFrameTimeMarker(float afValue) {
    m_simulateUntilTime = afValue + m_currentTime;
}

bool hkpSimulation::isSimulationAtMarker() {
    return m_currentTime == m_simulateUntilTime;
}

bool hkpSimulation::isSimulationAtPsi() const {
    return m_currentPsiTime == m_currentTime;
}

void hkpSimulation::checkDeltaTimeIsOk(float afValue) {}

hkpStepResult hkpSimulation::stepDeltaTime(float afValue) {
    if (m_previousStepResult <= 1)
        integrate(afValue);
    if ((m_previousStepResult & ~0x2) == 0)
        collide();
    if (m_previousStepResult == 0 || m_previousStepResult == 3)
        advanceTime();
    if (m_previousStepResult != 0 && m_world->getMemoryWatchDog())
        hkpWorldMemoryUtil::tryToRecoverFromMemoryErrors(m_world);
    return static_cast<hkpStepResult>(m_previousStepResult);
}
