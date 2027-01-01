#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/physics/physics/dynamics/material/hknpmaterialid.h"

class hkBool;
class hkVector4f;
class hknpBody;
class hknpCollisionQueryCollector;
struct hkContainerHeapAllocator;
struct hknpAabbQueryResult;
struct hknpBodyId;
struct hknpClosestPointsQueryResult;
struct hknpCollisionResult;
struct hknpMaterialId;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
struct hknpRayCastQueryResult;
struct hknpShapeCastQuery;
struct hknpShapeCastQueryResult;
template <class T, class U> class hkArray;

struct hknpCollisionResult {
    struct BodyInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BodyInfo);
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned int> m_shapeKey;
        hkPadSpu<unsigned int> m_shapeCollisionFilterInfo;
        hkPadSpu<unsigned __int64> m_shapeUserData;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCollisionResult);
    hknpCollisionResult() { clear(); }
    hkBool operator<(const hknpCollisionResult &other) const { return m_fraction < other.m_fraction; }
    void clear() {
        m_queryType = hknpCollisionQueryType::UNDEFINED;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e+38f;

        m_queryBodyInfo.m_bodyId = hknpBodyId(hknpBodyId::INVALID);
        m_queryBodyInfo.m_shapeKey = 0xFFFFFFFF;
        m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId(hknpMaterialId::INVALID);
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;

        m_hitBodyInfo.m_bodyId = hknpBodyId(hknpBodyId::INVALID);
        m_hitBodyInfo.m_shapeKey = 0xFFFFFFFF;
        m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId(hknpMaterialId::INVALID);
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
    }
    const hknpAabbQueryResult &asAabb() const;
    const hknpClosestPointsQueryResult &asClosestPoints() const;
    const hknpRayCastQueryResult &asRayCast() const;
    const hknpShapeCastQueryResult &asShapeCast() const;
    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<unsigned int> m_hitResult;
};

struct hknpRayCastQueryResult : public hknpCollisionResult {
    const hkVector4f &getPosition() const { return m_position; }
    const hkVector4f &getSurfaceNormal() const { return m_normal; }
    float getFraction(const hknpRayCastQuery &query) const {
        hkSimdFloat32 fraction;
        fraction.setFromFloat(m_fraction);
        fraction.div<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(query.m_ray.getFraction());
        return fraction.getReal();
    }
    float getDistance(const hknpRayCastQuery &query) const { return m_fraction * query.m_ray.m_direction.length<3>().getReal(); }
    float getFractionRaw() const { return m_fraction; }
    hknpBodyId getBodyId() const { return m_hitBodyInfo.m_bodyId; }
    unsigned int getShapeKey() const { return m_hitBodyInfo.m_shapeKey; }
    hknpMaterialId getShapeMaterialId() const { return m_hitBodyInfo.m_shapeMaterialId; }
    unsigned int getShapeCollisionFilterInfo() const { return m_hitBodyInfo.m_shapeCollisionFilterInfo; }
    unsigned __int64 getShapeUserData() const { return m_hitBodyInfo.m_shapeUserData; }
};

struct hknpShapeCastQueryResult : public hknpCollisionResult {
    const hkVector4f &getContactPosition() const { return m_position; }
    const hkVector4f &getHitShapeContactNormal() const { return m_normal; }
    void getQueryShapeContactNormal(hkVector4f *) const;
    float getFraction(const hknpShapeCastQuery &query) const {
        hkSimdFloat32 fraction;
        fraction.setFromFloat(m_fraction);
        fraction.div<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(query.m_ray.getFraction());
        return fraction.getReal();
    }
    float getDistance(const hknpShapeCastQuery &query) const { return m_fraction * query.m_ray.m_direction.length<3>().getReal(); }
    float getFractionRaw() const { return m_fraction; }
    hknpBodyId getQueryBodyId() const { return m_queryBodyInfo.m_bodyId; }
    unsigned int getQueryShapeKey() const { return m_queryBodyInfo.m_shapeKey; }
    hknpMaterialId getQueryShapeMaterialId() const { return m_queryBodyInfo.m_shapeMaterialId; }
    unsigned int getQueryShapeCollisionFilterInfo() const { return m_queryBodyInfo.m_shapeCollisionFilterInfo; }
    unsigned __int64 getQueryShapeUserData() const { return m_queryBodyInfo.m_shapeUserData; }
    hknpBodyId getHitBodyId() const { return m_hitBodyInfo.m_bodyId; }
    unsigned int getHitShapeKey() const { return m_hitBodyInfo.m_shapeKey; }
    hknpMaterialId getHitShapeMaterialId() const { return m_hitBodyInfo.m_shapeMaterialId; }
    unsigned int getHitShapeCollisionFilterInfo() const { return m_hitBodyInfo.m_shapeCollisionFilterInfo; }
    unsigned __int64 getHitShapeUserData() const { return m_hitBodyInfo.m_shapeUserData; }
};

