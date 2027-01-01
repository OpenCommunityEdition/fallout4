#pragma once
#include "havok/source/physics/physics/collide/query/collector/hknpclosesthitcollector.h"

class Explosion;
class ExplosionClosestHitCollector;
class TESObjectREFR;
class hknpBSWorld;
struct hknpCollisionResult;

class ExplosionClosestHitCollector : public hknpClosestHitCollector {
protected:
    ExplosionClosestHitCollector(const ExplosionClosestHitCollector &);
public:
    ExplosionClosestHitCollector(const Explosion * apExplosion, const hknpBSWorld & arWorld);
    virtual void addHit(const hknpCollisionResult & arHit);
protected:
    ExplosionClosestHitCollector & operator=(const ExplosionClosestHitCollector &);
    const Explosion * pExplosion;  // 0x90
    const TESObjectREFR * pExplosionOwner;  // 0x98
    const hknpBSWorld & rWorld;  // 0xa0
};
