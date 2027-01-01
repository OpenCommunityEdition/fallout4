#pragma once
// Included by the .cpp files that make a dispatcher, which pass the shapes they need: the functions of the others are not linked in.
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/physics/physics/collide/filter/hknpcollisionfilter.h"
#include "havok/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/physics/physics/collide/query/collector/hknpflippedgetclosestpointsquerycollector.h"
#include "havok/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h"
#include "havok/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/physics/physics/collide/shape/composite/compound/dynamic/hknpdynamiccompoundshape.h"
#include "havok/physics/physics/collide/shape/composite/compound/static/hknpstaticcompoundshape.h"
#include "havok/physics/physics/collide/shape/composite/heightfield/hknpheightfieldshape.h"
#include "havok/physics/physics/collide/shape/composite/lod/hknplodshape.h"
#include "havok/physics/physics/collide/shape/composite/mesh/compressed/hknpcompressedmeshshape.h"
#include "havok/physics/physics/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeutil.h"
#include "havok/physics/physics/collide/shape/composite/mesh/extern/hknpexternmeshshape.h"
#include "havok/physics/physics/collide/shape/composite/mesh/extern/hknpexternmeshshapeutil.h"
#include "havok/physics/physics/collide/shape/decorator/masked/hknpmaskedshape.h"
#include "havok/physics/physics/collide/shape/decorator/scaled/hknpscaledconvexshape.h"

namespace {

enum UnwrapMode {
    UNWRAP_QUERY,
    UNWRAP_TARGET,
    UNWRAP_BOTH,
};

hknpCollisionQueryDispatcherBase::BaseType _getDefaultBaseType(hknpShapeType::Enum shapeType) {
    switch (shapeType) {
    case hknpShapeType::DUMMY:
        return hknpCollisionQueryDispatcherBase::NONE;
    case hknpShapeType::CONVEX:
    case hknpShapeType::CONVEX_POLYTOPE:
    case hknpShapeType::SPHERE:
    case hknpShapeType::CAPSULE:
    case hknpShapeType::TRIANGLE:
        return hknpCollisionQueryDispatcherBase::CONVEX;
    case hknpShapeType::COMPRESSED_MESH:
        return hknpCollisionQueryDispatcherBase::COMPRESSED_MESH;
    case hknpShapeType::EXTERN_MESH:
        return hknpCollisionQueryDispatcherBase::EXTERN_MESH;
    case hknpShapeType::STATIC_COMPOUND:
        return hknpCollisionQueryDispatcherBase::STATIC_COMPOUND;
    case hknpShapeType::DYNAMIC_COMPOUND:
        return hknpCollisionQueryDispatcherBase::DYNAMIC_COMPOUND;
    case hknpShapeType::HEIGHT_FIELD:
    case hknpShapeType::COMPRESSED_HEIGHT_FIELD:
        return hknpCollisionQueryDispatcherBase::HEIGHT_FIELD;
    case hknpShapeType::USER_0:
    case hknpShapeType::USER_1:
    case hknpShapeType::USER_2:
    case hknpShapeType::USER_3:
        return hknpCollisionQueryDispatcherBase::USER;
    case hknpShapeType::LOD:
        return hknpCollisionQueryDispatcherBase::LOD;
    case hknpShapeType::MASKED:
    case hknpShapeType::MASKED_COMPOUND:
        return hknpCollisionQueryDispatcherBase::MASKED;
    case hknpShapeType::SCALED_CONVEX:
        return hknpCollisionQueryDispatcherBase::SCALED_CONVEX;
    default:
        return hknpCollisionQueryDispatcherBase::NUM_BASE_TYPES;
    }
}

template <hknpCollisionQueryType::Enum QUERY_TYPE, class QUERY>
bool _isCollisionEnabled(const QUERY &query, const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                         const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                         bool queryAndTargetSwapped) {
    if (query.m_filter) {
        hknpCollisionFilter::FilterInput queryInput;
        queryInput.m_filterData = query.m_filterData;
        queryInput.m_body = queryShapeInfo.m_body;
        queryInput.m_rootShape = queryShapeInfo.m_rootShape;
        queryInput.m_parentShape = queryShapeInfo.m_parentShape;
        queryInput.m_shapeKey = queryShapeInfo.m_shapeKeyPath.getKey();
        queryInput.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput targetInput;
        targetInput.m_filterData = targetShapeFilterData;
        targetInput.m_body = targetShapeInfo.m_body;
        targetInput.m_rootShape = targetShapeInfo.m_rootShape;
        targetInput.m_parentShape = targetShapeInfo.m_parentShape;
        targetInput.m_shapeKey = targetShapeInfo.m_shapeKeyPath.getKey();
        targetInput.m_shape = targetShape;
        return query.m_filter->isCollisionEnabled(QUERY_TYPE, !queryAndTargetSwapped, queryInput, targetInput);
    }
    return true;
}

void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<hknpCollisionQueryDispatcherBase::ClosestPointsFunc> &dispatchTable, hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector) {
    if (_isCollisionEnabled<hknpCollisionQueryType::GET_CLOSEST_POINTS>(query, queryShapeInfo, targetShape, targetShapeFilterData,
        targetShapeInfo,
                                                                     queryAndTargetSwapped)) {
        const hknpCollisionQueryDispatcherBase *dispatcher = queryContext->m_dispatcher;
        const hknpCollisionQueryDispatcherBase::BaseType queryType = dispatcher->getBaseShapeType(query.m_shape->getType());
        const hknpCollisionQueryDispatcherBase::BaseType targetType = dispatcher->getBaseShapeType(targetShape->getType());
        const hknpCollisionQueryDispatcherBase::ClosestPointsFunc func = dispatchTable.getFunction(queryType, targetType);
        func(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget,
             queryAndTargetSwapped, collector);
    }
}

