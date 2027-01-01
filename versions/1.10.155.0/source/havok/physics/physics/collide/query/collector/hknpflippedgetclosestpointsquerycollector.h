#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"

struct hknpCollisionResult;

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpFlippedGetClosestPointsQueryCollector);
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector *childCollector);
    virtual void reset();
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult *getHits() const;
    virtual void addHit(const hknpCollisionResult &flippedHit);
protected:
    hknpCollisionQueryCollector *m_childCollector;
};

#include "havok/physics/physics/collide/query/collector/hknpflippedgetclosestpointsquerycollector.inl"
