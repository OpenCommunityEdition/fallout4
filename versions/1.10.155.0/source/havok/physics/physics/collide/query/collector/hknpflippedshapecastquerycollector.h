#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"

struct hknpCollisionResult;

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpFlippedShapeCastQueryCollector);
    hknpFlippedShapeCastQueryCollector(const hkVector4f &castDirectionWS, hknpCollisionQueryCollector *childCollector);
    virtual void reset();
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult *getHits() const;
    virtual void addHit(const hknpCollisionResult &flippedHit);
protected:
    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector *m_childCollector;
};

#include "havok/physics/physics/collide/query/collector/hknpflippedshapecastquerycollector.inl"
