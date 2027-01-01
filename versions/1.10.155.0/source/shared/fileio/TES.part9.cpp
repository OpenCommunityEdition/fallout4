#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "hkcdRay.h"

// @f4 0x140105c50
// GridCellArray::AutoDisableQueuedCellAttachDetach::AutoDisableQueuedCellAttachDetach   gridcell.h:248
namespace f4m_140105c60 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void GridCellArray_EnableQueuedCellAttachDetach(unsigned __int64, unsigned int);

Object* GridCellArray_AutoDisableQueuedCellAttachDetach_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u0 = auiArg1;
	GridCellArray_EnableQueuedCellAttachDetach(auiArg1, 0);
	return apThis;
}
}   // namespace f4m_140105c60

// @f4 0x140105c90
// BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:432
namespace f4m_140105ca0 {
extern "C" {
    void BSFixedString_ctor(void* param);
}

void* EntryDBTraits_CArgs_ctor(void* self) {
    ((uint8_t*)self)[0] = 0;
    BSFixedString_ctor((uint8_t*)self + 8);
    return self;
}
}   // namespace f4m_140105ca0

// @f4 0x140105d60
// `anonymous namespace'::GatherQueuedRefFunctor::GatherQueuedRefFunctor
namespace f4m_140105d70 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* GatherQueuedRefFunctor_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140105d70

// @f4 0x140105f10
// bhkPickData::bhkPickData   bhkworld.h:706
namespace f4m_140105f20 {
// Real name (PC_PDB_2019 0x140105f20):
//   bhkPickData::bhkPickData(CFilter aiFilter, NiPoint3 const& arFrom, NiPoint3 const& arTo)
// Stand-in class/struct layouts from PC_PDB_2019 / Havok 2014.1 (not yet in include/).

class CFilter
{
public:
    unsigned int uiFilter; // 00
};

class hknpBSWorld
{
public:
    void addReference() const;
    void removeReference() const;
};

class hknpCollisionQueryCollector;
class hknpBodyIdBaseDiscriminant;
class hknpMaterialIdBaseDiscriminant;

typedef hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> hknpBodyId;
typedef hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant> hknpMaterialId;
typedef hkPadSpu<hknpBSWorld*> hknpCollisionFilter;

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData()
    {
        m_materialId = hknpMaterialId::invalid();
        m_collisionFilterInfo = 0;
        m_userData = 0;
    }

    hknpMaterialId m_materialId;                  // 00
    hkPadSpu<unsigned int> m_collisionFilterInfo; // 04
    hkPadSpu<unsigned __int64> m_userData;        // 08
};

struct hknpCollisionQuery
{
    __forceinline hknpCollisionQuery()
    {
        m_filter = (hknpBSWorld*)0;
        m_levelOfDetail = 0;
    }

    hknpCollisionFilter m_filter;     // 00
    hknpQueryFilterData m_filterData; // 08
    unsigned char m_levelOfDetail;    // 18
};

static __forceinline void SetRayDirection(hkVector4Parameter direction, hkSimdRealParameter fraction, hkcdRay* ray)
{
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero());
    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_MID, HK_DIV_SET_MAX>(directionV);
    ray->m_direction = directionV;
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_invDirection = invDirection;
}

static __forceinline void SetRayEndpoints(hkcdRay& ray, hkVector4fParameter start, hkVector4fParameter end, hkSimdFloat32 fraction)
{
    hkVector4f direction;
    direction.setSub(end, start);
    SetRayDirection(direction, fraction, &ray);
    ray.m_origin = start;
}

struct hknpRayCastQuery : public hknpCollisionQuery
{
    __forceinline hknpRayCastQuery()
    {
        m_flags = 0;
    }

    hkcdRay m_ray;                  // 20
    hkPadSpu<unsigned int> m_flags; // 50
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        __forceinline void reset()
        {
            m_bodyId = hknpBodyId::invalid();
            m_shapeKey = 0xffffffff;
            m_shapeMaterialId = hknpMaterialId::invalid();
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }

        hknpBodyId m_bodyId;                               // 00
        hknpMaterialId m_shapeMaterialId;                  // 04
        hkPadSpu<unsigned int> m_shapeKey;                 // 08
        hkPadSpu<unsigned int> m_shapeCollisionFilterInfo; // 0c
        hkPadSpu<unsigned __int64> m_shapeUserData;        // 10
    };

    __forceinline hknpCollisionResult()
    {
        reset();
    }

    __forceinline void reset()
    {
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
    }

    hkVector4f m_position;              // 00
    hkVector4f m_normal;                // 10
    hkPadSpu<float> m_fraction;         // 20
    BodyInfo m_queryBodyInfo;           // 28
    BodyInfo m_hitBodyInfo;             // 40
    int m_queryType;                    // 58
    hkPadSpu<unsigned int> m_hitResult; // 5c
};

struct hknpRayCastQueryResult : public hknpCollisionResult
{
};

// Per-TU internal const float fBS2HkScaleSC (dynamically initialized to 1.0f / fHk2BSScale).
extern const float fHk2BSScaleSC;
static const float fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;

class bhkPickData
{
public:
    enum COLLECTOR_TYPE
    {
        ALL_HIT = 0,
        CLOSEST_HIT = 1,
        ALL_HIT_TEMP = 2,
        INVALID = 3
    };

    bhkPickData(CFilter aiFilter, const NiPoint3& arFrom, const NiPoint3& arTo);

    hknpRayCastQuery npCastQuery;              // 00
    hknpRayCastQueryResult npResult;           // 60
    hkRefPtr<const hknpBSWorld> spCastWorld;   // c0
    unsigned __int64 CustomCollideLayers;      // c8
    hknpCollisionQueryCollector* pnpCollector; // d0
    COLLECTOR_TYPE eCollectorType;             // d8
    bool IncrementPickTime;                    // dc
    bool AllowFailedPicks;                     // dd
    bool bPickFailed;                          // de
};

// src: PC_PDB_2019 0x140105f20
bhkPickData::bhkPickData(CFilter aiFilter, const NiPoint3& arFrom, const NiPoint3& arTo)
    : spCastWorld()
    , CustomCollideLayers(0)
    , pnpCollector(0)
    , eCollectorType(INVALID)
    , IncrementPickTime(true)
    , AllowFailedPicks(true)
    , bPickFailed(false)
{
    npCastQuery.m_filterData.m_collisionFilterInfo = aiFilter.uiFilter;

    hkVector4f start;
    start(0) = arFrom.x * fBS2HkScaleSC_f;
    start(1) = arFrom.y * fBS2HkScaleSC_f;
    start(2) = arFrom.z * fBS2HkScaleSC_f;
    start(3) = 0.0f;

    hkVector4f end;
    end(0) = arTo.x * fBS2HkScaleSC_f;
    end(1) = arTo.y * fBS2HkScaleSC_f;
    end(2) = arTo.z * fBS2HkScaleSC_f;
    end(3) = 0.0f;

    SetRayEndpoints(npCastQuery.m_ray, start, end, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
}
}   // namespace f4m_140105f20
