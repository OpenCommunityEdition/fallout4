#pragma once

class hkRotationf;
class hkTransformf;
class hknpCollisionQueryCollector;
class hknpShape;
struct hkContainerHeapAllocator;
struct hknpAabbQuery;
struct hknpClosestPointsQuery;
struct hknpCollisionQueryContext;
struct hknpPointQuery;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
template <class T, class U> class hkArray;

class hknpShapeQueryInterface {
public:
    static void castRay(hknpCollisionQueryContext * queryContext, const hknpRayCastQuery & query, const hknpShape & targetShape, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, hknpCollisionQueryCollector * collector);
    static void castRay(const hknpRayCastQuery & query, const hknpShape & targetShape, const hkTransformf & targetShapeTransform, hknpCollisionQueryCollector * collector);
    static void castShape(hknpCollisionQueryContext * queryContext, const hknpShapeCastQuery & query, const hknpShapeQueryInfo & queryShapeInfo, const hknpShape & targetShape, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, hknpCollisionQueryCollector * collector, hknpCollisionQueryCollector * startCollector);
    static void castShape(hknpCollisionQueryContext * queryContext, const hknpShapeCastQuery & query, const hkRotationf & queryShapeOrientationInWorld, const hknpShape & targetShape, const hkTransformf & targetShapeToWorld, hknpCollisionQueryCollector * collector, hknpCollisionQueryCollector * startCollector);
    static void queryPoint(hknpCollisionQueryContext * queryContext, const hknpPointQuery & query, const hknpShape & targetShape, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, hknpCollisionQueryCollector * collector);
    static void queryPoint(hknpCollisionQueryContext * queryContext, const hknpPointQuery & query, const hknpShape & targetShape, const hkTransformf & targetShapeTransform, hknpCollisionQueryCollector * collector);
    static void getClosestPoints(hknpCollisionQueryContext * queryContext, const hknpClosestPointsQuery & query, const hknpShapeQueryInfo & queryShapeInfo, const hknpShape & targetShape, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, hknpCollisionQueryCollector * collector);
    static void getClosestPoints(hknpCollisionQueryContext * queryContext, const hknpClosestPointsQuery & query, const hkTransformf & queryShapeToWorld, const hknpShape & targetShape, const hkTransformf & targetShapeToWorld, hknpCollisionQueryCollector * collector);
    static void queryAabb(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShape &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *);
    static void queryAabb(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShape &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hkArray<unsigned int, hkContainerHeapAllocator> *);
    static void queryAabb(const hknpAabbQuery &, const hknpShape &, hknpCollisionQueryCollector *);
};
