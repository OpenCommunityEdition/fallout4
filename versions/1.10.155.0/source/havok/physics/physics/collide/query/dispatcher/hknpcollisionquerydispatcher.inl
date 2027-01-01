#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/matrix/hktransformutil.h"
#include "havok/physics/physics/collide/filter/hknpcollisionfilter.h"
#include "havok/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/physics/physics/collide/query/collector/hknpflippedgetclosestpointsquerycollector.h"
#include "havok/physics/physics/collide/query/collector/hknpflippedshapecastquerycollector.h"
#include "havok/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h"
#include "havok/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/physics/physics/collide/shape/composite/compound/dynamic/hknpdynamiccompoundshape.h"
#include "havok/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h"
#include "havok/physics/physics/collide/shape/composite/compound/static/hknpstaticcompoundshape.h"
#include "havok/physics/physics/collide/shape/composite/heightfield/hknpheightfieldshape.h"
#include "havok/physics/physics/collide/shape/composite/lod/hknplodshape.h"
#include "havok/physics/physics/collide/shape/composite/mesh/compressed/hknpcompressedmeshshape.h"
#include "havok/physics/physics/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeutil.h"
#include "havok/physics/physics/collide/shape/composite/mesh/extern/hknpexternmeshshape.h"
#include "havok/physics/physics/collide/shape/composite/mesh/extern/hknpexternmeshshapeutil.h"
#include "havok/physics/physics/collide/shape/convex/hknpconvexshape.h"
#include "havok/physics/physics/collide/shape/convex/hknpconvexshapeutil.inl"
#include "havok/physics/physics/collide/shape/convex/triangle/hknptriangleshape.h"
#include "havok/physics/physics/collide/shape/decorator/masked/hknpmaskedshape.h"
#include "havok/physics/physics/collide/shape/decorator/scaled/hknpscaledconvexshape.h"
#include "havok/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"
#include "havok/physics/physics/dynamics/body/hknpbody.h"

