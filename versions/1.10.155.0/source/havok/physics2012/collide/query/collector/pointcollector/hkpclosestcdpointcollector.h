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
    virtual ~hkpClosestCdPointCollector();
    hkBool hasHit() const;
    const hkpRootCdPoint &getHit() const;
    const hkContactPoint &getHitContact() const;
    const hkVector4f &getUnweldedNormal() const;
protected:
    virtual void addCdPoint(const hkpCdPoint &);
    hkpRootCdPoint m_hitPoint;
    hkVector4f m_unweldedNormal;
};
