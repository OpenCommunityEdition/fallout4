#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x140899830
// CombatBehaviorContextThrow::CombatBehaviorContextThrow   combatbehaviorrangedthrow.cpp:69
namespace f4m_140899840 {
// src: PC_PDB_2019 0x140899840
// CombatBehaviorContextThrow::CombatBehaviorContextThrow
// Unit: Game/AI/Combat/CombatBehaviorRangedThrow.cpp (CombatBehaviorRangedThrow.obj)
//
// Building a throw context around the item the attacker has equipped.  The context starts with no
// aim controller, no equip index and no throw ever made, takes the item's object instance as the
// weapon it will throw, and asks the attacker (the combat controller's cached pointer when it has
// one, otherwise the actor its handle resolves to) which equip index that item sits in.  When the
// weapon has a projectile the context builds a projectile aim controller for it, owned by the
// weapon's form and equip index, primed with the weapon's fire time and at least the minimum
// range the item allows, and updated at once when its update timer has run out.

inline void* operator new(size_t, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) { }

// gamebryo/corelibs/nimain/nirefobject.h
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    // src: PC_PDB_2019 0x1400118f0 (NiRefObject::DecRefCount returns the new count)
    unsigned int DecRefCount()
    {
        const unsigned int uiCount = static_cast<unsigned int>(
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));

        if (uiCount == 0)
            DeleteThis();

        return uiCount;
    }

    unsigned int m_uiRefCount;
};

// The reference counted object behind a pointer handle: the low bits of the count are the count,
// the rest belongs to the handle manager.
class BSHandleRefObject : public NiRefObject
{
public:
    unsigned int DecRefCount()
    {
        const unsigned int uiCount = static_cast<unsigned int>(
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));

        if ((uiCount & 0x3ff) == 0)
            DeleteThis();

        return uiCount;
    }
};

// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) { }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOldObject = m_pObject;
        if (pOldObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();

            m_pObject = apObject;

            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;

private:
    NiPointer(NiPointer&);
};

// src: PC_PDB_2019 BSIntrusiveRefCounted  (bssystem/bstsmartpointer.h)
struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 BSTSmartPointer<T,Policy>  (bssystem/bstsmartpointer.h)
template <class T, class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : m_pObject(apObject) { }

    ~BSTSmartPointer()
    {
        T* const pObject = m_pObject;
        if (pObject != 0
            && _InterlockedDecrement(reinterpret_cast<long*>(&pObject->uiRefCount)) == 0)
        {
            delete pObject;
        }
    }

    T* m_pObject;

private:
    BSTSmartPointer(const BSTSmartPointer&);
    BSTSmartPointer& operator=(const BSTSmartPointer&);
};

// src: PC_PDB_2019 TBO_InstanceData  (shared/tesforms/objects/tesobject.h)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk008;
    unsigned int uiFormFlags;               // +0x10
    unsigned int uiFormID;                  // +0x14
    uint64_t unk018;
};

// The attack data the weapon's data points at: the seconds its attack takes to reach the throw.
class BGSAttackData
{
public:
    uint64_t unk000;
    float fFireSeconds;                     // +0x08
};

// src: PC_PDB_2019 TESObjectWEAP::Data  (shared/tesforms/objects/tesobjectweap.h)
class WeaponData
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    BGSAttackData* pAttackData;             // +0x98
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    float fAttackSpeed;                     // +0xc8
};

// src: PC_PDB_2019 TESObjectWEAP  (shared/tesforms/objects/tesobjectweap.h)
class TESObjectWEAP : public TESForm
{
public:
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    WeaponData Data;                        // +0x198
};

// The weapon data an object instance carries: it overrides the form's field by field.
class WeaponInstanceData : public TBO_InstanceData
{
public:
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    BGSAttackData* pAttackData;             // +0x98
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    float fAttackSpeed;                     // +0xc8
};

// src: PC_PDB_2019 BGSObjectInstance  (shared/tesforms/objects/bgsobjectinstance.h)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arInstance);
    BGSObjectInstance& operator=(const BGSObjectInstance& arInstance);

    TESForm* pObject;                                                           // +0x00
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>
        spInstanceData;                                                         // +0x08
};

// src: PC_PDB_2019 BGSObjectInstanceT<T>  (shared/tesforms/objects/bgsobjectinstance.h)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT() : BGSObjectInstance(0, 0) { }
    BGSObjectInstanceT(const BGSObjectInstance& arInstance)
        : BGSObjectInstance(arInstance.pObject, arInstance.spInstanceData.m_pObject) { }

    T* QObject() const { return static_cast<T*>(pObject); }
};

class BGSEquipSlot;

// src: PC_PDB_2019 BGSEquipIndex  (shared/tesforms/character/bgsequipindex.h)
class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0xffffffff) { }

    unsigned int uiIndex;
};

// src: PC_PDB_2019 AITimeStamp  (game/ai/aitimer.h)
class AITimeStamp
{
public:
    AITimeStamp() : fTimeStamp(-3.402823466e+38f) { }

    float fTimeStamp;
};

// The game time the AI timers run on.
extern const float AITimer_fTimer;

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
class AITimer
{
public:
    bool IsTimeElapsed() const { return AITimer_fTimer - fStartTime >= fTargetTime; }

    float fStartTime;
    float fTargetTime;
};

class TESObjectREFR;

// src: PC_PDB_2019 BSUntypedPointerHandle<21,5>  (bscore/bspointerhandlemanager.h)
template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() { }
    BSPointerHandle(const BSPointerHandle& arHandle) : H(arHandle) { }
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        H::operator=(arHandle);
        return *this;
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot* apEquipSlot) const;
};

// src: PC_PDB_2019 0x140d89f00
class Actor : public TESObjectREFR
{
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class HandleManager;

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer: it writes only through
// the smart pointer it is given.
__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_hNull;

// src: PC_PDB_2019 MemoryManager  (bsmain/memorymanager.h)
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAlignmentRequired);

    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char* apManager, unsigned int* apuiInitState);
};

