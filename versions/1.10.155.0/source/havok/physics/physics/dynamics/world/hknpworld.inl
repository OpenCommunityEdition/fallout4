#pragma once
#include "havok/common/base/types/geometry/localframe/hklocalframe.h"
#include "havok/physics/physics/dynamics/constraint/hknpconstraint.h"
#include "havok/physics/physics/dynamics/motion/hknpmotion.h"
#include "havok/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h"

// Only the trees with the member have the check.
#if !HK_SOURCE_STATE
#define HKNP_READ_ONLY_ACCESS hknpThreadSafetyCheck::ReadOnlyAccessor _threadSafetyAccessor(m_threadSafetyCheck)
#define HKNP_READ_WRITE_ACCESS hknpThreadSafetyCheck::ReadWriteAccessor _threadSafetyAccessor(m_threadSafetyCheck)
#else
#define HKNP_READ_ONLY_ACCESS
#define HKNP_READ_WRITE_ACCESS
#endif

inline const hkVector4f &hknpWorld::getGravity() const {
    HKNP_READ_ONLY_ACCESS;
    return m_gravity;
}

inline const hknpSolverInfo &hknpWorld::getSolverInfo() const {
    HKNP_READ_ONLY_ACCESS;
    return m_solverInfo;
}

inline hknpContactSolverType::Enum hknpWorld::getContactSolverType() const {
    HKNP_READ_ONLY_ACCESS;
    return m_contactSolverType;
}

inline hknpBodyId hknpWorld::createDynamicBody(const hknpBodyCinfo &bodyCinfo, const hknpMotionCinfo &motionCinfo, AdditionMode additionMode,
                                               hkFlags<AdditionFlagsEnum, unsigned char> additionFlags) {
    HKNP_READ_WRITE_ACCESS;
    checkNotInSimulation();
    hknpBodyCinfo bodyCinfoCopy = bodyCinfo;
    bodyCinfoCopy.m_motionId = createMotion(motionCinfo);
    return createBody(bodyCinfoCopy, additionMode, additionFlags);
}

inline unsigned int hknpWorld::getBodyCapacity() const {
    HKNP_READ_ONLY_ACCESS;
    return m_bodyManager.getCapacity();
}

inline unsigned int hknpWorld::getStepCount() const {
    HKNP_READ_ONLY_ACCESS;
    return m_solverInfo.m_stepSolveCount;
}

inline unsigned int hknpWorld::isBodyValid(hknpBodyId bodyId) const {
    HKNP_READ_ONLY_ACCESS;
    return bodyId.isValid() && bodyId.value() < m_bodyManager.getCapacity() && m_bodyManager.getBody(bodyId).isValid();
}

inline unsigned int hknpWorld::isBodyAdded(hknpBodyId bodyId) const {
    HKNP_READ_ONLY_ACCESS;
    return isBodyValid(bodyId) && m_bodyManager.getBody(bodyId).isAddedToWorld();
}

inline const hknpBody &hknpWorld::getBody(hknpBodyId bodyId) const {
    HKNP_READ_ONLY_ACCESS;
    const hknpBody &body = m_bodyManager.getBody(bodyId);
    return body;
}

inline const hknpBody &hknpWorld::getBodyUnchecked(hknpBodyId bodyId) const {
    HKNP_READ_ONLY_ACCESS;
    const hknpBody &body = m_bodyManager.getBody(bodyId);
    return body;
}

inline hknpBodyManager::BodyIterator hknpWorld::getBodyIterator() const {
    HKNP_READ_ONLY_ACCESS;
    return m_bodyManager.getBodyIterator();
}

inline hknpBody &hknpWorld::accessBody(hknpBodyId bodyId) {
    HKNP_READ_WRITE_ACCESS;
    hknpBody &body = m_bodyManager.accessBody(bodyId);
    return body;
}

inline const hknpBody &hknpWorld::getSimulatedBody(hknpBodyId bodyId) const {
    HKNP_READ_ONLY_ACCESS;
    const hknpBody &body = m_bodyManager.getBody(bodyId);
    return body;
}

inline hknpModifierManager *hknpWorld::getModifierManager() {
    HKNP_READ_WRITE_ACCESS;
    return m_modifierManager;
}

inline hknpEventDispatcher *hknpWorld::getEventDispatcher() const {
    HKNP_READ_ONLY_ACCESS;
    return m_eventDispatcher;
}

inline hknpCollisionFilter *hknpWorld::getCollisionFilter() const {
    HKNP_READ_ONLY_ACCESS;
    return m_modifierManager->getCollisionFilter();
}

inline const hknpShapeTagCodec *hknpWorld::getShapeTagCodec() const {
    HKNP_READ_ONLY_ACCESS;
    return m_shapeTagCodec;
}

inline unsigned int hknpWorld::isDeactivationEnabled() const {
    HKNP_READ_ONLY_ACCESS;
    return m_deactivationEnabled ? 1 : 0;
}

inline const hkArray<hknpBodyId, hkContainerHeapAllocator> &hknpWorld::getActiveBodies() {
    HKNP_READ_WRITE_ACCESS;
    const hkArray<hknpBodyId, hkContainerHeapAllocator> &activeBodies = m_bodyManager.getActiveBodies();
    return activeBodies;
}

