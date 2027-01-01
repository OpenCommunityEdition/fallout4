#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4util.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/geometry/internal/algorithms/distance/hkcddistancepointtriangle.inl"
#include "havok/geometry/internal/algorithms/gsk/hkcdgsk.h"
#include "havok/geometry/internal/types/hkcdvertex.h"
#include "havok/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/physics/physics/collide/shape/convex/hknpconvexshapeutil.h"
#include "havok/physics/physics/dynamics/body/hknpbody.h"

// The vertices come in fours, the last ones repeated.
inline void hknpConvexShapeUtil::getSupportingVertices2(const hkVector4f *fvA, int numA, const hkVector4f *fvB, int numB,
                                                        const hkVector4f &directionA, const hkVector4f &directionB,
                                                        hkVector4f *bestAOut, hkVector4f *bestBOut) {
    hkMxVectorf<4> bestVerticesA;
    bestVerticesA.moveLoad(fvA);
    hkMxVectorf<4> bestVerticesB;
    bestVerticesB.moveLoad(fvB);
    hkMxSinglef<4> axisA;
    axisA.setVector(directionA);
    hkMxSinglef<4> axisB;
    axisB.setVector(directionB);
    hkMxRealf<4> bestDotsA;
    bestDotsA.setDot<3>(axisA, bestVerticesA);
    hkMxRealf<4> bestDotsB;
    bestDotsB.setDot<3>(axisB, bestVerticesB);

    numA -= 4;
    numB -= 4;
    fvA += 4;
    fvB += 4;
    for (int i = numA < numB ? numA : numB; i > 0; i -= 4) {
        hkMxVectorf<4> verticesA;
        verticesA.moveLoad(fvA);
        hkMxVectorf<4> verticesB;
        verticesB.moveLoad(fvB);
        hkMxRealf<4> dotsA;
        dotsA.setDot<3>(axisA, verticesA);
        hkMxRealf<4> dotsB;
        dotsB.setDot<3>(axisB, verticesB);

        hkMxMaskf<4> isBetterA;
        dotsA.greater(bestDotsA, isBetterA);
        hkMxMaskf<4> isBetterB;
        dotsB.greater(bestDotsB, isBetterB);
        bestDotsA.setSelect(isBetterA, dotsA, bestDotsA);
        bestVerticesA.setSelect(isBetterA, verticesA, bestVerticesA);
        bestDotsB.setSelect(isBetterB, dotsB, bestDotsB);
        bestVerticesB.setSelect(isBetterB, verticesB, bestVerticesB);

        fvA += 4;
        fvB += 4;
        numA -= 4;
        numB -= 4;
    }

    for (; numA > 0; numA -= 4) {
        hkMxVectorf<4> vertices;
        vertices.moveLoad(fvA);
        hkMxRealf<4> dots;
        dots.setDot<3>(axisA, vertices);
        hkMxMaskf<4> isBetter;
        dots.greater(bestDotsA, isBetter);
        bestDotsA.setSelect(isBetter, dots, bestDotsA);
        bestVerticesA.setSelect(isBetter, vertices, bestVerticesA);
        fvA += 4;
    }

    for (; numB > 0; numB -= 4) {
        hkMxVectorf<4> vertices;
        vertices.moveLoad(fvB);
        hkMxRealf<4> dots;
        dots.setDot<3>(axisB, vertices);
        hkMxMaskf<4> isBetter;
        dots.greater(bestDotsB, isBetter);
        bestDotsB.setSelect(isBetter, dots, bestDotsB);
        bestVerticesB.setSelect(isBetter, vertices, bestVerticesB);
        fvB += 4;
    }

    hkVector4f bestA;
    {
        const hkVector4fComparison is1Better = bestDotsA.getReal<1>().greater(bestDotsA.getReal<0>());
        const hkVector4fComparison is3Better = bestDotsA.getReal<3>().greater(bestDotsA.getReal<2>());
        hkSimdFloat32 dot01;
        dot01.setSelect(is1Better, bestDotsA.getReal<1>(), bestDotsA.getReal<0>());
        hkVector4f vertex01;
        vertex01.setSelect(is1Better, bestVerticesA.getVector<1>(), bestVerticesA.getVector<0>());
        hkSimdFloat32 dot23;
        dot23.setSelect(is3Better, bestDotsA.getReal<3>(), bestDotsA.getReal<2>());
        hkVector4f vertex23;
        vertex23.setSelect(is3Better, bestVerticesA.getVector<3>(), bestVerticesA.getVector<2>());
        bestA.setSelect(dot01.greater(dot23), vertex01, vertex23);
    }

    hkVector4f bestB;
    {
        const hkVector4fComparison is1Better = bestDotsB.getReal<1>().greater(bestDotsB.getReal<0>());
        const hkVector4fComparison is3Better = bestDotsB.getReal<3>().greater(bestDotsB.getReal<2>());
        hkSimdFloat32 dot01;
        dot01.setSelect(is1Better, bestDotsB.getReal<1>(), bestDotsB.getReal<0>());
        hkVector4f vertex01;
        vertex01.setSelect(is1Better, bestVerticesB.getVector<1>(), bestVerticesB.getVector<0>());
        hkSimdFloat32 dot23;
        dot23.setSelect(is3Better, bestDotsB.getReal<3>(), bestDotsB.getReal<2>());
        hkVector4f vertex23;
        vertex23.setSelect(is3Better, bestVerticesB.getVector<3>(), bestVerticesB.getVector<2>());
        bestB.setSelect(dot01.greater(dot23), vertex01, vertex23);
    }

    *bestAOut = bestA;
    *bestBOut = bestB;
}

