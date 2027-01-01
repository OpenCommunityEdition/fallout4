#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <intrin.h>
#include "NiRefObject.h"
#include "Setting.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include <new>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"

// @f4 0x14088e440
// CombatBehaviorContextGun::CombatBehaviorContextGun   combatbehaviorrangedgun.cpp:126
namespace f4m_14088e450 {
// src: PC_PDB_2019 0x14088e450
// CombatBehaviorContextGun::CombatBehaviorContextGun
// Unit: Game/AI/Combat/CombatBehaviorRangedGun.cpp (CombatBehaviorRangedGun.obj)
//
// Building a gun context around the item the attacker has equipped.  The context starts with two
// stopped timers, no aim controller, no equip index, takes the item's object instance as its weapon
// and asks the attacker (the combat controller's cached pointer when it has one, otherwise the
// actor its handle resolves to) which equip index the item sits in.  When the weapon fires a
// projectile the context builds a projectile aim controller owned by the weapon's form and equip
// index, primed with the fire time the attacker's fire animation reports, clones it as the
// suppression controller, and finally arms the two update timers from the attacker's gun state and
// intelligence.
#define BSTARRAY_SPECIAL_MEMBERS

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

// src: PC_PDB_2019 TESObjectWEAP::Data  (shared/tesforms/objects/tesobjectweap.h)
class WeaponData
{
public:
    uint64_t unk000[34];                    // +0x000
    unsigned int uiFlags;                   // +0x110
};

// src: PC_PDB_2019 TESObjectWEAP  (shared/tesforms/objects/tesobjectweap.h)
class TESObjectWEAP : public TESForm
{
public:
    uint64_t unk020[47];                    // +0x020
    WeaponData Data;                        // +0x198
};

// The weapon data an object instance carries: it overrides the form's field by field.
class WeaponInstanceData : public TBO_InstanceData
{
public:
    uint64_t unk010[32];                    // +0x010
    unsigned int uiFlags;                   // +0x110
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

// src: PC_PDB_2019 AITimeStamp  (game/ai/aitimer.h)
class AITimeStamp
{
public:
    AITimeStamp() : fTimeStamp(-FLT_MAX) { }

    float fTimeStamp;
};

// The time the combat AI is running on.
extern float AITimer_fTimer;

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
class AITimer
{
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) { }

    bool Elapsed() const { return AITimer_fTimer - fStartTime >= fTargetTime; }

    void Reset(float afTime)
    {
        fStartTime = AITimer_fTimer;
        fTargetTime = afTime;
    }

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

class BSFixedString
{
public:
    ~BSFixedString();

    const char* pData;
};

// The animation event whose payload carries the weapon's fire time.
extern BSFixedString FixedStrings_strWeaponFire;

class NiAVObject;
class BGSProjectile;
class TESAmmo;
class BGSAction;
class TESIdleForm;
class ScrapHeap;
class ActorStance;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class CombatController;

// src: PC_PDB_2019 NiPoint3  (gamebryo/corelibs/nimain/nipoint3.h)
class NiPoint3
{
public:
    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 NiPoint2  (gamebryo/corelibs/nimain/nipoint2.h)
class NiPoint2
{
public:
    float x;
    float y;
};

// src: PC_PDB_2019 BGSEquipIndex  (shared/tesforms/character/bgsequipindex.h)
class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0xffffffff) { }

    unsigned int uiIndex;
};

// src: PC_PDB_2019 ActionInput  (shared/misc/bgsactiondata.h)
class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        ACTIONPRIORITY_DEFAULT = 0
    };

    // src: PC_PDB_2019 ActionInput::Data  (shared/misc/bgsactiondata.h)
    struct Data
    {
        Data(const BGSEquipIndex& arEquipIndex) : uiData(arEquipIndex.uiIndex) { }

        union
        {
            float fData;
            int iData;
            unsigned int uiData;
        };
    };

    virtual ~ActionInput();

    NiPointer<TESObjectREFR> spRef;                                             // +0x08
    NiPointer<TESObjectREFR> spTargetRef;                                       // +0x10
    BGSAction* pAction;                                                         // +0x18
    ACTIONPRIORITY ePriority;                                                   // +0x20
    Data ActionData;                                                            // +0x24
};

// src: PC_PDB_2019 ActionOutput  (shared/misc/bgsactiondata.h)
class ActionOutput
{
public:
    BSFixedString AnimEvent;                                                    // +0x00
    BSFixedString TargetAnimEvent;                                              // +0x08
    int iResult;                                                                // +0x10
    TESIdleForm* pSequence;                                                     // +0x18
    const TESIdleForm* pAnimObjIdle;                                            // +0x20
    unsigned int uiSequenceIndex;                                               // +0x28
};

// src: PC_PDB_2019 BGSActionData  (shared/misc/bgsactiondata.h)
class BGSActionData : public ActionInput, public ActionOutput
{
public:
    ~BGSActionData() { }

    unsigned int uiFlags;                                                       // +0x58
};

// src: PC_PDB_2019 TESActionData  (game/ai/tesactiondata.h)
class TESActionData : public BGSActionData
{
};

// src: PC_PDB_2019 BSScrapArrayAllocator  (bscore/bsscraparray.h)
class BSScrapArrayAllocator
{
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;                                                      // +0x00
    void* pBuffer;                                                              // +0x08
    unsigned int uiAllocSize;                                                   // +0x10
};

// src: PC_PDB_2019 BSScrapArray<T>  (bscore/bsscraparray.h)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSScrapArray()
    {
        T* pItem = static_cast<T*>(pBuffer);
        if (pItem != 0)
        {
            const unsigned int uiSize = size;
            for (unsigned int ui = 0; ui < uiSize; ui++)
            {
                pItem->~T();
                pItem++;
            }

            Deallocate();
            size = 0;
        }
    }
};

class AnimationSystemUtils
{
public:
    // src: PC_PDB_2019 AnimationSystemUtils::UtilsClipData  (shared/animation/animationsystemutils.h)
    struct UtilsClipData
    {
        ~UtilsClipData();

        const void* pClipData;                                                  // +0x00
        const void* pAnimData;                                                  // +0x08
        float fPlaybackSpeed;                                                   // +0x10
        float fMotionWeight;                                                    // +0x14
        float fCurrentTime;                                                     // +0x18
    };
};

class Actor;

// src: PC_PDB_2019 CombatAnimation  (game/ai/combat/combatanimation.h)
class CombatAnimation
{
public:
    // the animation the context asks about; the enumerator value is the one at the call site
    enum ANIM
    {
        ANIM_NONE = 0,
        ANIM_FIRE = 14
    };

    enum STATE
    {
        STATE_NONE = 0
    };

    CombatAnimation(Actor* apActor, ANIM aeAnim, ActionInput::Data aActionData);

    bool Check();
    bool GetEventData(const BSFixedString& arEvent, float& arfTime);

    TESActionData ActionData;                                                   // +0x00
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;                 // +0x60
    STATE eState;                                                               // +0x80
};

// src: PC_PDB_2019 GUN_STATE  — the enumerator values are the ones at the call sites
enum GUN_STATE
{
    GUN_STATE_NONE = 0,
    GUN_STATE_FIRE = 1,
    GUN_STATE_RELOAD = 6
};

// src: PC_PDB_2019 ACTOR_INTELLIGENCE_LEVEL — the enumerator value is the one at the call site
enum ACTOR_INTELLIGENCE_LEVEL
{
    ACTOR_INTELLIGENCE_LEVEL_LOWEST = 0,
    ACTOR_INTELLIGENCE_LEVEL_AVERAGE = 2
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot* apEquipSlot) const;
};

// src: PC_PDB_2019 0x140d89f00
class Actor : public TESObjectREFR
{
public:
    NiAVObject* GetFireNode(BGSEquipIndex aEquipIndex) const;
    bool CanUseGunState(GUN_STATE aeGunState) const;
    ACTOR_INTELLIGENCE_LEVEL GetIntelligenceLevel() const;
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
    void SetBit(unsigned int auiBit, bool abSet)
    {
        if (abSet)
            iFlags |= (T)(1 << auiBit);
        else
            iFlags &= (T)~(1 << auiBit);
    }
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

// src: PC_PDB_2019 CombatObject  (game/ai/combat/combatobject.h)
class CombatObject : public NiRefObject
{
public:
    virtual int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
};

// src: PC_PDB_2019 CombatAimControllerBase  (game/ai/combat/combataimcontroller.h)
class CombatAimControllerBase : public CombatObject
{
};

class CombatProjectileAimController;

// src: PC_PDB_2019 CombatAimController  (game/ai/combat/combataimcontroller.h)
class CombatAimController : public CombatAimControllerBase
{
public:
    // the enumerator values are the ones at the call sites
    enum PRIORITY
    {
        PRIORITY_DEFAULT = 0,
        PRIORITY_SUPPRESS = 3,
        PRIORITY_FIRE = 4
    };

