#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x1410aeab0
// CombatUtilities::GetWeaponReach   combatutilities.cpp:309
namespace f4m_1410aeac0 {
// src: PC_PDB_2019 0x1410aeac0

class TESForm {
public:
    __declspec(nothrow) virtual ~TESForm();
    volatile long refCount;
};

class TESObjectWEAP : public TESForm {
public:
    char unusedData[0xbc];
    float reach;
};

class TBO_InstanceData {
public:
    char unusedData[0x264];
    float reach;
};

class BGSObjectInstance {
public:
    TBO_InstanceData* instanceData;
    TESForm* form;

    BGSObjectInstance(const BGSObjectInstance& other);
    __declspec(nothrow) ~BGSObjectInstance()
    {
        TESForm* pForm = form;
        if (pForm && _InterlockedDecrement(&pForm->refCount) == 0) {
            delete pForm;
        }
    }
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
};

class TESObjectREFR {
public:
    float GetScale() const;
};

class Actor : public TESObjectREFR {
public:
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;
};

class CombatFormulas {
public:
    static float CalcWeaponReach(float reach);
};

class CombatUtilities {
public:
    static float GetWeaponReach(Actor* apAttacker, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

float CombatUtilities::GetWeaponReach(Actor* apAttacker, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
    BGSObjectInstance weapon = arWeapon.instanceData ? arWeapon : apAttacker->GetUnarmedWeapon();

    float baseReach = weapon.form ? static_cast<TESObjectWEAP*>(weapon.form)->reach
                                  : weapon.instanceData->reach;
    return CombatFormulas::CalcWeaponReach(baseReach) * apAttacker->GetScale();
}
}   // namespace f4m_1410aeac0

// @f4 0x1410af8b0
// CombatUtilities::CalculateProjectileSpeed   combatutilities.cpp:907
namespace f4m_1410af8c0 {
class TESForm {
public:
  char formHeader[0x1a];
  unsigned char formType;
};
class TESObjectWEAP : public TESForm {
public:
  char weapPad[0x260 - 0x1b];
  float fSpeed;
  char weapPad2[0x2cf - 0x264];
  unsigned char eWeaponType;
};

struct RefCounted {
  virtual ~RefCounted() throw();
  mutable long refs;
};
class TBO_InstanceData : public RefCounted {
public:
  char instPad[0xc8 - 0x10];
  float fSpeed;
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *pInstanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData) throw();
  BGSObjectInstance(const BGSObjectInstance &arOther) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *data = pInstanceData;
    if (data && !_InterlockedDecrement(&data->refs))
      delete data;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(const BGSObjectInstance &arOther) throw() : BGSObjectInstance(arOther) {}
  BGSObjectInstanceT(TESForm *apObject, TBO_InstanceData *apInstanceData) throw() : BGSObjectInstance(apObject, apInstanceData) {}
};

class ActorValueInfo;
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &arInfo) const;
};
class Actor {
public:
  char actorPad[0x58];
  ActorValueOwner actorValueOwner;
};
template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance() throw();
};
class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
  char avPad[0x290];
  ActorValueInfo *pProjectileSpeedValue;
};
class BGSProjectile {
public:
  char projPad[0xc0];
  unsigned int uiFlags;
  char projPad2[4];
  float fSpeed;
};
class CombatFormulas {
public:
  static float GetArrowWeaponSpeedMult(float afWeaponSpeed) throw();
};
extern const float DAT_142c48d60;
extern const float DAT_142c48d68;

class CombatUtilities {
public:
  static float CalculateProjectileSpeed(Actor *apActor, BGSProjectile *apProjectile, const BGSObjectInstance &arItem);
};

// src: PC_PDB_2019 0x1410af8c0
float CombatUtilities::CalculateProjectileSpeed(Actor *apActor, BGSProjectile *apProjectile, const BGSObjectInstance &arItem) {
  float fSpeed = apProjectile->fSpeed;
  BGSObjectInstanceT<TESObjectWEAP> weapon(arItem.pObject && arItem.pObject->formType == 0x2b ? BGSObjectInstanceT<TESObjectWEAP>(arItem) : BGSObjectInstanceT<TESObjectWEAP>(0, 0));
  if (weapon.pObject && static_cast<TESObjectWEAP *>(weapon.pObject)->eWeaponType == 7) {
    ActorValueInfo *pInfo = ActorValue::QInstance().pProjectileSpeedValue;
    float fSkill = apActor->actorValueOwner.GetActorValue(*pInfo);
    if (!(fSkill > 0.0f))
      fSkill = DAT_142c48d60;
    float fWeaponSpeed = weapon.pInstanceData ? weapon.pInstanceData->fSpeed : static_cast<TESObjectWEAP *>(weapon.pObject)->fSpeed;
    fSpeed *= CombatFormulas::GetArrowWeaponSpeedMult(fWeaponSpeed * fSkill);
  }
  if ((apProjectile->uiFlags & 0x7f0000) == 0x40000 || (apProjectile->uiFlags & 0x7f0000) == 0x80000)
    fSpeed = DAT_142c48d68;
  return fSpeed;
}
}   // namespace f4m_1410af8c0

// @f4 0x1410b1ae0
// CombatUtilities::CalculateExactLOS   combatutilities.cpp:806
namespace f4m_1410b1af0 {
class NiPoint3;
class NiAVObject;
class TESFile;

class CFilter
{
public:
    CFilter() : uiFilter(0) {}

    unsigned int uiFilter;
};

class hknpWorld : public hkReferencedObject
{
};

class hknpBSWorld : public hknpWorld
{
};

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

// The symbols name both handle types. Their invalid values follow the query defaults.
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant>  // base tag inferred
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle(value) {}
};

struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    explicit hknpBodyId(int value) : hkHandle(value) {}
};

struct hknpRayCastQuery
{
    hknpRayCastQuery()
    {
        materialId = hknpMaterialId(hknpMaterialId::InvalidValue);
        uiFilterInfo = 0;
        uiUnknown10 = 0;
        pUnknown00 = 0;
        ucUnknown18 = 0;
        uiUnknown50 = 0;
    }

