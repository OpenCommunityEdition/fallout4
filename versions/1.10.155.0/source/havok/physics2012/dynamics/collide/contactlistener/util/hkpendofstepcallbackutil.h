#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/dynamics/collide/contactlistener/hkpcollisionevent.h"
#include "havok/physics2012/dynamics/world/listener/hkpworldpostsimulationlistener.h"

class hkpContactListener;
class hkpSimpleConstraintContactMgr;
class hkpWorld;
struct hkContainerHeapAllocator;

class hkpEndOfStepCallbackUtil : public hkReferencedObject, public hkpWorldPostSimulationListener {
public:
    struct Collision {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Collision);
        hkBool operator==(const Collision &) const;
        unsigned __int64 getUid() const;
        hkBool operator<(const Collision &) const;
        hkpSimpleConstraintContactMgr *m_mgr;
        hkpContactListener *m_listener;
        hkpCollisionEvent::CallbackSource m_source;
    };
    struct NewCollision : public Collision {
        hkBool operator<(const NewCollision &) const;
        int m_sequenceNumber;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpEndOfStepCallbackUtil);
    void registerCollision(hkpSimpleConstraintContactMgr *, hkpContactListener *, hkpCollisionEvent::CallbackSource);
    void unregisterCollision(hkpSimpleConstraintContactMgr *, hkpContactListener *, hkpCollisionEvent::CallbackSource);
    hkpEndOfStepCallbackUtil();
    static void fireContactPointEventsForCollision(hkpSimpleConstraintContactMgr *, hkpContactListener *, hkpCollisionEvent::CallbackSource);
    virtual void postSimulationCallback(hkpWorld *);
    int m_sequenceNumber;
    hkBool m_deterministicOrder;
    hkArray<Collision, hkContainerHeapAllocator> m_collisions;
    hkArray<NewCollision, hkContainerHeapAllocator> m_newCollisions;
    hkArray<Collision, hkContainerHeapAllocator> m_removedCollisions;
};
