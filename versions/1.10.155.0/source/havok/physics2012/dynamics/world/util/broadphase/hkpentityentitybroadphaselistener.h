#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics2012/collide/dispatch/broadphase/hkpbroadphaselistener.h"

class hkpTypedBroadPhaseHandlePair;
class hkpWorld;

class hkpEntityEntityBroadPhaseListener : public hkReferencedObject, public hkpBroadPhaseListener {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpEntityEntityBroadPhaseListener);
    hkpEntityEntityBroadPhaseListener(hkpWorld *);
    virtual void addCollisionPair(hkpTypedBroadPhaseHandlePair &);
    virtual void removeCollisionPair(hkpTypedBroadPhaseHandlePair &);
private:
    hkpWorld *m_world;
};