struct hknpClosestPointsQueryResult : public hknpCollisionResult {
    const hkVector4f &getClosestPointOnHitShape() const { return m_position; }
    void getClosestPointOnQueryShape(hkVector4f *) const;
    const hkVector4f &getSeparatingDirection() const { return m_normal; }
    float getDistance() const { return m_fraction; }
    hknpBodyId getQueryBodyId() const { return m_queryBodyInfo.m_bodyId; }
    unsigned int getQueryShapeKey() const { return m_queryBodyInfo.m_shapeKey; }
    hknpMaterialId getQueryShapeMaterialId() const { return m_queryBodyInfo.m_shapeMaterialId; }
    unsigned int getQueryShapeCollisionFilterInfo() const { return m_queryBodyInfo.m_shapeCollisionFilterInfo; }
    unsigned __int64 getQueryShapeUserData() const { return m_queryBodyInfo.m_shapeUserData; }
    hknpBodyId getHitBodyId() const { return m_hitBodyInfo.m_bodyId; }
    unsigned int getHitShapeKey() const { return m_hitBodyInfo.m_shapeKey; }
    hknpMaterialId getHitShapeMaterialId() const { return m_hitBodyInfo.m_shapeMaterialId; }
    unsigned int getHitShapeCollisionFilterInfo() const { return m_hitBodyInfo.m_shapeCollisionFilterInfo; }
    unsigned __int64 getHitShapeUserData() const { return m_hitBodyInfo.m_shapeUserData; }
};

struct hknpAabbQueryResult : public hknpCollisionResult {
    hknpBodyId getBodyId() const { return m_hitBodyInfo.m_bodyId; }
    unsigned int getShapeKey() const { return m_hitBodyInfo.m_shapeKey; }
    hknpMaterialId getShapeMaterialId() const { return m_hitBodyInfo.m_shapeMaterialId; }
    unsigned int getShapeCollisionFilterInfo() const { return m_hitBodyInfo.m_shapeCollisionFilterInfo; }
    unsigned __int64 getShapeUserData() const { return m_hitBodyInfo.m_shapeUserData; }
};

struct hknpAabbQueryUtil {
    static void addHit(const hknpBody *queryBody, const hknpBody *targetBody, unsigned int targetShapeKey, hknpCollisionQueryCollector *results);
    static void addHit(const hknpBody *queryBody, const hknpQueryFilterData &queryShapeFilterData, const hknpBody *targetBody, unsigned int targetShapeKey, const hknpQueryFilterData &targetShapeFilterData, hknpCollisionQueryCollector *results);
    static void addHit(const hknpBody *queryBody, const hknpBody *targetBody, unsigned int targetShapeKey, hkArray<unsigned int, hkContainerHeapAllocator> *results);
    static void addHit(const hknpBody *queryBody, const hknpQueryFilterData &queryShapeFilterData, const hknpBody *targetBody, unsigned int targetShapeKey, const hknpQueryFilterData &targetShapeFilterData, hkArray<unsigned int, hkContainerHeapAllocator> *results);
};

#include "havok/physics/physics/collide/query/hknpcollisionresult.inl"
