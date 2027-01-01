#pragma once
#include "havok/physics/physics/dynamics/constraint/hknpconstraint.h"

inline void hknpConstraintManager::Iterator::next() {
    for (++m_index; m_index < m_numConstraints; ++m_index) {
        if (m_constraints[m_index].isValid()) {
            return;
        }
    }
    m_index = 0x7FFFFFFF;
}

inline hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> hknpConstraintManager::Iterator::getConstraintId() const {
    return hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>(m_index);
}

inline const hknpConstraint &hknpConstraintManager::Iterator::getConstraint() const {
    return m_constraints[m_index];
}

inline const hknpConstraint *hknpConstraintManager::getConstraintBuffer() const {
    return m_constraintBuffer;
}

inline bool hknpConstraintManager::isFull() const {
    return !m_firstFreeConstraintId.isValid();
}

inline void hknpConstraintManager::destroyConstraint(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> id) {
    hknpConstraint &constraint = m_constraintBuffer[id.value()];
    constraint.~hknpConstraint();
    ConstraintOps::invalidate(constraint);
    ConstraintOps::setNextId(constraint, m_firstDestroyedConstraintId);
    m_firstDestroyedConstraintId = id;
    ++m_numDestroyedConstraints;
    --m_numAllocatedConstraints;
}

inline hknpConstraintManager::Iterator hknpConstraintManager::getConstraintIterator() const {
    return Iterator(*this);
}

inline bool hknpConstraintManager::isConstraintValid(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> id) const {
    return id.isValid() && id.value() < m_capacity && m_constraintBuffer[id.value()].isValid();
}

inline const hknpConstraint &hknpConstraintManager::getConstraint(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> id) const {
    return m_constraintBuffer[id.value()];
}

inline hknpConstraint &hknpConstraintManager::accessConstraint(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> id) {
    return m_constraintBuffer[id.value()];
}

inline hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> hknpConstraintManager::getPeakConstraintId() const {
    return m_peakConstraintId;
}