    virtual bool CheckAim(const ActorStance& arStance, const NiPoint3& arLocation,
                          TESObjectREFR& arTarget);
    virtual void AimAtOffset(void* apFirst, void* apSecond, const NiPoint3& arOffset);
    virtual bool CheckExactAim(const NiPoint3& arLocation);
    virtual bool CheckAim(const NiPoint3& arFirst, const NiPoint3& arSecond);
    virtual bool CheckAim(const NiPoint3& arLocation);
    virtual bool CheckAim(float afDistance);
    virtual bool CheckExactAim(const ActorStance& arStance, const NiPoint3& arFirst,
                               const NiPoint3& arSecond, const NiPoint3& arThird);
    virtual NiPoint3 GetTargetLocation() const;
    virtual void Update();
    virtual void ClearCombatController();

    void ClearAim();

    void SetPriority(PRIORITY aePriority)
    {
        ePriority = aePriority;
        eCurrentPriority = aePriority;
    }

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
                                  const BGSObjectInstance& arItem,
                                  NiAVObject* apFireNode,
                                  float afMaxRange,
                                  CombatAimController::PRIORITY aePriority);

    virtual CombatProjectileAimController* Clone() const;

    void SetMaxRange(float afMaxRange) { Range.fMaxRange = afMaxRange; }

    BGSProjectile* pProjectile;                                             // +0x40
    float fProjectileSpeed;                                                 // +0x48
    float fProjectileRadius;                                                // +0x4c
    float fProjectileDelay;                                                 // +0x50
    NiPoint3 AnticipatedLocation;                                           // +0x54
    NiPoint3 AnticipatedRotation;                                           // +0x60
    NiPoint2 AnticipatedAimAngles;                                          // +0x6c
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

// src: PC_PDB_2019 CombatUtilities  (game/ai/combat/combatutilities.h)
class CombatUtilities
{
public:
    static float GetProjectileMaximumRange(BGSProjectile* apProjectile, float afProjectileSpeed);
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
    virtual float GetOptimalRange() const;
    virtual float GetMaxRange() const;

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

// The aim variance a gun aim controller starts at.
extern float DAT_14371d990;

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

// src: PC_PDB_2019 CombatBehaviorContextGun  (game/ai/combat/combatbehaviorrangedgun.h)
class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun>
{
public:
    CombatBehaviorContextGun(const CombatInventoryItem* apEquippedItem);

    AITimer TargetUpdateTimer;                                              // +0x00
    AITimer GunStateUpdateTimer;                                            // +0x08
    NiPointer<CombatProjectileAimController> spAimController;               // +0x10
    NiPointer<CombatProjectileAimController> spSuppressionAimController;    // +0x18
    CombatProjectileAimController* pCurrentAimController;                   // +0x20
    BGSObjectInstanceT<TESObjectWEAP> Weapon;                               // +0x28
    BGSEquipIndex EquipIndex;                                               // +0x38
};

// src: PC_PDB_2019 0x14088e450
CombatBehaviorContextGun::CombatBehaviorContextGun(const CombatInventoryItem* apEquippedItem)
    : pCurrentAimController(0)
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
            const BGSEquipIndex kEquipIndex = EquipIndex;
            pAimController = new (pStorage) CombatProjectileAimController(
                CombatBehaviorAccessors::GetCombatController(), pProjectile, Weapon,
                spattacker.pActor->GetFireNode(kEquipIndex), apEquippedItem->GetMaxRange(),
                CombatAimController::PRIORITY_FIRE);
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

        const WeaponInstanceData* const pInstanceData =
            static_cast<const WeaponInstanceData*>(Weapon.spInstanceData.m_pObject);
        bool bSilenced;
        if (pInstanceData != 0)
            bSilenced = ((pInstanceData->uiFlags >> 15) & 1) != 0;
        else
            bSilenced = ((Weapon.QObject()->Data.uiFlags >> 15) & 1) != 0;

        spAimController.m_pObject->Flags.SetBit(10, bSilenced);

        float ffireTime = 0.0f;
        CombatAnimation fireAnim(spattacker.pActor, CombatAnimation::ANIM_FIRE, EquipIndex);

        if (!spAimController.m_pObject->Flags.GetBit(10) && fireAnim.Check()
            && fireAnim.GetEventData(FixedStrings_strWeaponFire, ffireTime))
        {
            spAimController.m_pObject->fFireTime = ffireTime;
        }

        spAimController.m_pObject->fAimVariance = DAT_14371d990;

        CombatProjectileAimController* const pAim = spAimController.m_pObject;
        if (pAim->UpdateTimer.Elapsed() && pAim->Flags.IsBitClear(1))
            pAim->Update();

        spSuppressionAimController = spAimController.m_pObject->Clone();

        spSuppressionAimController.m_pObject->SetPriority(CombatAimController::PRIORITY_SUPPRESS);
        spSuppressionAimController.m_pObject->Flags.SetMask(0x2000);
        CombatProjectileAimController* const pRangeOwner = spSuppressionAimController.m_pObject;
        pRangeOwner->SetMaxRange(
            CombatUtilities::GetProjectileMaximumRange(pProjectile, 0.0f));
        CombatProjectileAimController* const pSuppression = spSuppressionAimController.m_pObject;
        pSuppression->Flags.SetMask(2);
        pSuppression->ClearAim();

        pCurrentAimController = spAimController.m_pObject;
    }

    GunStateUpdateTimer.Reset(
        spattacker.pActor->CanUseGunState(GUN_STATE_FIRE)
            || spattacker.pActor->CanUseGunState(GUN_STATE_RELOAD) ? 0.0f : -FLT_MAX);
    TargetUpdateTimer.Reset(
        spAimController.m_pObject != 0
            && spattacker.pActor->GetIntelligenceLevel() >= ACTOR_INTELLIGENCE_LEVEL_AVERAGE
            ? 0.0f : -FLT_MAX);
}
}   // namespace f4m_14088e450

// @f4 0x14088f6d0
// CombatBehaviorContextGun::CheckAmmo   combatbehaviorrangedgun.cpp:318
namespace f4m_14088f6e0 {
class HandleManager;

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

// Only the members this function needs.
class TESForm
{
public:
    virtual ~TESForm();

    void* pSourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short usInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

struct BGSEquipIndex
{
    unsigned int uiIndex;  // guess
};

class Actor : public TESForm, public BSHandleRefObject
{
public:
    unsigned int GetCurrentAmmoCount(BGSEquipIndex);
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    unsigned int iHandle;  // guess

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

    operator bool() const { return iHandle != 0; }
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;  // an empty handle (guess)

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>, 16 bytes; member names are guesses)
// An actor known either by a cached pointer or, when there is none, by its handle.
template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;                 // +00
    BSPointerHandle<T> hObject; // +08

    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_hNull : ahObject)
    {
    }
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>, 16 bytes; member names are guesses)
// The object of a CombatHandlePtrProxy; a reference is held only when it was looked up through the handle.
template <class T>
class CombatHandlePtr
{
public:
    NiPointer<T> spObject;  // +00
    T* pObject;             // +08

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }

    operator T*() const { return pObject; }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table field names are guesses from their use here; offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value> struct BSTHashMapTraits {};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class BSFixedString;
class CombatDelegateBase;
template <class T, int N> class BSTSmallArray;
class CombatBehaviorTree;
struct CombatBehaviorThread;
struct CombatBehaviorController;
class CombatBehaviorTreeNode;

// Member names in the combat state and behavior layouts are inferred.
struct CombatController
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> delegates;
    uint32_t uiUnknown30; // meaning unknown
    uint32_t uiUnknown34; // meaning unknown
    uint64_t uiUnknown38; // meaning unknown
    class CombatGroup* group;
    class CombatState* state;
    class CombatInventory* inventory;
    class CombatBlackboard* blackboard;
    CombatBehaviorController* behavior;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    uint32_t uiUnknown70; // meaning unknown
    uint32_t uiUnknown74; // meaning unknown
    uint32_t uiUnknown78; // meaning unknown
    uint64_t uiUnknown80; // meaning unknown
    float uiUnknown88; // meaning unknown
    float uiUnknown8C; // meaning unknown
    uint32_t uiUnknown90; // meaning unknown
    BSTArray<class CombatAimController*> aimControllers;
    class CombatAimController* aimController;
    uint64_t uiUnknownB8; // meaning unknown
    BSTArray<class CombatViewController*> viewControllers;
    class CombatViewController* viewController;
    BSTArray<class CombatArea*> areas;
    class CombatArea* area;
    BSTArray<class CombatTargetSelector*> selectors;
    NiPointer<class CombatTargetSelector> targetSelector;
    uint64_t uiUnknown120; // meaning unknown
    BSTArray<class CombatObject*> objects;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> behaviorTrees;
    uint32_t uiUnknown170; // meaning unknown
    Actor* pCachedAttacker;
};

