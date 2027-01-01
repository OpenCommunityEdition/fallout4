#pragma once
#include "havok/physics/physics/collide/query/collector/hknpclosesthitcollector.h"

class bhkWorld;
struct hknpCollisionResult;

namespace {

class hknpBSQuadOrientationCollector : public hknpClosestHitCollector {
    hknpBSQuadOrientationCollector(const hknpBSQuadOrientationCollector &);
public:
    hknpBSQuadOrientationCollector(bhkWorld &, float);
    virtual void addHit(const hknpCollisionResult &);
private:
    hknpBSQuadOrientationCollector &operator=(const hknpBSQuadOrientationCollector &);
    bhkWorld &rWorld;
    const float MoveMassLimit;
};

}  // namespace
