#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkContactPoint;
class hkpCdBody;
class hkpCollidable;
class hkpConstraintOwner;
class hkpContactPointProperties;
class hkpGskCache;
struct hkResult;
struct hkpProcessCollisionData;
struct hkpProcessCollisionInput;
struct hkpProcessCollisionOutput;

class hkpContactMgr : public hkReferencedObject {
public:
    enum ToiAccept {
        TOI_ACCEPT,
        TOI_REJECT,
    };
    enum Type {
        TYPE_SIMPLE_CONSTRAINT_CONTACT_MGR,
        TYPE_REPORT_CONTACT_MGR,
        TYPE_CONVEX_LIST_CONTACT_MGR,
        TYPE_NULL_CONTACT_MGR,
        TYPE_USER_CONTACT_MGR,
        TYPE_MAX,
    };
    virtual unsigned short addContactPointImpl(const hkpCdBody &, const hkpCdBody &, const hkpProcessCollisionInput &, hkpProcessCollisionOutput &, const hkpGskCache *, hkContactPoint &) = 0;
    virtual hkResult reserveContactPointsImpl(int) = 0;
    virtual void removeContactPointImpl(unsigned short, hkpConstraintOwner &) = 0;
    virtual void processContactImpl(const hkpCollidable &, const hkpCollidable &, const hkpProcessCollisionInput &, hkpProcessCollisionData &) = 0;
    virtual ToiAccept addToiImpl(const hkpCdBody &, const hkpCdBody &, const hkpProcessCollisionInput &, hkpProcessCollisionOutput &, float, hkContactPoint &, const hkpGskCache *, float &, hkpContactPointProperties &) = 0;
    virtual void removeToiImpl(hkpConstraintOwner &, hkpContactPointProperties &) = 0;
    virtual void cleanup() {}
    HK_DECLARE_CLASS_ALLOCATOR(hkpContactMgr);
    hkpContactMgr(Type);
    unsigned short addContactPoint(const hkpCdBody &, const hkpCdBody &, const hkpProcessCollisionInput &, hkpProcessCollisionOutput &, const hkpGskCache *, hkContactPoint &);
    hkResult reserveContactPoints(int);
    void removeContactPoint(unsigned short, hkpConstraintOwner &);
    void processContact(const hkpCollidable &, const hkpCollidable &, const hkpProcessCollisionInput &, hkpProcessCollisionData &);
    ToiAccept addToi(const hkpCdBody &, const hkpCdBody &, const hkpProcessCollisionInput &, hkpProcessCollisionOutput &, float, hkContactPoint &, const hkpGskCache *, float &, hkpContactPointProperties &);
    void removeToi(hkpConstraintOwner &, hkpContactPointProperties &);
    Type m_type;
};