    void* pUnknown00;            // meaning unknown
    hknpMaterialId materialId;       // name is a guess from the invalid value
    hkUint32 uiFilterInfo;       // set from the CFilter argument
    hkUint64 uiUnknown10;        // meaning unknown
    hkUint8 ucUnknown18;         // meaning unknown
    hkcdRay m_ray;
    hkUint32 uiUnknown50;        // meaning unknown
};

struct hknpCollisionQueryType
{
    enum Enum { Unknown0 = 0 };  // meaning unknown
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        void reset()  // name is a guess
        {
            bodyId = hknpBodyId(hknpBodyId::InvalidValue);
            uiUnknown08 = 0xffffffff;
            materialId = hknpMaterialId(hknpMaterialId::InvalidValue);
            uiUnknown0C = 0;
            uiUnknown10 = 0;
        }

        hknpBodyId bodyId;       // field name inferred
        hknpMaterialId materialId;   // name is a guess
        hkUint32 uiUnknown08;    // meaning unknown
        hkUint32 uiUnknown0C;    // meaning unknown
        hkUint64 uiUnknown10;    // meaning unknown
    };

    hknpCollisionResult() { clear(); }

    void clear()
    {
        m_queryType = hknpCollisionQueryType::Unknown0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
        m_hitResult = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

struct hknpRayCastQueryResult : public hknpCollisionResult
{
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    hkUint32 uiHints;  // name inferred
    hkSimdReal earlyOutHitFraction;  // name inferred
};

class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    hknpCollisionResult hit;  // name inferred
    bool hasHitFlag;  // name inferred
};

class SpecificItemCollector : public hknpClosestHitCollector
{
public:
    SpecificItemCollector(CFilter&);

    CFilter filter;  // name inferred
    hkUint32 uiUnknown94;  // meaning unknown
};

class bhkPickData
{
public:
    enum COLLECTOR_TYPE
    {
        COLLECTOR_CLOSEST = 1, COLLECTOR_UNKNOWN3 = 3  // meaning unknown
    };

    bhkPickData() : CustomCollideLayers(0), pnpCollector(0), eCollectorType(COLLECTOR_UNKNOWN3),
        IncrementPickTime(true), AllowFailedPicks(true), bPickFailed(false) {}

    void SetStartEnd(const NiPoint3&, const NiPoint3&);

    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    COLLECTOR_TYPE eCollectorType;
    bool IncrementPickTime;
    bool AllowFailedPicks;
    bool bPickFailed;
};

struct TESFileContainer { TESFile** pFiles; };  // member name inferred

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

class TESObjectREFR : public TESForm
{
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject*);
};

class Actor : public TESObjectREFR
{
public:
    CFilter GetCollisionFilter() const;
};

class TES
{
public:
    NiAVObject* Pick(bhkPickData&);
};

// The TES singleton pointer (a data global with no name in the shared map).
extern TES* tes_f;

class CombatUtilities
{
public:
    static bool CalculateExactLOS(Actor*, TESObjectREFR*, const NiPoint3&, const NiPoint3&, int);
};

// src: PC_PDB_2019 0x1410b1af0
bool CombatUtilities::CalculateExactLOS(Actor* apAttacker, TESObjectREFR* apTarget,
    const NiPoint3& arAttackerLOSLocation, const NiPoint3& arTargetLOSLocation, int aiCollisionLayer)
{
    bool clear = false;  // Q14: holds the outcome across the pick, kept for the bytes (the PDB lists no such local)
    if (aiCollisionLayer == -1)
        aiCollisionLayer = 41;
    Actor* targetActor = apTarget ? (apTarget->cFormType == 65 ? static_cast<Actor*>(apTarget) : 0) : 0;  // Q14: the target as an actor, kept for the bytes
    CFilter icolFilter = apAttacker ? apAttacker->GetCollisionFilter() :
        (targetActor ? targetActor->GetCollisionFilter() : CFilter());
    SpecificItemCollector collector(icolFilter);
    bhkPickData pickData;
    pickData.pnpCollector = &collector;
    pickData.eCollectorType = bhkPickData::COLLECTOR_CLOSEST;
    icolFilter.uiFilter = (icolFilter.uiFilter & ~127u) | (aiCollisionLayer & 127);
    pickData.npCastQuery.uiFilterInfo = icolFilter.uiFilter;
    pickData.SetStartEnd(arAttackerLOSLocation, arTargetLOSLocation);
    NiAVObject* hit = tes_f->Pick(pickData);
    if (!hit) {
        clear = true;
    } else {
        TESObjectREFR* reference = TESObjectREFR::FindReferenceFor3D(hit);
        if (apTarget && reference == apTarget)
            clear = true;
    }
    return clear;
}


}   // namespace f4m_1410b1af0

// @f4 0x1410b1d90
// CombatUtilities::IsActorUsingUnarmed   combatutilities.cpp:1328
namespace f4m_1410b1da0 {
class TESForm
{
public:
    virtual ~TESForm();
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer() { RefManager::Release(pObject); }

    T* pObject;
};

// An object form and its instance data.
class BGSObjectInstance
{
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

class BGSEquipSlot;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void CopyComponent(BaseFormComponent* apComponent);
};

class BGSEquipType : public BaseFormComponent
{
public:
    // slot 7 (the name of the static GetEquipSlot that takes a BGSObjectInstance)
    virtual BGSEquipSlot* GetEquipSlot(const TBO_InstanceData* apInstanceData) const;
};

class TESObjectWEAP : public TESForm
{
public:
    // The BGSEquipType component (+0xf0).
    BGSEquipType* QEquipType() { return reinterpret_cast<BGSEquipType*>(reinterpret_cast<char*>(this) + 0xf0); }
};

class AIProcess
{
public:
    BGSObjectInstance GetEquippedItem(const BGSEquipSlot* apSlot) const;
};

class Actor
{
public:
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;
    AIProcess* QCurrentProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300); }
};

class CombatUtilities
{
public:
    static bool IsActorUsingUnarmed(Actor* apActor);
};

