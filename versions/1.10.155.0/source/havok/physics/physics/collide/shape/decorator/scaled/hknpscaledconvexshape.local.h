#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"

class hkTransformf;
struct hknpCollisionResult;

namespace `anonymous-namespace' {

class hknpScaledConvexShapeScaleAndTransformCollector : public hknpCollisionQueryCollector {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpScaledConvexShapeScaleAndTransformCollector(const hkTransformf *, const hkVector4f &, const hkVector4f &, const hkVector4f &, hknpCollisionQueryCollector *);
    virtual void reset();
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult * getHits() const;
    virtual void addHit(const hknpCollisionResult &);
protected:
    hkVector4f m_translation;  // 0x20
    hkVector4f m_scale;  // 0x30
    hkVector4f m_invScale;  // 0x40
    const hkTransformf * m_transform;  // 0x50
    hknpCollisionQueryCollector * m_childCollector;  // 0x58
};

}  // namespace `anonymous-namespace'
