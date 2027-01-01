#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/query/collector/hknpclosesthitcollector.h"

class hknpBSWorld;
struct hknpCollisionResult;

namespace {

class hknpRagdollPenetrationHitCollector : public hknpClosestHitCollector {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpRagdollPenetrationHitCollector);
private:
    hknpRagdollPenetrationHitCollector(const hknpRagdollPenetrationHitCollector &);
public:
    hknpRagdollPenetrationHitCollector(const hknpBSWorld &);
    virtual ~hknpRagdollPenetrationHitCollector();
    virtual void addHit(const hknpCollisionResult &);
private:
    hknpRagdollPenetrationHitCollector &operator=(const hknpRagdollPenetrationHitCollector &);
public:
    const hknpBSWorld &rWorld;
};

}  // namespace
