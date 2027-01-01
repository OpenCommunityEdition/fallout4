#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterialid.h"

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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hknpBodyId m_bodyId;  // 0x0
        hknpMaterialId m_shapeMaterialId;  // 0x4
        hkPadSpu<unsigned int> m_shapeKey;  // 0x8
        hkPadSpu<unsigned int> m_shapeCollisionFilterInfo;  // 0xc
        hkPadSpu<unsigned __int64> m_shapeUserData;  // 0x10
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpCollisionResult();
    hkBool operator<(const hknpCollisionResult &) const;
    void clear();
    const hknpAabbQueryResult & asAabb() const;
    const hknpClosestPointsQueryResult & asClosestPoints() const;
    const hknpRayCastQueryResult & asRayCast() const;
    const hknpShapeCastQueryResult & asShapeCast() const;
    hkVector4f m_position;  // 0x0
    hkVector4f m_normal;  // 0x10
    hkPadSpu<float> m_fraction;  // 0x20
    hknpCollisionResult::BodyInfo m_queryBodyInfo;  // 0x28
    hknpCollisionResult::BodyInfo m_hitBodyInfo;  // 0x40
    hknpCollisionQueryType::Enum m_queryType;  // 0x58
    hkPadSpu<unsigned int> m_hitResult;  // 0x5c
};

struct hknpRayCastQueryResult : public hknpCollisionResult {
    const hkVector4f & getPosition() const;
    const hkVector4f & getSurfaceNormal() const;
    float getFraction(const hknpRayCastQuery & query) const;
    float getDistance(const hknpRayCastQuery & query) const;
    float getFractionRaw() const;
    hknpBodyId getBodyId() const;
    unsigned int getShapeKey() const;
    hknpMaterialId getShapeMaterialId() const;
    unsigned int getShapeCollisionFilterInfo() const;
    unsigned __int64 getShapeUserData() const;
};

struct hknpShapeCastQueryResult : public hknpCollisionResult {
    const hkVector4f & getContactPosition() const;
    const hkVector4f & getHitShapeContactNormal() const;
    void getQueryShapeContactNormal(hkVector4f *) const;
    float getFraction(const hknpShapeCastQuery & query) const;
    float getDistance(const hknpShapeCastQuery & query) const;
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
    const hkVector4f & getClosestPointOnHitShape() const;
    void getClosestPointOnQueryShape(hkVector4f *) const;
    const hkVector4f & getSeparatingDirection() const;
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
    static void addHit(const hknpBody * queryBody, const hknpBody * targetBody, unsigned int targetShapeKey, hknpCollisionQueryCollector * results);
    static void addHit(const hknpBody * queryBody, const hknpQueryFilterData & queryShapeFilterData, const hknpBody * targetBody, unsigned int targetShapeKey, const hknpQueryFilterData & targetShapeFilterData, hknpCollisionQueryCollector * results);
    static void addHit(const hknpBody * queryBody, const hknpBody * targetBody, unsigned int targetShapeKey, hkArray<unsigned int, hkContainerHeapAllocator> * results);
    static void addHit(const hknpBody * queryBody, const hknpQueryFilterData & queryShapeFilterData, const hknpBody * targetBody, unsigned int targetShapeKey, const hknpQueryFilterData & targetShapeFilterData, hkArray<unsigned int, hkContainerHeapAllocator> * results);
};
