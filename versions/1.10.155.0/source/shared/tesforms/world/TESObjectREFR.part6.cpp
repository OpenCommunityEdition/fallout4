#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "havok_base.h"
#include <math.h>
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include "NiExtraData.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSPointerHandle.h"

// @f4 0x140405800
// TESObjectREFR::Set3DSimple   tesobjectrefr.cpp:8809
namespace f4m_140405810 {
class NiAVObject;
class BSMultiBoundRoom;
class BSPortal;
class BGSKeyword;
class TBO_InstanceData;
class TESEffectShader;
class ShaderReferenceEffect;
class TESBoundObject;
class TESObjectREFR;

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BSExtraData;

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    bool HasExtra(unsigned char aucType) const;
    BSExtraData* GetExtraData(unsigned char aucType) const;

    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pPresence;
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    bool HasType(unsigned char aucType)
    {
        BSAutoReadLock kLock(&ExtraRWLock);
        return ExtraData.HasExtra(aucType);
    }
    BSExtraData* GetByType(unsigned char aucType)
    {
        BSAutoReadLock kLock(&ExtraRWLock);
        return ExtraData.GetExtraData(aucType);
    }
    void SetRoom(BSMultiBoundRoom* apRoom);
    void SetPortal(BSPortal* apPortal);
    float GetCurrentCharge() const;

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 (BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>)
template <class T> class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (NiPointer<NiAVObject>)
template <class T> class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (LOADED_REF_DATA)
struct LOADED_REF_DATA
{
    void* HandleList;
    NiPointer<NiAVObject> m_spData3D;
};

// src: PC_PDB_2019 (BGSObjectInstanceExtra)
class BGSObjectInstanceExtra
{
public:
    void RecreateSubsegmentDamage(const TESObjectREFR& arRef, bool abForce) const;
};

// src: PC_PDB_2019 (MagicSystem::CastingType)
namespace MagicSystem
{
enum CastingType
{
    kConstantEffect = 0,
    kFireAndForget = 1,
    kConcentration = 2,
    kScroll = 3
};
}

// src: PC_PDB_2019 (BGSReferenceEffect)
class BGSReferenceEffect
{
public:
    char pad000[0x28];
    TESEffectShader* pEffectShader;
};

// src: PC_PDB_2019 (EffectSetting)
class EffectSetting
{
public:
    char pad000[0xb0];
    TESEffectShader* pEnchantEffect;
    char pad0b8[0x88];
    BGSReferenceEffect* pEnchantVisuals;
};

// src: PC_PDB_2019 (MagicItem)
class MagicItem
{
public:
    virtual ~MagicItem();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void Unk1A8();
    virtual void Unk1B0();
    virtual void Unk1B8();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual void Unk1D0();
    virtual void Unk1D8();
    virtual void Unk1E0();
    virtual void Unk1E8();
    virtual void Unk1F0();
    virtual void Unk1F8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2A0();
    virtual void Unk2A8();
    virtual void Unk2B0();
    virtual void Unk2B8();
    virtual void Unk2C0();
    virtual void Unk2C8();
    virtual void Unk2D0();
    virtual void Unk2D8();
    virtual void Unk2E0();
    virtual void Unk2E8();
    virtual void Unk2F0();
    virtual void Unk2F8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual MagicSystem::CastingType GetCastingType() const;

    EffectSetting* GetAVEffect();
};

// src: PC_PDB_2019 (EnchantmentItem)
class EnchantmentItem : public MagicItem
{
};

class TESForm;

// src: PC_PDB_2019 (TESEnchantableForm)
class TESEnchantableForm
{
public:
    static EnchantmentItem* GetFormEnchanting(TESForm* apForm, const ExtraDataList* apExtraList);
};

// src: PC_PDB_2019 (ReferenceEffect)
class ReferenceEffect
{
public:
    template <class T, class E>
    static E* InstantiateTransientHitEffect(TESObjectREFR* apTarget, T* apEffect, float afDuration, TESObjectREFR* apAggressor, bool abFaceTarget,
                                            bool abAttachToCamera, NiAVObject* apAttachRoot, bool abInterfaceEffect);
};

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void Unk1A8();
    virtual void Unk1B0();
    virtual void Unk1B8();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual void Unk1D0();
    virtual void Unk1D8();
    virtual void Unk1E0();
    virtual void Unk1E8();
    virtual void Unk1F0();
    virtual void Unk1F8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2A0();
    virtual void Unk2A8();
    virtual void Unk2B0();
    virtual void Unk2B8();
    virtual void Unk2C0();
    virtual void Unk2C8();
    virtual void Unk2D0();
    virtual void Unk2D8();
    virtual void Unk2E0();
    virtual void Unk2E8();
    virtual void Unk2F0();
    virtual void Unk2F8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3A0();
    virtual void Unk3A8();
    virtual void Unk3B0();
    virtual void Unk3B8();
    virtual void Unk3C0();
    virtual void Unk3C8();
    virtual void Unk3D0();
    virtual void Unk3D8();
    virtual void Unk3E0();
    virtual void Unk3E8();
    virtual void Unk3F0();
    virtual void Unk3F8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual bool DetachHavok(NiAVObject* ap3D);
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual NiAVObject* Get3D() const;

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// The handle object, event sinks and animation graph holder of a reference.
class TESObjectREFRBases
{
public:
    virtual ~TESObjectREFRBases();