void _dispatchShapeCastQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<hknpCollisionQueryDispatcherBase::ShapeCastFunc> &dispatchTable, hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector, hknpCollisionQueryCollector *startPointCollector) {
    if (_isCollisionEnabled<hknpCollisionQueryType::SHAPE_CAST>(query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
                                                                     queryAndTargetSwapped)) {
        const hknpCollisionQueryDispatcherBase *dispatcher = queryContext->m_dispatcher;
        const hknpCollisionQueryDispatcherBase::BaseType queryType = dispatcher->getBaseShapeType(query.m_shape->getType());
        const hknpCollisionQueryDispatcherBase::BaseType targetType = dispatcher->getBaseShapeType(targetShape->getType());
        const hknpCollisionQueryDispatcherBase::ShapeCastFunc func = dispatchTable.getFunction(queryType, targetType);
        func(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget,
             queryAndTargetSwapped, collector, startPointCollector);
    }
}

void notImplementedClosestPoints(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &,
                                 const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool,
                                 hknpCollisionQueryCollector *) {}

void nopClosestPoints(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *,
                      const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *) {}

void notImplementedShapeCast(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *,
                             const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool,
                             hknpCollisionQueryCollector *, hknpCollisionQueryCollector *) {}

void nopShapeCast(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *,
                  const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *,
                  hknpCollisionQueryCollector *) {}

// The shape in the mask takes the place of the mask.
void _unwrapMaskedShape(const hknpShape *&shape, hknpShapeQueryInfo *shapeInfo) {
    const hknpMaskedShape *maskedShape = static_cast<const hknpMaskedShape *>(shape);
    shapeInfo->m_shapeKeyMask = maskedShape->getMask();
    shape = maskedShape->getCoreShape();
}