// The face whose plane is the highest at the point. The last four planes are taken first, as their number need not be a multiple of 4.
inline void hknpConvexShapeUtil::getSupportingFace(const hkVector4f *__restrict planeA, int facesA, const hkVector4f &surfacePointA,
                                                   int &faceAOut) {
    const int lastFour = facesA - 4;
    hkVector4f point;
    point.setXYZ_W(surfacePointA, hkVector4f::getConstant<HK_QUADREAL_1>());

    hkVector4f bestDots;
    hkVector4fUtil::dot4_4vs4(planeA[lastFour], point, planeA[lastFour + 1], point, planeA[lastFour + 2], point, planeA[lastFour + 3],
                              point, bestDots);

    hkIntVector step;
    step.splatImmediate32<4>();
    hkIntVector indices = hkIntVector::getConstant<HK_QUADINT_0123>();
    hkIntVector bestIndices;
    bestIndices.setAll(lastFour);
    bestIndices.setAddU32(bestIndices, indices);

    for (int i = lastFour; i > 0; i -= 4) {
        hkVector4f dots;
        hkVector4fUtil::dot4_4vs4(planeA[0], point, planeA[1], point, planeA[2], point, planeA[3], point, dots);
        const hkVector4fComparison isBetter = bestDots.less(dots);
        bestDots.setSelect(isBetter, dots, bestDots);
        bestIndices.setSelect(isBetter, indices, bestIndices);
        indices.setAddU32(indices, step);
        planeA += 4;
    }
    faceAOut = bestIndices.getComponentAtVectorMax(bestDots);
}