    char pad028[0x28];
};

// src: PC_PDB_2019 (IKeywordFormBase)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// src: PC_PDB_2019 (OBJ_REFR)
struct OBJ_REFR
{
    float Angle[4];
    float Location[4];
    TESBoundObject* pObjectReference;
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm, public TESObjectREFRBases, public IKeywordFormBase
{
public:
    void Set3DSimple(NiAVObject* ap3D, bool abQueue3DTasks);
    void Set3DVerySimple(NiAVObject* ap3D);

protected:
    void NotifyObstacleManagerOn3DChange(NiAVObject* ap3D);
    void UpdateDynamicNavmesh(bool abHas3D);

public:
    char pad058[0x60];
    void* pParentCell;
    OBJ_REFR data;
    char pad0e8[0x8];
    LOADED_REF_DATA* pLoadedData;
    void* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
};

// src: PC_PDB_2019 (TaskQueueInterface)
class TaskQueueInterface
{
public:
    void QueueHavokDetach(TESObjectREFR* apRef);
    void QueueAttachEnchantmentVisuals(TESObjectREFR* apRef);
};

namespace PowerArmor
{
void HandleFurniture3DLoad(TESObjectREFR& arRef);
}

// PowerArmor::GetPipboyLightOverrideKeyword.
BGSKeyword* PowerArmor_GetFurnitureKeyword();

// The room and portal markers.
extern TESBoundObject* pRoomMarker;
extern TESBoundObject* pPortalMarker;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
// The length of the enchantment shader.
extern const float DAT_142c4b1f0;
// The reference whose 3D is being set up on this thread, and that 3D.
extern __declspec(thread) TESObjectREFR* TESObjectREFR_pBackgroundLoadingRef;
extern __declspec(thread) NiAVObject* TESObjectREFR_pBackgroundLoading3D;

// src: PC_PDB_2019 0x140405810
void TESObjectREFR::Set3DSimple(NiAVObject* ap3D, bool abQueue3DTasks)
{
    NotifyObstacleManagerOn3DChange(ap3D);
    if (!ap3D)
    {
        if (data.pObjectReference == pRoomMarker)
            spExtraList->SetRoom(0);
        else if (data.pObjectReference == pPortalMarker)
            spExtraList->SetPortal(0);
    }

    NiAVObject* pOld3D = 0;
    if (this == TESObjectREFR_pBackgroundLoadingRef)
        pOld3D = TESObjectREFR_pBackgroundLoading3D;
    else if (pLoadedData)
        pOld3D = pLoadedData->m_spData3D;
    if (pOld3D && pOld3D != ap3D)
    {
        if (abQueue3DTasks)
            TaskQueueInterface_pInstance->QueueHavokDetach(this);
        else
            DetachHavok(0);
    }

    Set3DVerySimple(ap3D);
    UpdateDynamicNavmesh(ap3D != 0);

    if (abQueue3DTasks)
    {
        TaskQueueInterface_pInstance->QueueAttachEnchantmentVisuals(this);
    }
    else if (Get3D())
    {
        EnchantmentItem* pEnchantment = TESEnchantableForm::GetFormEnchanting(reinterpret_cast<TESForm*>(data.pObjectReference), spExtraList);
        if (pEnchantment && (pEnchantment->GetCastingType() == MagicSystem::kConstantEffect || spExtraList->GetCurrentCharge() != 0.0f))
        {
            EffectSetting* pEffect = pEnchantment->GetAVEffect();
            if (pEffect)
            {
                TESEffectShader* pShader = pEffect->pEnchantVisuals ? pEffect->pEnchantVisuals->pEffectShader : pEffect->pEnchantEffect;
                if (pShader)
                    ReferenceEffect::InstantiateTransientHitEffect<TESEffectShader, ShaderReferenceEffect>(this, pShader, DAT_142c4b1f0, 0, false, false, 0, false);
            }
        }
    }

    if (spExtraList->HasType(0x35))
    {
        BGSObjectInstanceExtra* pInstance = reinterpret_cast<BGSObjectInstanceExtra*>(spExtraList->GetByType(0x35));
        if (pInstance)
            pInstance->RecreateSubsegmentDamage(*this, false);
    }

    if (ap3D && HasKeyword(PowerArmor_GetFurnitureKeyword(), 0))
        PowerArmor::HandleFurniture3DLoad(*this);
}
}   // namespace f4m_140405810

// @f4 0x140406490
// TESObjectREFR::InitHavokForPrimitiveTrigger   tesobjectrefr.cpp:7352
namespace f4m_1404064a0 {
extern __declspec(thread) unsigned etMemContextS; // thread memory context

struct MemoryContextScope
{
    unsigned previous;
    MemoryContextScope(unsigned current) : previous(etMemContextS) { etMemContextS = current; }
    ~MemoryContextScope() { etMemContextS = previous; }
};

class hknpShape : public hkReferencedObject
{
};
struct hknpBodyQualityIdDiscriminant;
struct hknpBodyQualityId : hkHandle<hkUint8, 0xff, hknpBodyQualityIdDiscriminant>
{
    hknpBodyQualityId() {}
    explicit hknpBodyQualityId(int value) : hkHandle<hkUint8, 0xff, hknpBodyQualityIdDiscriminant>(value) {}
};
struct hknpMaterialIdDiscriminant;
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant>
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant>(value) {}
};
struct hknpMotionIdDiscriminant;
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant>
{
    hknpMotionId() {}
    explicit hknpMotionId(int value) : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant>(value) {}
    static hknpMotionId invalid() { return hknpMotionId(InvalidValue); }
};

enum hknpBodyFlags
{
    TRIGGER_BODY_FLAG = 0x10
};

struct hknpBodyCinfo
{
    hknpBodyCinfo();

