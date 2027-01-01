#include "bshavok/hknpfixedclosesthitcollector.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"

bool hknpFixedClosestHitCollector::hasHit() const {
    return Results.getSize() != 0;
}

int hknpFixedClosestHitCollector::getNumHits() const {
    return Results.getSize();
}

const hknpCollisionResult *hknpFixedClosestHitCollector::getHits() const {
    return &Results[0];
}
