#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"

struct hkContainerHeapAllocator;
struct hknpCollisionResult;

class hknpFixedClosestHitCollector : public hknpCollisionQueryCollector {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpFixedClosestHitCollector);
    hknpFixedClosestHitCollector(hknpCollisionResult *apResultBuffer, int aiBufferSize);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult *getHits() const;
    virtual void reset();
    virtual void addHit(const hknpCollisionResult &hit);
    hkArray<hknpCollisionResult, hkContainerHeapAllocator> Results;
    int iLargestFractionIdx;
};