// src: PC_PDB_2019 0x1410b1da0
bool CombatUtilities::IsActorUsingUnarmed(Actor* apActor)
{
    BGSObjectInstanceT<TESObjectWEAP> kUnarmed = apActor->GetUnarmedWeapon();
    BGSEquipSlot* pSlot = static_cast<TESObjectWEAP*>(kUnarmed.pObject)->QEquipType()->GetEquipSlot(kUnarmed.spInstanceData.pObject);
    return pSlot && apActor->QCurrentProcess() && apActor->QCurrentProcess()->GetEquippedItem(pSlot).pObject == 0;
}
}   // namespace f4m_1410b1da0

// @f4 0x1410b3280
// CombatUtilities::CheckNavmeshLocation   combatutilities.cpp:2038
namespace f4m_1410b3290 {
// src: PC_PDB_2019 0x1410b3290
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& arLocation);
    ~BSPathingLocation();

    char data[48];  // src: reasoned (size only)
};

// src: PC_PDB_2019 0x1410b3290
class CombatUtilities {
public:
    static bool CheckNavmeshLocation(BSPathingLocation& arLocation, float afRadius, unsigned char aucTraversalFlags);
    static bool CheckNavmeshLocation(const BSPathingLocation& arLocation, float afRadius, unsigned char aucTraversalFlags);
};

bool CombatUtilities::CheckNavmeshLocation(const BSPathingLocation& arLocation, float afRadius,
                                           unsigned char aucTraversalFlags)
{
    BSPathingLocation location(arLocation);
    return CheckNavmeshLocation(location, afRadius, aucTraversalFlags);
}
}   // namespace f4m_1410b3290

// @f4 0x1410b4710
// CombatUtilities::CheckNavmeshLineOfSight   combatutilities.cpp:2234
namespace f4m_1410b4720 {
class BSNavmeshInfo;

class BSPathingLocation
{
public:
    BSPathingLocation();
    BSPathingLocation(const NiPoint3& aLocation, const BSNavmeshInfo* apNavMesh, unsigned short ausTriangle);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arOther);
    bool HasNavMeshData() const;
    bool ResolveNavMeshInfo();

    char data[48];
};

struct BSFastNavmeshEdgeLocation
{
    void* pNavmesh;             // 0x00
    unsigned short usTriangle;  // 0x08
    char pad0a[0x0e];
    NiPoint3 Location;          // 0x18
};

namespace CombatNavmeshUtilities
{
struct CheckNavmeshLineOfSightFilter {};

template <class Filter>
bool CheckNavmeshLineOfSight(BSPathingLocation& arStart, const NiPoint3& arEnd, BSFastNavmeshEdgeLocation& arIntersection, const Filter& arFilter);
}

const BSNavmeshInfo* BSNavmesh_QNavmeshInfo(void* navmesh);

class CombatUtilities
{
public:
    static bool CheckNavmeshLineOfSight(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation);
};

// src: PC_PDB_2019 0x1410b4720
bool CombatUtilities::CheckNavmeshLineOfSight(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation)
{
    BSPathingLocation location;
    bool result = false;
    if (arStartLocation.ResolveNavMeshInfo() && arStartLocation.HasNavMeshData())
    {
        BSFastNavmeshEdgeLocation intersection;
        CombatNavmeshUtilities::CheckNavmeshLineOfSightFilter filter;
        result = CombatNavmeshUtilities::CheckNavmeshLineOfSight(arStartLocation, arEndLocation, intersection, filter);
        location = BSPathingLocation(intersection.Location, BSNavmesh_QNavmeshInfo(intersection.pNavmesh), intersection.usTriangle);
    }
    else
    {
        location = arStartLocation;
    }
    return result;
}
}   // namespace f4m_1410b4720

