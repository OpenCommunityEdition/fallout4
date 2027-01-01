#include "havok/cloth/cloth/constraint/transition/hcltransitionconstraintset.h"

void hclTransitionConstraintInstanceData::transitionToSimulation() {
    m_state = STATE_TO_SIMULATION;
    m_time = 0.0f;
}

void hclTransitionConstraintInstanceData::step(float afValue) {
    switch (m_state) {
    case STATE_TO_SIMULATION:
        m_time = afValue + m_time;
        if (m_time > m_owner->m_toSimPlusDelayPeriod)
            m_state = static_cast<hclTransitionConstraintInstanceData::State>(m_state - 3);
        break;
    case STATE_TO_ANIMATION:
        m_time = afValue + m_time;
        if (m_time > m_owner->m_toAnimPlusDelayPeriod)
            m_state = STATE_ANIMATED;
        break;
    }
}