extern MemoryManager DAT_1438cc980;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);

    return DAT_1438cc980;
}

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    bool GetBit(unsigned int auiBit) const
    {
        return (((unsigned int)iFlags >> auiBit) & 1) != 0;
    }
    bool IsBitClear(unsigned int auiBit) const { return !GetBit(auiBit); }
    void SetMask(T aMask) { iFlags |= aMask; }

    T iFlags;
};

// src: PC_PDB_2019 CombatRange  (game/ai/combat/combatdefs.h)
class CombatRange
{
public:
    float fMinRange;
    float fMaxRange;
};

// src: PC_PDB_2019 NiPoint3  (gamebryo/corelibs/nimain/nipoint3.h)
class NiPoint3
{
public:
    float x;
    float y;
    float z;
};

class NiAVObject;
class BGSProjectile;
class TESAmmo;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class CombatController;

// src: PC_PDB_2019 CombatObject  (game/ai/combat/combatobject.h)
class CombatObject : public NiRefObject
{
public:
    virtual int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
};

// src: PC_PDB_2019 CombatAimControllerBase  (game/ai/combat/combataimcontroller.h)
class CombatAimControllerBase : public CombatObject
{
public:
    virtual void Reset();
    virtual void Clear();
    virtual void Begin();
    virtual void End();
    virtual void Setup();
};

// src: PC_PDB_2019 CombatAimController  (game/ai/combat/combataimcontroller.h)
class CombatAimController : public CombatAimControllerBase
{
public:
    enum PRIORITY
    {
        PRIORITY_DEFAULT = 0
    };

    virtual void UpdateTarget();
    virtual void UpdateAim();

    CombatController* pCombatController;                                   // +0x10
    NiPoint3 AimLocation;                                                   // +0x18
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget; // +0x24
    PRIORITY ePriority;                                                     // +0x28
    PRIORITY eCurrentPriority;                                              // +0x2c
    unsigned int uiOwnerID;                                                 // +0x30
    CombatFlagsT<int> Flags;                                                // +0x34
    AITimer UpdateTimer;                                                    // +0x38
};

// src: PC_PDB_2019 CombatProjectileAimController  (game/ai/combat/combataimcontroller.h)
class CombatProjectileAimController : public CombatAimController
{
public:
    CombatProjectileAimController(CombatController* apCombatController,
                                  BGSProjectile* apProjectile,
                                  const BGSObjectInstance& arInstance,
                                  NiAVObject* apFireNode,
                                  float afAimVariance,
                                  CombatAimController::PRIORITY aePriority);

    BGSProjectile* pProjectile;                                             // +0x40
    float fProjectileSpeed;                                                 // +0x48
    float fProjectileRadius;                                                // +0x4c
    float fProjectileDelay;                                                 // +0x50
    NiPoint3 AnticipatedLocation;                                           // +0x54
    NiPoint3 AnticipatedRotation;                                           // +0x60
    float fAnticipatedAimAngleX;                                            // +0x6c
    float fAnticipatedAimAngleY;                                            // +0x70
    NiPoint3 AnticipatedFireLocation;                                       // +0x74
    NiPoint3 TargetLocation;                                                // +0x80
    NiPoint3 TargetLocationOffset;                                          // +0x8c
    NiPoint3 AimOffset;                                                     // +0x98
    float fImpactTime;                                                      // +0xa4
    float fFireTime;                                                        // +0xa8
    CombatRange Range;                                                      // +0xac
    float fAimVariance;                                                     // +0xb4
    NiPointer<NiAVObject> spFireNode;                                       // +0xb8
    AITimeStamp fBlockedTimeStamp;                                          // +0xc0
    BSFixedString FireNodeName;                                             // +0xc8
};

// src: PC_PDB_2019 CombatInventoryItemSlot  (game/ai/combat/combatinventoryitem.h)
class CombatInventoryItemSlot
{
public:
    const BGSEquipSlot* pEquipSlot;                                         // +0x00
    unsigned int eSlot;                                                     // +0x08
    unsigned int uiPad00c;
};

// src: PC_PDB_2019 CombatInventoryItem  (game/ai/combat/combatinventoryitem.h)
class CombatInventoryItem
{
public:
    virtual ~CombatInventoryItem();
    virtual void DeleteThis();
    virtual int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual float QMinRange() const;
    virtual float QAimVariance() const;

    BGSObjectInstance QItem() const { return Item; }

    unsigned int m_uiRefCount;                                              // +0x08
    unsigned int uiPad00c;
    BGSObjectInstance Item;                                                 // +0x10
    float fScore;                                                           // +0x20
    CombatFlagsT<int> Flags;                                                // +0x24
    CombatInventoryItemSlot Slot;                                           // +0x28
};

// src: PC_PDB_2019 CombatInventoryItemComposite  (game/ai/combat/combatinventoryitem.h)
class CombatInventoryItemComposite : public CombatInventoryItem
{
public:
    TESForm* pSecondaryItem;                                                // +0x38
};

// src: PC_PDB_2019 CombatInventoryItemRanged  (game/ai/combat/combatinventoryitem.h)
class CombatInventoryItemRanged : public CombatInventoryItemComposite
{
public:
    TESAmmo* QAmmo() const;

    CombatRange Range;                                                      // +0x40
    float fOptimalRange;                                                    // +0x48
};

class CombatBehaviorThread;

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    uint64_t ResourceMap[6];                     // +0x000
    uint64_t ThreadArray[3];                     // +0x030
    uint64_t CurrentThreadStack[3];              // +0x048
    CombatBehaviorThread* pDefaultThread;        // +0x060
    CombatController* pCombatController;         // +0x068
    unsigned int uiNextThreadID;                 // +0x070
};

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    uint64_t unk000[12];                             // +0x000
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int unk074;
    uint64_t unk078[31];                             // +0x078
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188
};

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    static CombatBehaviorThread* GetCurrentThread();

    uint64_t Stack[2];                                                      // +0x000
    uint64_t StackFrameArray[34];                                           // +0x010
    unsigned int uiStackPosition;                                           // +0x120
    unsigned int unk124;
    uint64_t ContextPtr[2];                                                 // +0x128
    uint64_t unk138;
    uint64_t unk140;
    int eStatus;                                                            // +0x148
    int eState;                                                             // +0x14c
    CombatFlagsT<int> Flags;                                                // +0x150
    unsigned int uiThreadID;                                                // +0x154
    CombatBehaviorController* pController;                                  // +0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return CombatBehaviorController_pCurrentThread;
}

