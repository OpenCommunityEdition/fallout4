#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionresult.h"

class hknpClosestHitCollector : public hknpCollisionQueryCollector {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpClosestHitCollector();
    virtual ~hknpClosestHitCollector();
    virtual void reset();
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult * getHits() const;
    virtual void addHit(const hknpCollisionResult &);
protected:
    hknpCollisionResult m_hit;  // 0x20
    hkBool m_hasHit;  // 0x80
};
