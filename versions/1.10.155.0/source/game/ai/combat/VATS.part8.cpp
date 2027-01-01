#include "f4_common.h"
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "Actor.h"
#include "AIProcess.h"
#include "BSIntrusiveRefCounted.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "hkcdRay.h"
#include "havok_base.h"
#include "BSPathingLocation.h"
#include "NiTransform.h"

// @f4 0x140fec3a0
// VATSCameraContext::InitializeCamera   vats.cpp:821
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140fec3b0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedPtr;
class BGSEquipIndex {
  public:
    unsigned uiIndex;
};
class NiAVObject {};
class NiNode : public NiAVObject {};
class BGSBodyPart {
  public:
    BSFixedString NodeName;
    BSFixedString TargetName;
};
template <class T> class NiPointer {
  public:
    T* m_pObject;
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

class BGSBodyPartData;
class BGSCameraShot;
class BGSCameraPath {
  public:
    bool GetZoomDefault();
};
class BGSSynchronizedAnimationManager;

// The camera path query returns a Boolean that guards the zoom timer update.
extern bool BGSCameraPath_GetZoomShotList(BGSCameraPath* self);
extern void UIUtils_PlayMenuSound(const char* apSoundName); // UIUtils::PlayMenuSound
extern NiNode* AIProcess_GetWeaponBone(AIProcess* self, const Actor& arActor, const BipedPtr& aspBiped,
                             BGSEquipIndex aEquipIndex);
extern BGSBodyPartData* Actor_GetBodyPartData(const Actor* self); // Actor::GetBodyPartData
// The limb selector and action enum are both passed as 32-bit integers.
extern BGSBodyPart* BGSBodyPartData_GetBodyPart(const BGSBodyPartData* self, int aType);
extern NiAVObject* BSUtilities_GetObjectByName(NiAVObject* apScene, const BSFixedString& aName, bool bTestScenegraph,
                                 bool abDefer);
extern bool ActionPoints_IsMeleeAttackAction(int aeAction);           // ActionPoints::IsMeleeAttackAction
extern NiAVObject* AIProcess_GetTorsoNode(AIProcess* self); // AIProcess::GetTorsoNode
extern NiAVObject* BGSCameraShot_GetLocationNode(const BGSCameraShot* self);
extern NiAVObject* BGSCameraShot_GetTargetNode(const BGSCameraShot* self);
template <class T> class BGSObjectInstanceT;
class TESObjectWEAP;
// Both member calls take their return slot after the object. The scene lookup takes a handle copy by address.
extern RefHandle* BGSSynchronizedAnimationManager_GetLeadForSceneContaining(const BGSSynchronizedAnimationManager* self, RefHandle* out, RefHandle* ahCompare);
// GetWeaponEquipIndex returns the address of the index read by GetWeaponBone.
extern BGSEquipIndex* Actor_GetWeaponEquipIndex(const Actor* self, BGSEquipIndex* out,
                                    const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
extern BGSSynchronizedAnimationManager* DAT_1459d7608;
class VATS {
  public:
    unsigned char pad_0000[0xc0];
    float fVATSPlaybackTimer;
};
extern VATS* DAT_1458e2a30;
extern float DAT_143726b88;

class TBO_InstanceData : public BSIntrusiveRefCounted {
  public:
    virtual ~TBO_InstanceData();
};
class BGSObjectInstance {
  public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    ~BGSObjectInstance() {
        TBO_InstanceData* p = spInstanceData;
        if (p) {
            long count = _InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount));
            if (!count)
                delete p;
        }
    }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};
// Construct an empty object instance for the equipment lookup.
extern void BGSObjectInstance_ctor(BGSObjectInstance* self, TESForm* apObject, TBO_InstanceData* apData);

// TESObjectREFR virtual slots: 0x458 is Get3D(bool), 0x460 is Get3D(). Actor slot 0x510 returns the biped smart
// pointer.
struct RefSlots {
    unsigned char pad_0000[0x458];
    NiAVObject* (*Get3DFlag)(TESObjectREFR* self, bool abFirstPerson);
    NiAVObject* (*Get3D)(TESObjectREFR* self);
    unsigned char pad_0468[0x510 - 0x468];
    const BipedPtr& (*GetBiped)(Actor* self);
};
static inline const RefSlots* Slots(const TESObjectREFR* ref) {
    return *reinterpret_cast<const RefSlots* const*>(ref);
}

