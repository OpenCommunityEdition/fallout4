#pragma once
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"

struct hkContainerHeapAllocator;
struct hknpCollisionResult;

class hknpFixedClosestHitCollector : public hknpCollisionQueryCollector {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpFixedClosestHitCollector(hknpCollisionResult * apResultBuffer, int aiBufferSize);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult * getHits() const;
    virtual void reset();
    virtual void addHit(const hknpCollisionResult & hit);
    hkArray<hknpCollisionResult, hkContainerHeapAllocator> Results;  // 0x20
    int iLargestFractionIdx;  // 0x30
};