template <UnwrapMode MODE>
void unwrapMaskedShapeClosestPointsFunc(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                                        const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                        const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                        const hkTransformf &queryToTarget, bool queryAndTargetSwapped,
                                        hknpCollisionQueryCollector *collector) {
    hknpClosestPointsQuery unwrappedQuery = query;
    hknpShapeQueryInfo unwrappedQueryInfo(&queryShapeInfo);
    hknpShapeQueryInfo unwrappedTargetInfo(&targetShapeInfo);
    if (MODE == UNWRAP_QUERY || MODE == UNWRAP_BOTH) {
        const hknpShape *shape = query.m_shape;
        _unwrapMaskedShape(shape, &unwrappedQueryInfo);
        unwrappedQuery.m_shape = shape;
    }
    if (MODE == UNWRAP_TARGET || MODE == UNWRAP_BOTH) {
        const hknpShape *shape = targetShape;
        _unwrapMaskedShape(shape, &unwrappedTargetInfo);
        targetShape = shape;
    }
    _dispatchClosestPointsQuery(queryContext->m_dispatcher->m_closestPointsDispatchTable, queryContext, unwrappedQuery,
                                unwrappedQueryInfo, targetShape, targetShapeFilterData, unwrappedTargetInfo, queryToTarget,
                                queryAndTargetSwapped, collector);
}

template <UnwrapMode MODE>
void unwrapMaskedShapeShapeCastFunc(hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &query,
                                    const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                    const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                    const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector,
                                    hknpCollisionQueryCollector *startPointCollector) {
    hknpShapeCastQuery unwrappedQuery = query;
    hknpShapeQueryInfo unwrappedQueryInfo(&queryShapeInfo);
    hknpShapeQueryInfo unwrappedTargetInfo(&targetShapeInfo);
    if (MODE == UNWRAP_QUERY || MODE == UNWRAP_BOTH) {
        const hknpShape *shape = query.m_shape;
        _unwrapMaskedShape(shape, &unwrappedQueryInfo);
        unwrappedQuery.m_shape = shape;
    }
    if (MODE == UNWRAP_TARGET || MODE == UNWRAP_BOTH) {
        const hknpShape *shape = targetShape;
        _unwrapMaskedShape(shape, &unwrappedTargetInfo);
        targetShape = shape;
    }
    _dispatchShapeCastQuery(queryContext->m_dispatcher->m_shapeCastDispatchTable, queryContext, unwrappedQuery,
                            unwrappedQueryInfo, targetShape, targetShapeFilterData, unwrappedTargetInfo, queryToTarget,
                            queryAndTargetSwapped, collector, startPointCollector);
}

void _unwrapLodShape(const hknpShape *&shape, int levelOfDetail, hknpShapeQueryInfo *shapeInfo) {
    const hknpLodShape *lodShape = static_cast<const hknpLodShape *>(shape);
    shape = lodShape->resolveLod(levelOfDetail, shapeInfo);
}

template <UnwrapMode MODE>
void unwrapLodShapeClosestPointsFunc(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                                     const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                     const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                     const hkTransformf &queryToTarget, bool queryAndTargetSwapped,
                                     hknpCollisionQueryCollector *collector) {
    hknpClosestPointsQuery unwrappedQuery = query;
    hknpShapeQueryInfo unwrappedQueryInfo(&queryShapeInfo);
    hknpShapeQueryInfo unwrappedTargetInfo(&targetShapeInfo);
    if (MODE == UNWRAP_QUERY || MODE == UNWRAP_BOTH) {
        const hknpShape *shape = query.m_shape;
        _unwrapLodShape(shape, query.m_levelOfDetail, &unwrappedQueryInfo);
        unwrappedQuery.m_shape = shape;
    }
    if (MODE == UNWRAP_TARGET || MODE == UNWRAP_BOTH) {
        const hknpShape *shape = targetShape;
        _unwrapLodShape(shape, query.m_levelOfDetail, &unwrappedTargetInfo);
        targetShape = shape;
    }
    _dispatchClosestPointsQuery(queryContext->m_dispatcher->m_closestPointsDispatchTable, queryContext, unwrappedQuery,
                                unwrappedQueryInfo, targetShape, targetShapeFilterData, unwrappedTargetInfo, queryToTarget,
                                queryAndTargetSwapped, collector);
}