struct CombatBehaviorController
{
    BSTHashMap<BSFixedString, class CombatBehaviorResource*> resources;
    BSTArray<CombatBehaviorThread*> threads;
    BSTArray<CombatBehaviorThread*> queuedThreads;
    uint64_t uiUnknown60; // meaning unknown
    CombatController* pCombatController;
};

struct CombatContextEntry
{
    const CombatBehaviorTreeNode* node;
    unsigned int contextOffset;
};

struct CombatBehaviorContextStack
{
    char* buffer;
    uint64_t uiUnknown08; // meaning unknown
    uint32_t entryCapacity;
    union {
        CombatContextEntry* heapEntries;
        // The small-array allocator holds 256 bytes of node/offset pairs locally.
        CombatContextEntry localEntries[16];
    };
    uint32_t entryCount;
};

struct CombatBehaviorThread
{
    CombatBehaviorContextStack stack;
    uint32_t uiUnknown120; // meaning unknown
    CombatBehaviorContextStack* contextStack;
    uint32_t contextIndex;
    const CombatBehaviorTreeNode* currentNode;
    const CombatBehaviorTreeNode* previousNode;
    uint32_t uiUnknown148; // meaning unknown
    uint32_t uiUnknown14C; // meaning unknown
    uint32_t uiUnknown150; // meaning unknown
    uint32_t threadID;
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class BaseFormComponent { public: virtual ~BaseFormComponent(); };
class BSFixedString { public: const char* pData; };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };

class TESObject : public TESForm
{
};

class BGSTransform;
class BGSMaterialSwap;
class DestructibleObjectData;
class BGSKeyword;

namespace BGSMod
{
    namespace Template
    {
        class Template;

        class Items : public BaseFormComponent
        {
        public:
            BSTArray<Template*> Templates;  // +08 guess
        };
    }
}

class BGSPreviewTransform : public BaseFormComponent
{
public:
    BGSTransform* pTransform;  // +08 guess
};

class BGSSoundTagComponent : public BaseFormComponent
{
};

class TESBoundObject : public TESObject
{
public:
    struct BOUND_DATA
    {
        short sMinX;  // guess
        short sMinY;  // guess
        short sMinZ;  // guess
        short sMaxX;  // guess
        short sMaxY;  // guess
        short sMaxZ;  // guess
    };

    BOUND_DATA BoundData;                       // +20
    BGSMod::Template::Items ObjectTemplate;     // +30
    BGSPreviewTransform PreviewTransform;       // +50
    BGSSoundTagComponent SoundTagComponent;     // +60
};

class TESFullName : public BaseFormComponent
{
public:
    BSFixedString strFullName;  // +08 guess
};

class TESModel : public BaseFormComponent
{
public:
    BSFixedString strModel;           // +08 guess
    unsigned int* pTextures;          // +10 guess
    unsigned int* pMaterials;         // +18 guess
    unsigned int* pAddons;            // +20 guess
    unsigned char ucNumTextures;      // +28 guess
    unsigned char ucNumMaterials;     // +29 guess
    unsigned char ucNumAddons;        // +2A guess
};

class BGSModelMaterialSwap : public TESModel
{
public:
    BGSMaterialSwap* pSwapForm;       // +30 guess
    float fColorRemappingIndex;       // +38 guess
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    DestructibleObjectData* pData;  // +08 guess
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    BGSKeyword** pKeywords;      // +10 guess
    unsigned int uiNumKeywords;  // +18 guess
};

// Component names follow the weapon's vtables. Member names below are inferred.
class TESIcon : public BaseFormComponent { BSFixedString textureName; };
class TESEnchantableForm : public BaseFormComponent
{
    class EnchantmentItem* enchantment;
    unsigned short castingType, amount;
};
class BGSEquipType : public BaseFormComponent { class BGSEquipSlot* equipSlot; };
class BGSPreloadable : public BaseFormComponent {};
class BGSMessageIcon : public BaseFormComponent { TESIcon icon; };
class BGSPickupPutdownSounds : public BaseFormComponent
{
    class BGSSoundDescriptorForm* pickup;
    class BGSSoundDescriptorForm* putdown;
};
class BGSBlockBashData : public BaseFormComponent
{
    class BGSImpactDataSet* impactDataSet;
    class BGSMaterialType* material;
};
class BGSLocalizedStringDL { uint32_t stringID; };
class TESDescription : public BaseFormComponent
{
    uint32_t uiUnknown08; // meaning unknown
    uint32_t uiUnknown0C; // meaning unknown
    BGSLocalizedStringDL description;
};
class BGSInstanceNamingRulesForm : public BaseFormComponent { class BGSInstanceNamingRules* rules; };
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    volatile long uiRefCount;
};

class TESAmmo;
class TESObjectWEAP : public TESBoundObject, public TESFullName, public BGSModelMaterialSwap,
                      public TESIcon, public TESEnchantableForm, public BGSDestructibleObjectForm,
                      public BGSEquipType, public BGSPreloadable, public BGSMessageIcon,
                      public BGSPickupPutdownSounds, public BGSBlockBashData, public BGSKeywordForm,
                      public TESDescription, public BGSInstanceNamingRulesForm
{
public:
    struct InstanceData : public TBO_InstanceData
    {
        // Each member is individually initialized by the InstanceData constructor.
        uint64_t uiUnknown10; // meaning unknown
        uint64_t uiUnknown18; // meaning unknown
        uint64_t uiUnknown20; // meaning unknown
        uint64_t uiUnknown28; // meaning unknown
        uint64_t uiUnknown30; // meaning unknown
        uint64_t uiUnknown38; // meaning unknown
        uint64_t uiUnknown40; // meaning unknown
        uint64_t uiUnknown48; // meaning unknown
        uint64_t uiUnknown50; // meaning unknown
        uint64_t uiUnknown58; // meaning unknown
        uint64_t uiUnknown60; // meaning unknown
        TESAmmo* pAmmo; // name inferred
    };
    InstanceData Data; // name inferred
};
template <class T>
class BGSObjectInstanceT
{
public:
    T* pObject;
    typename T::InstanceData* pInstanceData;
};

class AITimer
{
public:
    float fStartTime, fDuration; // names inferred
};

class CombatProjectileAimController;
template <class T> class CombatBehaviorContext {};

class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun>
{
public:
    AITimer TargetUpdateTimer;
    AITimer GunStateUpdateTimer;
    NiPointer<CombatProjectileAimController> spAimController;
    NiPointer<CombatProjectileAimController> spSuppressionAimController;
    CombatProjectileAimController* pCurrentAimController;
    BGSObjectInstanceT<TESObjectWEAP> Weapon;
    BGSEquipIndex EquipIndex;

    bool CheckAmmo() const;
};

// src: PC_PDB_2019 0x14088f6e0
bool CombatBehaviorContextGun::CheckAmmo() const
{
    CombatController* controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
    CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(
        controller->pCachedAttacker, controller->hAttacker));
    TESAmmo* ammo = Weapon.pInstanceData ? Weapon.pInstanceData->pAmmo : Weapon.pObject->Data.pAmmo;
    return !ammo || spattacker.pObject->GetCurrentAmmoCount(EquipIndex) != 0;
}
}   // namespace f4m_14088f6e0

// @f4 0x14088f9c0
// CombatBehaviorContextGun::CheckAim   combatbehaviorrangedgun.cpp:358
namespace f4m_14088f9d0 {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        if (lCount == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        if ((lCount & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TESForm {
public:
    virtual ~TESForm();

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
};

class MagicTarget {
public:
    virtual ~MagicTarget();

    void* pUnknown08;
    void* pUnknown10;
};

class IMovementState {
public:
    virtual ~IMovementState();
};

class ActorState : public IMovementState {
public:
    // Bits 25-27 of the first flags word.
    unsigned int GetFlags1Bits25() const { return (uiFlags1 >> 25) & 7; }

    // Bits 11-13 of the second flags word.
    unsigned int GetFlags2Bits11() const { return (uiFlags2 >> 11) & 7; }
    // Bits 14-17 of the second flags word (written by SetGunState).
    unsigned int GetGunState() const { return (uiFlags2 >> 14) & 0xF; }

    unsigned int uiFlags1;    // +0x08
    unsigned int uiFlags2;    // +0x0c
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Declared noalias: the game's callers treat this call as keeping no pointer to its arguments (the CombatHandlePtr
    // fields stay in registers across later direct calls); noalias makes callers here assume the same.
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};

// The handle a proxy stores when it already holds the pointer (bss).
extern const BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;

// A reference to an actor that is either a cached pointer or a handle to look up.
template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* apPtr, BSPointerHandle<T> ahHandle) : pPtr(apPtr), hHandle(apPtr ? BSUntypedPointerHandle_hNull : ahHandle) {}

    T* pPtr;
    BSPointerHandle<T> hHandle;
};

// A resolved proxy: keeps the looked-up actor alive while it is used.
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy) {
        if (arProxy.hHandle.m_uiHandle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPtr);
            pPtr = spPtr;
        } else {
            pPtr = arProxy.pPtr;
        }
    }

    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }

    NiPointer<T> spPtr;
    T* pPtr;
};