struct HitData {
    unsigned char pad_0000[0xc4];
    unsigned uiFlags;
    bool TestFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
};
class VATSCommand : public BSIntrusiveRefCounted {
  public:
    int eAction;
    RefHandle hTarget;
    int eLimb;
    NiPointer<NiAVObject> spAimAtObj;
    unsigned char pad_0018[8];
    HitData hitData;
};
class BGSCameraShot {
  public:
    enum CAM_USER : int;
    bool IsInitialized() const;
    void InitCamera(TESObjectREFR* apAttackerRef, TESObjectREFR* apTargetRef, float afPlaybackTimer,
                    CAM_USER aeCamUser, float afTargetOffscreenBorder, float afTargetOffscreenSpring);
    void SetCameraLocation(NiAVObject* apLocation);
    void SetCameraTarget(NiAVObject* apTarget);
    unsigned char pad_0000[0x60];
    struct CAMERA_SHOT_DATA {
        int eCameraAction;
        int eLocation;
        int eTarget;
        unsigned iFlags;
        bool TestFlag(unsigned bit) const { return ((iFlags >> bit) & 1) != 0; }
        bool UseWeaponBone() const { return !TestFlag(2); }
        float fPlayerTimeMult, fTargetTimeMult, fGlobalTimeMult, fMaxTime, fMinTime;
    } Data;
};
class Projectile : public TESObjectREFR {
  public:
    void TurnOffParticles(bool abDetach);
    void TurnOffTracer();
    unsigned char pad_0110[0x260 - 0x110];
    unsigned __int64 uiFlags;
    bool TestFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
};

class VATSCameraContext {
  public:
    BGSCameraPath* pForceCameraPath;
    BGSCameraPath* pCameraPath;
    BSSimpleList<BGSCameraShot*>* pCameraList;
    BGSCameraShot* pCamera;
    unsigned char pad_0020[0x48 - 0x20];
    float fCameraTimer, fCameraMinTimer, fDynamicCamCutTime, fDynamicCamShotTimer, fDynamicCamActionTime;
    float fDynamicCamIntroTime, fDynamicCamOutroTime, fNextHitFrameSec;
    bool bAdvanceCameraShot, bHasFollowCamera, bHasHitCamera, bDynamicCameraTimes, bCalculateHitFrame;
    bool bForce1stPerson, bCameraPathFinished;
    NiPoint3 DollyStartingPos;
    float fDollyStartTime, fDollyPercentage, fDollyTime;
    bool bDollyToNewPos, bPlayCameraZoomSounds;

    void StartCameraImagespaceMod();
    void InitializeCamera(const VATSCommand& arCommand, const NiPointer<Actor>& aspVATSAttacker,
                          const NiPointer<TESObjectREFR>& aspVATSTarget,
                          const NiPointer<Projectile>& aspFirstProjectile,
                          const NiPointer<Projectile>& aspLastProjectile);
};