// @f4 0x1410b8e30
// CalculateLOSInternal   combatutilities.cpp:694
#pragma push_macro("g_vectorfConstants")
namespace f4m_1410b8e40 {
#define g_vectorfConstants g_vectorfConstants_f

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator+(const NiPoint3 &p) const {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct hkcdRay {
  hkVector4f m_origin, m_direction, m_invDirection;
};
class hknpBodyId {
public:
  unsigned m_serialAndIndex;
  hknpBodyId() : m_serialAndIndex(0x7fffffffu) {}
};
typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant>
    hknpMaterialId;
class hknpCollisionFilter;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
  hknpQueryFilterData()
      : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0),
        m_userData(0) {}
};
struct hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  hkUint8 m_levelOfDetail;
  hknpCollisionQuery() {
    m_filter = 0;
    m_levelOfDetail = 0;
  }
};
struct hknpCollisionResult {
  struct BodyInfo {
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<unsigned __int64> m_shapeUserData;
    void reset() {
      m_bodyId = hknpBodyId();
      m_shapeKey = ~0u;
      m_shapeMaterialId = hknpMaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
  hknpCollisionResult() { reset(); }
  void reset() {
    m_queryType = 0;
    m_hitResult = 0;
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.reset();
    m_hitBodyInfo.reset();
  }
};

struct hknpRayCastQueryResult : hknpCollisionResult {};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  unsigned m_flags;
  hknpRayCastQuery() : m_flags(0) {}
};
class bhkWorld;
class hknpBSWorld : public hkReferencedObject {};
extern const void *DAT_142c4a818[], *DAT_142c4a7c0[];
struct hknpCollisionQueryCollector {
  const void **vftable;
  int m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
  hknpCollisionQueryCollector(const void **table)
      : vftable(table), m_hints(0),
        m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}
};
struct hknpClosestHitCollector : hknpCollisionQueryCollector {
  hknpCollisionResult m_hit;
  hkBool m_hasHit;
  hknpClosestHitCollector()
      : hknpCollisionQueryCollector(DAT_142c4a818), m_hasHit(false) {}
  ~hknpClosestHitCollector() { vftable = DAT_142c4a7c0; }
};
class bhkPickData {
public:
  hknpRayCastQuery npCastQuery;
  hknpRayCastQueryResult npResult;
  hkRefPtr<const hknpBSWorld> spCastWorld;
  unsigned __int64 CustomCollideLayers;
  hknpCollisionQueryCollector *pnpCollector;
  unsigned eCollectorType;
  bool IncrementPickTime, AllowFailedPicks, bPickFailed;
  bhkPickData()
      : CustomCollideLayers(0), pnpCollector(0), eCollectorType(3),
        IncrementPickTime(true), AllowFailedPicks(true), bPickFailed(false) {}
  void SetStartEnd(const NiPoint3 &, const NiPoint3 &);
  float GetHitFraction() const;
};
class Actor {
public:
  unsigned GetCurrentCollisionGroup() const;
};
class NiAVObject;
class TESObjectREFR {
public:
  static TESObjectREFR *FindReferenceFor3D(NiAVObject *);
};
class TES {
public:
  NiAVObject *Pick(bhkPickData &);
};
struct CollisionGroups {
  char filterState[0x1c];
  unsigned nextGroup;
  unsigned Acquire() {
    nextGroup = (nextGroup + 1) & 0xffff;
    if (!nextGroup)
      nextGroup = 10;
    return nextGroup;
  }
};
extern CollisionGroups *DAT_1458e0ad8;
extern TES *tes_f;
// src: PC_PDB_2019 0x1410b8e40
bool CalculateLOSInternal(Actor *apActor, const NiPoint3 &arStartLocation,
                          const NiPoint3 &arEndLocation,
                          unsigned __int64 auiLayerFlags,
                          NiPoint3 *apHitLocation, TESObjectREFR **apRefHit,
                          float *apDistanceFraction) {
  bhkPickData pickData;
  hknpClosestHitCollector collector;
  pickData.pnpCollector = &collector;
  pickData.eCollectorType = 1;
  unsigned group =
      apActor ? apActor->GetCurrentCollisionGroup() : DAT_1458e0ad8->Acquire();
  pickData.npCastQuery.m_filterData.m_collisionFilterInfo = group << 16;
  pickData.SetStartEnd(arStartLocation, arEndLocation);
  pickData.CustomCollideLayers = auiLayerFlags;
  NiAVObject *hit = tes_f->Pick(pickData);
  if (hit) {
    if (apRefHit)
      *apRefHit = TESObjectREFR::FindReferenceFor3D(hit);
    if (apHitLocation) {
      NiPoint3 d = arEndLocation - arStartLocation;
      *apHitLocation = arStartLocation + (d * pickData.GetHitFraction());
    }
    if (apDistanceFraction)
      *apDistanceFraction = pickData.GetHitFraction();
  }
  return !hit;
}
}   // namespace f4m_1410b8e40
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1410b91f0
// CalculateAnticipatedPathLocation   combatutilities.cpp:1607
namespace f4m_1410b9200 {
// src: PDB 1.10.155 (the function's name and parameter names; class, member, method and parameter names, layouts)


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (members, the copy constructor and assignment it declares, operator+=)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3& operator+=(const NiPoint3& pt)
    {
        x += pt.x;
        y += pt.y;
        z += pt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (base, constructors, the conversion to __m128, operator-); a point held in one SSE register,
// 16-byte aligned, as its size and the game's aligned copies show
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
};

// src: PDB 1.10.155 (DecRefCount): the low ten bits of the count word are the references, which the game's own copy
// of DecRefCount (0x14000aa20) tests
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, the conversion)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, GetPtr, operator->)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

// src: PDB 1.10.155 (the virtual destructor)
struct IMovementInterface
{
    virtual ~IMovementInterface();
};

class BSPathingRequest;
class BSPathingSolution;

// src: PDB 1.10.155 (base, virtual slots 0-11, QClassType)
class IMovementQueryPathFollowing : public IMovementInterface
{
public:
    virtual bool QLastGoalReached() const = 0;
    virtual bool QLastPathInterrupted() const = 0;
    virtual float QCurrentPathParameter() const = 0;
    virtual bool IsPathing() const = 0;
    virtual bool IsMoving() const = 0;
    virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&) const = 0;
    virtual bool GetCurrentPath(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&) const = 0;
    virtual bool GetCurrentGoalAndRadius(NiPoint3&, float&) const = 0;
    virtual bool GetDistanceToCurrentGoal(float&) const = 0;
    virtual bool HasCurrentGoalAngle() const;
    virtual bool CalculateAnticipatedLocation(float, NiPoint3&) const;

    // IMovementQueryPathFollowing::TypeString (src: PDB 1.10.155), the name the interface is registered under, which
    // the shared map does not name: read through its placeholder
    static const BSFixedString& QClassType();
};

extern const BSFixedString IMovementQueryPathFollowing_TypeString;

inline const BSFixedString& IMovementQueryPathFollowing::QClassType()
{
    return IMovementQueryPathFollowing_TypeString;
}

// src: PDB 1.10.155 (virtual slots 0-4)
class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface&) = 0;
    virtual IMovementInterface* GetInterface(const BSFixedString&) = 0;
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const = 0;
    virtual void UnregisterInterface(const BSFixedString&) = 0;
};

// src: PDB 1.10.155 (base, the overrides of slots 1-4, the GetInterface member template): an interface is looked up
// by the name its class registers it under
class MovementControllerAI : public IMovementControllerRegisterInterface
{
public:
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface&);
    virtual IMovementInterface* GetInterface(const BSFixedString&);
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const;
    virtual void UnregisterInterface(const BSFixedString&);

    template <class T>
    T* GetInterface()
    {
        return static_cast<T*>(GetInterface(T::QClassType()));
    }
};

// src: PDB 1.10.155 (base)
class MovementControllerNPC : public MovementControllerAI
{
};

// src: PDB 1.10.155 (members)
struct OBJ_REFR
{
    NiPoint3A Angle;     // 00
    NiPoint3A Location;  // 10
    uint8_t unknown020[0x10];
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (bases, member)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unknown030[0x90];
    OBJ_REFR data;  // C0
};

// src: PDB 1.10.155 (GetMount, IsMobile, QMovementControllerNPC)
class Actor : public TESObjectREFR
{
public:
    bool GetMount(NiPointer<Actor>&) const;
    bool IsMobile() const;
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
};