    const hknpShape* m_shape;
    hkUint32 m_reservedBodyId;
    hknpMotionId m_motionId;
    hknpBodyQualityId m_qualityId;
    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkFlags<hknpBodyFlags, hkUint32> m_flags;
    hkReal m_collisionLookAheadDistance;
    const char* m_name;
    hkUlong m_userData;
    hkVector4f m_position;
    hkVector4f m_orientation;
    hkUlong m_spuFlags;
    hkReferencedObject* m_localFrame;
};

struct hknpMaterial
{
    hknpMaterial();
    void synchronizeFlags();

    const char* m_name;
    hkUint32 m_isExclusive;
    hkInt32 m_flags;
    hkUint8 m_triggerType;
    hkUFloat8 m_triggerManifoldTolerance;
    char materialState[0x3e];
};

class hknpMotionCinfo
{
  public:
    unsigned short m_motionPropertiesId;
    hkBool m_enableDeactivation;
    float m_inverseMass, m_massFactor, m_maxLinearAccelerationDistancePerStep,
        m_maxRotationToPreventTunneling;
    hkVector4f m_inverseInertiaLocal, m_centerOfMassWorld;
    hkQuaternionf m_orientation;
    hkVector4f m_linearVelocity, m_angularVelocity;
    hknpMotionCinfo();
    void initializeAsKeyFramed(const hknpBodyCinfo*, int);
};
class EngineAllocated
{
  public:
    // The caller tests for null before invoking each constructor.
    static void* operator new(size_t n) throw() { return MemoryManager::Instance().Allocate(n, 0, false); }
};
class hknpPhysicsSystemData : public hkReferencedObject
{
  public:
    hknpPhysicsSystemData();

    hkArray<hknpMaterial> m_materials;
    hkArray<char> m_motionProperties;
    hkArray<hknpMotionCinfo> m_motionCinfos;
    hkArray<hknpBodyCinfo> m_bodyCinfos;
    hkArray<char> m_constraintCinfos;
    hkArray<hkRefPtr<const hkReferencedObject>> m_referencedObjects;
    const char* m_name;
};

class bhkPhysicsSystem : public EngineAllocated
{
  public:
    bhkPhysicsSystem(hknpPhysicsSystemData& data);
    char systemState[0x28];
};

struct bhkWorld;
struct NiAVObject;

struct hknpBodyId
{
    unsigned value;
};
class bhkNPCollisionObject : public EngineAllocated
{
  public:
    bhkNPCollisionObject(unsigned, bhkPhysicsSystem&);
    hknpBodyId GetBodyId() const;
    struct Methods
    {
        void* destroy;
        void (*DeleteThis)(bhkNPCollisionObject*);
        void* objectMethods[38];
        void (*SetSceneObject)(bhkNPCollisionObject*, NiAVObject*);
        void* bodyMethods[4];
        void (*CreateInstance)(bhkNPCollisionObject*, bhkWorld*);
        void (*SetWorld)(bhkNPCollisionObject*, bhkWorld*);
    }* methods;
    long refCount;
    NiAVObject* sceneObject;
    char collisionState[0x30 - 0x18];
};

struct hknpEventHandlerInput;
struct hknpEvent;
namespace ActiveTriggers
{
void ContactEvent(const hknpEventHandlerInput&, const hknpEvent&);
}
struct hknpEventSignal;
class hknpWorld
{
};
struct hknpBSWorld : hknpWorld
{
};
struct bhkWorld
{
    char state[0x60];
    hknpBSWorld* world;
};
class NiExtraData : public EngineAllocated
{
    char state[24];
};
struct BSXFlags : NiExtraData
{
    BSXFlags(int);
    unsigned flags;
    unsigned reserved;
};
class NiObjectNET
{
};
struct NiAVObject : NiObjectNET
{
    char transform[0x6c];
    float scale;
};
struct NiUpdateData
{
    float time;
    void* camera;
    unsigned flags, renderObjects, fadeNodeDepth;
    NiUpdateData() : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};

struct BGSPrimitive
{
    enum PrimitiveType
    {
        None,
        Box,
        Sphere
    };
    void* methods;
    PrimitiveType eType;
    NiPoint3 Radii;
};
struct CollisionData
{
    unsigned layer;
};
class hknpConvexShape : public hknpShape
{
  public:
    struct BuildConfig
    {
        char settings[56];
        BuildConfig();
    };
};

// The primary virtual table supplies Get3D at slot 140.
struct ReferenceMethods
{
    void* baseMethods[140];
    NiAVObject* (*Get3D)(TESObjectREFR*);
};
static inline ReferenceMethods* GetMethods(TESObjectREFR* ref)
{
    return *reinterpret_cast<ReferenceMethods**>(ref);
}
extern float fBS2HkScaleSC; // World units to physics units.
extern hkVector4f DAT_143828470;

extern double DAT_142c5ac18;
extern BGSPrimitive* ExtraDataList_GetPrimitive(const ExtraDataList*);
extern bhkWorld* TESObjectCELL_GetbhkWorld(const TESObjectCELL*);
extern void TESObjectREFR_SetScale(TESObjectREFR*, float);
extern void NiAVObject_Update(NiAVObject*, NiUpdateData&);
extern hknpConvexShape* hknpConvexShape_createFromHalfExtents(const hkVector4f&, float, const hknpConvexShape::BuildConfig&);
class hknpSphereShape : public hknpConvexShape
{
};
extern hknpSphereShape* hknpSphereShape_createSphereShape(const hkVector4f&, float);
extern CollisionData* ExtraDataList_GetCollisionData(const ExtraDataList*);
extern bool NiObjectNET_AddExtraData(NiObjectNET*, NiExtraData*);
// Event type zero selects the contact signal.
extern hknpEventSignal& hknpWorld_getEventSignal(hknpWorld*, int, hknpBodyId);
typedef void (*ContactHandler)(const hknpEventHandlerInput&, const hknpEvent&);
// The signal passes the same two-argument callback to both subscription operations.
extern bool hkSignal2_hasSubscription(hknpEventSignal*, void*, ContactHandler);
// The subscription slot returned here is unused.
extern void* hkSignal2_subscribe(hknpEventSignal*, ContactHandler, const char*);
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern void hknpBSWorld_markForWrite(const hknpBSWorld*);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld*);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld*);
struct WorldLock
{
    enum Mode
    {
        Read,
        Write,
        None
    };
    hknpBSWorld* world;
    Mode mode;
    WorldLock(bhkWorld* owner) : mode(Write)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            world = owner->world;
            if (world)
                hknpBSWorld_markForWrite(world);
        }
        else
        {
            world = 0;
            mode = None;
        }
    }
    ~WorldLock()
    {
        if (world)
        {
            if (mode == Read)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }
};

