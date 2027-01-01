#pragma once
#include "havok/source/physics/physics/collide/query/collector/hknpclosesthitcollector.h"

class hknpBSWorld;
struct hknpCollisionResult;

namespace `anonymous-namespace' {

class hknpRagdollPenetrationHitCollector : public hknpClosestHitCollector {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
private:
    hknpRagdollPenetrationHitCollector(const `anonymous-namespace'::hknpRagdollPenetrationHitCollector &);
public:
    hknpRagdollPenetrationHitCollector(const hknpBSWorld &);
    virtual ~hknpRagdollPenetrationHitCollector();
    virtual void addHit(const hknpCollisionResult &);
private:
    `anonymous-namespace'::hknpRagdollPenetrationHitCollector & operator=(const `anonymous-namespace'::hknpRagdollPenetrationHitCollector &);
public:
    const hknpBSWorld & rWorld;  // 0x90
};

}  // namespace `anonymous-namespace'
