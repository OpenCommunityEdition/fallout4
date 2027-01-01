#pragma once
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"
#include "havok/physics/physics/collide/shape/hknpshapetype.h"

class hkAabb;
class hkDisplayGeometry;
class hkTransformf;
class hkVector4f;
class hkcdVertex;
class hknpCollisionQueryCollector;
class hknpConvexShape;
struct hkContainerHeapAllocator;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
struct hkResult;
struct hknpCdBody;
struct hknpCollisionQueryContext;
struct hknpPointQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
template <class T, class U> class hkArray;

class hknpShapeUtil {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpShapeUtil);
    static hkResult buildAabbMassProperties(const hknpShape::MassConfig &, const hkAabb &, hkDiagonalizedMassProperties &);
    static hkResult buildSphereMassProperties(const hknpShape::MassConfig &, const hkVector4f &, float, hkDiagonalizedMassProperties &);
    static hkResult buildCapsuleMassProperties(const hknpShape::MassConfig &, const hkVector4f &, const hkVector4f &, float, hkDiagonalizedMassProperties &);
    static hkResult buildTriangleMassProperties(const hknpShape::MassConfig &, const hkVector4f *, float, hkDiagonalizedMassProperties &);
    static hkResult buildQuadMassProperties(const hknpShape::MassConfig &, const hkVector4f *, float, hkDiagonalizedMassProperties &);
    static hkResult buildPolygonMassProperties(const hknpShape::MassConfig &, const hkVector4f *, const int, float, hkDiagonalizedMassProperties &);
    static hkResult buildHullMassProperties(const hknpShape::MassConfig &, const hkVector4f *, const int, float, hkDiagonalizedMassProperties &);
    static void buildShapeDisplayGeometries(const hknpShape *, const hkTransformf &, const hkVector4f &, hknpShape::ConvexRadiusDisplayMode, hkArray<hkDisplayGeometry *, hkContainerHeapAllocator> &);
    static hkResult createConvexHullGeometry(const hkVector4f *, int, float, hknpShape::ConvexRadiusDisplayMode, hkGeometry *, int);
    static hkResult createConvexHullGeometry(const hknpShape &, hknpShape::ConvexRadiusDisplayMode, hkGeometry *, int);
    static void calcScalingParameters(hknpShapeType::Enum, const hkcdVertex *, int, hknpShape::ScaleMode, hkVector4f *, float *, hkVector4f *);
    static void calcScalingParameters(const hknpConvexShape &convexShape, hknpShape::ScaleMode mode, hkVector4f *__restrict scaleInOut, float *__restrict radiusInOut, hkVector4f *__restrict offsetOut);
    static int getSignedDistanceContactsImpl(const hknpShape *, const hknpCdBody &, float, int, hkBlockStream<hknpShape::SdfContactPoint>::Writer &);
    static void queryPointUsingSphereShape(hknpCollisionQueryContext *, const hknpPointQuery &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *);
    static void flattenIntoConvexShapes(const hknpShape *, const hkTransformf &, hkArray<const hknpConvexShape *, hkContainerHeapAllocator> &, hkArray<hkTransformf, hkContainerHeapAllocator> &);
protected:
    static int _getSignedDistanceContactsImpl(const hknpShape *, const hknpCdBody &, float, int, hkBlockStream<hknpShape::SdfContactPoint>::Writer &);
};

#include "havok/physics/physics/collide/shape/hknpshapeutil.inl"