class CombatBehaviorAccessors
{
public:
    static CombatController* GetCombatController()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    }
};

// An actor named by the combat controller: its cached pointer, and the handle to resolve when
// there is none.
struct CombatActorRef
{
    Actor* pActor;
    ActorHandle hActor;
};

// An actor held for the length of a construction: the smart pointer that keeps a resolved actor
// alive, and the pointer to use (the resolved one, or the controller's cached one).
struct CombatActorPtr
{
    NiPointer<Actor> spActor;
    Actor* pActor;
};

// The weapon's fire time when its attack data names no fire seconds.
extern const float TESObjectWEAP_fDefaultFireSeconds;

// The shortest range a thrown weapon is aimed over.
extern const float DAT_14371e3b0;

// TESObjectWEAP::GetProjectile: the projectile a weapon fires with the given ammunition, the
// instance data's override first and the form's own data as the fallback.
void* ResolveOverrideWithFallbacks(const void* apObject, const void* apAmmo,
                                   const void* apInstanceData);

class CombatBehaviorContextBase
{
};

template <class TContext, class TBase>
class CombatBehaviorStaticBlackboardBase : public TBase
{
};

// src: PC_PDB_2019 CombatStaticBlackboard<T>  (game/ai/combat/combatblackboard.h)
template <class TBlackboardBase>
class CombatStaticBlackboard : public TBlackboardBase
{
public:
    CombatStaticBlackboard();
};

template <class TContext, class TBase>
class CombatBehaviorStaticBlackboard
    : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<TContext, TBase> >
{
};

// src: PC_PDB_2019 CombatBehaviorContext<T>  (game/ai/combat/combatbehaviorcontext.h)
template <class TContext>
class CombatBehaviorContext
    : public CombatBehaviorStaticBlackboard<TContext, CombatBehaviorContextBase>
{
};

// src: PC_PDB_2019 CombatBehaviorContextThrow  (game/ai/combat/combatbehaviorrangedthrow.h)
class CombatBehaviorContextThrow : public CombatBehaviorContext<CombatBehaviorContextThrow>
{
public:
    CombatBehaviorContextThrow(const CombatInventoryItem* apEquippedItem);

    NiPointer<CombatProjectileAimController> spAimController;               // +0x00
    BGSObjectInstanceT<TESObjectWEAP> Weapon;                               // +0x08
    BGSEquipIndex EquipIndex;                                               // +0x18
    AITimeStamp fLastThrowTimeStamp;                                        // +0x1c
};

// src: PC_PDB_2019 0x140899840
CombatBehaviorContextThrow::CombatBehaviorContextThrow(const CombatInventoryItem* apEquippedItem)
{
    CombatController* const pCombatController = CombatBehaviorAccessors::GetCombatController();
    const ActorHandle hContext = pCombatController->hAttacker;
    CombatActorRef kRef;
    kRef.pActor = pCombatController->spCachedAttacker.m_pObject;
    kRef.hActor = kRef.pActor ? BSUntypedPointerHandle_hNull : hContext;
    CombatActorPtr spattacker;
    if (kRef.hActor.iBits)
    {
        BSPointerHandleManagerInterface_GetSmartPointer(kRef.hActor, spattacker.spActor);
        spattacker.pActor = spattacker.spActor.m_pObject;
    }
    else
    {
        spattacker.pActor = kRef.pActor;
    }

    Weapon = apEquippedItem->QItem();
    EquipIndex = spattacker.pActor->GetEquipIndex(apEquippedItem->Slot.pEquipSlot);

    TESAmmo* const pAmmo =
        static_cast<const CombatInventoryItemRanged*>(apEquippedItem)->QAmmo();
    BGSProjectile* const pProjectile = static_cast<BGSProjectile*>(ResolveOverrideWithFallbacks(
        Weapon.pObject, pAmmo, Weapon.spInstanceData.m_pObject));

    if (pProjectile != 0)
    {
        void* const pStorage = MemoryManager::GetSingleton().Allocate(
            sizeof(CombatProjectileAimController), 0, false);

        CombatProjectileAimController* pAimController;
        if (pStorage != 0)
        {
            CombatController* const pAimCombatController =
                CombatBehaviorAccessors::GetCombatController();
            pAimController = new (pStorage) CombatProjectileAimController(pAimCombatController,
                pProjectile, Weapon, 0, apEquippedItem->QAimVariance(),
                CombatAimController::PRIORITY_DEFAULT);
        }
        else
        {
            pAimController = 0;
        }

        spAimController = pAimController;

        CombatProjectileAimController* const pAimOwner = spAimController.m_pObject;
        const BGSEquipIndex kOwnerIndex = EquipIndex;
        unsigned int uiOwnerID;
        if (Weapon.pObject != 0)
            uiOwnerID = Weapon.pObject->uiFormID << 8;
        else
            uiOwnerID = 0;
        pAimOwner->uiOwnerID = uiOwnerID | kOwnerIndex.uiIndex;
        if ((reinterpret_cast<uintptr_t>(&Weapon) & 1) != 0)
            spAimController.m_pObject->Flags.SetMask(0x1000);
        else
            spAimController.m_pObject->Flags.SetMask(0x1000);

        WeaponInstanceData* const pInstanceData =
            static_cast<WeaponInstanceData*>(Weapon.spInstanceData.m_pObject);
        TESObjectWEAP* const pWeapon = Weapon.QObject();

        float fFireSeconds = TESObjectWEAP_fDefaultFireSeconds;
        if (pInstanceData != 0 && pInstanceData->pAttackData != 0)
            fFireSeconds = pInstanceData->pAttackData->fFireSeconds;
        else if (pWeapon->Data.pAttackData != 0)
            fFireSeconds = pWeapon->Data.pAttackData->fFireSeconds;

        const float fAttackSpeed =
            pInstanceData != 0 ? pInstanceData->fAttackSpeed : pWeapon->Data.fAttackSpeed;
        spAimController.m_pObject->fFireTime = fFireSeconds / fAttackSpeed;

        const float fShortestRange = DAT_14371e3b0;
        const float fMinRange = apEquippedItem->QMinRange();
        spAimController.m_pObject->Range.fMinRange =
            fMinRange > fShortestRange ? fMinRange : fShortestRange;

        CombatProjectileAimController* const pAim = spAimController.m_pObject;
        if (pAim->UpdateTimer.IsTimeElapsed() && pAim->Flags.IsBitClear(1))
            pAim->UpdateAim();
    }
}
}   // namespace f4m_140899840