template <UnwrapMode MODE>
void unwrapLodShapeShapeCastFunc(hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &query,
                                 const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                 const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                 const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector,
                                 hknpCollisionQueryCollector *startPointCollector) {
    hknpShapeCastQuery unwrappedQuery = query;
    hknpShapeQueryInfo unwrappedQueryInfo(&queryShapeInfo);
    hknpShapeQueryInfo unwrappedTargetInfo(&targetShapeInfo);
    if (MODE == UNWRAP_QUERY || MODE == UNWRAP_BOTH) {
        const hknpShape *shape = query.m_shape;
        _unwrapLodShape(shape, query.m_levelOfDetail, &unwrappedQueryInfo);
        unwrappedQuery.m_shape = shape;
    }
    if (MODE == UNWRAP_TARGET || MODE == UNWRAP_BOTH) {
        const hknpShape *shape = targetShape;
        _unwrapLodShape(shape, query.m_levelOfDetail, &unwrappedTargetInfo);
        targetShape = shape;
    }
    _dispatchShapeCastQuery(queryContext->m_dispatcher->m_shapeCastDispatchTable, queryContext, unwrappedQuery,
                            unwrappedQueryInfo, targetShape, targetShapeFilterData, unwrappedTargetInfo, queryToTarget,
                            queryAndTargetSwapped, collector, startPointCollector);
}

const hknpShape *unwrapScaledConvexShape(const hknpScaledConvexShape *scaledShape, hknpShapeQueryInfo &shapeInfo) {
    shapeInfo.m_shapeConvexRadius = scaledShape->m_convexRadius;
    if (!scaledShape->getScale().allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
        shapeInfo.m_shapeIsScaled = true;
        shapeInfo.m_shapeScale = scaledShape->getScale();
        shapeInfo.m_shapeScaleOffset = scaledShape->getTranslation();
    }
    return scaledShape->getCoreShape();
}

template <UnwrapMode MODE>
void unwrapScaledConvexShapeClosestPointsFunc(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                                              const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                              const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                              const hkTransformf &queryToTarget, bool queryAndTargetSwapped,
                                              hknpCollisionQueryCollector *collector) {
    hknpClosestPointsQuery unwrappedQuery = query;
    hknpShapeQueryInfo unwrappedQueryInfo(&queryShapeInfo);
    hknpShapeQueryInfo unwrappedTargetInfo(&targetShapeInfo);
    if (MODE == UNWRAP_QUERY || MODE == UNWRAP_BOTH) {
        unwrappedQuery.m_shape = unwrapScaledConvexShape(static_cast<const hknpScaledConvexShape *>(query.m_shape.val()),
                                                         unwrappedQueryInfo);
    }
    if (MODE == UNWRAP_TARGET || MODE == UNWRAP_BOTH) {
        targetShape = unwrapScaledConvexShape(static_cast<const hknpScaledConvexShape *>(targetShape), unwrappedTargetInfo);
    }
    _dispatchClosestPointsQuery(queryContext->m_dispatcher->m_closestPointsDispatchTable, queryContext, unwrappedQuery,
                                unwrappedQueryInfo, targetShape, targetShapeFilterData, unwrappedTargetInfo, queryToTarget,
                                queryAndTargetSwapped, collector);
}

