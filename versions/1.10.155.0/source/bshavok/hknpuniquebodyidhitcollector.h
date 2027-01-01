#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/query/collector/hknpallhitscollector.h"

class hknpBSWorld;
class hknpWorld;
struct hknpBodyId;
struct hknpCollisionResult;

class hknpUniqueBodyIdHitCollector : public hknpAllHitsCollector {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual ~hknpUniqueBodyIdHitCollector();
    virtual void addHit(const hknpCollisionResult & arHit);
    void registerAsLatentCollector(hknpBSWorld & arWorld);
private:
    void onBodyDestroyedSignal(hknpWorld * apWorld, hknpBodyId aBodyID);
    hkRefPtr<hknpBSWorld> spLatentWorld;  // 0x3f0
};

class hknpClosestUniqueBodyIdHitCollector : public hknpUniqueBodyIdHitCollector {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpClosestUniqueBodyIdHitCollector(const hkVector4f & arCenter);
    hknpClosestUniqueBodyIdHitCollector();
    virtual void addHit(const hknpCollisionResult & arHit);
    void SetCenter(const hkVector4f & arCenter);
private:
    hkVector4f Center;  // 0x400
};