// @f4 0x140899b90
// CombatBehaviorContextThrow::StartThrow   combatbehaviorrangedthrow.cpp:94
namespace f4m_140899ba0 {
class HandleManager;
class TESObjectWEAP;

class BSHandleRefObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
	uint32_t QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

class Actor : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRefCount();
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld)
				pOld->DecRefCount();
		}
		return *this;
	}
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1 << INDEX_BITS) - 1,
		AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
		IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
	};

	bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
	uint32_t QAge() const { return iBits & AGE_MASK; }

	uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& a) : hUntyped(a.hUntyped) {}
	BSPointerHandle(const Handle& a) : hUntyped(a) {}
	operator bool() const { return hUntyped.iBits != 0; }
	Handle hUntyped;
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_hNull;   // the invalid handle

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
	BSUntypedPointerHandle21_5 hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut)
	{
		const uint32_t uiBits = arHandle.hUntyped.iBits;
		if (uiBits)
		{
			const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
			const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
			BSHandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
			arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
			if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || arSmartPointerOut->QHandleEntryIndex() != uiIndex)
				arSmartPointerOut = 0;
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

// A cached raw pointer, or (when there is none) the handle to resolve; stand-in name.
template <class T>
struct ActorPtrOrHandle
{
	T* pPointer;
	BSPointerHandle<T> hHandle;
	ActorPtrOrHandle(T* apPointer, const BSUntypedPointerHandle<21,5>& ahHandle) : pPointer(apPointer), hHandle(ahHandle) {}
};

// Holds the resolved reference for the scope of the local (spAttacker in the PDB); stand-in name.
template <class T>
struct ActorSmartPtr
{
	NiPointer<T> spPointer;
	T* pPointer;
	ActorSmartPtr(const ActorPtrOrHandle<T>& ar)
	{
		if (ar.hHandle)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ar.hHandle, spPointer);
			pPointer = spPointer;
		}
		else
			pPointer = ar.pPointer;
	}
	operator T*() const { return pPointer; }
};

struct CombatController
{
	uint8_t pad00[0x68];
	BSPointerHandle<Actor> hAttacker;
	uint8_t pad6c[0x178 - 0x6c];
	Actor* pCachedAttacker;

	ActorPtrOrHandle<Actor> GetAttacker() const
	{
		BSPointerHandle<Actor> h(hAttacker);
		return ActorPtrOrHandle<Actor>(pCachedAttacker, pCachedAttacker ? BSUntypedPointerHandle_hNull : h.hUntyped);
	}
};

struct CombatBehaviorTree
{
	uint8_t pad00[0x68];
	CombatController* pController;
};

class CombatBehaviorThread
{
public:
	void SetFailed(bool abFailed);
	void Ascend();

	uint8_t pad00[0x158];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class BGSEquipIndex
{
public:
	BGSEquipIndex& operator=(const BGSEquipIndex& a) { uiIndex = a.uiIndex; return *this; }
	uint32_t uiIndex;
};

class ActionInput
{
public:
	struct Data
	{
		BGSEquipIndex kEquipIndex;
		Data(BGSEquipIndex akEquipIndex) { kEquipIndex = akEquipIndex; }
	};
};

class CombatAnimation
{
public:
	enum ANIM { ANIM_THROW = 0x14 };
	static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data aData);
};

extern float AITimer_fTimer;

class AITimeStamp
{
public:
	AITimeStamp(float afTime) : fTime(afTime) {}
	static AITimeStamp GetCurrent() { return AITimeStamp(AITimer_fTimer); }

	float fTime;
};

class CombatProjectileAimController
{
public:
	void StartFiring();
	void IncRefCount();
	void DecRefCount();
};

class TBO_InstanceData;

template <class T>
class BGSObjectInstanceT
{
public:
	T* pObject;
	TBO_InstanceData* pInstanceData;
};

class CombatBehaviorContextThrow
{
public:
	bool StartThrow();

	NiPointer<CombatProjectileAimController> spAimController;
	BGSObjectInstanceT<TESObjectWEAP> Weapon;
	BGSEquipIndex EquipIndex;
	AITimeStamp fLastThrowTimeStamp;
};

// src: PC_PDB_2019 0x140899ba0
bool CombatBehaviorContextThrow::StartThrow()
{
	ActorSmartPtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pTree->pController->GetAttacker());
	bool bResult = CombatAnimation::Execute(spattacker, CombatAnimation::ANIM_THROW, ActionInput::Data(EquipIndex));
	if (bResult && spAimController)
	{
		spAimController->StartFiring();
		fLastThrowTimeStamp = AITimeStamp::GetCurrent();
	}
	return bResult;
}
}   // namespace f4m_140899ba0

