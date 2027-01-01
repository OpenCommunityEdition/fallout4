#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

struct hkpCdPoint;

class hkpCdPointCollector {
public:
    virtual ~hkpCdPointCollector();
    virtual void addCdPoint(const hkpCdPoint &) = 0;
    virtual void reset();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCdPointCollector);
    hkpCdPointCollector();
    float getEarlyOutDistance() const;
protected:
    float m_earlyOutDistance;
};