namespace {

enum UnwrapMode {
    UNWRAP_QUERY,
    UNWRAP_TARGET,
    UNWRAP_BOTH,
};

inline hknpCollisionQueryDispatcherBase::BaseType _getDefaultBaseType(hknpShapeType::Enum shapeType) {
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

inline void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<hknpCollisionQueryDispatcherBase::ClosestPointsFunc> &dispatchTable, hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector) {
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

inline void _dispatchShapeCastQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<hknpCollisionQueryDispatcherBase::ShapeCastFunc> &dispatchTable, hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector, hknpCollisionQueryCollector *startPointCollector) {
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
inline void _unwrapMaskedShape(const hknpShape *&shape, hknpShapeQueryInfo *shapeInfo) {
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

inline void _unwrapLodShape(const hknpShape *&shape, int levelOfDetail, hknpShapeQueryInfo *shapeInfo) {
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

inline const hknpShape *unwrapScaledConvexShape(const hknpScaledConvexShape *scaledShape, hknpShapeQueryInfo &shapeInfo) {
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
                                 const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector);
    static void convexVsExternMesh(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                             const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                             const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                             const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector);
    static void convexVsHeightField(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                              const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                              const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                              const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector);
    static void convexVsStaticCompound(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                                 const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                 const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                 const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector);
    static void convexVsDynamicCompound(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                  const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                  const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector);
    static void compressedMeshVsCompressedMesh(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                                         const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                         const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                         const hkTransformf &queryToTarget, bool queryAndTargetSwapped,
                                         hknpCollisionQueryCollector *collector);
    static void heightFieldVsCompressedMesh(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                                      const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                      const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                      const hkTransformf &queryToTarget, bool queryAndTargetSwapped,
                                      hknpCollisionQueryCollector *collector);
    static void heightFieldVsHeightfield(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                                   const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                   const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                   const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector);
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
                             const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector);
};

void hknpClosestPointFuncs::convexVsConvex(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                                           const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                           const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                           const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector) {
    const hknpConvexShape *queryConvex = query.m_shape->asConvexShape();
    const hknpConvexShape *targetConvex = targetShape->asConvexShape();
    hknpConvexShapeUtil::getClosestPointsWithScale(queryConvex->getVertices().begin(), queryConvex->getVertices().getSize(),
                                                   query.m_filterData, queryShapeInfo, targetConvex->getVertices().begin(),
                                                   targetConvex->getVertices().getSize(), targetShapeFilterData, targetShapeInfo,
                                                   queryToTarget, collector);
}

void hknpClosestPointFuncs::convexVsCompressedMesh(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                                                   const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                                   const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                                   const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector) {
    hknpCompressedMeshShapeUtil::getClosestPointsToConvex(queryContext, query, queryShapeInfo,
                                                          static_cast<const hknpCompressedMeshShape *>(targetShape),
                                                          targetShapeFilterData, targetShapeInfo, queryToTarget,
                                                          queryAndTargetSwapped, collector);
}

void hknpClosestPointFuncs::convexVsExternMesh(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                                               const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                               const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                               const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector) {
    hknpExternMeshShapeUtil::getClosestPointsToConvex(queryContext, query, queryShapeInfo,
                                                      static_cast<const hknpExternMeshShape *>(targetShape),
                                                      targetShapeFilterData, targetShapeInfo, queryToTarget,
                                                      queryAndTargetSwapped, collector);
}

void hknpClosestPointFuncs::convexVsHeightField(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                                                const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                                const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                                const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector) {
    hknpHeightFieldShape::getClosestPointsImpl(queryContext, query, queryShapeInfo,
                                               static_cast<const hknpHeightFieldShape *>(targetShape),
                                               targetShapeFilterData, targetShapeInfo, queryToTarget,
                                               queryAndTargetSwapped, collector);
}

void hknpClosestPointFuncs::convexVsStaticCompound(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                                                   const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                                   const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                                   const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector) {
    hknpStaticCompoundShape::getClosestPointsImpl(queryContext, query, queryShapeInfo,
                                                  static_cast<const hknpStaticCompoundShape *>(targetShape),
                                                  targetShapeFilterData, targetShapeInfo, queryToTarget,
                                                  queryAndTargetSwapped, collector);
}

void hknpClosestPointFuncs::convexVsDynamicCompound(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                                                    const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                                    const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                                    const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector) {
    hknpDynamicCompoundShape::getClosestPointsImpl(queryContext, query, queryShapeInfo,
                                                   static_cast<const hknpDynamicCompoundShape *>(targetShape),
                                                   targetShapeFilterData, targetShapeInfo, queryToTarget,
                                                   queryAndTargetSwapped, collector);
}

void hknpClosestPointFuncs::compressedMeshVsCompressedMesh(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                                                           const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                                           const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                                           const hkTransformf &queryToTarget, bool queryAndTargetSwapped,
                                                           hknpCollisionQueryCollector *collector) {
    hknpCompressedMeshShapeUtil::getClosestPointsToCompressedMesh(queryContext, query, queryShapeInfo,
                                                                  static_cast<const hknpCompressedMeshShape *>(targetShape),
                                                                      targetShapeFilterData, targetShapeInfo, queryToTarget,
                                                                      queryAndTargetSwapped, collector);
}

void hknpClosestPointFuncs::heightFieldVsCompressedMesh(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                                                        const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                                        const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                                        const hkTransformf &queryToTarget, bool queryAndTargetSwapped,
                                                        hknpCollisionQueryCollector *collector) {
    hknpCompressedMeshShapeUtil::getClosestPointsToHeightfield(queryContext, query, queryShapeInfo,
                                                               static_cast<const hknpCompressedMeshShape *>(targetShape),
                                                               targetShapeFilterData, targetShapeInfo, queryToTarget,
                                                               queryAndTargetSwapped, collector);
}

void hknpClosestPointFuncs::heightFieldVsHeightfield(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                                                     const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                                     const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                                     const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector) {
    hknpHeightFieldShape::getClosestPointsToHeightfieldImpl(queryContext, query, queryShapeInfo,
                                                            static_cast<const hknpHeightFieldShape *>(targetShape),
                                                            targetShapeFilterData, targetShapeInfo, queryToTarget,
                                                            queryAndTargetSwapped, collector);
}

void hknpClosestPointFuncs::externMeshVsShape(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                                              const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                              const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                              const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector) {
    const hknpExternMeshShape *queryMesh = static_cast<const hknpExternMeshShape *>(query.m_shape.val());
    const hknpExternMeshShapeGeometry *geometry = queryMesh->getGeometry();
    for (int i = 0; i < geometry->getNumTriangles(); i++) {
        hkVector4f vertices[3];
        geometry->getTriangleVertices(i, vertices);
        hknpTriangleShape *triangle = queryContext->m_queryTriangle;
        triangle->setVertices(vertices[0], vertices[1], vertices[2]);
        triangle->m_convexRadius = targetShape->m_convexRadius;

        hknpShapeQueryInfo triangleInfo(&queryShapeInfo);
        triangleInfo.m_shapeKeyPath.appendSubKey(i, queryMesh->getNumShapeKeyBits());
        hknpClosestPointsQuery triangleQuery = query;
        triangleQuery.m_shape = triangle;
        if (queryContext->m_shapeTagCodec) {
            const unsigned short shapeTag = geometry->getTriangleShapeTag(i);
            queryContext->m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::GET_CLOSEST_POINTS, queryShapeInfo.m_body,
                                                  queryShapeInfo.m_rootShape, queryMesh, triangleInfo.m_shapeKeyPath.getKey(), triangle,
                                                  &triangleQuery.m_filterData);
        }

        queryContext->m_dispatcher->getClosestPoints(queryContext, triangleQuery, triangleInfo, targetShape, targetShapeFilterData,
                                                     targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    }
}

void hknpClosestPointFuncs::compoundVsShape(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                                            const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                            const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                            const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector) {
    const hknpCompoundShape *compound = static_cast<const hknpCompoundShape *>(query.m_shape.val());
    typedef hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> InstanceId;
    typedef hkFreeListArray<hknpShapeInstance, InstanceId, 8, hknpShapeInstance>::Iterator InstanceIterator;
    for (InstanceIterator it = compound->getShapeInstanceIterator(); it.isValid(); it.next()) {
        const hknpShapeInstance &instance = compound->getInstance(it.getIndex());
        hkTransformf instanceToTarget;
        instanceToTarget.setMul(queryToTarget, instance.getTransform());
        hkTransformf instanceToWorld;
        hkTransformfUtil::_mulTransformTransform(*queryShapeInfo.m_shapeToWorld, instance.getTransform(), &instanceToWorld);
        const hknpShape *instanceShape = instance.getShape();

        hknpShapeQueryInfo instanceInfo(&queryShapeInfo);
        instanceInfo.m_shapeKeyPath.appendSubKey(it.getIndex().value(), compound->getNumShapeKeyBits());
        instanceInfo.m_shapeToWorld = &instanceToWorld;
        instanceInfo.m_shapeConvexRadius = instanceShape->m_convexRadius;
        const hkVector4f scale = instance.getScale();
        if (!scale.allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
            instanceInfo.m_shapeIsScaled = true;
            instanceInfo.m_shapeScaleMode = instance.getScaleMode();
            instanceInfo.m_shapeScale = scale;
            instanceInfo.m_shapeScaleOffset.setZero();
        }

        hknpClosestPointsQuery instanceQuery = query;
        instanceQuery.m_shape = instanceShape;
        if (queryContext->m_shapeTagCodec) {
            queryContext->m_shapeTagCodec->decode(instance.getShapeTag(), hknpCollisionQueryType::GET_CLOSEST_POINTS, queryShapeInfo.m_body,
                                                  queryShapeInfo.m_rootShape, compound, instanceInfo.m_shapeKeyPath.getKey(), instanceShape,
                                                  &instanceQuery.m_filterData);
        }

        queryContext->m_dispatcher->getClosestPoints(queryContext, instanceQuery, instanceInfo, targetShape, targetShapeFilterData,
                                                     targetShapeInfo, instanceToTarget, queryAndTargetSwapped, collector);
    }
}

void hknpClosestPointFuncs::compoundVsCompound(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query,
                                               const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                               const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                               const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector) {
    // The one with more children is opened first.
    if (query.m_shape->getNumShapeKeyBits() > targetShape->getNumShapeKeyBits()) {
        getClosestPointsFlipped<&compoundVsShape>(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData,
                                                  targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    } else {
        compoundVsShape(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
                        queryToTarget, queryAndTargetSwapped, collector);
    }
}

struct hknpCastShapeFuncs {
    template <hknpCollisionQueryDispatcherBase::ShapeCastFunc FUNC>
    static void shapeCastFlipped(hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &query,
                                 const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                 const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                 const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector,
                                 hknpCollisionQueryCollector *startPointCollector) {
        // The target moves the other way.
        hkVector4f castDirection;
        castDirection._setRotatedInverseDir(queryToTarget.getRotation(), query.m_ray.m_direction);
        castDirection.setNeg<3>(castDirection);

        hknpShapeCastQuery flippedQuery = query;
        flippedQuery.m_filterData = targetShapeFilterData;
        flippedQuery.m_ray.m_direction = castDirection;
        flippedQuery.m_body = targetShapeInfo.m_body;
        flippedQuery.m_shape = targetShape;
        const hknpQueryFilterData queryFilterData = query.m_filterData;

        hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);

        hkVector4f castDirectionWS;
        castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), query.m_ray.m_direction);
        hknpFlippedShapeCastQueryCollector flippedCollector(castDirectionWS, collector);
        if (startPointCollector) {
            hknpFlippedGetClosestPointsQueryCollector flippedStartPointCollector(startPointCollector);
            FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, queryFilterData, queryShapeInfo, queryToTarget,
                 !queryAndTargetSwapped, &flippedCollector, &flippedStartPointCollector);
        } else {
            FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, queryFilterData, queryShapeInfo, queryToTarget,
                 !queryAndTargetSwapped, &flippedCollector, 0);
        }

        hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
    }

    template <class SHAPE>
    static void castShapeFunc(hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &query,
                              const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                              const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                              const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector,
                              hknpCollisionQueryCollector *startPointCollector) {
        SHAPE::castShapeImpl(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
                             queryAndTargetSwapped, collector, startPointCollector);
    }

    // Conservative advancement: the shape moves along the ray by the distance over the speed of approach, until it touches.
    static void castShapeConvex(hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &query,
                                const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector,
                                hknpCollisionQueryCollector *startPointCollector);
};