// The distance is the limit as well. The normal points from the target to the query shape.
__forceinline bool hknpConvexShapeUtil::getClosestPoints(const hkcdVertex *queryVertices, int numQueryVertices, float queryRadius,
                                                  const hkcdVertex *targetVertices, int numTargetVertices, float targetRadius,
                                                  const hkTransformf &queryToTarget, hkSimdFloat32 *distance,
                                                  hkVector4f *__restrict normal, hkVector4f *__restrict pointOnTarget) {
    const hkSimdFloat32 radiusTarget = hkSimdFloat32::fromFloat(targetRadius);
    const hkSimdFloat32 radiusSum = hkSimdFloat32::fromFloat(queryRadius) + radiusTarget;

    if (numQueryVertices == 1 && numTargetVertices == 3) {
        hkVector4f center;
        center._setTransformedPos(queryToTarget, queryVertices[0]);
        hkVector4f projection;
        hkcdPointTriangleProject(center, targetVertices[0], targetVertices[1], targetVertices[2], &projection);
        hkVector4f direction;
        direction.setSub(center, projection);
        hkSimdFloat32 newDistance = direction.normalizeWithLength<3>();
        newDistance.sub(radiusSum);
        if (newDistance.isLess(*distance)) {
            pointOnTarget->setAddMul(projection, direction, radiusTarget);
            *normal = direction;
            *distance = newDistance;
            return true;
        }
        return false;
    }

    hkcdGsk::GetClosestPointInput input;
    input.m_aTb = queryToTarget;
    hkcdGsk::Cache cache;
    cache.init();
    hkcdGsk::GetClosestPointOutput output;
    const hkcdGsk::GetClosestPointStatus status = hkcdGsk::getClosestPoint(targetVertices, numTargetVertices, queryVertices,
                                                                           numQueryVertices, input, &cache, output);
    hkSimdFloat32 newDistance;
    newDistance.setSub(output.m_distance, radiusSum);
    if (status <= hkcdGsk::STATUS_OK_FLAG && newDistance.isLess(*distance)) {
        pointOnTarget->setSubMul(output.m_pointAinA, output.m_normalInA, radiusTarget);
        normal->setNeg<4>(output.m_normalInA);
        *distance = newDistance;
        return true;
    }
    return false;
}

__forceinline bool hknpConvexShapeUtil::getClosestPointsWithScale(const hkcdVertex *queryShapeVertices, int numQueryShapeVertices,
                                                           const hknpQueryFilterData &queryShapeFilterData,
                                                           const hknpShapeQueryInfo &queryShapeInfo,
                                                           const hkcdVertex *targetShapeVertices, int numTargetShapeVertices,
                                                           const hknpQueryFilterData &targetShapeFilterData,
                                                           const hknpShapeQueryInfo &targetShapeInfo, const hkTransformf &queryToTarget,
                                                           hknpCollisionQueryCollector *__restrict collector) {
    if (queryShapeInfo.m_shapeIsScaled) {
        hkcdVertex *scaledVertices = hkAllocateStack<hkcdVertex>(numQueryShapeVertices);
        for (int i = 0; i < numQueryShapeVertices; i++) {
            const hkcdVertex &vertex = queryShapeVertices[i];
            hkVector4f scaled;
            scaled.setMul(vertex, queryShapeInfo.m_shapeScale);
            scaled.add(queryShapeInfo.m_shapeScaleOffset);
            scaledVertices[i].setXYZ_W(scaled, vertex);
        }
        queryShapeVertices = scaledVertices;
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        hkcdVertex *scaledVertices = hkAllocateStack<hkcdVertex>(numTargetShapeVertices);
        for (int i = 0; i < numTargetShapeVertices; i++) {
            const hkcdVertex &vertex = targetShapeVertices[i];
            hkVector4f scaled;
            scaled.setMul(vertex, targetShapeInfo.m_shapeScale);
            scaled.add(targetShapeInfo.m_shapeScaleOffset);
            scaledVertices[i].setXYZ_W(scaled, vertex);
        }
        targetShapeVertices = scaledVertices;
    }

    hkSimdFloat32 distance = collector->getEarlyOutThreshold();
    hkVector4f normal;
    normal.setZero();
    hkVector4f pointOnTarget;
    pointOnTarget.setZero();
    const bool isHit = getClosestPoints(queryShapeVertices, numQueryShapeVertices, queryShapeInfo.m_shapeConvexRadius, targetShapeVertices,
                                        numTargetShapeVertices, targetShapeInfo.m_shapeConvexRadius, queryToTarget, &distance, &normal,
                                        &pointOnTarget);

    if (targetShapeInfo.m_shapeIsScaled) {
        hkDeallocateStack(const_cast<hkcdVertex *>(targetShapeVertices), numTargetShapeVertices);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        hkDeallocateStack(const_cast<hkcdVertex *>(queryShapeVertices), numQueryShapeVertices);
    }

    if (isHit) {
        hknpCollisionResult result;
        result.m_queryType = hknpCollisionQueryType::GET_CLOSEST_POINTS;
        result.m_fraction = distance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld, pointOnTarget);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), normal);

        result.m_queryBodyInfo.m_bodyId = queryShapeInfo.m_body ? queryShapeInfo.m_body->m_id : hknpBodyId(hknpBodyId::INVALID);
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.getKey();
        result.m_queryBodyInfo.m_shapeMaterialId = queryShapeFilterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryShapeFilterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = queryShapeFilterData.m_userData;

        result.m_hitBodyInfo.m_bodyId = targetShapeInfo.m_body ? targetShapeInfo.m_body->m_id : hknpBodyId(hknpBodyId::INVALID);
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.getKey();
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
        return true;
    }
    return false;
}