class CombatState;

class CombatController {
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }
    CombatState* GetCombatState() const { return pCombatState; }

    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    CombatState* pCombatState;                // +0x048
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    BSPointerHandle<Actor> hAttacker;         // +0x068
    BSPointerHandle<Actor> hTarget;           // +0x06c
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    uint32_t uiCachedHandleCount;             // +0x170
    NiPointer<Actor> spCachedAttacker;        // +0x178
    NiPointer<Actor> spCachedTarget;          // +0x180
};

class CombatBehaviorThread;

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorController {
public:
    static CombatController* GetCurrentCombatController();

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    CombatController* pCombatController;      // +0x68
};

class CombatBehaviorThread {
public:
    void Ascend();

    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    CombatBehaviorController* pController;    // +0x158
    CombatBehaviorThread* pParent;            // +0x160
};

inline CombatController* CombatBehaviorController::GetCurrentCombatController()
{
    return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

extern SettingT<GameSettingCollection> fCombatRangedGunBlindFireFiringArc;
extern SettingT<GameSettingCollection> fCombatRangedGunSuppressionFiringArc;
extern SettingT<GameSettingCollection> fCombatRangedGunProjectileFiringArc;

class AITimer {
public:
    float fStartTime;
    float fDuration;
};

class CombatProjectileAimController : public NiRefObject {
public:
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual bool CheckAim(float afArc);    // slot 10
};

class TESObjectWEAP;

template <class T>
class BGSObjectInstanceT {
public:
    T* pObject;
    void* pInstanceData;
};

class BGSEquipIndex {
public:
    uint32_t uiIndex;
};

template <class T>
class CombatBehaviorContext {
};

class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun> {
public:
    bool CheckAim() const;

    AITimer TargetUpdateTimer;                                             // +0x00
    AITimer GunStateUpdateTimer;                                           // +0x08
    NiPointer<CombatProjectileAimController> spAimController;              // +0x10
    NiPointer<CombatProjectileAimController> spSuppressionAimController;   // +0x18
    CombatProjectileAimController* pCurrentAimController;                  // +0x20
    BGSObjectInstanceT<TESObjectWEAP> Weapon;                              // +0x28
    BGSEquipIndex EquipIndex;                                              // +0x38
};

// src: PC_PDB_2019 0x14088f9d0
bool CombatBehaviorContextGun::CheckAim() const
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController::GetCurrentCombatController()->GetAttacker());
    float fArc;
    if (spattacker->GetFlags2Bits11() >= 2 && spattacker->GetFlags2Bits11() <= 5 &&
        !(spattacker->GetGunState() == 6 || spattacker->GetGunState() == 8)) {
        fArc = fCombatRangedGunBlindFireFiringArc.uValue.f;
    } else if (pCurrentAimController != spAimController) {
        fArc = fCombatRangedGunSuppressionFiringArc.uValue.f;
    } else {
        fArc = fCombatRangedGunProjectileFiringArc.uValue.f;
    }
    return pCurrentAimController ? pCurrentAimController->CheckAim(fArc) : true;
}
}   // namespace f4m_14088f9d0

// @f4 0x14088fea0
// CombatBehaviorContextGun::CalcBurstFireTime   combatbehaviorrangedgun.cpp:447
namespace f4m_14088feb0 {
class HandleManager;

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

class TESForm
{
public:
	virtual ~TESForm();
	uint8_t pad08[0x18];
};

class TESObjectREFR : public TESForm
{
};

class Actor : public TESObjectREFR, public BSHandleRefObject
{
public:
	uint8_t pad30[0xd0 - 0x30];
	struct { NiPoint3 location; } data;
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
			T* pOld = m_pObject;
			if (apObject)
				apObject->IncRefCount();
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
	// Inline in the engine header; the game keeps one out-of-line copy of it (0x140023870).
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

extern BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;   // the invalid handle

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtrProxy
{
public:
	CombatHandlePtrProxy(T* apObject, BSPointerHandle<T> ahObject)
		: pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_hNull : ahObject) {}

	T* pObject;                 // 00
	BSPointerHandle<T> hObject; // 08
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtr
{
public:
	CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
	{
		if (arProxy.hObject)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
			pObject = spObject;
		}
		else
			pObject = arProxy.pObject;
	}

	NiPointer<T> spObject;      // 00
	T* pObject;                 // 08
};

class CombatController
{
public:
	uint8_t pad00[0x68];
	BSPointerHandle<Actor> hAttacker;   // 68
	BSPointerHandle<Actor> hTarget;     // 6C
	uint8_t pad70[0x178 - 0x70];
	Actor* pCachedAttacker;             // 178
	Actor* pCachedTarget;               // 180

	CombatHandlePtrProxy<Actor> GetAttacker() const
	{
		return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker);
	}

	CombatHandlePtrProxy<Actor> GetTarget() const
	{
		return CombatHandlePtrProxy<Actor>(pCachedTarget, hTarget);
	}
};

class CombatBehaviorController
{
public:
	uint8_t pad00[0x68];
	CombatController* pCombatController;  // 68
};

