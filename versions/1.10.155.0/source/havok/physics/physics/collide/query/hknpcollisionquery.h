#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/geometry/internal/types/hkcdray.h"
#include "havok/physics/physics/hknptypes.h"

class hkTransformf;
class hkVector4f;
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShape;
class hknpShapeTagCodec;
class hknpTriangleShape;
class hknpWorld;
struct hknpShapeKeyMask;
struct hknpShapeQueryInfo;

struct hknpCollisionQueryType {
    enum Enum {
        UNDEFINED,
        RAY_CAST,
        SHAPE_CAST,
        POINT_QUERY,
        GET_CLOSEST_POINTS,
        QUERY_AABB,
    };
};

struct hknpShapeTagPathEntry {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpShapeTagPathEntry);
    unsigned short m_shapeTag;
    const hknpShape *m_parentShape;
    unsigned int m_shapeKey;
    const hknpShape *m_shape;
};

struct hknpCollisionQueryContext {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCollisionQueryContext);
    hknpCollisionQueryContext(hknpTriangleShape *queryTriangle, hknpTriangleShape *targetTriangle);
    hknpCollisionQueryContext();
    ~hknpCollisionQueryContext() {}
    void initializeFromWorld(hknpWorld *);
    const hknpCollisionQueryDispatcherBase *m_dispatcher;
    const hknpShapeTagCodec *m_shapeTagCodec;
    hknpTriangleShape *m_queryTriangle;
    hknpTriangleShape *m_targetTriangle;
protected:
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpShapeQueryInfo {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpShapeQueryInfo);
private:
    hknpShapeQueryInfo(const hknpShapeQueryInfo &source);
public:
    hknpShapeQueryInfo(const hknpShapeQueryInfo *source) { setFromInfo(*source); }
    hknpShapeQueryInfo() {
        m_body = 0;
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeToWorld = 0;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeScale = hkVector4f::getConstant<HK_QUADREAL_1>();
        m_shapeScaleOffset.setZero();
        m_shapeConvexRadius = 0.0f;
    }
    void setFromInfo(const hknpShapeQueryInfo &source) {
        m_body = source.m_body;
        m_rootShape = source.m_rootShape;
        m_parentShape = source.m_parentShape;
        m_shapeKeyPath = source.m_shapeKeyPath;
        m_shapeToWorld = source.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = source.m_shapeIsScaled;
        m_shapeScaleMode = source.m_shapeScaleMode;
        m_shapeScale = source.m_shapeScale;
        m_shapeScaleOffset = source.m_shapeScaleOffset;
        m_shapeConvexRadius = source.m_shapeConvexRadius;
    }
    void setFromBody(const hknpBody &);
private:
    hknpShapeQueryInfo &operator=(const hknpShapeQueryInfo &);
public:
    hkPadSpu<const hknpBody *> m_body;
    hkPadSpu<const hknpShape *> m_rootShape;
    hkPadSpu<const hknpShape *> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf *> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask *> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQuery {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCollisionQuery);
    hknpCollisionQuery();
    hkPadSpu<hknpCollisionFilter *> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};

struct hknpRayCastQuery : public hknpCollisionQuery {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpRayCastQuery);
    hknpRayCastQuery(const hkVector4f &start, const hkVector4f &end);
    hknpRayCastQuery();
    hkcdRay m_ray;
    hkFlags<hkcdRayQueryFlags::Enum, unsigned int> m_flags;
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpShapeCastQuery);
    hknpShapeCastQuery(const hknpBody &body, const hkVector4f &end);
    hknpShapeCastQuery(const hknpShape &shape, const hkVector4f &start, const hkVector4f &end);
    hknpShapeCastQuery();
    hkPadSpu<const hknpShape *> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<const hknpBody *> m_body;
};

struct hknpPointQuery : public hknpCollisionQuery {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpPointQuery);
    hknpPointQuery();
    hkVector4f m_point;
    hkPadSpu<float> m_maxDistance;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpClosestPointsQuery);
    hknpClosestPointsQuery(const hknpBody &body, float maxDistance);
    hknpClosestPointsQuery(const hknpShape &body, float maxDistance);
    hknpClosestPointsQuery();
    hkPadSpu<const hknpShape *> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody *> m_body;
};

struct hknpAabbQuery : public hknpCollisionQuery {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpAabbQuery);
    hknpAabbQuery(const hkAabb &aabb);
    hknpAabbQuery();
    hkAabb m_aabb;
};