// @f4 0x140899db0
// CombatBehaviorContextThrow::CalcThrowChance   combatbehaviorrangedthrow.cpp:148
namespace f4m_140899dc0 {
class HandleManager;
class TESObjectWEAP;

class BSHandleRefObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
	uint32_t QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

template <class T> class BGSObjectInstanceT;
class Actor : public TESForm, public BSHandleRefObject
{
public:
	bool ShouldUseAmmo(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRefCount();
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld)
				pOld->DecRefCount();
		}
		return *this;
	}
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1 << INDEX_BITS) - 1,
		AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
		IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
	};

	bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
	uint32_t QAge() const { return iBits & AGE_MASK; }

	uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& a) : hUntyped(a.hUntyped) {}
	BSPointerHandle(const Handle& a) : hUntyped(a) {}
	operator bool() const { return hUntyped.iBits != 0; }
	Handle hUntyped;
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_hNull;   // the invalid handle

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
	BSUntypedPointerHandle21_5 hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut)
	{
		const uint32_t uiBits = arHandle.hUntyped.iBits;
		if (uiBits)
		{
			const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
			const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
			BSHandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
			arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
			if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || arSmartPointerOut->QHandleEntryIndex() != uiIndex)
				arSmartPointerOut = 0;
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

// A cached raw pointer, or (when there is none) the handle to resolve; stand-in name.
template <class T>
struct ActorPtrOrHandle
{
	T* pPointer;
	BSPointerHandle<T> hHandle;
	ActorPtrOrHandle(T* apPointer, const BSUntypedPointerHandle<21,5>& ahHandle) : pPointer(apPointer), hHandle(ahHandle) {}
};

// Holds the resolved reference for the scope of the local (spAttacker in the PDB); stand-in name.
template <class T>
struct ActorSmartPtr
{
	NiPointer<T> spPointer;
	T* pPointer;
	ActorSmartPtr(const ActorPtrOrHandle<T>& ar)
	{
		if (ar.hHandle)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ar.hHandle, spPointer);
			pPointer = spPointer;
		}
		else
			pPointer = ar.pPointer;
	}
	operator T*() const { return pPointer; }
};

struct CombatController
{
	uint8_t pad00[0x68];
	BSPointerHandle<Actor> hAttacker;
	uint8_t pad6c[0x178 - 0x6c];
	Actor* pCachedAttacker;

	ActorPtrOrHandle<Actor> GetAttacker() const
	{
		BSPointerHandle<Actor> h(hAttacker);
		return ActorPtrOrHandle<Actor>(pCachedAttacker, pCachedAttacker ? BSUntypedPointerHandle_hNull : h.hUntyped);
	}
};

struct CombatBehaviorTree
{
	uint8_t pad00[0x68];
	CombatController* pController;
};

class CombatBehaviorThread
{
public:
	void SetFailed(bool abFailed);
	void Ascend();

	uint8_t pad00[0x158];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class BGSEquipIndex
{
public:
	BGSEquipIndex& operator=(const BGSEquipIndex& a) { uiIndex = a.uiIndex; return *this; }
	uint32_t uiIndex;
};

class ActionInput
{
public:
	struct Data
	{
		BGSEquipIndex kEquipIndex;
		Data(BGSEquipIndex akEquipIndex) { kEquipIndex = akEquipIndex; }
	};
};

extern float AITimer_fTimer;
extern const float DAT_142c4b1f4;
extern const float DAT_14371e3f8;
extern const float DAT_14371e410;
extern const float DAT_14371e428;
extern const float DAT_14371e440;
extern const float DAT_14371e458;
extern const float DAT_14371e470;
extern const float DAT_142c48d60;

class AITimeStamp
{
public:
	float fTime;
};

float MapRangeClamped(float afValue, float afInMin, float afInMax, float afOutMin, float afOutMax);
float CombatAIFormulas_CalcRangedThrowChance(Actor* apActor);

class CombatProjectileAimController
{
public:
	void IncRefCount();
	void DecRefCount();
};

class TBO_InstanceData;

template <class T>
class BGSObjectInstanceT
{
public:
	T* pObject;
	TBO_InstanceData* pInstanceData;
};

class CombatBehaviorContextThrow
{
public:
	float CalcThrowChance() const;

	NiPointer<CombatProjectileAimController> spAimController;
	BGSObjectInstanceT<TESObjectWEAP> Weapon;
	BGSEquipIndex EquipIndex;
	AITimeStamp fLastThrowTimeStamp;
};

// src: PC_PDB_2019 0x140899dc0
float CombatBehaviorContextThrow::CalcThrowChance() const
{
	ActorSmartPtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pTree->pController->GetAttacker());
	float fChance = CombatAIFormulas_CalcRangedThrowChance(spattacker);
	float fTimeMult;
	if (fLastThrowTimeStamp.fTime > DAT_142c4b1f4)
		fTimeMult = MapRangeClamped(AITimer_fTimer - fLastThrowTimeStamp.fTime, DAT_14371e440, DAT_14371e458, DAT_14371e3f8, DAT_14371e410);
	else
		fTimeMult = DAT_14371e428;
	fTimeMult *= fChance;
	float fAmmoMult = spattacker.pPointer->ShouldUseAmmo(Weapon) ? DAT_14371e470 : DAT_142c48d60;
	return fAmmoMult * fTimeMult;
}
}   // namespace f4m_140899dc0

