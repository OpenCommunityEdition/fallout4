#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/collide/query/collector/hknpallhitscollector.h"

class hknpBSWorld;
class hknpWorld;
struct hknpBodyId;
struct hknpCollisionResult;

class hknpUniqueBodyIdHitCollector : public hknpAllHitsCollector {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpUniqueBodyIdHitCollector);
    virtual ~hknpUniqueBodyIdHitCollector();
    virtual void addHit(const hknpCollisionResult &arHit);
    void registerAsLatentCollector(hknpBSWorld &arWorld);
private:
    void onBodyDestroyedSignal(hknpWorld *apWorld, hknpBodyId aBodyID);
    hkRefPtr<hknpBSWorld> spLatentWorld;
};

class hknpClosestUniqueBodyIdHitCollector : public hknpUniqueBodyIdHitCollector {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpClosestUniqueBodyIdHitCollector);
    hknpClosestUniqueBodyIdHitCollector(const hkVector4f &arCenter);
    hknpClosestUniqueBodyIdHitCollector();
    virtual void addHit(const hknpCollisionResult &arHit);
    void SetCenter(const hkVector4f &arCenter);
private:
    hkVector4f Center;
};
