#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/dynamics/collide/contactlistener/hkpcollisionevent.h"

class hkContactPoint;
class hkVector4f;
class hkpContactPointProperties;
class hkpRigidBody;
class hkpSimpleConstraintContactMgr;
class hkpVelocityAccumulator;

class hkpContactPointEvent : public hkpCollisionEvent {
public:
    enum Type {
        TYPE_TOI,
        TYPE_EXPAND_MANIFOLD,
        TYPE_MANIFOLD,
        TYPE_MANIFOLD_AT_END_OF_STEP,
        TYPE_MANIFOLD_FROM_SAVED_CONTACT_POINT,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpContactPointEvent);
    hkpContactPointEvent(hkpCollisionEvent::CallbackSource, hkpRigidBody *, hkpRigidBody *, hkpSimpleConstraintContactMgr *, Type, hkContactPoint *, hkpContactPointProperties *, float *, float *, hkBool, hkBool, hkBool, unsigned int *, hkpVelocityAccumulator *, hkpVelocityAccumulator *);
    hkBool isToi() const;
    unsigned int *getShapeKeys(int) const;
    unsigned short getContactPointId() const;
    void setNormal(const hkVector4f &);
    float getSeparatingVelocity() const;
    void setSeparatingVelocity(float) const;
    float getRotateNormal() const;
    void setRotateNormal(float) const;
    void accessVelocities(int bodyIdx) const;
    void updateVelocities(int bodyIdx) const;
    Type m_type;
    hkContactPoint *m_contactPoint;
    hkpContactPointProperties *m_contactPointProperties;
    hkBool m_firingCallbacksForFullManifold;
    hkBool m_firstCallbackForFullManifold;
    hkBool m_lastCallbackForFullManifold;
protected:
    float *m_separatingVelocity;
    float *m_rotateNormal;
    unsigned int *m_shapeKeyStorage;
    hkpVelocityAccumulator *m_accumulators[2];
};