void hknpCastShapeFuncs::castShapeConvex(hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &query,
                                         const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
                                         const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
                                         const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector,
                                         hknpCollisionQueryCollector *startPointCollector) {
    const hknpConvexShape *queryConvex = static_cast<const hknpConvexShape *>(query.m_shape.val());
    const hknpConvexShape *targetConvex = static_cast<const hknpConvexShape *>(targetShape);

    hkTransformf queryToTargetAtFraction = queryToTarget;
    bool isHit = false;
    hkSimdFloat32 fraction;
    fraction.setZero();
    hkSimdFloat32 distance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    const hkSimdFloat32 accuracy = hkSimdFloat32::fromFloat(query.m_accuracy);
    const hkSimdFloat32 startTolerance = hkSimdFloat32::fromFloat(query.m_startTolerance);
    hkVector4f normal;
    normal.setZero();
    hkVector4f pointOnTarget;
    pointOnTarget.setZero();

    const int numQueryVertices = queryConvex->getVertices().getSize();
    const int numTargetVertices = targetConvex->getVertices().getSize();
    const hkcdVertex *queryVertices = queryConvex->getVertices().begin();
    const hkcdVertex *targetVertices = targetConvex->getVertices().begin();
    float queryRadius = queryConvex->m_convexRadius;
    float targetRadius = targetConvex->m_convexRadius;

    if (queryShapeInfo.m_shapeIsScaled) {
        hkcdVertex *scaledVertices = hkAllocateStack<hkcdVertex>(numQueryVertices);
        for (int i = 0; i < numQueryVertices; i++) {
            const hkcdVertex &vertex = queryVertices[i];
            hkVector4f scaled;
            scaled.setMul(vertex, queryShapeInfo.m_shapeScale);
            scaled.add(queryShapeInfo.m_shapeScaleOffset);
            scaledVertices[i].setXYZ_W(scaled, vertex);
        }
        queryVertices = scaledVertices;
        queryRadius = queryShapeInfo.m_shapeConvexRadius;
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        hkcdVertex *scaledVertices = hkAllocateStack<hkcdVertex>(numTargetVertices);
        for (int i = 0; i < numTargetVertices; i++) {
            const hkcdVertex &vertex = targetVertices[i];
            hkVector4f scaled;
            scaled.setMul(vertex, targetShapeInfo.m_shapeScale);
            scaled.add(targetShapeInfo.m_shapeScaleOffset);
            scaledVertices[i].setXYZ_W(scaled, vertex);
        }
        targetVertices = scaledVertices;
        targetRadius = targetShapeInfo.m_shapeConvexRadius;
    }

    for (int i = 0; i < 256; i++) {
        if (!hknpConvexShapeUtil::getClosestPoints(queryVertices, numQueryVertices, queryRadius, targetVertices, numTargetVertices,
                                                   targetRadius, queryToTargetAtFraction, &distance, &normal, &pointOnTarget)) {
            break;
        }

        const hkSimdFloat32 distanceToHit = distance + hkSimdFloat32::fromFloat(query.m_hitTolerance);
        if (i == 0 && startPointCollector && distance <= startTolerance) {
            hknpCollisionResult result;
            result.m_queryType = hknpCollisionQueryType::GET_CLOSEST_POINTS;
            result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld, pointOnTarget);
            result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), normal);
            result.m_fraction = distance.getReal();

            result.m_queryBodyInfo.m_bodyId = queryShapeInfo.m_body ? queryShapeInfo.m_body->m_id : hknpBodyId(hknpBodyId::INVALID);
            result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.getKey();
            result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
            result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
            result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

            result.m_hitBodyInfo.m_bodyId = targetShapeInfo.m_body ? targetShapeInfo.m_body->m_id : hknpBodyId(hknpBodyId::INVALID);
            result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.getKey();
            result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
            result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
            result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;
            startPointCollector->addHit(result);
        }

        if (distanceToHit <= accuracy) {
            isHit = true;
            break;
        }

        const hkSimdFloat32 approach = query.m_ray.m_direction.dot<3>(normal);
        if (approach.isGreaterEqualZero()) {
            break;
        }

        hkSimdFloat32 step;
        step.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(distanceToHit, approach);
        const hkSimdFloat32 newFraction = fraction - step;
        if (newFraction > collector->getEarlyOutThreshold()) {
            break;
        }
        fraction = newFraction;
        queryToTargetAtFraction.getTranslation().setAddMul(queryToTarget.getTranslation(), query.m_ray.m_direction, fraction);
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        hkDeallocateStack(const_cast<hkcdVertex *>(targetVertices), numTargetVertices);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        hkDeallocateStack(const_cast<hkcdVertex *>(queryVertices), numQueryVertices);
    }

    if (isHit) {
        hknpCollisionResult result;
        result.m_queryType = hknpCollisionQueryType::SHAPE_CAST;
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld, pointOnTarget);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), normal);
        result.m_fraction = fraction.getReal();

        result.m_queryBodyInfo.m_bodyId = queryShapeInfo.m_body ? queryShapeInfo.m_body->m_id : hknpBodyId(hknpBodyId::INVALID);
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.getKey();
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        result.m_hitBodyInfo.m_bodyId = targetShapeInfo.m_body ? targetShapeInfo.m_body->m_id : hknpBodyId(hknpBodyId::INVALID);
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.getKey();
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;
        collector->addHit(result);
    }
}

