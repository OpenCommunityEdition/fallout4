#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraintsolver/solve/hkpsolve.h"

class hkBool;
class hkContactPoint;
class hkpConstraintInstance;
class hkpContactPointProperties;
class hkpRigidBody;
class hkpSimpleConstraintContactMgr;

class hkpContactImpulseLimitBreachedListenerInfo {
public:
    struct SingleImpulseElem {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SingleImpulseElem);
        unsigned short m_type;
        unsigned short m_isContact;
        hkpConstraintInstance *m_constraintInstance;
        hkpContactPointProperties *m_properties;
        hkContactPoint *m_contactPoint;
    };
    union ListenerData {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ListenerData);
        union {
            hkpImpulseLimitBreachedElem m_solver;
            SingleImpulseElem m_single;
        };
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpContactImpulseLimitBreachedListenerInfo);
    hkpSimpleConstraintContactMgr *getContactMgr() const;
    hkpContactPointProperties *getContactPointProperties() const;
    hkContactPoint *getContactPoint() const;
    hkpRigidBody *getBodyA() const;
    hkpRigidBody *getBodyB() const;
    const hkpConstraintInstance *getConstraintInstance() const;
    void set(hkpConstraintInstance *, hkpContactPointProperties *, hkContactPoint *, bool);
    hkBool isToi() const;
    hkBool isContact() const;
protected:
    ListenerData m_data;
};

class hkpContactImpulseLimitBreachedListener {
public:
    virtual ~hkpContactImpulseLimitBreachedListener();
    virtual void contactImpulseLimitBreachedCallback(const hkpContactImpulseLimitBreachedListenerInfo *, int) = 0;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpContactImpulseLimitBreachedListener);
};