// The shared class lacks this method. The first argument is the reference used for Get3D.
// src: PC_PDB_2019 0x1404064a0
void InitHavokForPrimitiveTrigger(TESObjectREFR* self)
{
    MemoryContextScope context(50);
    BGSPrimitive* primitive = ExtraDataList_GetPrimitive(self->spExtraList.pPtr);
    if (!self->pParentCell)
        return;
    bhkWorld* world = TESObjectCELL_GetbhkWorld(self->pParentCell);
    if (!world || !primitive)
        return;
    TESObjectREFR_SetScale(self, 1.0f);
    GetMethods(self)->Get3D(self)->scale = (float)fabs(DAT_142c5ac18);
    NiUpdateData UpdateData;
    NiAVObject_Update(GetMethods(self)->Get3D(self), UpdateData);
    hknpShape* shape = 0;
    bool box = false;
    {
        MemoryContextScope shapeContext(55);
        const NiPoint3& bounds = primitive->Radii;
        if (primitive->eType == BGSPrimitive::Box && bounds.x > 0.0f && bounds.y > 0.0f && bounds.z > 0.0f)
        {
            hkVector4f halfExt;
            const NiPoint3& radii = primitive->Radii;
            halfExt(0) = radii.x * fBS2HkScaleSC;
            halfExt(1) = radii.y * fBS2HkScaleSC;
            halfExt(2) = radii.z * fBS2HkScaleSC;
            halfExt(3) = 0;
            shape = hknpConvexShape_createFromHalfExtents(halfExt, 0.01f, hknpConvexShape::BuildConfig());
            box = true;
        }
        else if (primitive->eType == BGSPrimitive::Sphere && bounds.x > 0.0f)
        {
            shape = hknpSphereShape_createSphereShape(DAT_143828470, primitive->Radii.x * fBS2HkScaleSC);
        }
        if (!shape)
            shape = hknpSphereShape_createSphereShape(DAT_143828470, fBS2HkScaleSC);
    }
    CollisionData* collision = ExtraDataList_GetCollisionData(self->spExtraList.pPtr);
    hknpPhysicsSystemData* systemData = new hknpPhysicsSystemData;
    hknpBodyCinfo& body = systemData->m_bodyCinfos.expandOne();
    body.m_collisionFilterInfo = (collision ? collision->layer : 22) | 0x50000;
    body.m_motionId = hknpMotionId::invalid();
    body.m_shape = shape;
    body.m_flags.orWith(TRIGGER_BODY_FLAG);
    body.m_materialId = hknpMaterialId(systemData->m_materials.getSize());
    hknpMaterial& material = systemData->m_materials.expandOne();
    material.m_triggerType = 1;
    if (!box || NiPoint3::ZERO.x != self->data.Angle.x || NiPoint3::ZERO.y != self->data.Angle.y ||
        NiPoint3::ZERO.z != self->data.Angle.z)
    {
        material.m_triggerType = 2;
        material.m_triggerManifoldTolerance = 0.1f;
    }
    material.synchronizeFlags();
    systemData->m_referencedObjects.pushBack(shape);
    shape->removeReference();
    bhkPhysicsSystem* system = new bhkPhysicsSystem(*systemData);
    systemData->removeReference();
    {
        MemoryContextScope flagContext(60);
        BSXFlags* flags = new BSXFlags(2);
        NiObjectNET_AddExtraData(GetMethods(self)->Get3D(self), flags);
    }
    MemoryContextScope objectContext(65);
    bhkNPCollisionObject* object = new bhkNPCollisionObject(0, *system);
    object->methods->SetSceneObject(object, GetMethods(self)->Get3D(self));
    object->methods->SetWorld(object, world);
    WorldLock lock(world);
    hknpBSWorld* physicsWorld = world->world;
    hknpEventSignal& event = hknpWorld_getEventSignal(physicsWorld, 0, object->GetBodyId());
    if (!hkSignal2_hasSubscription(&event, 0, ActiveTriggers::ContactEvent))
        hkSignal2_subscribe(&event, ActiveTriggers::ContactEvent, "TrapListener");
}
}   // namespace f4m_1404064a0

