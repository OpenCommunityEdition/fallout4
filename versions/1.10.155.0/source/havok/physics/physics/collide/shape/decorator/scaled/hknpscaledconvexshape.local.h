#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"

class hkTransformf;
struct hknpCollisionResult;

namespace {

class hknpScaledConvexShapeScaleAndTransformCollector : public hknpCollisionQueryCollector {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpScaledConvexShapeScaleAndTransformCollector);
    hknpScaledConvexShapeScaleAndTransformCollector(const hkTransformf *, const hkVector4f &, const hkVector4f &, const hkVector4f &, hknpCollisionQueryCollector *);
    virtual void reset();
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult *getHits() const;
    virtual void addHit(const hknpCollisionResult &);
protected:
    hkVector4f m_translation;
    hkVector4f m_scale;
    hkVector4f m_invScale;
    const hkTransformf *m_transform;
    hknpCollisionQueryCollector *m_childCollector;
};

}  // namespace
