#pragma once
#include "havok/source/physics/physics/collide/query/collector/hknpclosesthitcollector.h"

struct hknpCollisionResult;

class hknpAnyHitCollector : public hknpClosestHitCollector {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpAnyHitCollector();
    virtual void addHit(const hknpCollisionResult &);
};
