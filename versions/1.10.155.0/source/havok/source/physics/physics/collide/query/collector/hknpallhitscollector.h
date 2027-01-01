#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"

struct hkContainerHeapAllocator;
struct hknpCollisionResult;

class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpAllHitsCollector();
    virtual ~hknpAllHitsCollector();
    void sortHits();
    virtual void reset();
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult * getHits() const;
    virtual void addHit(const hknpCollisionResult &);
protected:
    hkInplaceArray<hknpCollisionResult, 10, hkContainerHeapAllocator> m_hits;  // 0x20
};