inline const hknpMotion &hknpWorld::getMotion(hknpMotionId motionId) const {
    HKNP_READ_ONLY_ACCESS;
    return m_motionManager.m_motions[motionId.value()];
}

inline const hkTransformf &hknpWorld::getBodyTransform(hknpBodyId bodyId) const {
    HKNP_READ_ONLY_ACCESS;
    return getBody(bodyId).getTransform();
}

inline void hknpWorld::getBodyCinfo(hknpBodyId bodyId, hknpBodyCinfo &cinfo) const {
    HKNP_READ_ONLY_ACCESS;
    m_bodyManager.getBodyCinfo(bodyId, cinfo);
}

inline void hknpWorld::getMotionCinfo(hknpMotionId motionId, hknpMotionCinfo &cinfo) const {
    HKNP_READ_ONLY_ACCESS;
    m_motionManager.getMotionCinfo(motionId, cinfo);
}

inline hknpMotion &hknpWorld::accessMotion(hknpMotionId motionId) {
    HKNP_READ_WRITE_ACCESS;
    checkNotInSimulation();
    return m_motionManager.m_motions[motionId.value()];
}

inline hknpMotion &hknpWorld::accessMotionUnchecked(hknpMotionId motionId) {
    HKNP_READ_WRITE_ACCESS;
    return m_motionManager.m_motions[motionId.value()];
}

inline const hknpMaterialLibrary *hknpWorld::getMaterialLibrary() const {
    HKNP_READ_ONLY_ACCESS;
    return m_materialLibrary;
}

inline hknpMaterialLibrary *hknpWorld::accessMaterialLibrary() {
    HKNP_READ_WRITE_ACCESS;
    checkNotInSimulation();
    return m_materialLibrary;
}

inline unsigned int hknpWorld::getNumConstraints() const {
    HKNP_READ_ONLY_ACCESS;
    return m_constraintManager.getNumAllocatedConstraints();
}

inline hknpConstraintManager::Iterator hknpWorld::getConstraintIterator() const {
    HKNP_READ_ONLY_ACCESS;
    return m_constraintManager.getConstraintIterator();
}

inline const hknpConstraint &hknpWorld::getConstraint(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> constraintId) const {
    HKNP_READ_ONLY_ACCESS;
    checkNotInSimulation();
    return m_constraintManager.getConstraint(constraintId);
}

inline hknpConstraint &hknpWorld::accessConstraint(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> constraintId) {
    HKNP_READ_WRITE_ACCESS;
    checkNotInSimulation();
    return m_constraintManager.accessConstraint(constraintId);
}

inline bool hknpWorld::isConstraintValid(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> constraintId) const {
    HKNP_READ_ONLY_ACCESS;
    return m_constraintManager.isConstraintValid(constraintId);
}

inline bool hknpWorld::isConstraintEnabled(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> constraintId) const {
    HKNP_READ_ONLY_ACCESS;
    return getConstraint(constraintId).isEnabled() != 0;
}

inline const hknpBodyQualityLibrary *hknpWorld::getBodyQualityLibrary() const {
    HKNP_READ_ONLY_ACCESS;
    return m_qualityLibrary;
}

inline const hknpMotionPropertiesLibrary *hknpWorld::getMotionPropertiesLibrary() const {
    HKNP_READ_ONLY_ACCESS;
    return m_motionPropertiesLibrary;
}

inline hknpMotionPropertiesLibrary *hknpWorld::accessMotionPropertiesLibrary() {
    HKNP_READ_WRITE_ACCESS;
    checkNotInSimulation();
    return m_motionPropertiesLibrary;
}

inline void hknpWorld::checkNotInSimulation(int allowedStates) const {
    HKNP_READ_ONLY_ACCESS;
}

inline void hknpWorld::setBodyStatic(hknpBodyId bodyId, RebuildCachesMode cacheBehavior) {
    HKNP_READ_WRITE_ACCESS;
    setBodyMotion(bodyId, hknpMotionId::PRESET_STATIC, cacheBehavior);
}

inline void hknpWorld::setBodyKeyframed(hknpBodyId bodyId, RebuildCachesMode cacheBehavior) {
    HKNP_READ_WRITE_ACCESS;
    setBodyMass(bodyId, 0.0f);
}

template <class T>
inline void hknpWorld::setBodyProperty(hknpBodyId bodyId, unsigned short key, const T &value) {
    HKNP_READ_WRITE_ACCESS;
    m_bodyManager.setProperty<T>(bodyId, key, value);
}

template <class T>
inline T *hknpWorld::getBodyProperty(hknpBodyId bodyId, unsigned short key) const {
    HKNP_READ_ONLY_ACCESS;
    return m_bodyManager.getProperty<T>(bodyId, key);
}

inline void hknpWorld::clearBodyProperty(hknpBodyId bodyId, unsigned short key) {
    HKNP_READ_WRITE_ACCESS;
    m_bodyManager.clearProperty(bodyId, key);
}

inline void hknpWorld::clearAllPropertiesFromBody(hknpBodyId bodyId) {
    HKNP_READ_WRITE_ACCESS;
    m_bodyManager.clearAllPropertiesFromBody(bodyId);
}

inline unsigned int hknpWorld::areConsistencyChecksEnabled() const {
    HKNP_READ_ONLY_ACCESS;
    return 0;
}

#undef HKNP_READ_ONLY_ACCESS
#undef HKNP_READ_WRITE_ACCESS