__forceinline void _initializeUnwrapClosestPointsFunctions(unsigned int shapeMask,
                                                           hknpCollisionQueryDispatcherBase::DispatchTable<hknpCollisionQueryDispatcherBase::ClosestPointsFunc> &table) {
    typedef hknpCollisionQueryDispatcherBase Base;
    for (int i = 0; i < Base::NUM_BASE_TYPES; i++) {
        const Base::BaseType type = static_cast<Base::BaseType>(i);
        table.setFunction(Base::MASKED, type, unwrapMaskedShapeClosestPointsFunc<UNWRAP_QUERY>, shapeMask);
        table.setFunction(type, Base::MASKED, unwrapMaskedShapeClosestPointsFunc<UNWRAP_TARGET>, shapeMask);
        table.setFunction(Base::LOD, type, unwrapLodShapeClosestPointsFunc<UNWRAP_QUERY>, shapeMask);
        table.setFunction(type, Base::LOD, unwrapLodShapeClosestPointsFunc<UNWRAP_TARGET>, shapeMask);
        table.setFunction(Base::SCALED_CONVEX, type, unwrapScaledConvexShapeClosestPointsFunc<UNWRAP_QUERY>, shapeMask);
        table.setFunction(type, Base::SCALED_CONVEX, unwrapScaledConvexShapeClosestPointsFunc<UNWRAP_TARGET>, shapeMask);
    }

    table.setFunction(Base::MASKED, Base::MASKED, unwrapMaskedShapeClosestPointsFunc<UNWRAP_BOTH>, shapeMask);
    table.setFunction(Base::LOD, Base::LOD, unwrapLodShapeClosestPointsFunc<UNWRAP_BOTH>, shapeMask);
    table.setFunction(Base::SCALED_CONVEX, Base::SCALED_CONVEX, unwrapScaledConvexShapeClosestPointsFunc<UNWRAP_BOTH>, shapeMask);
}

