#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/agent/query/hkpcdpointcollector.h"
#include "havok/physics2012/collide/query/collector/pointcollector/hkprootcdpoint.h"

class hkBool;
struct hkpCdPoint;
template <class T, class U> class hkArray;

class hkpAllCdPointCollector : public hkpCdPointCollector {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAllCdPointCollector);
    hkpAllCdPointCollector();
    virtual void reset();
    virtual ~hkpAllCdPointCollector();
    hkArray<hkpRootCdPoint, hkContainerHeapAllocator> &getHits();
    const hkArray<hkpRootCdPoint, hkContainerHeapAllocator> &getHits() const;
    int getNumHits() const;
    hkBool hasHit() const;
    void sortHits();
    virtual void addCdPoint(const hkpCdPoint &);
protected:
    hkInplaceArray<hkpRootCdPoint, 8, hkContainerHeapAllocator> m_hits;
};
