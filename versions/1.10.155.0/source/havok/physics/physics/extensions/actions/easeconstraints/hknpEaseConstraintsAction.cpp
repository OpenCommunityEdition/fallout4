#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/extensions/actions/easeconstraints/hknpeaseconstraintsaction.h"

void hknpEaseConstraintsAction::loosenConstraints(const hknpWorld &arHknpWorld) {
    m_duration = -1.0f;
    m_timePassed = 0.0f;
    _loosenConstraints(arHknpWorld, m_constraintIds);
}

void hknpEaseConstraintsAction::restoreConstraints(const hknpWorld &arHknpWorld, float afValue) {
    m_duration = afValue;
    m_timePassed = 0.0f;
    if (afValue == 0.0f)
        _restoreLimits(arHknpWorld, m_constraintIds, m_originalLimits);
}

float hknpEaseConstraintsAction::getDuration() const {
    return m_duration;
}