// @f4 0x1404070c0
// TESObjectREFR::InitHavokForAcousticSpace   tesobjectrefr.cpp:7517
namespace f4m_1404070d0 {
extern __declspec(thread) unsigned etMemContextS; // thread memory context

struct MemoryContextScope
{
    unsigned previous;
    MemoryContextScope(unsigned current) : previous(etMemContextS) { etMemContextS = current; }
    ~MemoryContextScope() { etMemContextS = previous; }
};

class hknpShape : public hkReferencedObject
{
};
struct hknpBodyQualityIdDiscriminant;
struct hknpBodyQualityId : hkHandle<hkUint8, 0xff, hknpBodyQualityIdDiscriminant>
{
};
struct hknpMaterialIdDiscriminant;
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant>
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant>(value) {}
};
struct hknpMotionIdDiscriminant;
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant>
{
    hknpMotionId() {}
    explicit hknpMotionId(int value) : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant>(value) {}
    static hknpMotionId invalid() { return hknpMotionId(InvalidValue); }
};

enum hknpBodyFlags
{
    TRIGGER_BODY_FLAG = 0x10
};

struct hknpBodyCinfo
{
    hknpBodyCinfo();

    const hknpShape* m_shape;
    hkUint32 m_reservedBodyId;
    hknpMotionId m_motionId;
    hknpBodyQualityId m_qualityId;
    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkFlags<hknpBodyFlags, hkUint32> m_flags;
    hkReal m_collisionLookAheadDistance;
    const char* m_name;
    hkUlong m_userData;
    hkVector4f m_position;
    hkVector4f m_orientation;
    hkUlong m_spuFlags;
    hkReferencedObject* m_localFrame;
};

struct hknpMaterial
{
    hknpMaterial();
    void synchronizeFlags();

    const char* m_name;
    hkUint32 m_isExclusive;
    hkInt32 m_flags;
    hkUint8 m_triggerType;
    hkUFloat8 m_triggerManifoldTolerance;
    char materialState[0x3e];
};

class hknpMotionCinfo;

class EngineAllocated
{
  public:
    // The caller tests for null before invoking each constructor.
    static void* operator new(size_t n) throw() { return MemoryManager::Instance().Allocate(n, 0, false); }
};
class hknpPhysicsSystemData : public hkReferencedObject
{
  public:
    hknpPhysicsSystemData();

    hkArray<hknpMaterial> m_materials;
    hkArray<char> m_motionProperties;
    hkArray<hknpMotionCinfo> m_motionCinfos;
    hkArray<hknpBodyCinfo> m_bodyCinfos;
    hkArray<char> m_constraintCinfos;
    hkArray<hkRefPtr<const hkReferencedObject>> m_referencedObjects;
    const char* m_name;
};

class bhkPhysicsSystem : public EngineAllocated
{
  public:
    bhkPhysicsSystem(hknpPhysicsSystemData& data);
    char systemState[0x28];
};

struct bhkWorld;
struct NiAVObject;

struct hknpBodyId
{
    unsigned value;
};
class bhkNPCollisionObject : public EngineAllocated
{
  public:
    bhkNPCollisionObject(unsigned, bhkPhysicsSystem&);
    hknpBodyId GetBodyId() const;
    struct Methods
    {
        void* destroy;
        void (*DeleteThis)(bhkNPCollisionObject*);
        void* objectMethods[38];
        void (*SetSceneObject)(bhkNPCollisionObject*, NiAVObject*);
        void* bodyMethods[4];
        void (*CreateInstance)(bhkNPCollisionObject*, bhkWorld*);
        void (*SetWorld)(bhkNPCollisionObject*, bhkWorld*);
    }* methods;
    long refCount;
    NiAVObject* sceneObject;
    char collisionState[0x30 - 0x18];
};

