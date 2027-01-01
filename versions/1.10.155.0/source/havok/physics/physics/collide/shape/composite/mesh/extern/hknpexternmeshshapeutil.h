#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkTransformf;
class hknpCollisionQueryCollector;
class hknpExternMeshShape;
struct hknpClosestPointsQuery;
struct hknpCollisionQueryContext;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;

class hknpExternMeshShapeUtil {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpExternMeshShapeUtil);
    static void getClosestPointsToConvex(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const hknpExternMeshShape *targetShape, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector);
};