// src: PC_PDB_2019 0x140fec3b0
void VATSCameraContext::InitializeCamera(const VATSCommand& arCommand, const NiPointer<Actor>& aspVATSAttacker,
                                         const NiPointer<TESObjectREFR>& aspVATSTarget,
                                         const NiPointer<Projectile>& aspFirstProjectile,
                                         const NiPointer<Projectile>& aspLastProjectile) {
    if (!pCameraPath || !pCamera || pCamera->IsInitialized())
        return;
    int eLocation = pCamera->Data.eLocation;
    if (eLocation == 3) {
        RefHandle hlead;
        RefHandle hTarget = arCommand.hTarget;
        BGSSynchronizedAnimationManager_GetLeadForSceneContaining(DAT_1459d7608, &hlead, &hTarget);
        eLocation = hlead == arCommand.hTarget ? 2 : 0;
    }
    pCamera->InitCamera(aspVATSAttacker.m_pObject, aspVATSTarget.m_pObject, DAT_1458e2a30->fVATSPlaybackTimer,
                        static_cast<BGSCameraShot::CAM_USER>(1), 0.0f, 0.0f);
    DollyStartingPos = NiPoint3::ZERO;
    fDollyStartTime = -1.0f;
    fDollyPercentage = 0.0f;
    fDollyTime = 0.0f;
    bDollyToNewPos = false;
    if (pCameraPath->GetZoomDefault()) {
        bDollyToNewPos = true;
        fDollyTime = DAT_143726b88;
    } else if (BGSCameraPath_GetZoomShotList(pCameraPath) && pCamera->Data.eCameraAction == 3) {
        bDollyToNewPos = true;
        float fTime = pCamera->Data.fMinTime;
        fDollyTime = fTime > 0.0f ? fTime : DAT_143726b88;
    }
    if (!bPlayCameraZoomSounds && pCamera->Data.eCameraAction == 2 &&
        (arCommand.hitData.TestFlag(3) || arCommand.hitData.TestFlag(4) || arCommand.hitData.TestFlag(5))) {
        bPlayCameraZoomSounds = true;
        UIUtils_PlayMenuSound("UIVATSCameraIn");
    } else if (bPlayCameraZoomSounds && pCamera->Data.eCameraAction != 2) {
        bPlayCameraZoomSounds = false;
        UIUtils_PlayMenuSound("UIVATSCameraOut");
    }

    Actor* pAttacker = aspVATSAttacker.m_pObject;
    NiAVObject* pRoot = Slots(pAttacker)->Get3DFlag(pAttacker, 0);
    NiAVObject *pWeaponBone = 0, *pTarget3D = 0, *pAim = 0;
    if (pCamera->Data.UseWeaponBone()) {
        BGSObjectInstanceT<TESObjectWEAP> kWeapon;
        BGSObjectInstance_ctor(&kWeapon, 0, 0);
        AIProcess* pProcess = aspVATSAttacker->pCurrentProcess;
        Actor* pActor = aspVATSAttacker;
        BGSEquipIndex uiEquip;
        BGSEquipIndex* pIndex = Actor_GetWeaponEquipIndex(pActor, &uiEquip, kWeapon);
        const BipedPtr& biped = Slots(pActor)->GetBiped(pActor);
        pWeaponBone = AIProcess_GetWeaponBone(pProcess, *pActor, biped, *pIndex);
    }
    BGSBodyPartData* pPartData = Actor_GetBodyPartData(aspVATSAttacker.m_pObject);
    if (pPartData) {
        BGSBodyPart* pPart = BGSBodyPartData_GetBodyPart(pPartData, 0);
        if (pPart)
            pRoot = BSUtilities_GetObjectByName(pRoot, pPart->TargetName, true, true);
    }
    TESObjectREFR* pTarget = aspVATSTarget.m_pObject;
    if (pTarget) {
        Actor* pTargetActor = pTarget->cFormType == 0x41 ? static_cast<Actor*>(pTarget) : 0;
        pTarget3D = Slots(pTarget)->Get3D(pTarget);
        if (pTargetActor && pTargetActor->pCurrentProcess) {
            AIProcess* pProc = pTargetActor->pCurrentProcess;
            if (ActionPoints_IsMeleeAttackAction(arCommand.eAction) || !(pAim = arCommand.spAimAtObj.m_pObject))
                pAim = AIProcess_GetTorsoNode(pProc);
        }
    }
    switch (eLocation) {
    case 0:
        if (pWeaponBone)
            pCamera->SetCameraLocation(pWeaponBone);
        else
            pCamera->SetCameraLocation(pRoot);
        break;
    case 1:
        if (!BGSCameraShot_GetLocationNode(pCamera)) {
            Projectile* pProj =
                aspFirstProjectile.m_pObject ? aspFirstProjectile.m_pObject : aspLastProjectile.m_pObject;
            if (pProj)
                pCamera->SetCameraLocation(Slots(pProj)->Get3D(pProj));
            else if (pWeaponBone)
                pCamera->SetCameraTarget(pWeaponBone);
            else
                pCamera->SetCameraTarget(pRoot);
        }
        break;
    case 2:
        if (pAim)
            pCamera->SetCameraLocation(pAim);
        else if (pTarget3D)
            pCamera->SetCameraLocation(pTarget3D);
        else if (pWeaponBone)
            pCamera->SetCameraLocation(pWeaponBone);
        else
            pCamera->SetCameraLocation(pRoot);
        break;
    }

    int eTarget = pCamera->Data.eTarget;
    if (eTarget == 3) {
        RefHandle hlead;
        RefHandle hTarget = arCommand.hTarget;
        BGSSynchronizedAnimationManager_GetLeadForSceneContaining(DAT_1459d7608, &hlead, &hTarget);
        eTarget = hlead == arCommand.hTarget ? 2 : 0;
    }
    switch (eTarget) {
    case 0:
        if (pWeaponBone)
            pCamera->SetCameraTarget(pWeaponBone);
        else
            pCamera->SetCameraTarget(pRoot);
        break;
    case 1:
        if (!BGSCameraShot_GetTargetNode(pCamera)) {
            const NiPointer<Projectile>& rProj =
                aspFirstProjectile.m_pObject ? aspFirstProjectile : aspLastProjectile;
            Projectile* pProj = rProj.m_pObject;
            if (pProj) {
                if (pProj->TestFlag(26))
                    pProj->TurnOffParticles(false);
                if (pCamera->Data.TestFlag(4))
                    pProj->TurnOffTracer();
                pCamera->SetCameraTarget(Slots(pProj)->Get3D(pProj));
            } else {
                if (pWeaponBone)
                    pCamera->SetCameraTarget(pWeaponBone);
                else
                    pCamera->SetCameraTarget(pRoot);
            }
        }
        break;
    case 2:
        if (pAim)
            pCamera->SetCameraTarget(pAim);
        else if (pTarget3D)
            pCamera->SetCameraTarget(pTarget3D);
        else if (pWeaponBone)
            pCamera->SetCameraTarget(pWeaponBone);
        else
            pCamera->SetCameraTarget(pRoot);
        break;
    }
    StartCameraImagespaceMod();
}
}   // namespace f4m_140fec3b0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140feeb80
// VATSUtils::ValidateStrangerLineOfSightGoalToOriginFunctor::ValidateGoalCandidate   vats.cpp:1351
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140feeb90 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern const float DAT_142c4b1a0;
extern const hkSimdFloat32 DAT_143828670;
typedef hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> hknpBodyId;
typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdBaseDiscriminant> hknpMaterialId;
struct hknpCollisionResult {
  struct BodyInfo {
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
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
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.m_bodyId = m_queryBodyInfo.m_bodyId.invalid();
    m_queryBodyInfo.m_shapeKey = ~0u;
    m_queryBodyInfo.m_shapeMaterialId = m_queryBodyInfo.m_shapeMaterialId.invalid();
    m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_queryBodyInfo.m_shapeUserData = 0;
    m_hitBodyInfo.m_bodyId = m_hitBodyInfo.m_bodyId.invalid();
    m_hitBodyInfo.m_shapeKey = ~0u;
    m_hitBodyInfo.m_shapeMaterialId = m_hitBodyInfo.m_shapeMaterialId.invalid();
    m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hitBodyInfo.m_shapeUserData = 0;
    m_hitResult = 0;
  }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
  hknpCollisionQueryCollector() : m_hints(0) {}
  virtual void reset() = 0;
  virtual void addHit(const hknpCollisionResult &) = 0;
  virtual bool hasHit() const = 0;
  virtual int getNumHits() const = 0;
  virtual const hknpCollisionResult *getHits() const = 0;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
  void addHit(const hknpCollisionResult &);
  bool hasHit() const;
  int getNumHits() const;
  const hknpCollisionResult *getHits() const;
  hkInplaceArray<hknpCollisionResult, 10> m_hits;

