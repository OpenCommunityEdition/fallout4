#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/agent/contactmgr/hkpcontactmgr.h"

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

class hkpNullContactMgr : public hkpContactMgr {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpNullContactMgr);
    hkpNullContactMgr();
    virtual unsigned short addContactPointImpl(const hkpCdBody &, const hkpCdBody &, const hkpProcessCollisionInput &, hkpProcessCollisionOutput &, const hkpGskCache *, hkContactPoint &) {
        return 0;
    }
    virtual void removeContactPointImpl(unsigned short, hkpConstraintOwner &) {}
    virtual void processContactImpl(const hkpCollidable &, const hkpCollidable &, const hkpProcessCollisionInput &, hkpProcessCollisionData &) {
    }
    virtual hkpContactMgr::ToiAccept addToiImpl(const hkpCdBody &, const hkpCdBody &, const hkpProcessCollisionInput &, hkpProcessCollisionOutput &, float, hkContactPoint &, const hkpGskCache *, float &, hkpContactPointProperties &) {
        return hkpContactMgr::TOI_ACCEPT;
    }
    virtual void removeToiImpl(hkpConstraintOwner &, hkpContactPointProperties &) {}
    virtual hkResult reserveContactPointsImpl(int) { return hkResult(HK_SUCCESS); }
    virtual void cleanup() {}
};