// @f4 0x140899ff0
// CombatBehaviorThrow::Enter   combatbehaviorrangedthrow.cpp:186
namespace f4m_14089a000 {
class TESObjectCELL;
class BGSEquipIndex {
public:
  unsigned uiIndex;
};

class BSFixedString;

class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  T *operator->() const throw() { return ptr; }
  operator T *() const throw() { return ptr; }

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
class Actor : public TESObjectREFR {
public:
  bool IsStartingAttack(BGSEquipIndex aEquipIndex) const throw();
  bool CanThrow(BGSEquipIndex aEquipIndex) const throw();
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

class CombatState {
public:
  char state[0x22];
  bool bCanAttack;
};
struct CombatController {
  char state[0x48];
  CombatState *pCombatState;
  char state50[0x68 - 0x50];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorStack {
  unsigned char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiSize;
};
struct BehaviorFrame {
  const void *node;
  unsigned stackOffset;
  unsigned state;
};
struct BehaviorFrames {
  CombatBehaviorStack stack;
  unsigned capacity;
  union {
    BehaviorFrame *heap;
    BehaviorFrame local[1];
  };
};
struct BehaviorCursor {
  BehaviorFrames *frames;
  unsigned index;
  unsigned depth;
};
class CombatBehaviorThread {
public:
  char stack[0x128];
  BehaviorCursor current;
  char pad[0x158 - 0x128 - sizeof(BehaviorCursor)];
  CombatBehaviorController *pController;
  void SetFailed(bool abFailed) throw();
  void Ascend() throw();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
static inline CombatController *CurrentController() throw() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}
template <class T> class CombatBehaviorContext {
public:
  static T *GetContext() throw() {
    BehaviorCursor current = CombatBehaviorController_pCurrentThread->current;
    BehaviorFrames *frames = current.frames;
    BehaviorFrame *entries =
        (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    return reinterpret_cast<T *>(frames->stack.pBuffer +
                                 entries[current.index].stackOffset);
  }
};

class CombatProjectileAimController {
public:
  virtual ~CombatProjectileAimController() throw();
  virtual void Slot01() throw();
  virtual void Slot02() throw();
  virtual void Slot03() throw();
  virtual void Slot04() throw();
  virtual void Slot05() throw();
  virtual void Slot06() throw();
  virtual void Slot07() throw();
  virtual void Slot08() throw();
  virtual void Slot09() throw();
  virtual bool CheckAim(float afArc) throw();
  bool CheckRange() throw();
};

class CombatBehaviorContextThrow : public CombatBehaviorContext<CombatBehaviorContextThrow> {
public:
  CombatProjectileAimController *pAimController;
  char pad08[0x10];
  BGSEquipIndex EquipIndex;
  bool CheckShouldThrow() const throw();
  bool StartThrow() throw();
};
template <class Context> class CombatBehaviorContextAction {};

extern BGSEquipIndex BGSEquipIndex_INVALID;
extern SettingT<GameSettingCollection> fCombatRangedThrowProjectileFiringArc;

class CombatBehaviorThrow
    : public CombatBehaviorContextAction<CombatBehaviorContextThrow> {
public:
  void Enter();
};

// src: PC_PDB_2019 0x14089a000
void CombatBehaviorThrow::Enter() {
  ActorRef spattacker(CurrentController()->Attacker());
  CombatBehaviorContextThrow *context = CombatBehaviorContextThrow::GetContext();
  if (spattacker.actor->IsStartingAttack(BGSEquipIndex_INVALID) ||
      !spattacker.actor->CanThrow(context->EquipIndex) || !context->CheckShouldThrow() ||
      !CurrentController()->pCombatState->bCanAttack ||
      (context->pAimController &&
       (!context->pAimController->CheckRange() ||
        (context->pAimController &&
         !context->pAimController->CheckAim(fCombatRangedThrowProjectileFiringArc.uValue.f)))) ||
      !context->StartThrow()) {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    thread->SetFailed(true);
    thread->Ascend();
  }
}
}   // namespace f4m_14089a000

// @f4 0x14089a180
// CombatBehaviorThrow::Update   combatbehaviorrangedthrow.cpp:206
namespace f4m_14089a190 {
class HandleManager;
class TESObjectWEAP;

class BSHandleRefObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
	uint32_t QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

class BGSEquipIndex;

enum ATTACK_STATE_ENUM
{
	ATTACK_STATE_15 = 15
};

class Actor : public TESForm, public BSHandleRefObject
{
public:
	ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex aEquipIndex) const;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRefCount();
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld)
				pOld->DecRefCount();
		}
		return *this;
	}
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1 << INDEX_BITS) - 1,
		AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
		IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
	};

	bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
	uint32_t QAge() const { return iBits & AGE_MASK; }

	uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& a) : hUntyped(a.hUntyped) {}
	BSPointerHandle(const Handle& a) : hUntyped(a) {}
	operator bool() const { return hUntyped.iBits != 0; }
	Handle hUntyped;
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_hNull;   // the invalid handle

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
	BSUntypedPointerHandle21_5 hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut)
	{
		const uint32_t uiBits = arHandle.hUntyped.iBits;
		if (uiBits)
		{
			const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
			const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
			BSHandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
			arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
			if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || arSmartPointerOut->QHandleEntryIndex() != uiIndex)
				arSmartPointerOut = 0;
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

// A cached raw pointer, or (when there is none) the handle to resolve; stand-in name.
template <class T>
struct ActorPtrOrHandle
{
	T* pPointer;
	BSPointerHandle<T> hHandle;
	ActorPtrOrHandle(T* apPointer, const BSUntypedPointerHandle<21,5>& ahHandle) : pPointer(apPointer), hHandle(ahHandle) {}
};

// Holds the resolved reference for the scope of the local (spAttacker in the PDB); stand-in name.
template <class T>
struct ActorSmartPtr
{
	NiPointer<T> spPointer;
	T* pPointer;
	ActorSmartPtr(const ActorPtrOrHandle<T>& ar)
	{
		if (ar.hHandle)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ar.hHandle, spPointer);
			pPointer = spPointer;
		}
		else
			pPointer = ar.pPointer;
	}
	operator T*() const { return pPointer; }
};

struct CombatController
{
	uint8_t pad00[0x68];
	BSPointerHandle<Actor> hAttacker;
	uint8_t pad6c[0x178 - 0x6c];
	Actor* pCachedAttacker;

	ActorPtrOrHandle<Actor> GetAttacker() const
	{
		BSPointerHandle<Actor> h(hAttacker);
		return ActorPtrOrHandle<Actor>(pCachedAttacker, pCachedAttacker ? BSUntypedPointerHandle_hNull : h.hUntyped);
	}
};

struct CombatBehaviorTree
{
	uint8_t pad00[0x68];
	CombatController* pController;
};

struct CombatBehaviorStackFrame
{
	uint64_t unk00;
	uint32_t uiDataOffset;
	uint32_t unk0c;
};