class CombatBehaviorThread
{
public:
	uint8_t pad00[0x158];
	CombatBehaviorController* pController;  // 158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class TESObjectWEAP;
class CombatProjectileAimController;

template <class T>
class BGSObjectInstanceT
{
public:
	T* pObject;             // 00
	void* pInstanceData;    // 08
};

class CombatAIFormulas
{
public:
	static float CalcRangedGunBurstFireTime(Actor* apAttacker, Actor* apTarget, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
	static float CalcRangedGunSuppressionBurstFireTime(Actor* apAttacker, Actor* apTarget, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

namespace BSRandom
{
	float Float(float afMin, float afMax);
}

// The shortest burst the suppression path keeps firing for.
extern const float DAT_14371e008;

class AITimer
{
public:
	float fStartTime;   // 00
	float fTargetTime;  // 04
};

class CombatBehaviorContextGun
{
public:
	float CalcSuppressiveFireTime() const;
	float CalcBurstFireTime() const;

	AITimer TargetUpdateTimer;                                              // 00
	AITimer GunStateUpdateTimer;                                            // 08
	NiPointer<CombatProjectileAimController> spAimController;               // 10
	NiPointer<CombatProjectileAimController> spSuppressionAimController;    // 18
	CombatProjectileAimController* pCurrentAimController;                   // 20
	BGSObjectInstanceT<TESObjectWEAP> Weapon;                               // 28
	uint32_t EquipIndex;                                                    // 38
};

// src: PC_PDB_2019 0x14088feb0
float CombatBehaviorContextGun::CalcBurstFireTime() const
{
	CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
	CombatHandlePtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget());
	float fBurstTime;
	if (pCurrentAimController != spAimController)
	{
		float fMinimumTime = DAT_14371e008;
		float fRandom = BSRandom::Float(0.0f, 0.5f);
		float fSuppressionTime = CalcSuppressiveFireTime() + fRandom;
		fSuppressionTime = fSuppressionTime > fMinimumTime ? fSuppressionTime : fMinimumTime;
		fBurstTime = CombatAIFormulas::CalcRangedGunSuppressionBurstFireTime(spattacker.pObject, sptarget.pObject, Weapon);
		if (fBurstTime >= fSuppressionTime)
			fBurstTime = fSuppressionTime;
	}
	else
	{
		fBurstTime = CombatAIFormulas::CalcRangedGunBurstFireTime(spattacker.pObject, sptarget.pObject, Weapon);
	}
	return fBurstTime;
}
}   // namespace f4m_14088feb0

// @f4 0x1408900c0
// CombatBehaviorContextGun::CalcCooldownTime   combatbehaviorrangedgun.cpp:457
namespace f4m_1408900d0 {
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
	uint8_t pad00[0x158];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

template <class T>
class BGSObjectInstanceT
{
public:
	T* pObject;
	void* pInstanceData;
};

struct BGSEquipIndex { uint32_t uiIndex; };

struct AITimer { float fStart; float fEnd; };
class CombatProjectileAimController;

class CombatAIFormulas
{
public:
	static float CalcRangedGunCooldownTime(Actor* apAttacker, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

template <class T> class CombatBehaviorContext {};

class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun>
{
public:
	float CalcCooldownTime() const;

	AITimer TargetUpdateTimer;
	AITimer GunStateUpdateTimer;
	CombatProjectileAimController* spAimController;
	CombatProjectileAimController* spSuppressionAimController;
	CombatProjectileAimController* pCurrentAimController;
	BGSObjectInstanceT<TESObjectWEAP> Weapon;
	BGSEquipIndex EquipIndex;
};

// src: PC_PDB_2019 0x1408900d0
float CombatBehaviorContextGun::CalcCooldownTime() const
{
	ActorSmartPtr<Actor> spAttacker(CombatBehaviorController_pCurrentThread->pTree->pController->GetAttacker());
	return CombatAIFormulas::CalcRangedGunCooldownTime(spAttacker, Weapon);
}
}   // namespace f4m_1408900d0

// @f4 0x1408901a0
// CombatBehaviorContextGun::CalcFireWaitTime   combatbehaviorrangedgun.cpp:466
namespace f4m_1408901b0 {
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
	uint8_t pad00[0x158];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

template <class T>
class BGSObjectInstanceT
{
public:
	T* pObject;
	void* pInstanceData;
};

struct BGSEquipIndex { uint32_t uiIndex; };

struct AITimer { float fStart; float fEnd; };
class CombatProjectileAimController;

class CombatAIFormulas
{
public:
	static float CalcRangedGunFireWaitTime(Actor* apAttacker, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
	static float CalcRangedGunSuppressionFireWaitTime(Actor* apAttacker, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

template <class T> class CombatBehaviorContext {};

class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun>
{
public:
	float CalcFireWaitTime() const;

	AITimer TargetUpdateTimer;
	AITimer GunStateUpdateTimer;
	CombatProjectileAimController* spAimController;
	CombatProjectileAimController* spSuppressionAimController;
	CombatProjectileAimController* pCurrentAimController;
	BGSObjectInstanceT<TESObjectWEAP> Weapon;
	BGSEquipIndex EquipIndex;
};

// src: PC_PDB_2019 0x1408901b0
float CombatBehaviorContextGun::CalcFireWaitTime() const
{
	ActorSmartPtr<Actor> spAttacker(CombatBehaviorController_pCurrentThread->pTree->pController->GetAttacker());
	if (pCurrentAimController != spAimController)
		return CombatAIFormulas::CalcRangedGunSuppressionFireWaitTime(spAttacker, Weapon);
	else
		return CombatAIFormulas::CalcRangedGunFireWaitTime(spAttacker, Weapon);
}
}   // namespace f4m_1408901b0

// @f4 0x140890310
// CombatBehaviorContextGun::CalcSuppressiveFireTime   combatbehaviorrangedgun.cpp:483
namespace f4m_140890320 {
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

class CombatGroup
{
public:
	float GetTargetLastAttackTime(Actor* apTarget) const;
};

class AITimeStamp
{
public:
	float fTime;
};

extern float AITimer_fTimer;   // the current AI time
extern float DAT_14371dfd8;
extern float DAT_14371dfc0;

class CombatState
{
public:
	uint8_t pad00[0x21];
	bool bTargetUnreachable21;
	uint8_t pad22[0x48 - 0x22];
	AITimeStamp kTimeStamp48;
};

struct CombatController
{
	uint8_t pad00[0x40];
	CombatGroup* pCombatGroup;
	CombatState* pCombatState;
	uint8_t pad50[0x68 - 0x50];
	BSPointerHandle<Actor> hAttacker;
	BSPointerHandle<Actor> hTarget;
	uint8_t pad70[0x178 - 0x70];
	Actor* pCachedAttacker;
	Actor* pCachedTarget;

	ActorPtrOrHandle<Actor> GetTarget() const
	{
		BSPointerHandle<Actor> h(hTarget);
		return ActorPtrOrHandle<Actor>(pCachedTarget, pCachedTarget ? BSUntypedPointerHandle_hNull : h.hUntyped);
	}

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
	uint8_t pad00[0x158];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

template <class T>
class BGSObjectInstanceT
{
public:
	T* pObject;
	void* pInstanceData;
};

struct BGSEquipIndex { uint32_t uiIndex; };

struct AITimer { float fStart; float fEnd; };
class CombatProjectileAimController;

class CombatAIFormulas
{
public:
	static float CalcRangedGunCooldownTime(Actor* apAttacker, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

template <class T> class CombatBehaviorContext {};

class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun>
{
public:
	float CalcSuppressiveFireTime() const;

	AITimer TargetUpdateTimer;
	AITimer GunStateUpdateTimer;
	CombatProjectileAimController* spAimController;
	CombatProjectileAimController* spSuppressionAimController;
	CombatProjectileAimController* pCurrentAimController;
	BGSObjectInstanceT<TESObjectWEAP> Weapon;
	BGSEquipIndex EquipIndex;
};

// src: PC_PDB_2019 0x140890320
float CombatBehaviorContextGun::CalcSuppressiveFireTime() const
{
	CombatController* pController = CombatBehaviorController_pCurrentThread->pTree->pController;
	CombatState* pState = pController->pCombatState;
	float fTime;
	if (pState->bTargetUnreachable21)
	{
		float fDelay = DAT_14371dfd8;
		Actor* pTarget = ActorSmartPtr<Actor>(pController->GetTarget());
		CombatGroup* pGroup = CombatBehaviorController_pCurrentThread->pTree->pController->pCombatGroup;
		fTime = fDelay - pGroup->GetTargetLastAttackTime(pTarget);
	}
	else
		fTime = 0.0f;
	AITimeStamp kStamp = pState->kTimeStamp48;
	float fRemaining = DAT_14371dfc0 - (AITimer_fTimer - kStamp.fTime);
	if (!(fRemaining > fTime))
		fRemaining = fTime;
	return fRemaining > 0.0f ? fRemaining : 0.0f;
}
}   // namespace f4m_140890320

// @f4 0x140891680
// CombatBehaviorGunReload::Enter   combatbehaviorrangedgun.cpp:851
namespace f4m_140891690 {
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

class ActionInput
{
public:
	struct Data
	{
		float fValue;
		Data(float afValue = 0.0f) : fValue(afValue) {}
	};
};

class CombatAnimation
{
public:
	enum ANIM { ANIM_RELOAD = 0x1a };
	static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data aData);
};

class CombatBehaviorGunReload
{
public:
	void Enter();
};

// src: PC_PDB_2019 0x140891690
void CombatBehaviorGunReload::Enter()
{
	ActorSmartPtr<Actor> spAttacker(CombatBehaviorController_pCurrentThread->pTree->pController->GetAttacker());
	if (!CombatAnimation::Execute(spAttacker, CombatAnimation::ANIM_RELOAD, ActionInput::Data()))
	{
		CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
		pThread->SetFailed(true);
		pThread->Ascend();
	}
}
}   // namespace f4m_140891690

// @f4 0x140891780
// CombatBehaviorGunReload::Update   combatbehaviorrangedgun.cpp:859
namespace f4m_140891790 {
class Actor;
class HandleManager;

template <uint32_t T_BITS, uint32_t T_GEN>
class BSUntypedPointerHandle
{
public:
    uint32_t m_uiHandle;

    BSUntypedPointerHandle() : m_uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : m_uiHandle(arOther.m_uiHandle) {}
    operator bool() const { return m_uiHandle != 0; }
};

template <class T, class T_HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public T_HANDLE
{
};

typedef BSPointerHandle<Actor> ActorHandle;

extern const ActorHandle BSUntypedPointerHandle_hNull;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject() {}
    virtual void DeleteThis() = 0;

    volatile long m_uiRefCount;

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

class TESForm
{
public:
    virtual ~TESForm();
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t m_unk30, m_unk38, m_unk40, m_unk48;
    uint64_t m_unk50, m_unk58, m_unk60, m_unk68;
    uint64_t m_unk70, m_unk78, m_unk80, m_unk88;
    uint64_t m_unk90, m_unk98, m_unkA0, m_unkA8;
    uint64_t m_unkB0, m_unkB8, m_unkC0, m_unkC8;
    uint64_t m_unkD0, m_unkD8, m_unkE0, m_unkE8;
    uint64_t m_unkF0, m_unkF8, m_unk100, m_unk108;
};

class Actor : public TESObjectREFR
{
public:
    uint64_t m_unk110, m_unk118, m_unk120, m_unk128;
    uint32_t m_unk130;
    uint32_t m_uiWeaponStateFlags;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
        {
            static_cast<BSHandleRefObject*>(m_pObject)->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
            {
                static_cast<BSHandleRefObject*>(apObject)->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
            {
                static_cast<BSHandleRefObject*>(pOld)->DecRefCount();
            }
        }
        return *this;
    }
};

struct HandleEntry
{
    uint32_t m_uiNextFreeEntry;
    uint32_t m_uiPad;
    BSHandleRefObject* m_pObject;
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];

template <class T, class T_MANAGER>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_uiHandle;
        if (uiHandle != 0)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            HandleEntry* pEntry = &BSPointerHandleManager_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(static_cast<TESObjectREFR*>(pEntry->m_pObject));
            uint32_t uiEntryMeta = pEntry->m_uiNextFreeEntry;
            if (((uiEntryMeta >> 26) & 1) == 0 ||
                (uiEntryMeta & 0x3e00000) != uiAge ||
                (static_cast<uint32_t>(static_cast<BSHandleRefObject*>(arSmartPointer.m_pObject)->m_uiRefCount) >> 11) != uiIndex)
            {
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer.m_pObject != 0;
    }
};

struct CombatHandlePtrProxy
{
    Actor* m_pCached;
    ActorHandle m_hActor;

    CombatHandlePtrProxy(Actor* apCached, const ActorHandle& ahHandle)
        : m_pCached(apCached)
        , m_hActor(apCached ? BSUntypedPointerHandle_hNull : ahHandle)
    {
    }
};

class CombatHandlePtr
{
public:
    NiPointer<Actor> m_spActor;
    Actor* m_pActor;

    CombatHandlePtr(const CombatHandlePtrProxy& arProxy)
        : m_spActor(0)
    {
        if (arProxy.m_hActor)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arProxy.m_hActor, m_spActor);
            m_pActor = m_spActor.m_pObject;
        }
        else
        {
            m_pActor = arProxy.m_pCached;
        }
    }

    Actor* const& GetPtr() const { return m_pActor; }
};

class CombatController
{
public:
    uint64_t m_unk00, m_unk08, m_unk10, m_unk18;
    uint64_t m_unk20, m_unk28, m_unk30, m_unk38;
    uint64_t m_unk40, m_unk48, m_unk50, m_unk58, m_unk60;
    ActorHandle m_hAttacker;
    uint32_t m_unk6c;
    uint64_t m_unk70, m_unk78, m_unk80, m_unk88;
    uint64_t m_unk90, m_unk98, m_unkA0, m_unkA8;
    uint64_t m_unkB0, m_unkB8, m_unkC0, m_unkC8;
    uint64_t m_unkD0, m_unkD8, m_unkE0, m_unkE8;
    uint64_t m_unkF0, m_unkF8, m_unk100, m_unk108;
    uint64_t m_unk110, m_unk118, m_unk120, m_unk128;
    uint64_t m_unk130, m_unk138, m_unk140, m_unk148;
    uint64_t m_unk150, m_unk158, m_unk160, m_unk168, m_unk170;
    Actor* m_pCachedAttacker;

    ActorHandle GetAttackerHandle() const { return m_hAttacker; }
    CombatHandlePtrProxy GetAttacker() const
    {
        return CombatHandlePtrProxy(m_pCachedAttacker, GetAttackerHandle());
    }
};

class CombatBehaviorController
{
public:
    uint64_t m_unk00, m_unk08, m_unk10, m_unk18;
    uint64_t m_unk20, m_unk28, m_unk30, m_unk38;
    uint64_t m_unk40, m_unk48, m_unk50, m_unk58, m_unk60;
    CombatController* m_pCombatController;
};

class CombatBehaviorThread
{
public:
    uint64_t m_unk00, m_unk08, m_unk10, m_unk18;
    uint64_t m_unk20, m_unk28, m_unk30, m_unk38;
    uint64_t m_unk40, m_unk48, m_unk50, m_unk58;
    uint64_t m_unk60, m_unk68, m_unk70, m_unk78;
    uint64_t m_unk80, m_unk88, m_unk90, m_unk98;
    uint64_t m_unkA0, m_unkA8, m_unkB0, m_unkB8;
    uint64_t m_unkC0, m_unkC8, m_unkD0, m_unkD8;
    uint64_t m_unkE0, m_unkE8, m_unkF0, m_unkF8;
    uint64_t m_unk100, m_unk108, m_unk110, m_unk118;
    uint64_t m_unk120, m_unk128, m_unk130, m_unk138;
    uint64_t m_unk140, m_unk148, m_unk150;
    CombatBehaviorController* m_pController;

    bool GetInitialUpdate() const;
    void Ascend();
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorGunReload
{
public:
    void Update();
};

// src: PC_PDB_2019 0x140891790
void CombatBehaviorGunReload::Update()
{
    CombatHandlePtr spattacker(CombatBehaviorController_pCurrentThread->m_pController->m_pCombatController->GetAttacker());

    if (!CombatBehaviorController_pCurrentThread->GetInitialUpdate())
    {
        if ((spattacker.GetPtr()->m_uiWeaponStateFlags & 0x3c000) != 0x10000)
        {
            CombatBehaviorController_pCurrentThread->Ascend();
        }
    }
}
}   // namespace f4m_140891790

// @f4 0x140893de0
// CombatBehaviorTree::AddConditionalSelectorNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun,bool (__cdecl CombatBehaviorContextGun::*)(void)const> > >   combatbehaviortree.inl:41
namespace f4m_140893df0 {
struct BSFixedString {
    const char* data;
    BSFixedString(const char* text);
    ~BSFixedString();
};

struct Node {
    char header[8];
    char name[8];
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
Node* CombatBehaviorTree_CreateConditionalNode(void* owner, bool flag);
void BSFixedString_op_assign(void* destination, const BSFixedString& source);
void CombatBehaviorTreeNode_AddChild(Node* node, void* context);
void CombatBehaviorTree_AddNode(void* result, void* name, void* context);

// Creates a named node, labels it and registers it.
void* CombatBehaviorTree_AddConditionalSelectorNode(void* result, void* name, void* owner, void* context)
{
    Node* node = CombatBehaviorTree_CreateConditionalNode(owner, true);
    char buffer[260];
    FormatTextBuffer(buffer, 260, "ConditionalNode - %s", name);
    BSFixedString_op_assign(node->name, BSFixedString(buffer));
    CombatBehaviorTreeNode_AddChild(node, context);
    CombatBehaviorTree_AddNode(result, name, context);
    return result;
}
}   // namespace f4m_140893df0

// @f4 0x140893e90
// CombatBehaviorTree::AddRandomNode<CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(Actor *),CombatBehaviorTree::CombatBehaviorAttacker> > >   combatbehaviortree.inl:56
namespace f4m_140893ea0 {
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

// src: RTTI (??_7?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBe
// haviorExpression@V?$CombatBehaviorFunc1@P6AMPEAVActor@@@ZVCombatBehaviorAttacker@CombatBehaviorTree@@@@@@@@@@@
// @6B@
// at DAT_142d0de88, the vtable installed here).
extern const void* const DAT_142d0de88;

class Actor;

// The empty argument tag of a behaviour function: the attacker.
struct CombatBehaviorAttacker
{
};

// The chance: an expression that calls a float function of a reference, given the attacker.
struct AttackerFunctionChanceExpression
{
	float (*m_function)(Actor*);         // 00
	CombatBehaviorAttacker m_attacker;  // 08
};

// The condition: a bool function of one float, called with the chance.
struct AttackerFunctionRandomCondition
{
	bool (*m_function)(float);                 // 00
	AttackerFunctionChanceExpression m_argument;  // 08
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
struct AttackerFunctionRandomConditionalNode : CombatBehaviorTreeNode
{
	AttackerFunctionRandomCondition m_condition;  // 28
	bool m_flag40;                             // 40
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
TreeNodeResult CombatBehaviorTree_AddRandomNode(const char* a_name, const AttackerFunctionChanceExpression* a_chance, TreeBuilder* a_builder)
{
	AttackerFunctionRandomCondition condition;
	condition.m_function = RandomBoolChance;
	condition.m_argument = *a_chance;

	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	AttackerFunctionRandomConditionalNode* node =
		static_cast<AttackerFunctionRandomConditionalNode*>(DAT_1438cc980.Allocate(sizeof(AttackerFunctionRandomConditionalNode), 0, false));
	if (node)
	{
		CombatBehaviorTreeNode_ctor(node);
		node->m_vtable = &DAT_142d0de88;
		node->m_condition = condition;
		node->m_flag40 = true;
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
}   // namespace f4m_140893ea0

// @f4 0x140894150
// CombatBehaviorStack::Allocate<CombatBehaviorContextGun>   combatbehaviorstack.inl:74
namespace f4m_140894160 {
class TESForm;
class TBO_InstanceData;

// A form plus the instance data that modifies it.
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* object, TBO_InstanceData* instanceData);

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class CombatBehaviorContextBase {
};

template <class T, class Base>
class CombatBehaviorStaticBlackboardBase : public Base {
};

// Registers the static blackboard members of a context.
template <class Base>
class CombatStaticBlackboard : public Base {
public:
    CombatStaticBlackboard();
};

// The static blackboard members of one context type.
template <class Base>
class CombatStaticBlackboardMemberArray {
public:
    uint8_t unk00[0x18];
    uint32_t uiSize;   // 0x18
};

typedef CombatBehaviorStaticBlackboardBase<class CombatBehaviorContextGun, CombatBehaviorContextBase> CombatBehaviorContextGunBase;

// BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...Gun...>>::QInstance
CombatStaticBlackboardMemberArray<CombatBehaviorContextGunBase>* BSTSingletonImplicit_QInstance();

// The state a gun combat behaviour keeps.
class CombatBehaviorContextGun : public CombatStaticBlackboard<CombatBehaviorContextGunBase> {
public:
    CombatBehaviorContextGun() :
        pUnk20(0), Weapon(0, 0), iEquipIndex(-1)
    {
    }

    struct Timer {
        Timer() : fStart(-FLT_MAX), fEnd(-FLT_MAX) {}
        float fStart;
        float fEnd;
    };
    Timer TimerA;                 // 0x00
    Timer TimerB;                 // 0x08
    struct Pair {
        Pair() : pFirst(0), pSecond(0) {}
        void* pFirst;
        void* pSecond;
    };
    Pair Targets;                 // 0x10
    void* pUnk20;                 // 0x20
    BGSObjectInstance Weapon;     // 0x28
    int32_t iEquipIndex;          // 0x38
};

// A byte buffer of behaviour contexts, each with its static blackboard.
class CombatBehaviorStack {
public:
    // A context in the buffer, by position (the buffer may move).
    class ObjectPtr {
    public:
        ObjectPtr(const CombatBehaviorStack* stack, uint32_t position) : pStack(stack), uiPosition(position) {}

        const CombatBehaviorStack* pStack;
        uint32_t uiPosition;
    };

    template <class T>
    ObjectPtr Allocate();

    void CheckBuffer(uint32_t size);

    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

template <class T>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate()
{
    uint32_t uiNewSize = ((((BSTSingletonImplicit_QInstance()->uiSize + 3) & ~3u) + sizeof(T)) & ~3u) + uiSize;
    CheckBuffer(uiNewSize);
    uint32_t uiPosition = uiSize;
    uiSize = uiNewSize;
    ObjectPtr ptr(this, uiPosition);
    new (pBuffer + uiPosition) T;
    return ptr;
}

// src: PC_PDB_2019 0x140894160
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextGun>();
}   // namespace f4m_140894160

// @f4 0x140894410
// CombatBehaviorStack::Allocate<CombatBehaviorGunReload>   combatbehaviorstack.inl:74
namespace f4m_140894420 {
struct QueuedCallback
{
    uint8_t unk00;

    QueuedCallback() { CombatBehaviorEventSink_ctor(); }

    QueuedCallback* CombatBehaviorEventSink_ctor();
};

// One 4-byte record in the command buffer.
struct QueuedEntry
{
    uint8_t kind;
    QueuedCallback callback;
    uint16_t unk02;

    QueuedEntry() {}
};

struct CommandBuffer;

struct BufferPosition
{
    CommandBuffer* buffer;
    uint32_t offset;

    BufferPosition(CommandBuffer* owner, uint32_t start) : buffer(owner), offset(start) {}
};

struct CommandBuffer
{
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;

    void CombatBehaviorStack_CheckBuffer(uint32_t required);

    BufferPosition CombatBehaviorStack_Allocate();
};

// Appends one entry at the end of the buffer and returns where it was placed.
BufferPosition CommandBuffer::CombatBehaviorStack_Allocate()
{
    uint32_t newSize = size + 4;
    CombatBehaviorStack_CheckBuffer(newSize);
    BufferPosition position(this, size);
    size = newSize;
    new (data + position.offset) QueuedEntry();
    return position;
}
}   // namespace f4m_140894420

// @f4 0x140894630
// CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorFunc1<float (__cdecl*)(Actor *),CombatBehaviorTree:   combatbehaviortree.inl:178
namespace f4m_140894640 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate_140894640(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// src: RTTI; its default constructor is CombatBehaviorTreeNode_ctor.
class CombatBehaviorTreeNode_FUN_1410cb900
{
public:
    CombatBehaviorTreeNode_FUN_1410cb900();
    virtual ~CombatBehaviorTreeNode_FUN_1410cb900();

    char pad08[0x28 - 0x8];
};

template <class Function, class Argument>
class CombatBehaviorFunc1
{
public:
    Function function;
    Argument argument;
};

template <class Expression>
class CombatBehaviorExpression
{
public:
    Expression expression;
};

class CombatBehaviorTreeNode;

template <class Expression>
class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeNode_FUN_1410cb900
{
public:
    CombatBehaviorTreeConditionalNode(const Expression& expression, bool negate)
        : expression(expression), negate(negate)
    {
    }
    virtual ~CombatBehaviorTreeConditionalNode();

    static void* operator new(size_t size) { return Allocate_140894640(size); }

    Expression expression;   // 0x28
    bool negate;             // 0x40
};

class Actor;

class CombatBehaviorTree
{
public:
    class CombatBehaviorAttacker
    {
    };
    template <class Expression>
    static CombatBehaviorTreeNode* CreateConditionalNode(const Expression& arCondition, bool abFail);
};

typedef CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float),
    CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor*), CombatBehaviorTree::CombatBehaviorAttacker> > > >
    ChargingExpression_140894640;


// src: PC_PDB_2019 0x140894640
template <>
CombatBehaviorTreeNode* CombatBehaviorTree::CreateConditionalNode<ChargingExpression_140894640>(const ChargingExpression_140894640& arCondition, bool abFail)
{
    return (CombatBehaviorTreeNode*)new CombatBehaviorTreeConditionalNode<ChargingExpression_140894640>(arCondition, abFail);
}
}   // namespace f4m_140894640

// @f4 0x140896050
// CombatHandlePtrProxy<Actor>::operator->   combatdefs.h:148
namespace f4m_140896060 {
// src: RTTI (Actor)
class Actor : public TESObjectREFR {
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// An object given either directly or by handle.  src: PC_PDB_2019 CombatHandlePtrProxy<Actor>
template <class T>
class CombatHandlePtrProxy {
public:
    T* operator->() const;

    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

// An object held while it is used, looked up by handle when needed.  src: PC_PDB_2019 CombatHandlePtr<Actor>
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arProxy.pObject;
        }
    }

    NiPointer<T> spObject;
    T* pObject;
};

// The object: looked up by handle when there is one, else the pointer given.
// src: PC_PDB_2019 0x140896060
template <class T>
T* CombatHandlePtrProxy<T>::operator->() const
{
    return CombatHandlePtr<T>(*this).pObject;
}

template class CombatHandlePtrProxy<Actor>;
}   // namespace f4m_140896060

// @f4 0x1408960d0
// CombatHandlePtrProxy<Actor>::operator*   combatdefs.h:149
namespace f4m_1408960e0 {
// src: RTTI (Actor)
class Actor : public TESObjectREFR {
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// An object given either directly or by handle.  src: PC_PDB_2019 CombatHandlePtrProxy<Actor>
template <class T>
class CombatHandlePtrProxy {
public:
    T& operator*() const;

    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

// An object held while it is used, looked up by handle when needed.  src: PC_PDB_2019 CombatHandlePtr<Actor>
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arProxy.pObject;
        }
    }

    NiPointer<T> spObject;
    T* pObject;
};

// The object: looked up by handle when there is one, else the pointer given.
// src: PC_PDB_2019 0x1408960e0
template <class T>
T& CombatHandlePtrProxy<T>::operator*() const
{
    return *CombatHandlePtr<T>(*this).pObject;
}

template class CombatHandlePtrProxy<Actor>;
}   // namespace f4m_1408960e0

// @f4 0x1408970d0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>::Enter   combatbehaviortreenode.inl:260
namespace f4m_1408970e0 {
class TESForm;
class TBO_InstanceData;
class CombatAimController;
class CombatBehaviorTreeNode;
class CombatBehaviorContextBase;
class CombatBehaviorContextGun;

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apForm, TBO_InstanceData* apData);

private:
    TESForm* pForm;
    TBO_InstanceData* pInstanceData;
};

template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase;

template <class Blackboard>
class CombatStaticBlackboardMemberArray
{
public:
    struct MemberList : BSTArrayHeapAllocator, BSTArrayBase {} Members;
    unsigned int uiMemberDataSize;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class Blackboard>
class CombatStaticBlackboard
{
public:
    CombatStaticBlackboard();
};

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun, CombatBehaviorContextBase> GunBlackboard;

struct ControllerRefs
{
    void Reset()
    {
        pPrimary = nullptr;
        pAlternate = nullptr;
    }

    CombatAimController* pPrimary;
    CombatAimController* pAlternate;
};

class CombatBehaviorContextBase : public CombatStaticBlackboard<GunBlackboard>
{
protected:
    CombatBehaviorContextBase();

    float fAimUpdateTime;
    float fAimUpdateInterval;
    float fGunStateUpdateTime;
    float fGunStateUpdateInterval;
    ControllerRefs Controllers;
};

inline CombatBehaviorContextBase::CombatBehaviorContextBase()
{
    // Q14: Initialize both controller references between the timer pairs.
    fAimUpdateTime = -FLT_MAX;
    fAimUpdateInterval = -FLT_MAX;
    Controllers.Reset();
    fGunStateUpdateTime = -FLT_MAX;
    fGunStateUpdateInterval = -FLT_MAX;
}

struct GunWeaponState
{
    GunWeaponState() : pActiveAimController(nullptr), Weapon(nullptr, nullptr), uiEquipIndex(UINT32_MAX)
    {
    }

    CombatAimController* pActiveAimController;
    BGSObjectInstance Weapon;
    unsigned int uiEquipIndex;
};

class CombatBehaviorContextGun : public CombatBehaviorContextBase
{
public:
    CombatBehaviorContextGun();
    void Update();

private:
    GunWeaponState WeaponState;
};

inline CombatBehaviorContextGun::CombatBehaviorContextGun()
{
}

class CombatBehaviorStack
{
public:
    void CheckBuffer(unsigned int auiSize);

    unsigned char* pBuffer;
    unsigned int uiCapacity;
    unsigned int uiSize;
};

template <class First, class Second>
struct BSTTuple
{
    First first;
    Second second;
};

template <class T, size_t Count>
class BSTSmallArray
{
public:
    unsigned int uiCapacity;
    union
    {
        T* pHeap;
        __declspec(align(8)) unsigned char InlineStorage[sizeof(T) * Count];
    };
    BSTArrayBase Base;
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(CombatBehaviorThread* apThread, unsigned int auiStackFrame)
            : pThread(apThread), uiStackFrame(auiStackFrame)
        {
        }

        CombatBehaviorThread* pThread;
        unsigned int uiStackFrame;
    };

    enum STATUS { kStopTraversal = 1 };

    void Descend(unsigned int auiChild);

    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16> StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    STATUS eStatus;
};

template <class Context>
class CombatBehaviorTreeCreateContextNode
{
public:
    virtual void Enter(CombatBehaviorThread* apThread) const;
};

// src: PC_PDB_2019 0x1408970e0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>::Enter(CombatBehaviorThread* apThread) const
{
    typedef CombatStaticBlackboardMemberArray<GunBlackboard> Members;
    const unsigned int memberSize = BSTSingletonImplicit<Members>::QInstance().uiMemberDataSize;
    const unsigned int alignedMemberSize = (memberSize + 3) & ~3u;
    const unsigned int contextSize = (sizeof(CombatBehaviorContextGun) + alignedMemberSize) & ~3u;

    CombatBehaviorStack& stack = apThread->Stack;
    unsigned int end = stack.uiSize + contextSize;
    stack.CheckBuffer(end);
    const unsigned int contextOffset = stack.uiSize;
    stack.uiSize = end;
    new (stack.pBuffer + contextOffset) CombatBehaviorContextGun;

    end = stack.uiSize + sizeof(CombatBehaviorThread::ObjectPtr);
    stack.CheckBuffer(end);
    unsigned char* previous = stack.pBuffer + stack.uiSize;
    stack.uiSize = end;
    memcpy(previous, &apThread->ContextPtr, sizeof(apThread->ContextPtr));
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->StackFrameArray.Base.size - 1);

    reinterpret_cast<CombatBehaviorContextGun*>(stack.pBuffer + contextOffset)->Update();
    if (apThread->eStatus != CombatBehaviorThread::kStopTraversal)
        apThread->Descend(0);
}
}   // namespace f4m_1408970e0

// @f4 0x140898710
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>::LoadGame   combatbehaviortreenode.inl:367
namespace f4m_140898720 {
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

struct SingletonArray_140898ec0
{
    uint8_t pad00[0x18];
    uint32_t uiSize;
};

SingletonArray_140898ec0* GetSingletonArray_140898ec0();

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT() : BGSObjectInstance(0, 0) {}
};

class TESObjectWEAP;
class CombatProjectileAimController;

struct AITimer
{
    AITimer() : fStart(-3.402823466e+38F), fEnd(-3.402823466e+38F) {}
    float fStart;
    float fEnd;
};

struct BGSEquipIndex
{
    BGSEquipIndex() : uiIndex(0xFFFFFFFF) {}
    uint32_t uiIndex;
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    T* pPtr;
};

class CombatBehaviorContextGun : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun, CombatBehaviorContextBase> >
{
public:
    CombatBehaviorContextGun() : pCurrentAimController(0) {}

