#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkTransformf;
class hknpCollisionQueryCollector;
class hknpCompressedMeshShape;
struct hknpClosestPointsQuery;
struct hknpCollisionQueryContext;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;

class hknpCompressedMeshShapeUtil {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCompressedMeshShapeUtil);
    static void getClosestPointsToCompressedMesh(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const hknpCompressedMeshShape *targetShape, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector);
    static void getClosestPointsToConvex(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const hknpCompressedMeshShape *targetShape, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector);
    static void getClosestPointsToHeightfield(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const hknpCompressedMeshShape *targetShape, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector);
};
