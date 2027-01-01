#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/agent/query/hkpcdpointcollector.h"
#include "havok/physics2012/collide/query/collector/pointcollector/hkprootcdpoint.h"

class hkBool;
class hkContactPoint;
struct hkpCdPoint;

class hkpClosestCdPointCollector : public hkpCdPointCollector {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpClosestCdPointCollector);
    hkpClosestCdPointCollector();
    virtual void reset();
    virtual ~hkpClosestCdPointCollector() {}
    hkBool hasHit() const { return hkBool(m_hitPoint.m_rootCollidableA != 0); }
    const hkpRootCdPoint &getHit() const { return m_hitPoint; }
    const hkContactPoint &getHitContact() const { return m_hitPoint.m_contact; }
    const hkVector4f &getUnweldedNormal() const { return m_unweldedNormal; }
protected:
    virtual void addCdPoint(const hkpCdPoint &);
    hkpRootCdPoint m_hitPoint;
    hkVector4f m_unweldedNormal;
};