    static uint32_t GetStackSize() { return ((GetSingletonArray_140898ec0()->uiSize + 3) & ~3u) + sizeof(CombatBehaviorContextGun); }

    void LoadGame(BGSLoadFormBuffer* apBuffer);

    AITimer TargetUpdateTimer;
    AITimer GunStateUpdateTimer;
    BSTSmartPointer<CombatProjectileAimController> spAimController;
    BSTSmartPointer<CombatProjectileAimController> spSuppressionAimController;
    CombatProjectileAimController* pCurrentAimController;
    BGSObjectInstanceT<TESObjectWEAP> Weapon;
    BGSEquipIndex EquipIndex;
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

// src: PC_PDB_2019 0x140898720
template class CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>;
}   // namespace f4m_140898720

// @f4 0x140898a80
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReloadBehindCover>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_140898a90 {
// addr: 0x140898a90
// src: public symbol name, PC_PDB_2019 0x140898a90
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReloadBehindCover>::LoadGame

class BGSLoadGameBuffer_140898a90;
class CombatBehaviorStack_140898a90;

class CombatObject_140898a90
{
public:
    virtual ~CombatObject_140898a90();
    virtual void DeleteThis();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        long lDecremented = _InterlockedDecrement(&refCount);
        if (lDecremented == 0)
            DeleteThis();
    }

    long refCount;
};

// CombatBehaviorStack::CheckBuffer
void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack_140898a90* apStack, uint32_t auiSize);
// CombatBehaviorEventSink<CombatBehaviorGunReload,CombatAnimationEvent>::CombatBehaviorEventSink
void CombatBehaviorEventSink_ctor(void* apSink);
// CombatObjectT<CombatObject,...>::Load
CombatObject_140898a90* CombatObjectT_Load(BGSLoadGameBuffer_140898a90* apBuffer);
// BGSLoadGameBuffer::LoadDataEndian
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer_140898a90* apBuffer, void* apData, uint32_t auiSize, uint32_t auiElementSize);

class CombatObjectPointer_140898a90
{
public:
    CombatObjectPointer_140898a90() : pObject(0) {}

