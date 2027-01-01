#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/query/collector/hknpclosesthitcollector.h"

struct hknpCollisionResult;

class hknpAnyHitCollector : public hknpClosestHitCollector {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpAnyHitCollector);
    hknpAnyHitCollector();
    virtual void addHit(const hknpCollisionResult &);
};
