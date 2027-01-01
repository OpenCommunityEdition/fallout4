#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/agent/contactmgr/hkpcontactmgr.h"
#include "havok/physics2012/collide/dispatch/contactmgr/hkpcontactmgrfactory.h"
#include "havok/physics2012/dynamics/collide/hkpdynamicscontactmgr.h"
#include "havok/physics2012/dynamics/constraint/contact/hkpsimplecontactconstraintdata.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintinstance.h"

class hkBool;
class hkClass;
class hkContactPoint;
class hkFinishLoadedObjectFlag;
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
struct hkpBodyVelocity;
struct hkpCollisionInput;
struct hkpProcessCollisionData;
struct hkpProcessCollisionInput;
struct hkpProcessCollisionOutput;
struct hkpSimpleConstraintInfoInitInput;
struct hkpSimpleContactConstraintAtom;
struct hkpToiEvent;
template <class T, class U> class hkArray;

class hkpSimpleConstraintContactMgr : public hkpDynamicsContactMgr {
public:
    class Factory : public hkpContactMgrFactory {
    public:
        HK_DECLARE_CLASS_ALLOCATOR(Factory);
        Factory(hkpWorld *);
        virtual hkpContactMgr *createContactMgr(const hkpCollidable &, const hkpCollidable &, const hkpCollisionInput &);
    protected:
        hkpWorld *m_world;
    };
    virtual const hkpConstraintInstance *getConstraintInstance() const;
    HK_DECLARE_CLASS_ALLOCATOR(hkpSimpleConstraintContactMgr);
    hkpSimpleConstraintContactMgr(hkFinishLoadedObjectFlag);
    hkpSimpleConstraintContactMgr(hkpWorld *, hkpRigidBody *, hkpRigidBody *);
    virtual ~hkpSimpleConstraintContactMgr();
    virtual hkContactPoint *getContactPoint(unsigned short);
    virtual hkpContactPointProperties *getContactPointProperties(unsigned short);
    void setRollingFrictionMultiplier(float);
    float getRollingFrictionMultiplier() const;
    virtual unsigned short addContactPointImpl(const hkpCdBody &, const hkpCdBody &, const hkpProcessCollisionInput &, hkpProcessCollisionOutput &, const hkpGskCache *, hkContactPoint &);
    virtual hkResult reserveContactPointsImpl(int);
    virtual void removeContactPointImpl(unsigned short, hkpConstraintOwner &);
    virtual void processContactImpl(const hkpCollidable &, const hkpCollidable &, const hkpProcessCollisionInput &, hkpProcessCollisionData &);
    virtual hkpContactMgr::ToiAccept addToiImpl(const hkpCdBody &, const hkpCdBody &, const hkpProcessCollisionInput &, hkpProcessCollisionOutput &, float, hkContactPoint &, const hkpGskCache *, float &, hkpContactPointProperties &);
    virtual void removeToiImpl(hkpConstraintOwner &, hkpContactPointProperties &);
    virtual hkBool fireCallbacksForEarliestToi(hkpToiEvent &, float &);
    virtual void confirmToi(hkpToiEvent &, float, hkArray<hkpEntity *, hkContainerHeapAllocator> &);
    virtual void cleanup() { delete this; }
    virtual hkpContactMgr::Type getType() const { return hkpContactMgr::TYPE_SIMPLE_CONSTRAINT_CONTACT_MGR; }
    virtual void getAllContactPointIds(hkArray<unsigned short, hkContainerHeapAllocator> &) const;
    const hkpSimpleContactConstraintAtom *getAtom() const;
    hkpSimpleContactConstraintAtom *getAtom() { return m_contactConstraintData.m_atom; }
    virtual hkpConstraintInstance *getConstraintInstance();
    virtual void toiCollisionResponseBeginCallback(const hkContactPoint &, hkpSimpleConstraintInfoInitInput &, hkpBodyVelocity &, hkpSimpleConstraintInfoInitInput &, hkpBodyVelocity &);
    virtual void toiCollisionResponseEndCallback(const hkContactPoint &, float, hkpSimpleConstraintInfoInitInput &, hkpBodyVelocity &, hkpSimpleConstraintInfoInitInput &, hkpBodyVelocity &);
    hkBool isConstraintDisabled() const;
protected:
    hkpRigidBody *setContactPointProperties(const hkpCdBody &, const hkpCdBody &, int, hkpContactPointProperties *);
    virtual const hkClass *getClassType() const;
public:
    unsigned short m_reservedContactPoints;
    unsigned short m_contactPointCallbackDelay;
    hkpSimpleContactConstraintData m_contactConstraintData;
    hkpConstraintInstance m_constraint;
    unsigned int m_pad[1];
};
