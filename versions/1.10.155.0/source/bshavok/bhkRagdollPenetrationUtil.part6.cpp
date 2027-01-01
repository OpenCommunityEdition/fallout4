#include "f4_common.h"
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

// @f4 0x141db6bb0
// `anonymous namespace'::CastRay   bhkragdollpenetrationutil.cpp:417
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141db6bc0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

class hknpCollisionQueryCollector;
struct hknpRayCastQuery;
class hknpWorld;
class hknpBSWorld;

class hknpWorld
{
public:
    void castRay(const hknpRayCastQuery& arQuery, hknpCollisionQueryCollector* apCollector) const;
};

class hknpBSWorld : public hknpWorld
{
public:
    char _pad0[0x6d0];
    void* m_userData;
};

extern void hknpBSWorld_markForRead(hknpBSWorld* apWorld);
extern void hknpBSWorld_unmarkForRead(hknpBSWorld* apWorld);
extern void hknpBSWorld_unmarkForWrite(hknpBSWorld* apWorld);

// The query-side pointer stored in the world's user data.
struct hknpBSWorldUserData
{
    char _pad0[0x60];
    hknpBSWorld* m_world;
};

struct hknpBodyInfo
{
    int m_bodyId;
    unsigned short m_shapeMaterialId;
    unsigned int m_shapeKey;
    unsigned int m_shapeCollisionFilterInfo;
    unsigned long long m_shapeUserData;
};

struct hknpCollisionResult
{
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    hknpBodyInfo m_queryBodyInfo;
    hknpBodyInfo m_hitBodyInfo;
    int m_queryType;
    unsigned int m_hitResult;
};

struct hknpRagdollPenetrationHitCollector
{
    void** __vftable;
    unsigned int m_hints;
    char _pad1[4];
    hkVector4f m_earlyOutThreshold;
    hknpCollisionResult m_hit;
    bool m_hasHit;
    char _pad3[15];
    hknpBSWorld* rWorld;
};

extern const hkVector4f DAT_143828670;
extern const float DAT_142cbf224;
extern void* DAT_142e435d8[];
extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;

// src: PC_PDB_2019 0x141db6bc0
bool CastRay(hknpBSWorld const& arWorld, hknpRayCastQuery const& arQuery, hkVector4f& arHitPointWS, hkVector4f& arHitNormalWS)
{
    hknpRagdollPenetrationHitCollector rayCollector;
    rayCollector.m_earlyOutThreshold = DAT_143828670;
    rayCollector.__vftable = DAT_142e435d8;
    rayCollector.m_hit.m_fraction = DAT_142cbf224;
    rayCollector.m_hit.m_position.setZero();
    rayCollector.m_hit.m_normal.setZero();
    rayCollector.m_hints = 0;
    rayCollector.rWorld = (hknpBSWorld*)&arWorld;
    rayCollector.m_hit.m_queryType = 0;
    rayCollector.m_hit.m_hitResult = 0;
    rayCollector.m_hit.m_queryBodyInfo.m_bodyId = 0x7fffffff;
    rayCollector.m_hit.m_queryBodyInfo.m_shapeKey = 0xffffffff;
    rayCollector.m_hit.m_queryBodyInfo.m_shapeMaterialId = 0xffff;
    rayCollector.m_hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    rayCollector.m_hit.m_queryBodyInfo.m_shapeUserData = 0;
    rayCollector.m_hit.m_hitBodyInfo.m_bodyId = 0x7fffffff;
    rayCollector.m_hit.m_hitBodyInfo.m_shapeKey = 0xffffffff;
    rayCollector.m_hit.m_hitBodyInfo.m_shapeMaterialId = 0xffff;
    rayCollector.m_hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    rayCollector.m_hit.m_hitBodyInfo.m_shapeUserData = 0;
    rayCollector.m_hasHit = false;

    int access = 0;
    hknpBSWorld* world;
    void* userData = &arWorld ? arWorld.m_userData : nullptr;
    if (bhkAutoWorldMark_UseEmptyMarks == 0)
    {
        if (userData != nullptr)
        {
            world = ((hknpBSWorldUserData*)userData)->m_world;
            if (world != nullptr)
                hknpBSWorld_markForRead(world);
        }
        else
        {
            world = nullptr;
        }
    }
    else
    {
        world = nullptr;
        access = 2;
    }

    arWorld.castRay(arQuery, (hknpCollisionQueryCollector*)&rayCollector);

    if (world != nullptr)
    {
        if (access == 0)
            hknpBSWorld_unmarkForRead(world);
        else
            hknpBSWorld_unmarkForWrite(world);
    }

    if (rayCollector.m_hasHit)
    {
        arHitPointWS = rayCollector.m_hit.m_position;
        arHitNormalWS = rayCollector.m_hit.m_normal;
        return true;
    }
    return false;
}
}   // namespace f4m_141db6bc0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
