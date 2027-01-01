#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

struct hkpCdPoint;

class hkpCdPointCollector {
public:
    virtual ~hkpCdPointCollector() {}
    virtual void addCdPoint(const hkpCdPoint &) = 0;
    virtual void reset() { m_earlyOutDistance = 3.40282e38f; }
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCdPointCollector);
    hkpCdPointCollector() : m_earlyOutDistance(3.40282e38f) {}
    float getEarlyOutDistance() const { return m_earlyOutDistance; }
protected:
    float m_earlyOutDistance;
};