  __forceinline hknpAllHitsCollector() { reset(); }
  ~hknpAllHitsCollector() { reset(); }
  void reset() {
    m_hits.clear();
    m_earlyOutThreshold = DAT_143828670;
  }
};

class CFilter {
public:
  union {
    unsigned value;
    struct {
      unsigned short layer, group;
    };
  };
};
struct hknpRayCastQueryResult : public hknpCollisionResult {};
class hknpBSWorld : public hkReferencedObject {};
class hknpCollisionFilter;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
  hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()),
      m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  hkUint8 m_levelOfDetail;
  hknpCollisionQuery() { m_filter = 0; m_levelOfDetail = 0; }
};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  unsigned m_flags;
  hknpRayCastQuery() : m_flags(0) {}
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
  // The constructor uses one world scale for both endpoints.
  bhkPickData(CFilter, const NiPoint3 &, const NiPoint3 &, float);
  void SetCollector(hknpCollisionQueryCollector *collector) {
    pnpCollector = collector;
    eCollectorType = 0;
  }
};

extern const float fBS2HkScaleSC;
static inline hkVector4f ToHavok(const NiPoint3 &point, float scale) {
  hkVector4f scaled;
  scaled.m_quad.m128_f32[0] = point.x * scale;
  scaled.m_quad.m128_f32[1] = point.y * scale;
  scaled.m_quad.m128_f32[2] = point.z * scale;
  scaled.m_quad.m128_f32[3] = 0.0f;
  return scaled;
}