template <UnwrapMode MODE>
void unwrapScaledConvexShapeShapeCastFunc(hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &query,
                                          const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                          const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                          const hkTransformf &queryToTarget, bool queryAndTargetSwapped,
                                          hknpCollisionQueryCollector *collector, hknpCollisionQueryCollector *startPointCollector) {
    hknpShapeCastQuery unwrappedQuery = query;
    hknpShapeQueryInfo unwrappedQueryInfo(&queryShapeInfo);
    hknpShapeQueryInfo unwrappedTargetInfo(&targetShapeInfo);
    if (MODE == UNWRAP_QUERY || MODE == UNWRAP_BOTH) {
        unwrappedQuery.m_shape = unwrapScaledConvexShape(static_cast<const hknpScaledConvexShape *>(query.m_shape.val()),
                                                         unwrappedQueryInfo);
    }
    if (MODE == UNWRAP_TARGET || MODE == UNWRAP_BOTH) {
        targetShape = unwrapScaledConvexShape(static_cast<const hknpScaledConvexShape *>(targetShape), unwrappedTargetInfo);
    }
    _dispatchShapeCastQuery(queryContext->m_dispatcher->m_shapeCastDispatchTable, queryContext, unwrappedQuery,
                            unwrappedQueryInfo, targetShape, targetShapeFilterData, unwrappedTargetInfo, queryToTarget,
                            queryAndTargetSwapped, collector, startPointCollector);
}

struct hknpClosestPointFuncs {
    template <hknpCollisionQueryDispatcherBase::ClosestPointsFunc FUNC>
    static void getClosestPointsFlipped(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                  const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                  const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector) {
        hkTransformf targetToQuery;
        targetToQuery.setInverse(queryToTarget);

        hknpClosestPointsQuery flippedQuery;
        flippedQuery.m_filter = query.m_filter;
        flippedQuery.m_filterData = targetShapeFilterData;
        flippedQuery.m_shape = targetShape;
        flippedQuery.m_maxDistance = query.m_maxDistance;
        flippedQuery.m_body = targetShapeInfo.m_body;

        hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);
        hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
        FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, query.m_filterData, queryShapeInfo, targetToQuery,
             !queryAndTargetSwapped, &flippedCollector);
        hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
    }

    static void convexVsConvex(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                         const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                         const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                         const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector);

    static void convexVsCompressedMesh(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                                 const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                 const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                 const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector) {
        hknpCompressedMeshShapeUtil::getClosestPointsToConvex(queryContext, query, queryShapeInfo,
                                                              static_cast<const hknpCompressedMeshShape *>(targetShape),
                                                              targetShapeFilterData, targetShapeInfo, queryToTarget,
                                                              queryAndTargetSwapped, collector);
    }

    static void convexVsExternMesh(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                             const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                             const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                             const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector) {
        hknpExternMeshShapeUtil::getClosestPointsToConvex(queryContext, query, queryShapeInfo,
                                                          static_cast<const hknpExternMeshShape *>(targetShape),
                                                          targetShapeFilterData, targetShapeInfo, queryToTarget,
                                                          queryAndTargetSwapped, collector);
    }

    static void convexVsHeightField(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                              const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                              const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                              const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector) {
        hknpHeightFieldShape::getClosestPointsImpl(queryContext, query, queryShapeInfo,
                                                   static_cast<const hknpHeightFieldShape *>(targetShape),
                                                   targetShapeFilterData, targetShapeInfo, queryToTarget,
                                                   queryAndTargetSwapped, collector);
    }

    static void convexVsStaticCompound(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                                 const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                 const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                 const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector) {
        hknpStaticCompoundShape::getClosestPointsImpl(queryContext, query, queryShapeInfo,
                                                      static_cast<const hknpStaticCompoundShape *>(targetShape),
                                                      targetShapeFilterData, targetShapeInfo, queryToTarget,
                                                      queryAndTargetSwapped, collector);
    }

    static void convexVsDynamicCompound(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                  const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                  const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector) {
        hknpDynamicCompoundShape::getClosestPointsImpl(queryContext, query, queryShapeInfo,
                                                       static_cast<const hknpDynamicCompoundShape *>(targetShape),
                                                       targetShapeFilterData, targetShapeInfo, queryToTarget,
                                                       queryAndTargetSwapped, collector);
    }

    static void compressedMeshVsCompressedMesh(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                                         const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                         const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                         const hkTransformf &queryToTarget, bool queryAndTargetSwapped,
                                         hknpCollisionQueryCollector *collector) {
        hknpCompressedMeshShapeUtil::getClosestPointsToCompressedMesh(queryContext, query, queryShapeInfo,
                                                                      static_cast<const hknpCompressedMeshShape *>(targetShape),
                                                                          targetShapeFilterData, targetShapeInfo, queryToTarget,
                                                                          queryAndTargetSwapped, collector);
    }

    static void heightFieldVsCompressedMesh(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                                      const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                      const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                      const hkTransformf &queryToTarget, bool queryAndTargetSwapped,
                                      hknpCollisionQueryCollector *collector) {
        hknpCompressedMeshShapeUtil::getClosestPointsToHeightfield(queryContext, query, queryShapeInfo,
                                                                   static_cast<const hknpCompressedMeshShape *>(targetShape),
                                                                   targetShapeFilterData, targetShapeInfo, queryToTarget,
                                                                   queryAndTargetSwapped, collector);
    }

    static void heightFieldVsHeightfield(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                                   const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                   const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                   const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector) {
        hknpHeightFieldShape::getClosestPointsToHeightfieldImpl(queryContext, query, queryShapeInfo,
                                                                static_cast<const hknpHeightFieldShape *>(targetShape),
                                                                targetShapeFilterData, targetShapeInfo, queryToTarget,
                                                                queryAndTargetSwapped, collector);
    }

    static void externMeshVsShape(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                            const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                            const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                            const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector);

    static void compoundVsShape(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                          const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                          const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                          const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector);

    static void compoundVsCompound(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                             const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                             const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                             const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector) {
        // The one with more children is opened first.
        if (query.m_shape->getNumShapeKeyBits() > targetShape->getNumShapeKeyBits()) {
            compoundVsShape(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
                            queryToTarget, queryAndTargetSwapped, collector);
        } else {
            getClosestPointsFlipped<&compoundVsShape>(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData,
                                                      targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
        }
    }
};

