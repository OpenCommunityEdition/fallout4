#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"

struct hknpCollisionResult;

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpFlippedShapeCastQueryCollector(const hkVector4f & castDirectionWS, hknpCollisionQueryCollector * childCollector);
    virtual void reset();
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult * getHits() const;
    virtual void addHit(const hknpCollisionResult & flippedHit);
protected:
    hkVector4f m_castDirectionWS;  // 0x20
    hknpCollisionQueryCollector * m_childCollector;  // 0x30
};
