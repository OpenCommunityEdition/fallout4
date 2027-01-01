#pragma once
#include "havok/source/physics/physics/collide/query/collector/hknpclosesthitcollector.h"

class bhkWorld;
struct hknpCollisionResult;

namespace `anonymous-namespace' {

class hknpBSQuadOrientationCollector : public hknpClosestHitCollector {
    hknpBSQuadOrientationCollector(const `anonymous-namespace'::hknpBSQuadOrientationCollector &);
public:
    hknpBSQuadOrientationCollector(bhkWorld &, float);
    virtual void addHit(const hknpCollisionResult &);
private:
    `anonymous-namespace'::hknpBSQuadOrientationCollector & operator=(const `anonymous-namespace'::hknpBSQuadOrientationCollector &);
    bhkWorld & rWorld;  // 0x90
    const float MoveMassLimit;  // 0x98
};

}  // namespace `anonymous-namespace'
