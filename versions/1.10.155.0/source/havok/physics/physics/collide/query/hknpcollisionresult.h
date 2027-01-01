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
    hknpCollisionResult();
    hkBool operator<(const hknpCollisionResult &) const;
    void clear();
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
    float getFraction(const hknpRayCastQuery &query) const;
    float getDistance(const hknpRayCastQuery &query) const;
    float getFractionRaw() const;
    hknpBodyId getBodyId() const;
    unsigned int getShapeKey() const;
    hknpMaterialId getShapeMaterialId() const;
    unsigned int getShapeCollisionFilterInfo() const;
    unsigned __int64 getShapeUserData() const;
};

struct hknpShapeCastQueryResult : public hknpCollisionResult {
    const hkVector4f &getContactPosition() const { return m_position; }
    const hkVector4f &getHitShapeContactNormal() const { return m_normal; }
    void getQueryShapeContactNormal(hkVector4f *) const;
    float getFraction(const hknpShapeCastQuery &query) const;
    float getDistance(const hknpShapeCastQuery &query) const;
    float getFractionRaw() const;
    hknpBodyId getQueryBodyId() const;
    unsigned int getQueryShapeKey() const;
    hknpMaterialId getQueryShapeMaterialId() const;
    unsigned int getQueryShapeCollisionFilterInfo() const;
    unsigned __int64 getQueryShapeUserData() const;
    hknpBodyId getHitBodyId() const;
    unsigned int getHitShapeKey() const;
    hknpMaterialId getHitShapeMaterialId() const;
    unsigned int getHitShapeCollisionFilterInfo() const;
    unsigned __int64 getHitShapeUserData() const;
};

struct hknpClosestPointsQueryResult : public hknpCollisionResult {
    const hkVector4f &getClosestPointOnHitShape() const { return m_position; }
    void getClosestPointOnQueryShape(hkVector4f *) const;
    const hkVector4f &getSeparatingDirection() const { return m_normal; }
    float getDistance() const;
    hknpBodyId getQueryBodyId() const;
    unsigned int getQueryShapeKey() const;
    hknpMaterialId getQueryShapeMaterialId() const;
    unsigned int getQueryShapeCollisionFilterInfo() const;
    unsigned __int64 getQueryShapeUserData() const;
    hknpBodyId getHitBodyId() const;
    unsigned int getHitShapeKey() const;
    hknpMaterialId getHitShapeMaterialId() const;
    unsigned int getHitShapeCollisionFilterInfo() const;
    unsigned __int64 getHitShapeUserData() const;
};

struct hknpAabbQueryResult : public hknpCollisionResult {
    hknpBodyId getBodyId() const;
    unsigned int getShapeKey() const;
    hknpMaterialId getShapeMaterialId() const;
    unsigned int getShapeCollisionFilterInfo() const;
    unsigned __int64 getShapeUserData() const;
};

struct hknpAabbQueryUtil {
    static void addHit(const hknpBody *queryBody, const hknpBody *targetBody, unsigned int targetShapeKey, hknpCollisionQueryCollector *results);
    static void addHit(const hknpBody *queryBody, const hknpQueryFilterData &queryShapeFilterData, const hknpBody *targetBody, unsigned int targetShapeKey, const hknpQueryFilterData &targetShapeFilterData, hknpCollisionQueryCollector *results);
    static void addHit(const hknpBody *queryBody, const hknpBody *targetBody, unsigned int targetShapeKey, hkArray<unsigned int, hkContainerHeapAllocator> *results);
    static void addHit(const hknpBody *queryBody, const hknpQueryFilterData &queryShapeFilterData, const hknpBody *targetBody, unsigned int targetShapeKey, const hknpQueryFilterData &targetShapeFilterData, hkArray<unsigned int, hkContainerHeapAllocator> *results);
};
