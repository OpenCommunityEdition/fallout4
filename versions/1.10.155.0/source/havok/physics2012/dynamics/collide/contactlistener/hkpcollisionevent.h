#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkpRigidBody;
class hkpSimpleConstraintContactMgr;
class hkpSimulationIsland;

class hkpCollisionEvent {
public:
    enum CallbackSource {
        SOURCE_A,
        SOURCE_B,
        SOURCE_WORLD,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCollisionEvent);
    hkpCollisionEvent(CallbackSource, hkpRigidBody *, hkpRigidBody *, hkpSimpleConstraintContactMgr *);
    hkpRigidBody *getBody(int bodyIdx) const { return m_bodies[bodyIdx]; }
    hkpSimulationIsland *getSimulationIsland() const;
    CallbackSource m_source;
    hkpRigidBody *m_bodies[2];
    hkpSimpleConstraintContactMgr *m_contactMgr;
};
