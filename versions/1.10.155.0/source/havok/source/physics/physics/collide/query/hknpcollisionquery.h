#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/geometry/internal/types/hkcdray.h"
#include "havok/source/physics/physics/hknptypes.h"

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    unsigned short m_shapeTag;  // 0x0
    const hknpShape * m_parentShape;  // 0x8
    unsigned int m_shapeKey;  // 0x10
    const hknpShape * m_shape;  // 0x18
};

struct hknpCollisionQueryContext {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpCollisionQueryContext(hknpTriangleShape * queryTriangle, hknpTriangleShape * targetTriangle);
    hknpCollisionQueryContext();
    ~hknpCollisionQueryContext();
    void initializeFromWorld(hknpWorld *);
    const hknpCollisionQueryDispatcherBase * m_dispatcher;  // 0x0
    const hknpShapeTagCodec * m_shapeTagCodec;  // 0x8
    hknpTriangleShape * m_queryTriangle;  // 0x10
    hknpTriangleShape * m_targetTriangle;  // 0x18
protected:
    unsigned int m_externallyAllocatedTriangles;  // 0x20
};

struct hknpShapeQueryInfo {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
private:
    hknpShapeQueryInfo(const hknpShapeQueryInfo & source);
public:
    hknpShapeQueryInfo(const hknpShapeQueryInfo * source);
    hknpShapeQueryInfo();
    void setFromInfo(const hknpShapeQueryInfo & source);
    void setFromBody(const hknpBody &);
private:
    hknpShapeQueryInfo & operator=(const hknpShapeQueryInfo &);
public:
    hkPadSpu<const hknpBody *> m_body;  // 0x0
    hkPadSpu<const hknpShape *> m_rootShape;  // 0x8
    hkPadSpu<const hknpShape *> m_parentShape;  // 0x10
    hknpShapeKeyPath m_shapeKeyPath;  // 0x18
    hkPadSpu<const hkTransformf *> m_shapeToWorld;  // 0x20
    hkPadSpu<const hknpShapeKeyMask *> m_shapeKeyMask;  // 0x28
    hkPadSpu<float> m_shapeConvexRadius;  // 0x30
    hkPadSpu<unsigned int> m_shapeIsScaled;  // 0x34
    hkPadSpu<unsigned int> m_shapeScaleMode;  // 0x38
    hkVector4f m_shapeScale;  // 0x40
    hkVector4f m_shapeScaleOffset;  // 0x50
};

struct hknpCollisionQuery {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpCollisionQuery();
    hkPadSpu<hknpCollisionFilter *> m_filter;  // 0x0
    hknpQueryFilterData m_filterData;  // 0x8
    unsigned char m_levelOfDetail;  // 0x18
};

struct hknpRayCastQuery : public hknpCollisionQuery {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpRayCastQuery(const hkVector4f & start, const hkVector4f & end);
    hknpRayCastQuery();
    hkcdRay m_ray;  // 0x20
    hkFlags<hkcdRayQueryFlags::Enum, unsigned int> m_flags;  // 0x50
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpShapeCastQuery(const hknpBody & body, const hkVector4f & end);
    hknpShapeCastQuery(const hknpShape & shape, const hkVector4f & start, const hkVector4f & end);
    hknpShapeCastQuery();
    hkPadSpu<const hknpShape *> m_shape;  // 0x20
    hkcdRay m_ray;  // 0x30
    hkPadSpu<float> m_accuracy;  // 0x60
    hkPadSpu<float> m_startTolerance;  // 0x64
    hkPadSpu<const hknpBody *> m_body;  // 0x68
};

struct hknpPointQuery : public hknpCollisionQuery {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpPointQuery();
    hkVector4f m_point;  // 0x20
    hkPadSpu<float> m_maxDistance;  // 0x30
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpClosestPointsQuery(const hknpBody & body, float maxDistance);
    hknpClosestPointsQuery(const hknpShape & body, float maxDistance);
    hknpClosestPointsQuery();
    hkPadSpu<const hknpShape *> m_shape;  // 0x20
    hkPadSpu<float> m_maxDistance;  // 0x28
    hkPadSpu<const hknpBody *> m_body;  // 0x30
};

struct hknpAabbQuery : public hknpCollisionQuery {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpAabbQuery(const hkAabb & aabb);
    hknpAabbQuery();
    hkAabb m_aabb;  // 0x20
};