struct hknpCastShapeFuncs {
    template <class SHAPE>
    static void castShapeFunc(hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &query,
                              const hknpShapeQueryInfo &queryShapeInfo,
                        const hknpShape *targetShape, const hknpQueryFilterData &targetShapeFilterData,
                        const hknpShapeQueryInfo &targetShapeInfo, const hkTransformf &queryToTarget, bool queryAndTargetSwapped,
                        hknpCollisionQueryCollector *collector, hknpCollisionQueryCollector *startPointCollector) {
        SHAPE::castShapeImpl(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
                             queryAndTargetSwapped, collector, startPointCollector);
    }

    static void castShapeConvex(hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &query,
                                const hknpShapeQueryInfo &queryShapeInfo,
                          const hknpShape *targetShape, const hknpQueryFilterData &targetShapeFilterData,
                          const hknpShapeQueryInfo &targetShapeInfo, const hkTransformf &queryToTarget, bool queryAndTargetSwapped,
                          hknpCollisionQueryCollector *collector, hknpCollisionQueryCollector *startPointCollector);
};

}  // namespace

template <class FUNC>
inline void hknpCollisionQueryDispatcherBase::DispatchTable<FUNC>::setFunction(const BaseType queryType, const BaseType targetType,
                                                                               FUNC func,
                                                                               unsigned int shapeMask) {
    const unsigned int bothTypes = (1 << queryType) | (1 << targetType);
    if ((bothTypes & shapeMask) == bothTypes) {
        m_dispatchTable[queryType][targetType] = func;
    }
}

template <class FUNC>
inline FUNC hknpCollisionQueryDispatcherBase::DispatchTable<FUNC>::getFunction(const BaseType queryType, const BaseType targetType) const {
    return m_dispatchTable[queryType][targetType];
}
