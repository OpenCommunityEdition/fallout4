#pragma once
#include "havok/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"

struct hkContainerHeapAllocator;
struct hknpCollisionResult;

class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpAllHitsCollector);
    hknpAllHitsCollector();
    virtual ~hknpAllHitsCollector() {}
    void sortHits();
    virtual void reset();
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult *getHits() const;
    virtual void addHit(const hknpCollisionResult &);
protected:
    hkInplaceArray<hknpCollisionResult, 10, hkContainerHeapAllocator> m_hits;
};

#include "havok/physics/physics/collide/query/collector/hknpallhitscollector.inl"
