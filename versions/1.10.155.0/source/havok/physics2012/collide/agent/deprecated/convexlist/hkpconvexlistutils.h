#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/agent/contactmgr/hkpcontactmgr.h"
#include "havok/physics2012/collide/agent/hkpprocesscollisiondata.h"
#include "havok/physics2012/collide/agent/hkpprocesscollisionoutput.h"

class hkContactPoint;
class hkpCdBody;
class hkpCollidable;
class hkpConstraintOwner;
class hkpContactMgr;
class hkpContactPointProperties;
class hkpGskCache;
struct hkResult;
struct hkpProcessCdPoint;
struct hkpProcessCollisionData;
struct hkpProcessCollisionInput;
struct hkpProcessCollisionOutput;

struct hkpProcessCollisionOutputBackup {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpProcessCollisionOutputBackup);
    hkpProcessCollisionOutputBackup(const hkpProcessCollisionOutput &);
    void rollbackOutput(const hkpCdBody &, const hkpCdBody &, hkpProcessCollisionOutput &, hkpContactMgr *);
    hkpProcessCdPoint *m_firstPoint;
    hkpProcessCollisionOutput::PotentialInfo m_weldingInformation;
    hkpProcessCollisionData::ToiInfo m_toi;
};

class hkpMapPointsToSubShapeContactMgr : public hkpContactMgr {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpMapPointsToSubShapeContactMgr);
    hkpMapPointsToSubShapeContactMgr(hkpContactMgr *);
    virtual unsigned short addContactPointImpl(const hkpCdBody &, const hkpCdBody &, const hkpProcessCollisionInput &, hkpProcessCollisionOutput &, const hkpGskCache *, hkContactPoint &);
    virtual hkResult reserveContactPointsImpl(int);
    virtual void removeContactPointImpl(unsigned short, hkpConstraintOwner &);
    virtual void processContactImpl(const hkpCollidable &, const hkpCollidable &, const hkpProcessCollisionInput &, hkpProcessCollisionData &);
    virtual void cleanup() { m_contactMgr->cleanup(); }
    virtual hkpContactMgr::ToiAccept addToiImpl(const hkpCdBody &, const hkpCdBody &, const hkpProcessCollisionInput &, hkpProcessCollisionOutput &, float, hkContactPoint &, const hkpGskCache *, float &, hkpContactPointProperties &);
    virtual void removeToiImpl(hkpConstraintOwner &, hkpContactPointProperties &);
    hkpContactMgr *m_contactMgr;
    hkBool m_invalidPointHit;
};