__forceinline void _initializeUnwrapShapeCastFunctions(unsigned int shapeMask,
                                                       hknpCollisionQueryDispatcherBase::DispatchTable<hknpCollisionQueryDispatcherBase::ShapeCastFunc> &table) {
    typedef hknpCollisionQueryDispatcherBase Base;
    for (int i = 0; i < Base::NUM_BASE_TYPES; i++) {
        const Base::BaseType type = static_cast<Base::BaseType>(i);
        table.setFunction(Base::MASKED, type, unwrapMaskedShapeShapeCastFunc<UNWRAP_QUERY>, shapeMask);
        table.setFunction(type, Base::MASKED, unwrapMaskedShapeShapeCastFunc<UNWRAP_TARGET>, shapeMask);
        table.setFunction(Base::LOD, type, unwrapLodShapeShapeCastFunc<UNWRAP_QUERY>, shapeMask);
        table.setFunction(type, Base::LOD, unwrapLodShapeShapeCastFunc<UNWRAP_TARGET>, shapeMask);
        table.setFunction(Base::SCALED_CONVEX, type, unwrapScaledConvexShapeShapeCastFunc<UNWRAP_QUERY>, shapeMask);
        table.setFunction(type, Base::SCALED_CONVEX, unwrapScaledConvexShapeShapeCastFunc<UNWRAP_TARGET>, shapeMask);
    }

    table.setFunction(Base::MASKED, Base::MASKED, unwrapMaskedShapeShapeCastFunc<UNWRAP_BOTH>, shapeMask);
    table.setFunction(Base::LOD, Base::LOD, unwrapLodShapeShapeCastFunc<UNWRAP_BOTH>, shapeMask);
    table.setFunction(Base::SCALED_CONVEX, Base::SCALED_CONVEX, unwrapScaledConvexShapeShapeCastFunc<UNWRAP_BOTH>, shapeMask);
}

