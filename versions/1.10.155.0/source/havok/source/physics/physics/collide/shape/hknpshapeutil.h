#pragma once
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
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
    static void calcScalingParameters(const hknpConvexShape & convexShape, hknpShape::ScaleMode mode, hkVector4f * scaleInOut, float * radiusInOut, hkVector4f * offsetOut);
    static int getSignedDistanceContactsImpl(const hknpShape *, const hknpCdBody &, float, int, hkBlockStream<hknpShape::SdfContactPoint>::Writer &);
    static void queryPointUsingSphereShape(hknpCollisionQueryContext *, const hknpPointQuery &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *);
    static void flattenIntoConvexShapes(const hknpShape *, const hkTransformf &, hkArray<const hknpConvexShape *, hkContainerHeapAllocator> &, hkArray<hkTransformf, hkContainerHeapAllocator> &);
protected:
    static int _getSignedDistanceContactsImpl(const hknpShape *, const hknpCdBody &, float, int, hkBlockStream<hknpShape::SdfContactPoint>::Writer &);
};
