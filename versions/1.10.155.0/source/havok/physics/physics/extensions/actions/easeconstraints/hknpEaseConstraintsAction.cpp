#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintid.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/extensions/actions/easeconstraints/hknpeaseconstraintsaction.h"
#include "havok/source/physics/physics/extensions/actions/hknpaction.h"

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

hknpAction::Result hknpEaseConstraintsAction::applyAction(hknpWorld *world, float deltaTime) {
    int numBodies = m_bodyIds.getSize();
    for (int i = numBodies - 1; i >= 0; --i) {
        if (!world->isBodyValid(m_bodyIds[i])) {
            m_bodyIds.removeAt(i);
            --numBodies;
        }
    }
    if (numBodies < 2)
        return RESULT_REMOVE;
    if (m_duration <= 0.0f) {
        if (m_duration == 0.0f)
            return RESULT_REMOVE;
        return RESULT_OK;
    }
    float restorationWeight = deltaTime / (m_duration - m_timePassed);
    m_timePassed += deltaTime;
    if (m_timePassed >= m_duration) {
        restoreConstraints(*world, 0.0f);
        return RESULT_REMOVE;
    }
    int limitIndex = 0;
    for (int j = 0; j < m_constraintIds.getSize(); ++j)
        limitIndex += _partiallyRestoreConstraint(world->getConstraint(m_constraintIds[j]), &m_originalLimits[limitIndex],
            restorationWeight);
    return RESULT_OK;
}

float hknpEaseConstraintsAction::getDuration() const {
    return m_duration;
}
