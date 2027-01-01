#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/agent/contactmgr/hkpcontactmgr.h"
#include "havok/physics2012/collide/dispatch/contactmgr/hkpcontactmgrfactory.h"
#include "havok/physics2012/dynamics/collide/hkpdynamicscontactmgr.h"

class hkContactPoint;
class hkpCdBody;
class hkpCollidable;
class hkpConstraintOwner;
class hkpContactPointProperties;
class hkpEntity;
class hkpGskCache;
class hkpRigidBody;
class hkpWorld;
struct hkContainerHeapAllocator;
struct hkResult;
struct hkpCollisionInput;
struct hkpProcessCollisionData;
struct hkpProcessCollisionInput;
struct hkpProcessCollisionOutput;
struct hkpToiEvent;
template <class T, class U> class hkArray;

class hkpReportContactMgr : public hkpDynamicsContactMgr {
public:
    class Factory : public hkpContactMgrFactory {
    public:
        HK_DECLARE_CLASS_ALLOCATOR(Factory);
        Factory(hkpWorld *);
        virtual hkpContactMgr *createContactMgr(const hkpCollidable &, const hkpCollidable &, const hkpCollisionInput &);
    protected:
        hkpWorld *m_world;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpReportContactMgr);
    hkpReportContactMgr(hkpWorld *, hkpRigidBody *, hkpRigidBody *);
    virtual ~hkpReportContactMgr();
    virtual unsigned short addContactPointImpl(const hkpCdBody &, const hkpCdBody &, const hkpProcessCollisionInput &, hkpProcessCollisionOutput &, const hkpGskCache *, hkContactPoint &);
    virtual hkResult reserveContactPointsImpl(int) { return hkResult(HK_SUCCESS); }
    virtual void removeContactPointImpl(unsigned short, hkpConstraintOwner &);
    virtual void processContactImpl(const hkpCollidable &, const hkpCollidable &, const hkpProcessCollisionInput &, hkpProcessCollisionData &);
    virtual hkpContactMgr::ToiAccept addToiImpl(const hkpCdBody &, const hkpCdBody &, const hkpProcessCollisionInput &, hkpProcessCollisionOutput &, float, hkContactPoint &, const hkpGskCache *, float &, hkpContactPointProperties &);
    virtual void removeToiImpl(hkpConstraintOwner &, hkpContactPointProperties &);
    virtual void confirmToi(hkpToiEvent &, float, hkArray<hkpEntity *, hkContainerHeapAllocator> &);
    virtual void cleanup() { delete this; }
    virtual hkpContactMgr::Type getType() const { return hkpContactMgr::TYPE_REPORT_CONTACT_MGR; }
protected:
    hkpRigidBody *m_bodyA;
    hkpRigidBody *m_bodyB;
    short m_skipNextNprocessCallbacks;
};