// src: PC_PDB_2019 0x1410b91a0 (function name, parameter name); src: PDB 1.10.155 (local name)
// The actor that moves for this one: its mount while it rides, else itself.
static Actor* GetControllingActor(Actor* apActor)
{
    NiPointer<Actor> spmount;
    return (apActor && apActor->GetMount(spmount)) ? spmount : apActor;
}

// CalculateAnticipatedPathLocation (src: PDB 1.10.155; file-static in the original, which the shared map does not
// name). Where the actor is expected to be after afTime along the path it follows: asks the path-following interface
// of the moving actor (its mount while it rides); a rider's location is the mount's, moved by the rider's offset from
// the mount.
bool CalculateAnticipatedPathLocation_f(Actor* apActor, float afTime, NiPoint3& arLocation)
{
    bool bResult = false;
    Actor* pActor = GetControllingActor(apActor);
    if (pActor && pActor->IsMobile() && pActor->QMovementControllerNPC().GetPtr())
    {
        IMovementQueryPathFollowing* pPathFollowing =
            pActor->QMovementControllerNPC()->GetInterface<IMovementQueryPathFollowing>();
        if (pPathFollowing && pPathFollowing->CalculateAnticipatedLocation(afTime, arLocation))
        {
            bResult = true;
            if (apActor != pActor)
                arLocation += apActor->data.Location - pActor->data.Location;
        }
    }
    return bResult;
}
}   // namespace f4m_1410b9200

// @f4 0x1410bc5a0
// CombatNavmeshUtilities::CheckNavmeshLineOfSight<CombatNavmeshUtilities::CheckNavmeshLineOfSightFilter>   combatutilities.cpp:1917
namespace f4m_1410bc5b0 {
// The engine's reference-counted fixed string. The shared headers do not define it yet, so this
// stand-in carries the size the original's temporary occupies; its contents are opaque.
class BSFixedString;

void BSPathingLocation_dtor(BSFixedString* str);

class BSFixedString {
public:
    ~BSFixedString() { BSPathingLocation_dtor(this); }

    void* data;
    uint8_t unk_08[0x30];
};

// True when the name is well formed enough to look up.
bool BSPathingLocation_ResolveNavMeshInfo(const BSFixedString& name);
bool BSPathingLocation_HasNavMeshData(const BSFixedString& name);
// Resolves the name through the table; writes the lookup record and reports success.
bool CombatNavmeshUtilities_CheckNavmeshLineOfSight(const BSFixedString& name, void* table, void* result, void* context);
// Text behind a stored string handle.
const char* BSNavmesh_QNavmeshInfo(void* data);
// Builds the display string for one lookup record.
BSFixedString BSPathingLocation_ctor(const void* source, const char* text, uint16_t index);
// Assigns one fixed string to another.
void BSPathingLocation_op_assign(BSFixedString* dest, const BSFixedString& source);

// CombatNavmeshUtilities_CheckNavmeshLineOfSight_2
bool CombatNavmeshUtilities_CheckNavmeshLineOfSight_2(BSFixedString* name, void* table, BSFixedString* out, void* context)
{
    if (BSPathingLocation_ResolveNavMeshInfo(*name) && BSPathingLocation_HasNavMeshData(*name)) {
        struct LookupResult {
            void* data;
            uint16_t count;
            uint8_t pad[0x0E];
            void* source;
            uint8_t tail[0x08];
        } result;

        bool found = CombatNavmeshUtilities_CheckNavmeshLineOfSight(*name, table, &result, context);
        const char* text = BSNavmesh_QNavmeshInfo(result.data);
        BSPathingLocation_op_assign(out, BSPathingLocation_ctor(&result.source, text, result.count));
        return found;
    }
    BSPathingLocation_op_assign(out, *name);
    return false;
}
}   // namespace f4m_1410bc5b0

// @f4 0x1410bc750
// CombatNavmeshUtilities::CheckNavmeshLineOfSight<CombatNavmeshUtilities::CheckPathingLineOfSightFilter>   combatutilities.cpp:1917
namespace f4m_1410bc760 {
// The engine's reference-counted fixed string. The shared headers do not define it yet, so this
// stand-in carries the size the original's temporary occupies; its contents are opaque.
class BSFixedString;

void BSPathingLocation_dtor(BSFixedString* str);

class BSFixedString {
public:
    ~BSFixedString() { BSPathingLocation_dtor(this); }

    void* data;
    uint8_t unk_08[0x30];
};

// True when the name is well formed enough to look up.
bool BSPathingLocation_ResolveNavMeshInfo(const BSFixedString& name);
bool BSPathingLocation_HasNavMeshData(const BSFixedString& name);
// Resolves the name through the table; writes the lookup record and reports success.
bool CombatNavmeshUtilities_CheckNavmeshLineOfSight_3(const BSFixedString& name, void* table, void* result, void* context);
// Text behind a stored string handle.
const char* BSNavmesh_QNavmeshInfo(void* data);
// Builds the display string for one lookup record.
BSFixedString BSPathingLocation_ctor(const void* source, const char* text, uint16_t index);
// Assigns one fixed string to another.
void BSPathingLocation_op_assign(BSFixedString* dest, const BSFixedString& source);

// CombatNavmeshUtilities_CheckNavmeshLineOfSight_4
bool CombatNavmeshUtilities_CheckNavmeshLineOfSight_4(BSFixedString* name, void* table, BSFixedString* out, void* context)
{
    if (BSPathingLocation_ResolveNavMeshInfo(*name) && BSPathingLocation_HasNavMeshData(*name)) {
        struct LookupResult {
            void* data;
            uint16_t count;
            uint8_t pad[0x0E];
            void* source;
            uint8_t tail[0x08];
        } result;

        bool found = CombatNavmeshUtilities_CheckNavmeshLineOfSight_3(*name, table, &result, context);
        const char* text = BSNavmesh_QNavmeshInfo(result.data);
        BSPathingLocation_op_assign(out, BSPathingLocation_ctor(&result.source, text, result.count));
        return found;
    }
    BSPathingLocation_op_assign(out, *name);
    return false;
}

}   // namespace f4m_1410bc760