// The radius of the shapes is not used. Always false.
__forceinline bool hknpConvexShapeUtil::getClosestPointsToTriangleWithScale(const hkcdVertex &queryShapeVertex,
                                                                     const hknpQueryFilterData &queryShapeFilterData,
                                                                     const hknpShapeQueryInfo &queryShapeInfo,
                                                                     const hkcdVertex *targetShapeVertices,
                                                                     const hknpQueryFilterData &targetShapeFilterData,
                                                                     const hknpShapeQueryInfo &targetShapeInfo,
                                                                     const hkTransformf &queryToTarget,
                                                                     hknpCollisionQueryCollector *__restrict collector) {
    hkVector4f vertex = queryShapeVertex;
    if (queryShapeInfo.m_shapeIsScaled) {
        vertex.mul(queryShapeInfo.m_shapeScale);
        vertex.add(queryShapeInfo.m_shapeScaleOffset);
        vertex.setXYZ_W(vertex, queryShapeVertex);
    }

    hkcdVertex scaledVertices[3];
    if (targetShapeInfo.m_shapeIsScaled) {
        for (int i = 0; i < 3; i++) {
            const hkcdVertex &vertex = targetShapeVertices[i];
            hkVector4f scaled;
            scaled.setMul(vertex, targetShapeInfo.m_shapeScale);
            scaled.add(targetShapeInfo.m_shapeScaleOffset);
            scaledVertices[i].setXYZ_W(scaled, vertex);
        }
        targetShapeVertices = scaledVertices;
    }

    hkVector4f center;
    center._setTransformedPos(queryToTarget, vertex);
    hkVector4f projection;
    hkcdPointTriangleProject(center, targetShapeVertices[0], targetShapeVertices[1], targetShapeVertices[2], &projection);
    hkVector4f normal;
    normal.setSub(center, projection);
    const hkSimdFloat32 distanceSquared = normal.lengthSquared<3>();
    if (distanceSquared.isLess(collector->getEarlyOutThreshold() * collector->getEarlyOutThreshold())) {
        hknpCollisionResult result;
        normal.mul(distanceSquared.sqrtInverse());
        result.m_queryType = hknpCollisionQueryType::GET_CLOSEST_POINTS;
        result.m_fraction = distanceSquared.sqrt().getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld, projection);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), normal);

        result.m_queryBodyInfo.m_bodyId = queryShapeInfo.m_body ? queryShapeInfo.m_body->m_id : hknpBodyId(hknpBodyId::INVALID);
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.getKey();
        result.m_queryBodyInfo.m_shapeMaterialId = queryShapeFilterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryShapeFilterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = queryShapeFilterData.m_userData;

        result.m_hitBodyInfo.m_bodyId = targetShapeInfo.m_body ? targetShapeInfo.m_body->m_id : hknpBodyId(hknpBodyId::INVALID);
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.getKey();
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
    return false;
}