struct hknpEventHandlerInput;
struct hknpEvent;
namespace BGSAcousticSpaceListener
{
void ContactEvent(const hknpEventHandlerInput&, const hknpEvent&);
}
struct hknpEventSignal;
class hknpWorld
{
};
struct hknpBSWorld : hknpWorld
{
};
struct bhkWorld
{
    char state[0x60];
    hknpBSWorld* world;
};
struct BSXFlags : NiExtraData
{
    unsigned flags;
    unsigned reserved;
};
class NiObjectNET
{
};
struct NiAVObject : NiObjectNET
{
    char transform[0x6c];
    float scale;
};
struct NiUpdateData
{
    float time;
    void* camera;
    unsigned flags, renderObjects, fadeNodeDepth;
    NiUpdateData() : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};

struct BGSPrimitive
{
    enum PrimitiveType
    {
        None,
        Box,
        Sphere
    };
    void* methods;
    PrimitiveType eType;
    NiPoint3 Radii;
};
class hknpConvexShape : public hknpShape
{
  public:
    struct BuildConfig
    {
        char settings[56];
        BuildConfig();
    };
};

// The primary virtual table supplies Get3D at slot 140.
struct ReferenceMethods
{
    void* baseMethods[140];
    NiAVObject* (*Get3D)(TESObjectREFR*);
};
static inline ReferenceMethods* GetMethods(TESObjectREFR* ref)
{
    return *reinterpret_cast<ReferenceMethods**>(ref);
}
extern float fBS2HkScaleSC; // World units to physics units.

extern double DAT_142c5ac18;
extern BGSPrimitive* ExtraDataList_GetPrimitive(const ExtraDataList*);
extern bhkWorld* TESObjectCELL_GetbhkWorld(const TESObjectCELL*);
extern void TESObjectREFR_SetScale(TESObjectREFR*, float);
extern void NiAVObject_Update(NiAVObject*, NiUpdateData&);
extern hknpConvexShape* hknpConvexShape_createFromHalfExtents(const hkVector4f&, float, const hknpConvexShape::BuildConfig&);

struct CreateFlags
{
    CreateFlags() {}
};
extern BSFixedString BSXFlags_TagS;
// The returned extra data supplies the flags field. The factory has no captures.
extern BSXFlags* NiObjectNET_GetOrCreateExtraData(NiObjectNET*, const BSFixedString&, const CreateFlags&);
// Event type zero selects the contact signal.
extern hknpEventSignal& hknpWorld_getEventSignal(hknpWorld*, int, hknpBodyId);
typedef void (*ContactHandler)(const hknpEventHandlerInput&, const hknpEvent&);
// The subscription slot returned here is unused.
extern void* hkSignal2_subscribe(hknpEventSignal*, ContactHandler, const char*);
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern void hknpBSWorld_markForWrite(const hknpBSWorld*);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld*);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld*);
struct WorldLock
{
    enum Mode
    {
        Read,
        Write,
        None
    };
    hknpBSWorld* world;
    Mode mode;
    WorldLock(bhkWorld* owner) : mode(Write)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            world = owner->world;
            if (world)
                hknpBSWorld_markForWrite(world);
        }
        else
        {
            world = 0;
            mode = None;
        }
    }
    ~WorldLock()
    {
        if (world)
        {
            if (mode == Read)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }
};

static __forceinline hkVector4f MakeHalfExtents(NiPoint3 radii)
{
    hkVector4f halfExt;
    const float scale = fBS2HkScaleSC;
    halfExt(0) = radii.x * scale;
    halfExt(1) = radii.y * scale;
    halfExt(3) = 0.0f;
    halfExt(2) = radii.z * scale;
    return halfExt;
}

