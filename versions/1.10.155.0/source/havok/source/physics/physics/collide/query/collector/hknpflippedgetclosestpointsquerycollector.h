#pragma once
#include "havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"

struct hknpCollisionResult;

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector * childCollector);
    virtual void reset();
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult * getHits() const;
    virtual void addHit(const hknpCollisionResult & flippedHit);
protected:
    hknpCollisionQueryCollector * m_childCollector;  // 0x20
};