struct CombatBehaviorStack
{
	char* pDataBuffer;
	uint64_t unk08;
	uint32_t uiCapacity : 31;
	uint32_t bLocal : 1;
	uint32_t unk14;
	union
	{
		CombatBehaviorStackFrame* pHeap;
		CombatBehaviorStackFrame kLocal[1];
	};

	CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
	template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }
};

struct CombatBehaviorStackObjectPtr
{
	CombatBehaviorStack* pStack;
	uint32_t uiIndex;

	template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
};

class CombatBehaviorThread
{
public:
	bool GetInitialUpdate() const;
	void Ascend();
	CombatBehaviorStackObjectPtr GetCurrentObject() const { return kCurrentObject; }

	uint8_t pad00[0x128];
	CombatBehaviorStackObjectPtr kCurrentObject;
	uint8_t pad138[0x20];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class BGSEquipIndex
{
public:
	uint32_t uiIndex;
};

class CombatBehaviorContextThrow
{
public:
	BGSEquipIndex GetEquipIndex() const { return EquipIndex; }
	uint8_t pad00[0x18];
	BGSEquipIndex EquipIndex;
};

class CombatBehaviorThrow
{
public:
	void Update();
};

// src: PC_PDB_2019 0x14089a190
void CombatBehaviorThrow::Update()
{
	ActorSmartPtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pTree->pController->GetAttacker());
	if (!CombatBehaviorController_pCurrentThread->GetInitialUpdate())
	{
		if (spattacker.pPointer->GetAttackState(CombatBehaviorController_pCurrentThread->GetCurrentObject().Get<CombatBehaviorContextThrow>()->GetEquipIndex()) != ATTACK_STATE_15)
			CombatBehaviorController_pCurrentThread->Ascend();
	}
}
}   // namespace f4m_14089a190

// @f4 0x14089aad0
// CombatBehaviorTree::AddRandomNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextThrow,float (__cdecl CombatBehaviorContextThrow::*)(void)const> > >   combatbehaviortree.inl:56
namespace f4m_14089aae0 {
// BSFixedString: a pooled engine string, one pointer wide. The constructor from text, assignment from text and the
// destructor are bound by name; the move construction and move assignment are called by their addresses.
class BSFixedString
{
public:
	BSFixedString(const char* a_string);
	BSFixedString& operator=(const char* a_string);

	BSFixedString() {}
	~BSFixedString();
	BSFixedString* BSFixedString_ctor(BSFixedString* a_other);
	BSFixedString& BSFixedString_op_assign(BSFixedString&& a_other);

	const char* m_data;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

int FormatTextBuffer(char* a_buffer, size_t a_size, const char* a_format, ...);

// src: RTTI (??_7?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@Z
// V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextThrow@@P81@EBAMXZ@@@@@@@@@@6B@ at
// DAT_142d0e258, the vtable installed here).
extern const void* const DAT_142d0e258;

// The throw context of the combat behaviour (its members are not used here).
class CombatBehaviorContextThrow
{
};

// The chance: an expression that calls a const float member function of the throw context.
struct ChanceExpression
{
	float (CombatBehaviorContextThrow::*m_function)() const;  // 00
};

// The condition: a bool function of one float, called with the chance.
struct RandomCondition
{
	bool (*m_function)(float);   // 00
	ChanceExpression m_argument;  // 08
};

bool RandomBoolChance(float a_chance);

// A behaviour-tree node: vtable, name, the rest of the base part (built by CombatBehaviorTreeNode_ctor).
struct CombatBehaviorTreeNode
{
	const void* const* m_vtable;  // 00
	BSFixedString m_name;         // 08
	void* unk10;                  // 10
	void* unk18;                  // 18
	void* unk20;                  // 20
};

// The conditional node built here: the base node, its condition and a flag set on creation.
struct RandomConditionalNode : CombatBehaviorTreeNode
{
	RandomCondition m_condition;  // 28
	bool m_flag38;                // 38
};

struct TreeBuilder;

// The value returned: what CombatBehaviorTree_AddNode makes of the node's name and the builder.
struct TreeNodeResult
{
	void* m_first;   // 00
	void* m_second;  // 08

	TreeNodeResult(const TreeNodeResult& a_other);
};

void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* a_node);
void CombatBehaviorTreeNode_AddChild(CombatBehaviorTreeNode* a_node, TreeBuilder* a_builder);
TreeNodeResult CombatBehaviorTree_AddNode(const char* a_name, TreeBuilder* a_builder);

// Creates a random node: a conditional node that passes with the given chance, named "RandomNode - <name>", hands
// it to the builder and returns the builder's result for the name.
TreeNodeResult CombatBehaviorTree_AddRandomNode(const char* a_name, const ChanceExpression* a_chance, TreeBuilder* a_builder)
{
	RandomCondition condition;
	condition.m_function = RandomBoolChance;
	condition.m_argument = *a_chance;

	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	RandomConditionalNode* node = static_cast<RandomConditionalNode*>(DAT_1438cc980.Allocate(sizeof(RandomConditionalNode), 0, false));
	if (node)
	{
		CombatBehaviorTreeNode_ctor(node);
		node->m_vtable = &DAT_142d0e258;
		node->m_condition = condition;
		node->m_flag38 = true;
	}
	else
	{
		node = 0;
	}

	char buffer[260];
	FormatTextBuffer(buffer, 260, "RandomNode - %s", a_name);
	node->m_name.BSFixedString_op_assign(BSFixedString(buffer));
	CombatBehaviorTreeNode_AddChild(node, a_builder);
	return CombatBehaviorTree_AddNode(a_name, a_builder);
}
}   // namespace f4m_14089aae0

// @f4 0x14089b4f0
// CombatBehaviorContextThrow::~CombatBehaviorContextThrow
namespace f4m_14089b500 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

// A registered member handler: knows the offset of its member inside the owner.
class MemberHandler
{
public:
    virtual ~MemberHandler();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Destroy(void* member);