// The shared class lacks this method. The first argument is the reference used for Get3D.
// src: PC_PDB_2019 0x1404070d0
void InitHavokForAcousticSpace(TESObjectREFR* self)
{
    MemoryContextScope context(54);
    BGSPrimitive* primitive = ExtraDataList_GetPrimitive(self->spExtraList.pPtr);
    if (!self->pParentCell)
        return;
    bhkWorld* world = TESObjectCELL_GetbhkWorld(self->pParentCell);
    if (!world || !primitive)
        return;
    TESObjectREFR_SetScale(self, 1.0f);
    GetMethods(self)->Get3D(self)->scale = (float)fabs(DAT_142c5ac18);
    NiUpdateData UpdateData;
    NiAVObject_Update(GetMethods(self)->Get3D(self), UpdateData);

    hknpShape* shape = hknpConvexShape_createFromHalfExtents(
        MakeHalfExtents(primitive->Radii), 0.01f, hknpConvexShape::BuildConfig());
    hknpPhysicsSystemData* systemData = new hknpPhysicsSystemData;
    hknpBodyCinfo& body = systemData->m_bodyCinfos.expandOne();
    body.m_collisionFilterInfo = 21 | 0x50000;
    body.m_motionId = hknpMotionId::invalid();
    body.m_shape = shape;
    body.m_flags.orWith(TRIGGER_BODY_FLAG);
    body.m_materialId = hknpMaterialId(systemData->m_materials.getSize());

    hknpMaterial& material = systemData->m_materials.expandOne();
    material.m_triggerType = 1;
    if (NiPoint3::ZERO.x != self->data.Angle.x || NiPoint3::ZERO.y != self->data.Angle.y ||
        NiPoint3::ZERO.z != self->data.Angle.z)
    {
        material.m_triggerType = 2;
        material.m_triggerManifoldTolerance = 0.1f;
    }
    material.synchronizeFlags();

    systemData->m_referencedObjects.pushBack(shape);
    shape->removeReference();
    bhkPhysicsSystem* system = new bhkPhysicsSystem(*systemData);
    systemData->removeReference();

    BSXFlags* flags = NiObjectNET_GetOrCreateExtraData(GetMethods(self)->Get3D(self), BSXFlags_TagS, CreateFlags());
    flags->flags |= 2;
    bhkNPCollisionObject* object;
    {
        MemoryContextScope objectContext(65);
        object = new bhkNPCollisionObject(0, *system);
        object->methods->SetSceneObject(object, GetMethods(self)->Get3D(self));
        object->methods->SetWorld(object, world);
    }
    if (object->GetBodyId().value != 0x7fffffff)
    {
        WorldLock lock(world);
        hknpBSWorld* physicsWorld = world->world;
        hknpEventSignal& event = hknpWorld_getEventSignal(physicsWorld, 0, object->GetBodyId());
        hkSignal2_subscribe(&event, BGSAcousticSpaceListener::ContactEvent, "AcousticSpace");
    }
}
}   // namespace f4m_1404070d0

// @f4 0x140416db0
// <lambda_95acb38feef556d7018db3c4fdc1d21f>::operator()   tesobjectrefr.cpp:14823
namespace f4m_140416dc0 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

class TESObjectCELL;

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30
    void* animationGraphEventSink;          // 38
    void* inventoryListEventSink;           // 40
    void* animationGraphManagerHolder;      // 48
    void* keywordFormBase;                  // 50
    void* actorValueOwner;                  // 58
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a rotation, a position and the base object)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope;
// it is only made from a pointer that was found, so it drops the reference without a null test)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSAudioManager)
class BSAudioManager
{
public:
    // src: PC_PDB_2019 0x141accf70
    float GetListenerDistanceSq(const NiPoint3& arPos) const;
};

// src: PC_PDB_2019 0x141ac9a70 (BSAudioManager::QPlatformInstance)
BSAudioManager& BSAudioManager_QInstance();
// src: PC_PDB_2019 0x140416b50 (`anonymous namespace'::StartLoopingSoundOnRefr)
void StartLoopingSoundOnRefr_f(TESObjectREFR& arRef, uint16_t usFlags);
// src: PC_PDB_2019 0x140416d10 (`anonymous namespace'::StopLoopingSoundOnRefr)
void StopLoopingSoundOnRefr_f(TESObjectREFR& arRef, uint16_t usFlags);
extern const uint16_t DAT_1436ea1a0;

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace RefrAudioUtils
{
    // src: PC_PDB_2019 (RefrAudioUtils::RefrLoopingSoundEntry)
    // src: reasoned name (the members: the distance at which the sound plays, and whether it is playing)
    class RefrLoopingSoundEntry
    {
    public:
        uint64_t unk00;             // 00
        uint64_t unk08;             // 08
        float fMaxDistanceSq;       // 10
        bool bPlaying;              // 14
    };
}

// src: PC_PDB_2019 (BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;               // 00
};

// src: PC_PDB_2019 (the closure of a lambda in Shared/TESForms/World/TESObjectREFR.cpp; it captures nothing)
struct lambda_95acb38feef556d7018db3c4fdc1d21f
{
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR>& aRefHndl,
        const BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry>& arEntry, bool& arRemove) const;
};

// src: PC_PDB_2019 0x140416dc0
// Starts or stops the looping sound of one reference by the listener's distance; a reference that is gone is
// marked for removal from the table.
BSContainer::ForEachResult lambda_95acb38feef556d7018db3c4fdc1d21f::operator()(BSPointerHandle<TESObjectREFR>& aRefHndl,
    const BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry>& arEntry, bool& arRemove) const
{
    // Look the reference up by its handle.
    // Q14: the lookup goes through an inline helper, and the owning holder is made inside the branch where the
    // reference was found; one owning holder filled at the top tests the pointer again before the release and
    // moves the removal block.
    NiPointer<TESObjectREFR> spfound(LookupRefByHandle(aRefHndl));
    if (spfound) {
        BSScopedHandleRef<TESObjectREFR> spref(spfound);
        // How far the listener is from the reference, squared.
        float fDistanceSq = BSAudioManager_QInstance().GetListenerDistanceSq(spref->location);
        if (arEntry->bPlaying && fDistanceSq > arEntry->fMaxDistanceSq) {
            // Out of range: stop the sound.
            StopLoopingSoundOnRefr_f(*spref, DAT_1436ea1a0);
            arEntry->bPlaying = false;
        } else if (!arEntry->bPlaying && fDistanceSq <= arEntry->fMaxDistanceSq) {
            // Back in range: start the sound again.
            StartLoopingSoundOnRefr_f(*spref, 0);
            arEntry->bPlaying = true;
        }
    } else {
        // The reference no longer exists: drop its entry.
        arRemove = true;
    }
    // Go on with the next entry.
    return BSContainer::kContinue;
}
}   // namespace f4m_140416dc0