__forceinline bhkPickData::bhkPickData(CFilter aiFilter, const NiPoint3 &arFrom, const NiPoint3 &arTo, float scale)
    : CustomCollideLayers(0), pnpCollector(0), eCollectorType(3),
      IncrementPickTime(true), AllowFailedPicks(true), bPickFailed(false) {
  npCastQuery.m_filterData.m_collisionFilterInfo = aiFilter.value;
  hkVector4f start = ToHavok(arFrom, scale), end = ToHavok(arTo, scale);
  hkVector4f delta, dir, inv;
  delta.setSub(end, start);
  dir.setXYZ_W(delta, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
  dir.zeroIfTrue(dir.equalZero());
  inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
  inv.setInt24W(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
  npCastQuery.m_ray.m_direction = dir;
  npCastQuery.m_ray.m_invDirection = inv;
  npCastQuery.m_ray.m_origin = start;
}

// The destination precedes the filter and the two endpoints in the constructor call.
// @f4-second-body 0x140105f20
bhkPickData bhkPickData_ctor(CFilter aiFilter, const NiPoint3 &arFrom, const NiPoint3 &arTo) {
  return bhkPickData(aiFilter, arFrom, arTo, fBS2HkScaleSC);
}

class NiAVObject {
public:
  char sceneState[0x70];
  NiTransform m_world;
};

// The eye-height fallback dispatches through virtual slot 221.
struct ActorMethods {
  void *precedingMethods[221];
  float (*eyeHeight)(const Actor *);
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

template<class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer &operator=(T *object) {
    if (m_pObject != object) {
      T *previous = m_pObject;
      if (object)
        object->IncRefCount();
      m_pObject = object;
      if (previous)
        previous->DecRefCount();
    }
    return *this;
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_GetSmartPointer(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  unsigned bits = aHandle.iBits;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    const HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
    spSmartPointerOut = static_cast<Actor *>(entry.pObject);
    if (!(entry.iHandleEntryBits & 0x4000000) ||
        (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_2(const RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  unsigned bits = aHandle.iBits;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    const HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.pObject);
    if (!(entry.iHandleEntryBits & 0x4000000) ||
        (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

// The filter accessor receives storage for its class result after the actor.
extern CFilter *Actor_GetCollisionFilter(const Actor *, CFilter *);
extern bool AIProcess_GetActorEyeLocation(const AIProcess *, const Actor *, NiPoint3 &);
extern NiAVObject *AIProcess_GetHeadNode(AIProcess *);
extern NiAVObject *AIProcess_GetTorsoNode(AIProcess *);
extern float Actor_GetCurrentHeight(const Actor *);
class IValidateGoalFunctor {
  char functorState[8];

public:
  virtual bool ValidateGoalCandidate(const BSPathingLocation &,
                                     const BSPathingLocation &) const = 0;
};

namespace VATSUtils {
class ValidateStrangerLineOfSightGoalToOriginFunctor : public IValidateGoalFunctor {
  ActorHandle hStranger;
  RefHandle hTarget;

public:
  virtual bool ValidateGoalCandidate(const BSPathingLocation &,
                                     const BSPathingLocation &) const;
};
} // namespace VATSUtils
// src: PC_PDB_2019 0x140feeb90
bool VATSUtils::ValidateStrangerLineOfSightGoalToOriginFunctor::
    ValidateGoalCandidate(const BSPathingLocation &arOrigin,
                          const BSPathingLocation &arPotentialGoal) const {
  NiPointer<Actor> spstranger;
  BSPointerHandleManagerInterface_GetSmartPointer(hStranger, spstranger);
  Actor *stranger = spstranger.m_pObject;
  if (stranger) {
    NiPoint3 origin = arPotentialGoal.Location;
    NiPoint3 eyeLocation;
    AIProcess *process = stranger->pCurrentProcess;
    if (process && AIProcess_GetActorEyeLocation(process, stranger, eyeLocation))
      origin = eyeLocation;
    else {
      NiAVObject *node = process ? AIProcess_GetHeadNode(process) : 0;
      if (node)
        origin = node->m_world.m_Translate;
      else
        origin.z += (*reinterpret_cast<ActorMethods **>(stranger))->eyeHeight(stranger);
    }
    NiPoint3 target = arOrigin.Location;
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface_GetSmartPointer_2(hTarget, sptarget);
    TESObjectREFR *ref = sptarget.m_pObject;
    if (ref) {
      const unsigned char characterForm = 65;
      Actor *actor =
          ref->cFormType == characterForm ? static_cast<Actor *>(ref) : 0;
      if (actor) {
        NiAVObject *node =
            actor->pCurrentProcess ? AIProcess_GetTorsoNode(actor->pCurrentProcess) : 0;
        if (node)
          target = node->m_world.m_Translate;
        else
          target.z += Actor_GetCurrentHeight(actor) * DAT_142c4b1a0;
      }
    }
    {
      CFilter filter, actorFilter;
      filter.value =
          (static_cast<unsigned>(Actor_GetCollisionFilter(stranger, &actorFilter)->group) << 16) |
          6;
      bhkPickData pd = bhkPickData_ctor(filter, origin, target);
      hknpAllHitsCollector collector;
      pd.SetCollector(&collector);
    }
  }
  return true;
}
}   // namespace f4m_140feeb90
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