    uint64_t unk08;
    uint32_t offset;
};

struct MemberHandlerArray
{
    MemberHandler** data;
    uint64_t unk08;
    uint32_t size;
};

MemberHandlerArray* BSTSingletonImplicit_QInstance();

class CombatProjectileAimController : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* current = m_pObject;
        if (current)
        {
            long count = _InterlockedDecrement(&current->refCount);
            if (count == 0)
                current->DeleteThis();
        }
    }

    T* m_pObject;
};

class TESObjectWEAP;

// Instance data of a weapon; deleted through its virtual destructor when the last reference goes.
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long refCount;
};

template <class T>
class BGSObjectInstanceT
{
public:
    ~BGSObjectInstanceT()
    {
        TBO_InstanceData* current = instanceData;
        if (current)
        {
            long count = _InterlockedDecrement(&current->refCount);
            if (count == 0)
                delete current;
        }
    }

    T* object;
    TBO_InstanceData* instanceData;
};

struct BGSEquipIndex
{
    uint32_t uiIndex;
};

struct AITimeStamp
{
    float fTime;
};

template <class T>
class CombatBehaviorContext
{
public:
    ~CombatBehaviorContext()
    {
        MemberHandlerArray* handlers = BSTSingletonImplicit_QInstance();
        if (handlers->size)
        {
            for (uint32_t i = 0; i < handlers->size; ++i)
            {
                MemberHandler* handler = handlers->data[i];
                handler->Destroy(reinterpret_cast<char*>(this) + handler->offset);
            }
        }
    }
};

// src: PC_PDB_2019 0x14089b500 (layout)
class CombatBehaviorContextThrow : public CombatBehaviorContext<CombatBehaviorContextThrow>
{
public:
    ~CombatBehaviorContextThrow();

    NiPointer<CombatProjectileAimController> spAimController;  // 00
    BGSObjectInstanceT<TESObjectWEAP> Weapon;                   // 08
    BGSEquipIndex EquipIndex;                                   // 18
    AITimeStamp fLastThrowTimeStamp;                            // 1C
};

// src: PC_PDB_2019 0x14089b500
CombatBehaviorContextThrow::~CombatBehaviorContextThrow()
{
}
}   // namespace f4m_14089b500

// @f4 0x14089c020
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextThrow>::LoadGame   combatbehaviortreenode.inl:367
namespace f4m_14089c030 {
class TESForm;
class TBO_InstanceData;
class BGSLoadFormBuffer;

class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(CombatBehaviorStack* apStack, uint32_t auiOffset) : pStack(apStack), uiOffset(auiOffset) {}

        template <class T> T* Get() const { return pStack ? (T*)(pStack->pDataBuffer + uiOffset) : 0; }

        CombatBehaviorStack* pStack;
        uint32_t uiOffset;
    };

    void CheckBuffer(uint32_t auiSize);

    template <class T> ObjectPtr Allocate()
    {
        uint32_t uiObjectSize = T::GetStackSize();
        uiObjectSize = (uiObjectSize + 3) & ~3u;
        uint32_t uiNewSize = uiSize + uiObjectSize;
        CheckBuffer(uiNewSize);
        ObjectPtr kResult(this, uiSize);
        uiSize = uiNewSize;
        new (pDataBuffer + kResult.uiOffset) T();
        return kResult;
    }

    template <class T> void Push(const T& aValue)
    {
        uint32_t uiNewSize = uiSize + sizeof(T);
        CheckBuffer(uiNewSize);
        ObjectPtr kResult(this, uiSize);
        uiSize = uiNewSize;
        T* p = kResult.Get<T>();
        *p = aValue;
    }

    char* pDataBuffer;
    uint32_t uiCapacity;
    uint32_t uiSize;
};

// BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
struct CombatBehaviorStackFrameArray
{
    uint8_t pad00[0x108];
    uint32_t uiSize;
    uint32_t pad10c;
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(CombatBehaviorStack* apStack, uint32_t auiIndex) : pStack(apStack), uiIndex(auiIndex) {}

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    CombatBehaviorStack Stack;
    CombatBehaviorStackFrameArray StackFrameArray;
    uint32_t uiStackPosition;
    uint32_t pad124;
    ObjectPtr ContextPtr; // +0x128
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class CombatBehaviorContextBase
{
};

template <class T, class B>
class CombatBehaviorStaticBlackboardBase : public B
{
};

template <class B>
class CombatStaticBlackboardMemberArray
{
public:
    uint8_t pad00[0x18];
    uint32_t uiSize;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class B>
class CombatStaticBlackboard : public B
{
public:
    CombatStaticBlackboard();

    static uint32_t GetBlackboardSize() { return BSTSingletonImplicit<CombatStaticBlackboardMemberArray<B> >::QInstance().uiSize; }
};

class CombatBehaviorContextThrow : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow, CombatBehaviorContextBase> >
{
public:
    CombatBehaviorContextThrow() : pUnk00(0), kObject(0, 0), uiUnk18(0xFFFFFFFF), fUnk1c(-3.402823466e+38F) {}

    static uint32_t GetStackSize() { return ((GetBlackboardSize() + 3) & ~3u) + sizeof(CombatBehaviorContextThrow); }

    void LoadGame(BGSLoadFormBuffer* apBuffer);

    void* pUnk00;
    BGSObjectInstance kObject;
    uint32_t uiUnk18;
    float fUnk1c;
};

class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const;
};

template <class T>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeNode
{
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const;
};

template <class T>
void CombatBehaviorTreeCreateContextNode<T>::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const
{
    CombatBehaviorStack::ObjectPtr kObject = apThread->Stack.Allocate<T>();
    kObject.Get<T>()->LoadGame(apBuffer);
    apThread->Stack.Push(apThread->ContextPtr);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(&apThread->Stack, apThread->StackFrameArray.uiSize - 1);
}

// src: PC_PDB_2019 0x14089c030
template class CombatBehaviorTreeCreateContextNode<CombatBehaviorContextThrow>;
}   // namespace f4m_14089c030
