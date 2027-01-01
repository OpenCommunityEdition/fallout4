#pragma once

class hkTransformf;
class hknpCollisionQueryCollector;
class hknpExternMeshShape;
struct hknpClosestPointsQuery;
struct hknpCollisionQueryContext;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;

class hknpExternMeshShapeUtil {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static void getClosestPointsToConvex(hknpCollisionQueryContext * queryContext, const hknpClosestPointsQuery & query, const hknpShapeQueryInfo & queryShapeInfo, const hknpExternMeshShape * targetShape, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, const hkTransformf & queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector * collector);
};
