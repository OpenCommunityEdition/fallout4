#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/physics2012/collide/agent/query/hkpcdpointcollector.h"

struct hkpCdPoint;

class hkpSimpleClosestContactCollector : public hkpCdPointCollector {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSimpleClosestContactCollector);
    hkpSimpleClosestContactCollector();
    virtual void reset();
    virtual ~hkpSimpleClosestContactCollector() {}
    hkBool hasHit() const { return m_hasHit; }
    const hkContactPoint &getHitContact() const;
protected:
    virtual void addCdPoint(const hkpCdPoint &);
    hkBool m_hasHit;
    hkContactPoint m_hitPoint;
};