__forceinline void _initializeGetClosestPoints(unsigned int shapeMask,
                                 hknpCollisionQueryDispatcherBase::DispatchTable<hknpCollisionQueryDispatcherBase::ClosestPointsFunc> &table) {
    typedef hknpCollisionQueryDispatcherBase Base;
    for (int i = 0; i < Base::NUM_BASE_TYPES; i++) {
        const Base::BaseType type = static_cast<Base::BaseType>(i);
        for (int j = 0; j < Base::NUM_BASE_TYPES; j++) {
            table.setFunction(type, static_cast<Base::BaseType>(j), notImplementedClosestPoints, 0xFFFFFFFF);
        }
        table.setFunction(type, Base::NONE, nopClosestPoints, 0xFFFFFFFF);
        table.setFunction(Base::NONE, type, nopClosestPoints, 0xFFFFFFFF);
    }

    typedef hknpClosestPointFuncs Funcs;
    table.setFunction(Base::CONVEX, Base::CONVEX, Funcs::convexVsConvex, shapeMask);
    table.setFunction(Base::CONVEX, Base::COMPRESSED_MESH, Funcs::convexVsCompressedMesh, shapeMask);
    table.setFunction(Base::COMPRESSED_MESH, Base::CONVEX, Funcs::getClosestPointsFlipped<&Funcs::convexVsCompressedMesh>, shapeMask);
    table.setFunction(Base::CONVEX, Base::EXTERN_MESH, Funcs::convexVsExternMesh, shapeMask);
    table.setFunction(Base::EXTERN_MESH, Base::CONVEX, Funcs::getClosestPointsFlipped<&Funcs::convexVsExternMesh>, shapeMask);
    table.setFunction(Base::CONVEX, Base::STATIC_COMPOUND, Funcs::convexVsStaticCompound, shapeMask);
    table.setFunction(Base::STATIC_COMPOUND, Base::CONVEX, Funcs::getClosestPointsFlipped<&Funcs::convexVsStaticCompound>, shapeMask);
    table.setFunction(Base::CONVEX, Base::DYNAMIC_COMPOUND, Funcs::convexVsDynamicCompound, shapeMask);
    table.setFunction(Base::DYNAMIC_COMPOUND, Base::CONVEX, Funcs::getClosestPointsFlipped<&Funcs::convexVsDynamicCompound>, shapeMask);
    table.setFunction(Base::CONVEX, Base::HEIGHT_FIELD, Funcs::convexVsHeightField, shapeMask);
    table.setFunction(Base::HEIGHT_FIELD, Base::CONVEX, Funcs::getClosestPointsFlipped<&Funcs::convexVsHeightField>, shapeMask);

    table.setFunction(Base::COMPRESSED_MESH, Base::COMPRESSED_MESH, Funcs::compressedMeshVsCompressedMesh, shapeMask);
    table.setFunction(Base::HEIGHT_FIELD, Base::COMPRESSED_MESH, Funcs::heightFieldVsCompressedMesh, shapeMask);
    table.setFunction(Base::COMPRESSED_MESH, Base::HEIGHT_FIELD, Funcs::getClosestPointsFlipped<&Funcs::heightFieldVsCompressedMesh>, shapeMask);
    table.setFunction(Base::HEIGHT_FIELD, Base::HEIGHT_FIELD, Funcs::heightFieldVsHeightfield, shapeMask);

    table.setFunction(Base::EXTERN_MESH, Base::EXTERN_MESH, Funcs::externMeshVsShape, shapeMask);
    table.setFunction(Base::EXTERN_MESH, Base::COMPRESSED_MESH, Funcs::externMeshVsShape, shapeMask);
    table.setFunction(Base::COMPRESSED_MESH, Base::EXTERN_MESH, Funcs::getClosestPointsFlipped<&Funcs::externMeshVsShape>, shapeMask);
    table.setFunction(Base::EXTERN_MESH, Base::HEIGHT_FIELD, Funcs::externMeshVsShape, shapeMask);
    table.setFunction(Base::HEIGHT_FIELD, Base::EXTERN_MESH, Funcs::getClosestPointsFlipped<&Funcs::externMeshVsShape>, shapeMask);

    table.setFunction(Base::STATIC_COMPOUND, Base::COMPRESSED_MESH, Funcs::compoundVsShape, shapeMask);
    table.setFunction(Base::COMPRESSED_MESH, Base::STATIC_COMPOUND, Funcs::getClosestPointsFlipped<&Funcs::compoundVsShape>, shapeMask);
    table.setFunction(Base::STATIC_COMPOUND, Base::EXTERN_MESH, Funcs::compoundVsShape, shapeMask);
    table.setFunction(Base::EXTERN_MESH, Base::STATIC_COMPOUND, Funcs::getClosestPointsFlipped<&Funcs::compoundVsShape>, shapeMask);
    table.setFunction(Base::STATIC_COMPOUND, Base::HEIGHT_FIELD, Funcs::compoundVsShape, shapeMask);
    table.setFunction(Base::HEIGHT_FIELD, Base::STATIC_COMPOUND, Funcs::getClosestPointsFlipped<&Funcs::compoundVsShape>, shapeMask);
    table.setFunction(Base::STATIC_COMPOUND, Base::STATIC_COMPOUND, Funcs::compoundVsCompound, shapeMask);
    table.setFunction(Base::STATIC_COMPOUND, Base::DYNAMIC_COMPOUND, Funcs::compoundVsCompound, shapeMask);

    table.setFunction(Base::DYNAMIC_COMPOUND, Base::COMPRESSED_MESH, Funcs::compoundVsShape, shapeMask);
    table.setFunction(Base::COMPRESSED_MESH, Base::DYNAMIC_COMPOUND, Funcs::getClosestPointsFlipped<&Funcs::compoundVsShape>, shapeMask);
    table.setFunction(Base::DYNAMIC_COMPOUND, Base::EXTERN_MESH, Funcs::compoundVsShape, shapeMask);
    table.setFunction(Base::EXTERN_MESH, Base::DYNAMIC_COMPOUND, Funcs::getClosestPointsFlipped<&Funcs::compoundVsShape>, shapeMask);
    table.setFunction(Base::DYNAMIC_COMPOUND, Base::STATIC_COMPOUND, Funcs::compoundVsCompound, shapeMask);
    table.setFunction(Base::DYNAMIC_COMPOUND, Base::DYNAMIC_COMPOUND, Funcs::compoundVsCompound, shapeMask);
    table.setFunction(Base::DYNAMIC_COMPOUND, Base::HEIGHT_FIELD, Funcs::compoundVsShape, shapeMask);
    table.setFunction(Base::HEIGHT_FIELD, Base::DYNAMIC_COMPOUND, Funcs::getClosestPointsFlipped<&Funcs::compoundVsShape>, shapeMask);

    _initializeUnwrapClosestPointsFunctions(shapeMask, table);
}