    CombatObjectPointer_140898a90& operator=(CombatObject_140898a90* apObject)
    {
        CombatObject_140898a90* old = pObject;
        if (old != apObject)
        {
            if (apObject)
                apObject->IncRef();
            pObject = apObject;
            if (old)
                old->DecRef();
        }
        return *this;
    }

    CombatObject_140898a90* pObject;
};

struct NiPoint3_140898a90
{
    float x;
    float y;
    float z;
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

class CombatBehaviorEventSink_140898a90
{
public:
    CombatBehaviorEventSink_140898a90() { CombatBehaviorEventSink_ctor(this); }

    uint8_t unk00;
};

class CombatBehaviorGunReloadBehindCover_140898a90
{
public:
    CombatBehaviorGunReloadBehindCover_140898a90()
    {
        kPosition.x = NiPoint3_ZERO;
        kPosition.y = DAT_145c08da4;
        kPosition.z = DAT_145c08da8;
    }

    uint8_t unk00;
    CombatBehaviorEventSink_140898a90 kEventSink;
    CombatObjectPointer_140898a90 spTarget;
    NiPoint3_140898a90 kPosition;
    uint32_t unk1c;
};

class CombatBehaviorStack_140898a90
{
public:
    char* Allocate(uint32_t auiSize)
    {
        uint32_t uiNewSize = uiSize + auiSize;
        CombatBehaviorStack_CheckBuffer(this, uiNewSize);
        uint32_t uiOffset = uiSize;
        uiSize = uiNewSize;
        return pBuffer + uiOffset;
    }