// @f4 0x1410bd650
// StaticAvoidNodeManager::ForEachAvoidNode<<lambda_5d91e673d4412315e166372c5120cd5b> >   staticavoidnodemanager.h:136
namespace f4m_1410bd660 {
// StaticAvoidNodeManager::ForEachAvoidNode<<lambda_5d91e673d4412315e1...> >
// src: PC_PDB_2019 0x1410bd660
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct Lambda_1410bd660 { void* pCapture; };

template <class F> struct MapVisitor_1410bd660
{
    BSContainer::ForEachResult* peResult;
    F* pFunctor;
};

class AvoidNodeMap_1410bd660
{
public:
    unsigned int size() const { return uiSize - uiFree; }
    void BSTScatterTableBase_ForEachImpl(MapVisitor_1410bd660<Lambda_1410bd660>& arVisitor); // BSTScatterTableBase<...StaticAvoidNodeArray*...>::ForEach
    unsigned int pad00;
    unsigned int uiSize;   // +0x04
    unsigned int uiFree;   // +0x08
    char pad0c[0x1c];
};

class StaticAvoidNodeManager
{
public:
    char pad00[0x20];
    AvoidNodeMap_1410bd660 kAvoidNodes; // +0x20
    BSSpinLock kLock;                   // +0x48
    template <class F> BSContainer::ForEachResult ForEachAvoidNode(F& aFunctor);
};

template <class F> BSContainer::ForEachResult StaticAvoidNodeManager::ForEachAvoidNode(F& aFunctor)
{
    BSContainer::ForEachResult eresult = BSContainer::kContinue;
    if (kAvoidNodes.size())
    {
        BSAutoLock<BSSpinLock> kLocker(kLock);
        MapVisitor_1410bd660<F> kVisitor = { &eresult, &aFunctor };
        kAvoidNodes.BSTScatterTableBase_ForEachImpl(kVisitor);
    }
    return eresult;
}

template BSContainer::ForEachResult StaticAvoidNodeManager::ForEachAvoidNode<Lambda_1410bd660>(Lambda_1410bd660&);
}   // namespace f4m_1410bd660