__forceinline void _initializeShapeCast(unsigned int shapeMask,
                          hknpCollisionQueryDispatcherBase::DispatchTable<hknpCollisionQueryDispatcherBase::ShapeCastFunc> &table) {
    typedef hknpCollisionQueryDispatcherBase Base;
    for (int i = 0; i < Base::NUM_BASE_TYPES; i++) {
        const Base::BaseType type = static_cast<Base::BaseType>(i);
        for (int j = 0; j < Base::NUM_BASE_TYPES; j++) {
            table.setFunction(type, static_cast<Base::BaseType>(j), notImplementedShapeCast, 0xFFFFFFFF);
        }
        table.setFunction(type, Base::NONE, nopShapeCast, 0xFFFFFFFF);
        table.setFunction(Base::NONE, type, nopShapeCast, 0xFFFFFFFF);
    }

    typedef hknpCastShapeFuncs Funcs;
    table.setFunction(Base::CONVEX, Base::CONVEX, Funcs::castShapeConvex, shapeMask);

    if (shapeMask & (1 << Base::HEIGHT_FIELD)) {
        for (int i = 0; i < Base::USER; i++) {
            if (i == Base::CONVEX) {
                table.setFunction(Base::HEIGHT_FIELD, Base::CONVEX, Funcs::shapeCastFlipped<&Funcs::castShapeFunc<hknpHeightFieldShape> >, shapeMask);
            }
            table.setFunction(static_cast<Base::BaseType>(i), Base::HEIGHT_FIELD, Funcs::castShapeFunc<hknpHeightFieldShape>, shapeMask);
        }
    }

    if (shapeMask & (1 << Base::COMPRESSED_MESH)) {
        for (int i = 0; i < Base::USER; i++) {
            if (i == Base::CONVEX) {
                table.setFunction(Base::COMPRESSED_MESH, Base::CONVEX, Funcs::shapeCastFlipped<&Funcs::castShapeFunc<hknpCompressedMeshShape> >, shapeMask);
            }
            table.setFunction(static_cast<Base::BaseType>(i), Base::COMPRESSED_MESH, Funcs::castShapeFunc<hknpCompressedMeshShape>, shapeMask);
        }
    }

    if (shapeMask & (1 << Base::EXTERN_MESH)) {
        for (int i = 0; i < Base::USER; i++) {
            if (i == Base::CONVEX) {
                table.setFunction(Base::EXTERN_MESH, Base::CONVEX, Funcs::shapeCastFlipped<&Funcs::castShapeFunc<hknpExternMeshShape> >, shapeMask);
            }
            table.setFunction(static_cast<Base::BaseType>(i), Base::EXTERN_MESH, Funcs::castShapeFunc<hknpExternMeshShape>, shapeMask);
        }
    }

    if (shapeMask & (1 << Base::STATIC_COMPOUND)) {
        for (int i = 0; i < Base::USER; i++) {
            if (i == Base::CONVEX) {
                table.setFunction(Base::STATIC_COMPOUND, Base::CONVEX, Funcs::shapeCastFlipped<&Funcs::castShapeFunc<hknpStaticCompoundShape> >, shapeMask);
            }
            table.setFunction(static_cast<Base::BaseType>(i), Base::STATIC_COMPOUND, Funcs::castShapeFunc<hknpStaticCompoundShape>, shapeMask);
        }
    }

    if (shapeMask & (1 << Base::DYNAMIC_COMPOUND)) {
        for (int i = 0; i < Base::USER; i++) {
            if (i == Base::CONVEX) {
                table.setFunction(Base::DYNAMIC_COMPOUND, Base::CONVEX, Funcs::shapeCastFlipped<&Funcs::castShapeFunc<hknpDynamicCompoundShape> >, shapeMask);
            }
            table.setFunction(static_cast<Base::BaseType>(i), Base::DYNAMIC_COMPOUND, Funcs::castShapeFunc<hknpDynamicCompoundShape>, shapeMask);
        }
    }

    _initializeUnwrapShapeCastFunctions(shapeMask, table);
}

}  // namespace