    char* pBuffer;
    uint32_t uiCapacity;
    uint32_t uiSize;
};

class CombatBehaviorThread_140898a90
{
public:
    CombatBehaviorStack_140898a90 kStack;
    uint8_t unk10[0x110];
    uint32_t uiCurrent;
};

class CombatBehaviorTreeNodeObjectBase_140898a90
{
public:
    void CombatBehaviorTreeNodeObjectBase_LoadGame(CombatBehaviorThread_140898a90* apThread, BGSLoadGameBuffer_140898a90* apLoadGameBuffer);
};

// Pushes a fresh node object onto the thread stack, then restores its target and position from the save.
void CombatBehaviorTreeNodeObjectBase_140898a90::CombatBehaviorTreeNodeObjectBase_LoadGame(CombatBehaviorThread_140898a90* apThread, BGSLoadGameBuffer_140898a90* apLoadGameBuffer)
{
    new (apThread->kStack.Allocate(sizeof(CombatBehaviorGunReloadBehindCover_140898a90))) CombatBehaviorGunReloadBehindCover_140898a90;
    CombatBehaviorGunReloadBehindCover_140898a90* pData = reinterpret_cast<CombatBehaviorGunReloadBehindCover_140898a90*>(apThread->kStack.pBuffer + apThread->uiCurrent);
    pData->spTarget = CombatObjectT_Load(apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &pData->kPosition, sizeof(NiPoint3_140898a90), sizeof(float));
}
}   // namespace f4m_140898a90