// @f4 0x14041a4f0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>,BSTScatte   bstscattertable.h:1181
namespace f4m_14041a500 {
class BGSSoundDescriptorForm;
namespace RefrAudioUtils {
struct RefrLoopingSoundEntry {
  long refCount;
  const BGSSoundDescriptorForm *pSound;
  float MaxDistSq;
  bool Active;
  static void operator delete(void *value) { MemoryManager::Instance().Deallocate(value, false); }
};
}
using RefrAudioUtils::RefrLoopingSoundEntry;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > SoundHandle;
struct Entry {
  SoundHandle key;
  RefrLoopingSoundEntry *value;
  Entry *next;
};
extern bool BSPointerHandleManagerInterface_GetSmartPointer(SoundHandle &, TESObjectREFR *&);
class BSAudioManager { public: float GetListenerDistanceSq(const NiPoint3 &) const; };
class BSAudio : public BSAudioManager {};
extern BSAudio &BSAudioManager_QInstance();
extern void StopLoopingSoundOnRefr_f(TESObjectREFR &, unsigned short);
extern void StartLoopingSoundOnRefr_f(TESObjectREFR &, unsigned short);
extern unsigned short DAT_1436ea1a0;
namespace BSCRC32 { void GenerateCRC(unsigned &, unsigned, unsigned); }
extern Entry &BSTScatterTableEntry_op_assign(Entry *, const Entry &);

struct ReferenceOwner {
  TESObjectREFR *ptr;
  explicit ReferenceOwner(TESObjectREFR *ref) : ptr(ref) {}
  ~ReferenceOwner() { if (ptr) ptr->DecRefCount(); }
  TESObjectREFR *operator->() const { return ptr; }
  TESObjectREFR &operator*() const { return *ptr; }
  operator bool() const { return ptr != 0; }
};
class lambda_95acb38feef556d7018db3c4fdc1d21f {
public:
  __forceinline bool operator()(SoundHandle key, RefrLoopingSoundEntry *const &sound) const {
    TESObjectREFR *ref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(key, ref);
    ReferenceOwner object(ref);
    if (!object) return true;
    float distanceSq = BSAudioManager_QInstance().GetListenerDistanceSq(object->data.Location);
    if (sound->Active && distanceSq > sound->MaxDistSq) {
      StopLoopingSoundOnRefr_f(*object, DAT_1436ea1a0);
      sound->Active = false;
    } else if (!sound->Active && distanceSq <= sound->MaxDistSq) {
      StartLoopingSoundOnRefr_f(*object, 0);
      sound->Active = true;
    }
    return false;
  }
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
struct BSTScatterTableDefaultKVStorage;

template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage> struct BSTScatterTableEntry;
template <class EntryType> struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Alloc,
          unsigned Alignment>
struct BSTScatterTableTraits;
typedef BSTSmartPointer<RefrLoopingSoundEntry, BSTSmartPointerIntrusiveRefCount>
    EntryPtr;
typedef BSTScatterTableEntry<SoundHandle, EntryPtr,
                             BSTScatterTableDefaultKVStorage>
    TableEntry;
typedef BSTScatterTableTraits<SoundHandle, EntryPtr,
                              BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<SoundHandle>,
                              BSTScatterTableHeapAllocator<TableEntry>, 8>
    TableTraits;
template <class Traits> class BSTScatterTableBase {
public:
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  template <class Predicate>
  void ConditionalRemoveImpl(const Predicate &aFunctor);
};
template <>
template <>
// src: PC_PDB_2019 0x14041a500
void BSTScatterTableBase<TableTraits>::ConditionalRemoveImpl(
    const lambda_95acb38feef556d7018db3c4fdc1d21f &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (pTable) {
    bound = pTable + capacity;
    first = Seek(pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = pTable ? pTable + capacity : 0;
  while (curr != end) {
    if (aFunctor(curr->key, curr->value)) {
      Entry *following = curr;
      Entry *next = curr->next;
      if (next) {
        Entry *removed;
        if (next == sentinel) {
          unsigned hash;
          BSCRC32::GenerateCRC(hash, curr->key.iBits, 0);
          Entry *chain = pTable + (hash & (capacity - 1));
          if (chain != curr) {
            while (chain->next != curr)
              chain = chain->next;
            chain->next = sentinel;
          }
          removed = curr;
          ++following;
        } else {
          BSTScatterTableEntry_op_assign(curr, *next);
          removed = next;
          if (next < curr)
            ++following;
        }
        removed->next = 0;
        RefrLoopingSoundEntry *entry = removed->value;
        if (entry) {
          if (!_InterlockedDecrement(&entry->refCount)) {
            delete entry;
          }
        }
        ++freeCount;
      }
      following = Seek(following, limit);
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace f4m_14041a500