__forceinline hknpCollisionQueryDispatcherBase::hknpCollisionQueryDispatcherBase() {
    for (int i = 0; i < hknpShapeType::NUM_SHAPE_TYPES; i++) {
        const hknpShapeType::Enum shapeType = static_cast<hknpShapeType::Enum>(i);
        m_baseTypeMap[shapeType] = _getDefaultBaseType(shapeType);
    }
}

inline hknpCollisionQueryDispatcherBase::~hknpCollisionQueryDispatcherBase() {}

inline hknpShapeCastQueryDispatcher::hknpShapeCastQueryDispatcher(unsigned int shapeMask) {
    _initializeShapeCast(shapeMask, m_shapeCastDispatchTable);
}

inline hknpGetClosestPointsQueryDispatcher::hknpGetClosestPointsQueryDispatcher(unsigned int shapeMask) {
    _initializeGetClosestPoints(shapeMask, m_closestPointsDispatchTable);
}

inline hknpCollisionQueryDispatcher::hknpCollisionQueryDispatcher(unsigned int shapeMask) {
    _initializeGetClosestPoints(shapeMask, m_closestPointsDispatchTable);
    _initializeShapeCast(shapeMask, m_shapeCastDispatchTable);
}

inline void hknpCollisionQueryDispatcherBase::setBaseShapeType(hknpShapeType::Enum shapeType, BaseType dispatchType) {
    m_baseTypeMap[shapeType] = dispatchType;
}

inline hknpCollisionQueryDispatcherBase::BaseType hknpCollisionQueryDispatcherBase::getBaseShapeType(hknpShapeType::Enum shapeType) const {
    return m_baseTypeMap[shapeType];
}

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
