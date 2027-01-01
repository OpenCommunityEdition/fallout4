#pragma once
#include "havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactjacobian.h"
#include "havok/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactjacobianutil.h"

inline void hknpContactSolverEvent::initialize(const hknpModifier::ContactSolverCallbackInput &input) {
    m_contactJacobian = input.m_contactJacobian;
    m_manifoldIndex = static_cast<unsigned char>(input.m_manifoldIndex);
}

inline const hknpMxContactJacobianBase<1> *hknpContactSolverEvent::getJacobianMx() const {
    return reinterpret_cast<const hknpMxContactJacobianBase<1> *>(m_contactJacobian);
}

inline const hknpStreamContactJacobian *hknpContactSolverEvent::getJacobianStream() const {
    return reinterpret_cast<const hknpStreamContactJacobian *>(m_contactJacobian);
}

inline hknpManifoldCollisionCache *hknpContactSolverEvent::getManifoldCollisionCache() const {
    if (m_contactSolverType == hknpContactSolverType::MX) {
        return getJacobianMx()->m_manifoldData[m_manifoldIndex].m_collisionCacheInMainMemory;
    }
    return getJacobianStream()->m_manifoldCache;
}

inline unsigned int hknpContactSolverEvent::getShapeKeyA() const {
    if (m_contactSolverType == hknpContactSolverType::MX) {
        return getJacobianMx()->m_manifoldData[m_manifoldIndex].m_shapeKeyA;
    }
    const hknpStreamContactSolverTypes::JacModHdr *jm = hknpStreamContactJacobianUtil::getJacModHdr(getJacobianStream());
    return hknpStreamContactJacobianUtil::getJacModMfoldData(jm)->m_shapeKeyA;
}

inline unsigned int hknpContactSolverEvent::getShapeKeyB() const {
    if (m_contactSolverType == hknpContactSolverType::MX) {
        return getJacobianMx()->m_manifoldData[m_manifoldIndex].m_shapeKeyB;
    }
    const hknpStreamContactSolverTypes::JacModHdr *jm = hknpStreamContactJacobianUtil::getJacModHdr(getJacobianStream());
    return hknpStreamContactJacobianUtil::getJacModMfoldData(jm)->m_shapeKeyB;
}

inline int hknpContactSolverEvent::getNumContactPoints() const {
    if (m_contactSolverType == hknpContactSolverType::MX) {
        return getJacobianMx()->m_manifoldData[m_manifoldIndex].m_numContactPoints;
    }
    return getJacobianStream()->m_numPoints;
}
