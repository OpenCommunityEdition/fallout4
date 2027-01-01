#pragma once
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/hknpcollisionflags.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/physics/physics/extensions/actions/hknpaction.h"

class hknpWorld;

class hknpBSMouseSpringAction : public hknpUnaryAction {
public:
    struct Cinfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Cinfo);
        hkTransformf m_grabOffsetTransf;
        hkRotationf m_goalRotation;
        hkVector4f m_worldPosition;
        hkVector4f m_localPosition;
        hknpBodyId m_bodyId;
        float m_maxRelativeForce;
        float m_springElasticity;
        float m_springDamping;
        float m_objectDamping;
        hknpCollisionFlags m_collisionFlags;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hknpBSMouseSpringAction);
    hknpBSMouseSpringAction(const Cinfo &cInfo);
protected:
    void applyAction(hknpWorld *apWorld, const float aDeltaTime, const bool aCacheDiff);
public:
    virtual hknpAction::Result applyAction(hknpWorld *world, float deltaTime);
    hknpAction::Result applyActionForPhysicsUpdate(hknpWorld *apWorld, float aDeltaTime);
    void setWorldPosition(const hkVector4f &worldPosition);
    void setGoalRotation(const hkRotationf &arUserRotation, const hkTransformf &arUserWorldTransf);
    const hkVector4f &getWorldPosition() const;
    const hkVector4f &getLocalPosition() const;
protected:
    hkTransformf m_grabOffsetTransf;
    hkRotationf m_goalRotation;
    hkVector4f m_worldPosition;
    hkVector4f m_localPosition;
    hkVector4f m_previousDiff;
    float m_maxRelativeForce;
    float m_springElasticity;
    float m_springDamping;
    float m_objectDamping;
    hknpCollisionFlags m_collisionFlags;
};
