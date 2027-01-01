#pragma once
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/physics/physics/collide/hknpcollisionflags.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/extensions/actions/hknpaction.h"

class hknpWorld;

class hknpBSMouseSpringAction : public hknpUnaryAction {
public:
    struct Cinfo {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkTransformf m_grabOffsetTransf;  // 0x0
        hkRotationf m_goalRotation;  // 0x40
        hkVector4f m_worldPosition;  // 0x70
        hkVector4f m_localPosition;  // 0x80
        hknpBodyId m_bodyId;  // 0x90
        float m_maxRelativeForce;  // 0x94
        float m_springElasticity;  // 0x98
        float m_springDamping;  // 0x9c
        float m_objectDamping;  // 0xa0
        hknpCollisionFlags m_collisionFlags;  // 0xa4
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpBSMouseSpringAction(const hknpBSMouseSpringAction::Cinfo & cInfo);
protected:
    void applyAction(hknpWorld * apWorld, const float aDeltaTime, const bool aCacheDiff);
public:
    virtual hknpAction::Result applyAction(hknpWorld * world, float deltaTime);
    hknpAction::Result applyActionForPhysicsUpdate(hknpWorld * apWorld, float aDeltaTime);
    void setWorldPosition(const hkVector4f & worldPosition);
    void setGoalRotation(const hkRotationf & arUserRotation, const hkTransformf & arUserWorldTransf);
    const hkVector4f & getWorldPosition() const;
    const hkVector4f & getLocalPosition() const;
protected:
    hkTransformf m_grabOffsetTransf;  // 0x20
    hkRotationf m_goalRotation;  // 0x60
    hkVector4f m_worldPosition;  // 0x90
    hkVector4f m_localPosition;  // 0xa0
    hkVector4f m_previousDiff;  // 0xb0
    float m_maxRelativeForce;  // 0xc0
    float m_springElasticity;  // 0xc4
    float m_springDamping;  // 0xc8
    float m_objectDamping;  // 0xcc
    hknpCollisionFlags m_collisionFlags;  // 0xd0
};
