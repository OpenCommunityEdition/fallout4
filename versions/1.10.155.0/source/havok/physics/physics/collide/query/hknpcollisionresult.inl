#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/physics/physics/collide/query/collector/hknpcollisionquerycollector.h"
#include "havok/physics/physics/dynamics/body/hknpbody.h"

inline const hknpAabbQueryResult &hknpCollisionResult::asAabb() const {
    return *static_cast<const hknpAabbQueryResult *>(this);
}

inline const hknpClosestPointsQueryResult &hknpCollisionResult::asClosestPoints() const {
    return *static_cast<const hknpClosestPointsQueryResult *>(this);
}

inline const hknpRayCastQueryResult &hknpCollisionResult::asRayCast() const {
    return *static_cast<const hknpRayCastQueryResult *>(this);
}

inline const hknpShapeCastQueryResult &hknpCollisionResult::asShapeCast() const {
    return *static_cast<const hknpShapeCastQueryResult *>(this);
}

// Only the keys are wanted.
inline void hknpAabbQueryUtil::addHit(const hknpBody *__restrict queryBody, const hknpQueryFilterData &queryShapeFilterData, const hknpBody *__restrict targetBody, unsigned int targetShapeKey, const hknpQueryFilterData &targetShapeFilterData, hkArray<unsigned int, hkContainerHeapAllocator> *results) {
    results->pushBack(targetShapeKey);
}

inline void hknpAabbQueryUtil::addHit(const hknpBody *__restrict queryBody, const hknpBody *__restrict targetBody, unsigned int targetShapeKey, hkArray<unsigned int, hkContainerHeapAllocator> *results) {
    results->pushBack(targetShapeKey);
}

inline void hknpAabbQueryUtil::addHit(const hknpBody *__restrict queryBody, const hknpQueryFilterData &queryShapeFilterData, const hknpBody *__restrict targetBody, unsigned int targetShapeKey, const hknpQueryFilterData &targetShapeFilterData, hknpCollisionQueryCollector *collector) {
    hknpCollisionResult result;
    result.m_queryType = hknpCollisionQueryType::QUERY_AABB;
    result.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->m_id : hknpBodyId(hknpBodyId::INVALID);
    result.m_queryBodyInfo.m_shapeMaterialId = queryShapeFilterData.m_materialId;
    result.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryShapeFilterData.m_collisionFilterInfo;
    result.m_queryBodyInfo.m_shapeUserData = queryShapeFilterData.m_userData;
    result.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->m_id : hknpBodyId(hknpBodyId::INVALID);
    result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
    result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;
    collector->addHit(result);
}

inline void hknpAabbQueryUtil::addHit(const hknpBody *__restrict queryBody, const hknpBody *__restrict targetBody, unsigned int targetShapeKey, hknpCollisionQueryCollector *collector) {
    hknpCollisionResult result;
    result.m_queryType = hknpCollisionQueryType::QUERY_AABB;
    result.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->m_id : hknpBodyId(hknpBodyId::INVALID);
    result.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->m_id : hknpBodyId(hknpBodyId::INVALID);
    result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    collector->addHit(result);
}
