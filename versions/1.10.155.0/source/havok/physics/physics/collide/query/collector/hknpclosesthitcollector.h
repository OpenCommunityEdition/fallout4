#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/physics/physics/collide/query/hknpcollisionresult.h"

class hknpClosestHitCollector : public hknpCollisionQueryCollector {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpClosestHitCollector);
    hknpClosestHitCollector();
    virtual ~hknpClosestHitCollector() {}
    virtual void reset();
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult *getHits() const { return &m_hit; }
    virtual void addHit(const hknpCollisionResult &);
protected:
    hknpCollisionResult m_hit;
    hkBool m_hasHit;
};