// @f4 0x1410bd7d0
// AIProcess::ForEachEquippedItem<<lambda_287b762c5922e02e9a820989ac8f86ab> >   aiprocess.h:1423
namespace f4m_1410bd7e0 {
// AIProcess_ForEachEquippedItem: under the owner's spin lock, hands the owner's container and the visitor to BSTArray_ForEach and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Owner;
class Container;

class Visitor;

BSSpinLock* AIProcess_GetEquippedItemArrayLock(Owner* owner);
Container* AIProcess_GetEquippedItemArray(Owner* owner);
uint32_t BSTArray_ForEach(Container* container, Visitor& visitor);

uint32_t AIProcess_ForEachEquippedItem(Owner* owner, Visitor& visitor)
{
    AutoLock guard(AIProcess_GetEquippedItemArrayLock(owner));
    Container* container = AIProcess_GetEquippedItemArray(owner);
    uint32_t result;
    if (container)
    {
        result = BSTArray_ForEach(container, visitor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace f4m_1410bd7e0

// @f4 0x1410bd860
// AIProcess::ForEachEquippedItem<<lambda_3a5c52fbee94af996709c5742eba377f> >   aiprocess.h:1423
namespace f4m_1410bd870 {
// AIProcess_ForEachEquippedItem_2: under the owner's spin lock, hands the owner's container and the visitor to BSTArray_ForEach_2 and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Owner;
class Container;

class Visitor;

BSSpinLock* AIProcess_GetEquippedItemArrayLock(Owner* owner);
Container* AIProcess_GetEquippedItemArray(Owner* owner);
uint32_t BSTArray_ForEach_2(Container* container, Visitor& visitor);

uint32_t AIProcess_ForEachEquippedItem_2(Owner* owner, Visitor& visitor)
{
    AutoLock guard(AIProcess_GetEquippedItemArrayLock(owner));
    Container* container = AIProcess_GetEquippedItemArray(owner);
    uint32_t result;
    if (container)
    {
        result = BSTArray_ForEach_2(container, visitor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace f4m_1410bd870

// @f4 0x1410bd8f0
// AIProcess::ForEachEquippedItem<<lambda_584bb344bd306e0634d9fe79d95a03a5> >   aiprocess.h:1423
namespace f4m_1410bd900 {
// AIProcess_ForEachEquippedItem_3: under the owner's spin lock, hands the owner's container and the visitor to BSTArray_ForEach_3 and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Owner;
class Container;

class Visitor;

BSSpinLock* AIProcess_GetEquippedItemArrayLock(Owner* owner);
Container* AIProcess_GetEquippedItemArray(Owner* owner);
uint32_t BSTArray_ForEach_3(Container* container, Visitor& visitor);

uint32_t AIProcess_ForEachEquippedItem_3(Owner* owner, Visitor& visitor)
{
    AutoLock guard(AIProcess_GetEquippedItemArrayLock(owner));
    Container* container = AIProcess_GetEquippedItemArray(owner);
    uint32_t result;
    if (container)
    {
        result = BSTArray_ForEach_3(container, visitor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace f4m_1410bd900

// @f4 0x1410bd980
// AIProcess::ForEachEquippedItem<<lambda_7b4684cb443d48123d51b0e9360ee28a> >   aiprocess.h:1438
namespace f4m_1410bd990 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        T& operator*() const { return *pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        T* pEntry;
    };
    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size); }
    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (T& rElement : *this) {
            eResult = arFunctor(rElement);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

class TESForm {
public:
    uint8_t auiData00[0x1A];
    uint8_t ucFormType;  // +0x1A
};

class Unknown1410bd990Form : public TESForm {
public:
    uint8_t auiData1B[0x2CF - 0x1B];
    int8_t cData2CF;  // +0x2CF
};

class EquippedItem {
public:
    TESForm* pObject;
    uint8_t auiData08[0x18];
    void* pData;  // +0x20
};

struct Unknown1410bd990Lambda {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        bool*& rpbFound = *ppbFound;
        int iValue = static_cast<const Unknown1410bd990Form*>(arItem.pObject)->cData2CF;
        bool bFound = false;
        if (iValue >= -1 && iValue <= 6)
            bFound = true;
        *rpbFound = bFound;
        return *rpbFound ? BSContainer::kStop : BSContainer::kContinue;
    }

    bool** ppbFound;
};

class AIProcess {
public:
    BSSpinLock* AIProcess_GetEquippedItemArrayLock() const;
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* AIProcess_GetEquippedItemArray() const;

    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
};

// src: PC_PDB_2019 0x1410bd990
template <>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<Unknown1410bd990Lambda>(unsigned char aeFormType, const Unknown1410bd990Lambda& arFunctor) const
{
    BSAutoLock<BSSpinLock> kAutoLock(AIProcess_GetEquippedItemArrayLock());
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* pArray = AIProcess_GetEquippedItemArray();
    if (pArray) {
        return pArray->ForEach([&](EquippedItem& arItem) -> BSContainer::ForEachResult {
            return arItem.pObject->ucFormType == aeFormType ? arFunctor(arItem) : BSContainer::kContinue;
        });
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1410bd990

// @f4 0x1410bda80
// AIProcess::ForEachEquippedItem<<lambda_a25b16e56295beacef63de50d6f28608> >   aiprocess.h:1423
namespace f4m_1410bda90 {
// AIProcess_ForEachEquippedItem_4: under the owner's spin lock, hands the owner's container and the visitor to BSTArray_ForEach_4 and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Owner;
class Container;

class Visitor;

BSSpinLock* AIProcess_GetEquippedItemArrayLock(Owner* owner);
Container* AIProcess_GetEquippedItemArray(Owner* owner);
uint32_t BSTArray_ForEach_4(Container* container, Visitor& visitor);

uint32_t AIProcess_ForEachEquippedItem_4(Owner* owner, Visitor& visitor)
{
    AutoLock guard(AIProcess_GetEquippedItemArrayLock(owner));
    Container* container = AIProcess_GetEquippedItemArray(owner);
    uint32_t result;
    if (container)
    {
        result = BSTArray_ForEach_4(container, visitor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace f4m_1410bda90

// @f4 0x1410bdba0
// AIProcess::ForEachEquippedItem<<lambda_a35ff2381ec431436a9332e37295a2b9> >   aiprocess.h:1438
namespace f4m_1410bdbb0 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        T& operator*() const { return *pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        T* pEntry;
    };
    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size); }
    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (T& rElement : *this) {
            eResult = arFunctor(rElement);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

class TESForm {
public:
    uint8_t auiData00[0x1A];
    uint8_t ucFormType;  // +0x1A
};

class Unknown1410bdbb0Form : public TESForm {
public:
    uint8_t auiData1B[0x2CF - 0x1B];
    int8_t cData2CF;  // +0x2CF
};

class EquippedItem {
public:
    TESForm* pObject;
    uint8_t auiData08[0x18];
    void* pData;  // +0x20
};

struct Unknown1410bdbb0Lambda {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        bool*& rpbFound = *ppbFound;
        uint8_t ucValue = static_cast<const Unknown1410bdbb0Form*>(arItem.pObject)->cData2CF;
        *rpbFound = ucValue >= 7 && ucValue <= 9;
        return *rpbFound ? BSContainer::kStop : BSContainer::kContinue;
    }

    bool** ppbFound;
};

class AIProcess {
public:
    BSSpinLock* AIProcess_GetEquippedItemArrayLock() const;
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* AIProcess_GetEquippedItemArray() const;

    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
};

// src: PC_PDB_2019 0x1410bdbb0
template <>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<Unknown1410bdbb0Lambda>(unsigned char aeFormType, const Unknown1410bdbb0Lambda& arFunctor) const
{
    BSAutoLock<BSSpinLock> kAutoLock(AIProcess_GetEquippedItemArrayLock());
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* pArray = AIProcess_GetEquippedItemArray();
    if (pArray) {
        return pArray->ForEach([&](EquippedItem& arItem) -> BSContainer::ForEachResult {
            return arItem.pObject->ucFormType == aeFormType ? arFunctor(arItem) : BSContainer::kContinue;
        });
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1410bdbb0

// @f4 0x1410bdca0
// AIProcess::ForEachEquippedItem<<lambda_dc037346d000907cf53285b08436038d> >   aiprocess.h:1423
namespace f4m_1410bdcb0 {
// AIProcess_ForEachEquippedItem_5: under the owner's spin lock, hands the owner's container and the visitor to BSTArray_ForEach_5 and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Owner;
class Container;

class Visitor;

BSSpinLock* AIProcess_GetEquippedItemArrayLock(Owner* owner);
Container* AIProcess_GetEquippedItemArray(Owner* owner);
uint32_t BSTArray_ForEach_5(Container* container, Visitor& visitor);

uint32_t AIProcess_ForEachEquippedItem_5(Owner* owner, Visitor& visitor)
{
    AutoLock guard(AIProcess_GetEquippedItemArrayLock(owner));
    Container* container = AIProcess_GetEquippedItemArray(owner);
    uint32_t result;
    if (container)
    {
        result = BSTArray_ForEach_5(container, visitor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace f4m_1410bdcb0

// @f4 0x1410bddc0
// AIProcess::ForEachEquippedItem<CheckMagicFunctor>   aiprocess.h:1416
namespace f4m_1410bddd0 {
// AIProcess_ForEachEquippedItem_6: under the owner's spin lock, hands the owner's container and the visitor to BSTArray_ForEach_6 and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Owner;
class Container;

class Visitor;

BSSpinLock* AIProcess_GetEquippedItemArrayLock(Owner* owner);
Container* AIProcess_GetEquippedItemArray(Owner* owner);
uint32_t BSTArray_ForEach_6(Container* container, Visitor& visitor);

uint32_t AIProcess_ForEachEquippedItem_6(Owner* owner, Visitor& visitor)
{
    AutoLock guard(AIProcess_GetEquippedItemArrayLock(owner));
    Container* container = AIProcess_GetEquippedItemArray(owner);
    uint32_t result;
    if (container)
    {
        result = BSTArray_ForEach_6(container, visitor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace f4m_1410bddd0

// @f4 0x142abb420
// `dynamic initializer for 'bDebugCombatLOS''   combatutilities.cpp:119
namespace f4m_142abb430 {
// src: PC_PDB_2019 0x142abb430: bDebugCombatLOS. One definition, two functions: its dynamic initializer 0x142abb430 and its atexit
// destructor 0x142beb0f0.
SettingT<INISettingCollection> bDebugCombatLOS("bDebugCombatLOS:Combat", false);
}   // namespace f4m_142abb430

// @f4 0x142abb480
// `dynamic initializer for 'bDebugCombatProjectileLOS''   combatutilities.cpp:120
namespace f4m_142abb490 {
// src: PC_PDB_2019 0x142abb490: bDebugCombatProjectileLOS. One definition, two functions: its dynamic initializer 0x142abb490 and its atexit
// destructor 0x142beb130.
SettingT<INISettingCollection> bDebugCombatProjectileLOS("bDebugCombatProjectileLOS:Combat", false);
}   // namespace f4m_142abb490

// @f4 0x142abb4e0
// `dynamic initializer for 'bDebugCombatTextColorDark''   combatutilities.cpp:116
namespace f4m_142abb4f0 {
// src: PC_PDB_2019 0x142abb4f0: bDebugCombatTextColorDark. One definition, two functions: its dynamic initializer 0x142abb4f0 and its atexit
// destructor 0x142beb170.
SettingT<INISettingCollection> bDebugCombatTextColorDark("bDebugCombatTextColorDark:Combat", false);
}   // namespace f4m_142abb4f0

// @f4 0x142abb560
// `dynamic initializer for 'fDebugCombatProjectileLOSTime''   combatutilities.cpp:121
namespace f4m_142abb570 {
// src: PC_PDB_2019 0x142abb570: fDebugCombatProjectileLOSTime. One definition, two functions: its dynamic initializer 0x142abb570 and its atexit
// destructor 0x142beb1b0.
SettingT<INISettingCollection> fDebugCombatProjectileLOSTime("fDebugCombatProjectileLOSTime:Combat", 5.0f);
}   // namespace f4m_142abb570

// @f4 0x142abb6f0
// `dynamic initializer for 'fMountedAttackRangeMultiplier''   combatutilities.cpp:122
namespace f4m_142abb700 {
// src: PC_PDB_2019 0x142abb700: fMountedAttackRangeMultiplier. One definition, two functions: its dynamic initializer 0x142abb700 and its atexit
// destructor 0x142beb270.
SettingT<INISettingCollection> fMountedAttackRangeMultiplier("fMountedAttackRangeMultiplier:Combat", 1.1f);
}   // namespace f4m_142abb700

// @f4 0x142beb0e0
// `dynamic atexit destructor for 'bDebugCombatLOS''
namespace f4m_142beb0f0 {
// src: PC_PDB_2019 0x142abb430: bDebugCombatLOS. One definition, two functions: its dynamic initializer 0x142abb430 and its atexit
// destructor 0x142beb0f0.
SettingT<INISettingCollection> bDebugCombatLOS("bDebugCombatLOS:Combat", false);
}   // namespace f4m_142beb0f0

// @f4 0x142beb120
// `dynamic atexit destructor for 'bDebugCombatProjectileLOS''
namespace f4m_142beb130 {
// src: PC_PDB_2019 0x142abb490: bDebugCombatProjectileLOS. One definition, two functions: its dynamic initializer 0x142abb490 and its atexit
// destructor 0x142beb130.
SettingT<INISettingCollection> bDebugCombatProjectileLOS("bDebugCombatProjectileLOS:Combat", false);
}   // namespace f4m_142beb130

// @f4 0x142beb160
// `dynamic atexit destructor for 'bDebugCombatTextColorDark''
namespace f4m_142beb170 {
// src: PC_PDB_2019 0x142abb4f0: bDebugCombatTextColorDark. One definition, two functions: its dynamic initializer 0x142abb4f0 and its atexit
// destructor 0x142beb170.
SettingT<INISettingCollection> bDebugCombatTextColorDark("bDebugCombatTextColorDark:Combat", false);
}   // namespace f4m_142beb170

// @f4 0x142beb1a0
// `dynamic atexit destructor for 'fDebugCombatProjectileLOSTime''
namespace f4m_142beb1b0 {
// src: PC_PDB_2019 0x142abb570: fDebugCombatProjectileLOSTime. One definition, two functions: its dynamic initializer 0x142abb570 and its atexit
// destructor 0x142beb1b0.
SettingT<INISettingCollection> fDebugCombatProjectileLOSTime("fDebugCombatProjectileLOSTime:Combat", 5.0f);
}   // namespace f4m_142beb1b0

// @f4 0x142beb1e0
// `dynamic atexit destructor for 'fDebugCombatTextSize''
namespace f4m_142beb1f0 {
// src: PC_PDB_2019 0x142abb5e0: fDebugCombatTextSize. One definition, two functions: its dynamic initializer 0x142abb5e0 and its atexit
// destructor 0x142beb1f0.
SettingT<INISettingCollection> fDebugCombatTextSize("fDebugCombatTextSize:Combat", 0.5f);
}   // namespace f4m_142beb1f0

// @f4 0x142beb220
// `dynamic atexit destructor for 'fLowPerfCombatantVoiceDistance''
namespace f4m_142beb230 {
// src: PC_PDB_2019 0x142abb650: fLowPerfCombatantVoiceDistance. One definition, two functions: its dynamic initializer 0x142abb650 and its atexit
// destructor 0x142beb230.
SettingT<INISettingCollection> fLowPerfCombatantVoiceDistance("fLowPerfCombatantVoiceDistance", 1000.0f);
}   // namespace f4m_142beb230

// @f4 0x142beb260
// `dynamic atexit destructor for 'fMountedAttackRangeMultiplier''
namespace f4m_142beb270 {
// src: PC_PDB_2019 0x142abb700: fMountedAttackRangeMultiplier. One definition, two functions: its dynamic initializer 0x142abb700 and its atexit
// destructor 0x142beb270.
SettingT<INISettingCollection> fMountedAttackRangeMultiplier("fMountedAttackRangeMultiplier:Combat", 1.1f);
}   // namespace f4m_142beb270
