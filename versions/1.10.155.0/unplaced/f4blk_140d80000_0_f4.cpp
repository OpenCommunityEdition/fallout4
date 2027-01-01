#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <intrin.h>


// 1.10.163: 0x140d80360
namespace f4m_140d80360 {
class HandleManager;
class Actor;
class TESObjectCELL;
class TESFileArray;

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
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
private:
    T* m_pObject;
};

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPt) : x(arPt.x), y(arPt.y), z(arPt.z) {}

    float x;
    float y;
    float z;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

struct TESFileContainer { const TESFileArray* pSourceFiles; };  // member name inferred

class TESForm
{
public:
    virtual ~TESForm();
    // Placeholders for TESForm virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual008(), UnknownVirtual010(), UnknownVirtual018(), UnknownVirtual020(), UnknownVirtual028(), UnknownVirtual030();
    virtual void UnknownVirtual038(), UnknownVirtual040(), UnknownVirtual048(), UnknownVirtual050(), UnknownVirtual058(), UnknownVirtual060();
    virtual void UnknownVirtual068(), UnknownVirtual070(), UnknownVirtual078(), UnknownVirtual080(), UnknownVirtual088(), UnknownVirtual090();
    virtual void UnknownVirtual098(), UnknownVirtual0A0(), UnknownVirtual0A8(), UnknownVirtual0B0(), UnknownVirtual0B8(), UnknownVirtual0C0();
    virtual void UnknownVirtual0C8(), UnknownVirtual0D0(), UnknownVirtual0D8(), UnknownVirtual0E0(), UnknownVirtual0E8(), UnknownVirtual0F0();
    virtual void UnknownVirtual0F8(), UnknownVirtual100(), UnknownVirtual108(), UnknownVirtual110(), UnknownVirtual118(), UnknownVirtual120();
    virtual void UnknownVirtual128(), UnknownVirtual130(), UnknownVirtual138(), UnknownVirtual140(), UnknownVirtual148(), UnknownVirtual150();
    virtual void UnknownVirtual158(), UnknownVirtual160(), UnknownVirtual168(), UnknownVirtual170(), UnknownVirtual178(), UnknownVirtual180();
    virtual void UnknownVirtual188(), UnknownVirtual190(), UnknownVirtual198(), UnknownVirtual1A0(), UnknownVirtual1A8(), UnknownVirtual1B0();
    virtual void UnknownVirtual1B8(), UnknownVirtual1C0(), UnknownVirtual1C8(), UnknownVirtual1D0(), UnknownVirtual1D8(), UnknownVirtual1E0();
    virtual void UnknownVirtual1E8(), UnknownVirtual1F0(), UnknownVirtual1F8(), UnknownVirtual200(), UnknownVirtual208(), UnknownVirtual210();
    virtual void UnknownVirtual218(), UnknownVirtual220(), UnknownVirtual228(), UnknownVirtual230(), UnknownVirtual238(), UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

class TESBoundObject;

struct OBJ_REFR
{
    NiPoint3A rotation;               // +00 name is a guess
    NiPoint3A position;               // +10 name is a guess
    TESBoundObject* pUnknown20;       // +20 the base object; real name unknown
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    // Placeholders for TESObjectREFR virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual250(), UnknownVirtual258(), UnknownVirtual260(), UnknownVirtual268(), UnknownVirtual270(), UnknownVirtual278();
    virtual void UnknownVirtual280(), UnknownVirtual288(), UnknownVirtual290(), UnknownVirtual298(), UnknownVirtual2A0(), UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(), UnknownVirtual2B8(), UnknownVirtual2C0(), UnknownVirtual2C8(), UnknownVirtual2D0(), UnknownVirtual2D8();
    virtual void UnknownVirtual2E0(), UnknownVirtual2E8(), UnknownVirtual2F0(), UnknownVirtual2F8(), UnknownVirtual300(), UnknownVirtual308();
    virtual void UnknownVirtual310(), UnknownVirtual318(), UnknownVirtual320(), UnknownVirtual328(), UnknownVirtual330(), UnknownVirtual338();
    virtual void UnknownVirtual340(), UnknownVirtual348(), UnknownVirtual350(), UnknownVirtual358(), UnknownVirtual360(), UnknownVirtual368();
    virtual void UnknownVirtual370(), UnknownVirtual378(), UnknownVirtual380(), UnknownVirtual388(), UnknownVirtual390(), UnknownVirtual398();
    virtual void UnknownVirtual3A0(), UnknownVirtual3A8(), UnknownVirtual3B0(), UnknownVirtual3B8(), UnknownVirtual3C0(), UnknownVirtual3C8();
    virtual void UnknownVirtual3D0(), UnknownVirtual3D8(), UnknownVirtual3E0(), UnknownVirtual3E8(), UnknownVirtual3F0(), UnknownVirtual3F8();
    virtual void UnknownVirtual400(), UnknownVirtual408(), UnknownVirtual410(), UnknownVirtual418(), UnknownVirtual420(), UnknownVirtual428();
    virtual void UnknownVirtual430(), UnknownVirtual438(), UnknownVirtual440(), UnknownVirtual448(), UnknownVirtual450(), UnknownVirtual458();
    virtual void UnknownVirtual460(), UnknownVirtual468(), UnknownVirtual470(), UnknownVirtual478(), UnknownVirtual480(), UnknownVirtual488();
    virtual void UnknownVirtual490(), UnknownVirtual498(), UnknownVirtual4A0(), UnknownVirtual4A8(), UnknownVirtual4B0(), UnknownVirtual4B8();
    virtual void UnknownVirtual4C0(), UnknownVirtual4C8(), UnknownVirtual4D0(), UnknownVirtual4D8(), UnknownVirtual4E0(), UnknownVirtual4E8();
    virtual void UnknownVirtual4F0(), UnknownVirtual4F8(), UnknownVirtual500(), UnknownVirtual508(), UnknownVirtual510(), UnknownVirtual518();
    virtual void UnknownVirtual520(), UnknownVirtual528(), UnknownVirtual530(), UnknownVirtual538(), UnknownVirtual540(), UnknownVirtual548();
    virtual void UnknownVirtual550(), UnknownVirtual558(), UnknownVirtual560(), UnknownVirtual568(), UnknownVirtual570(), UnknownVirtual578();
    virtual void UnknownVirtual580(), UnknownVirtual588(), UnknownVirtual590(), UnknownVirtual598(), UnknownVirtual5A0(), UnknownVirtual5A8();
    virtual void UnknownVirtual5B0(), UnknownVirtual5B8(), UnknownVirtual5C0(), UnknownVirtual5C8(), UnknownVirtual5D0(), UnknownVirtual5D8();
    virtual void UnknownVirtual5E0(), UnknownVirtual5E8(), UnknownVirtual5F0(), UnknownVirtual5F8(), UnknownVirtual600(), UnknownVirtual608();
    virtual void UnknownVirtual610(), UnknownVirtual618(), UnknownVirtual620(), UnknownVirtual628();

    BSPointerHandle<TESObjectREFR> GetHandle();

    TESObjectCELL* pParentCell;       // +B8
    OBJ_REFR data;                    // +C0
    uint64_t pLoadedData;             // +F0 LOADED_REF_DATA*, not used here
    uint64_t pInventoryList;          // +F8 BGSInventoryList*, not used here
    uint64_t spExtraList;             // +100 BSTSmartPointer<ExtraDataList>, not used here
    unsigned short usRefScale;        // +108
    unsigned char eModelState;        // +10A
    bool bPredestroyed;               // +10B
};

// Base form components of an actor base (only their sizes matter here).
class TESObject : public TESForm {};
class TESBoundObject : public TESObject
{
public:
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
};
class TESBoundAnimObject : public TESBoundObject {};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESActorBaseData : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
};

class TESContainer : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

class TESSpellList : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;   // meaning unknown
};

class TESAIForm : public BaseFormComponent
{
public:
    unsigned int GetAggroRadius(unsigned int auiIndex) const;
};

class TESActorBase : public TESBoundAnimObject,
                     public TESActorBaseData,
                     public TESContainer,
                     public TESSpellList,
                     public TESAIForm
{
};

// The world locations a guard package watches.
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
};

class BGSAIWorldLocation : public IAIWorldLocation {};

template <class T, class Base>
class BGSTypedItem : public Base {};

class BGSAIWorldLocationRefRadius : public BGSTypedItem<BGSAIWorldLocationRefRadius, BGSAIWorldLocation>
{
public:
    static BGSAIWorldLocationRefRadius* Allocate(const NiPointer<TESObjectREFR>& arspRef, float afRadius);
};

class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle();
};

class PackageLocation : public IAIWorldLocationHandle
{
public:
    PackageLocation();
    virtual ~PackageLocation();

    void SetLocReference(TESObjectREFR* apRef);

    char eLocType;                       // +08
    unsigned int iRad;                   // +0C
    unsigned int uiRefCollectionIndex;   // +10
    TESForm* pObject;                    // +18 (a union in the source)
};

enum PACK_TARG_TYPE
{
    PACK_TARG_REFERENCE = 0   // name is a guess
};

class PackageTarget
{
public:
    PackageTarget();
    ~PackageTarget();

    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargReference(BSPointerHandle<TESObjectREFR> ahRef);
    void SetTargValue(int aiValue);

    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

enum PTYPE
{
    PTYPE_GUARD = 14   // name is a guess
};

enum PACKAGE_PROCEDURE_TYPE
{
    PROCEDURE_GUARD = 39   // name is a guess
};

struct PACKAGE_DATA
{
    unsigned int uiFlags;       // name is a guess
    uint32_t uiUnknown04;       // meaning unknown
    uint64_t uiUnknown08;       // meaning unknown
};

struct PackageSchedule
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
};

struct PackageEventAction
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

class TESPackageData;
class BGSIdleCollection;
class TESConditionItem;
class TESCombatStyle;
class TESQuest;

struct TESCondition { TESConditionItem* pHead; };   // member name inferred

class TESPackage : public TESForm
{
public:
    static TESPackage* CreatePackage(PTYPE aeType);
    void SetPackType(PTYPE aeType);
    void SetPackageLocation(const PackageLocation* apLoc);
    void SetPackageTarget(PackageTarget* apTarget);
    void CopyAllFlags(TESPackage* apSource);

    PACKAGE_DATA PackData;                    // +20
    TESPackageData* pPackData;                // +30
    PackageLocation* pPackLoc;                // +38
    PackageTarget* pPackTarg;                 // +40
    BGSIdleCollection* pIdleCollection;       // +48
    PackageSchedule packSched;                // +50
    TESCondition packConditions;              // +60
    TESCombatStyle* pCombatStyle;             // +68
    TESQuest* pOwnerQuest;                    // +70
    PackageEventAction OnBegin;               // +78
    PackageEventAction OnEnd;                 // +90
    PackageEventAction OnChange;              // +A8
    PACKAGE_PROCEDURE_TYPE ePROCEDURE_TYPE;   // +C0
    unsigned int uiRefCount;                  // +C4
};

class ActorPackageData
{
public:
    virtual ~ActorPackageData();
};

class GuardActorPackageData : public ActorPackageData
{
public:
    void SetAreas(const IAIWorldLocation* apFirst, const IAIWorldLocation* apSecond, const IAIWorldLocation* apThird);
    void SetWarnedActor(BSPointerHandle<Actor> ahActor);
};

struct ActorPackage
{
    BSSpinLock PackageLock;    // +00
    TESPackage* pPackage;      // +08
    ActorPackageData* pData;   // +10
};

class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;

class AIProcess
{
public:
    void ComputeLastTimeProcessed();
    ActorPackageData* GetRunOncePackageInstanceData();
    void SetActionHeadTrackTarget(Actor* apActor, TESObjectREFR* apTarget);
    void SetAggroRadiusStarted(bool abStarted);

    MiddleLowProcessData* pMiddleLow;     // +00
    MiddleHighProcessData* pMiddleHigh;   // +08
    HighProcessData* pHigh;               // +10
    ActorPackage CurrentPackage;          // +18
};

template <class T, class Owner>
class NiTFlags
{
public:
    T uFlags;   // name is a guess
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

class ActorState
{
public:
    virtual ~ActorState();
    uint64_t uiUnknown08;   // meaning unknown
};

class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;
class BGSLocation;

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    // Placeholders for Actor virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual630(), UnknownVirtual638(), UnknownVirtual640(), UnknownVirtual648(), UnknownVirtual650(), UnknownVirtual658();
    virtual void UnknownVirtual660(), UnknownVirtual668(), UnknownVirtual670(), UnknownVirtual678(), UnknownVirtual680(), UnknownVirtual688();
    virtual void UnknownVirtual690(), UnknownVirtual698(), UnknownVirtual6A0(), UnknownVirtual6A8(), UnknownVirtual6B0(), UnknownVirtual6B8();
    virtual void UnknownVirtual6C0(), UnknownVirtual6C8(), UnknownVirtual6D0(), UnknownVirtual6D8(), UnknownVirtual6E0(), UnknownVirtual6E8();
    virtual void UnknownVirtual6F0(), UnknownVirtual6F8(), UnknownVirtual700(), UnknownVirtual708(), UnknownVirtual710(), UnknownVirtual718();
    virtual void UnknownVirtual720(), UnknownVirtual728(), UnknownVirtual730(), UnknownVirtual738(), UnknownVirtual740(), UnknownVirtual748();
    virtual void UnknownVirtual750(), UnknownVirtual758(), UnknownVirtual760(), UnknownVirtual768(), UnknownVirtual770(), UnknownVirtual778();
    virtual void UnknownVirtual780(), UnknownVirtual788(), UnknownVirtual790(), UnknownVirtual798(), UnknownVirtual7A0(), UnknownVirtual7A8();
    virtual void UnknownVirtual7B0(), UnknownVirtual7B8(), UnknownVirtual7C0(), UnknownVirtual7C8();
    virtual void PutCreatedPackage(TESPackage* apPackage, bool abUnknown1, bool abUnknown2, bool abUnknown3);

    TESActorBase* GetActorBase() const { return static_cast<TESActorBase*>(data.pUnknown20); }
    bool ShouldRotateToTrack();
    bool RequestRotate(NiPoint3 aTarget, float afUnknown);
    void InitiateAggroRadiusGuardPackage(BSPointerHandle<Actor> ahActorToWarn);

    NiTFlags<unsigned int, Actor> m_uFlags;   // +2D0
    float fUpdateTargetTimer;                 // +2D4
    NiPoint3 EditorLocCoord;                  // +2D8
    NiPoint3 EditorLocRot;                    // +2E4
    TESForm* pEditorLocForm;                  // +2F0
    BGSLocation* pEditorLocation;             // +2F8
    AIProcess* pCurrentProcess;               // +300
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

extern const float DAT_142c9bdc0;   // FLT_MIN (1.17549435e-38) in the image; real name unknown

// src: PC_PDB_2019 0x140d80360
// Gives the actor a guard package around its own position and warns the given actor off.
void Actor::InitiateAggroRadiusGuardPackage(BSPointerHandle<Actor> ahActorToWarn)
{
    AutoMemContext memContext(static_cast<MEM_CONTEXT>(109), false, 0, 0);
    BSPointerHandle<TESObjectREFR> ahThis = GetHandle();

    TESPackage* package = TESPackage::CreatePackage(PTYPE_GUARD);
    package->SetPackType(PTYPE_GUARD);
    package->PackData.uiFlags &= ~6;

    PackageLocation loc;
    loc.SetLocReference(this);
    package->SetPackageLocation(&loc);

    PackageTarget target;
    package->SetPackageTarget(&target);
    package->ePROCEDURE_TYPE = PROCEDURE_GUARD;
    package->pPackTarg->SetTargType(PACK_TARG_REFERENCE);
    package->pPackTarg->SetTargReference(ahThis);

    if (pCurrentProcess->CurrentPackage.pPackage)
        package->CopyAllFlags(pCurrentProcess->CurrentPackage.pPackage);

    PackageTarget* packageTarget = package->pPackTarg;
    packageTarget->SetTargValue(GetActorBase()->GetAggroRadius(1));
    pCurrentProcess->ComputeLastTimeProcessed();
    PutCreatedPackage(package, true, true, false);

    GuardActorPackageData* guardData = static_cast<GuardActorPackageData*>(pCurrentProcess->GetRunOncePackageInstanceData());
    if (guardData)
    {
        // Three nested areas around this actor, one per aggro radius.
        TESActorBase* actorBase = GetActorBase();
        const BGSAIWorldLocationRefRadius* innerArea = BGSAIWorldLocationRefRadius::Allocate(this, (float)actorBase->GetAggroRadius(0));
        const BGSAIWorldLocationRefRadius* middleArea = BGSAIWorldLocationRefRadius::Allocate(this, (float)actorBase->GetAggroRadius(1));
        const BGSAIWorldLocationRefRadius* outerArea = BGSAIWorldLocationRefRadius::Allocate(this, (float)actorBase->GetAggroRadius(2));
        guardData->SetAreas(innerArea, middleArea, outerArea);
        guardData->SetWarnedActor(ahActorToWarn);

        NiPointer<Actor> spwarn;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActorToWarn, spwarn);
        pCurrentProcess->SetActionHeadTrackTarget(this, spwarn);
        if (ShouldRotateToTrack())
            m_uFlags.uFlags |= 0x400000;
        else
            m_uFlags.uFlags &= ~0x400000;
        const NiPoint3& warnPosition = spwarn->data.position;
        RequestRotate(warnPosition, DAT_142c9bdc0);
    }

    pCurrentProcess->SetAggroRadiusStarted(false);
}
}   // namespace f4m_140d80360

// 1.10.163: 0x140d80c20
namespace f4m_140d80c20 {
class Actor;
class TESObjectREFR;

enum MEM_CONTEXT { kActorPackageMemory = 0x6d };

class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int)
    {
        previousContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = previousContext; }

private:
    uint32_t previousContext;
};

enum PACK_TARG_TYPE { kReferenceTarget = 0 };
class PackageTarget {
public:
    PackageTarget();
    ~PackageTarget();
    void SetTargType(PACK_TARG_TYPE);
    void SetTargReference(TESObjectREFR*);

private:
    char targetData[0x18];
};

class PackageLocation {
public:
    PackageLocation();
    virtual ~PackageLocation();
    void SetLocReference(TESObjectREFR*);

private:
    char locationData[0x20];
};

enum PTYPE { kAvoid = 0x1f };
class TESPackage {
public:
    enum { kMustReachLocation = 2, kMustComplete = 4 };
    static TESPackage* CreatePackage(PTYPE);
    void SetPackageLocation(const PackageLocation*);
    void SetPackageTarget(PackageTarget*);
    void CalculateProcedureType(TESObjectREFR*);
    void CopyAllFlags(TESPackage*);

    char formFields[0x20];
    uint32_t packFlags;
    char beforeTarget[0x40 - 0x24];
    PackageTarget* target;
};

struct ActorPackage {
    char beforePackage[8];
    TESPackage* pPackage;
};

class AIProcess {
public:
    bool IsRunningRunOnce() const;
    void SetAvoidWaitTimer(float);

    char beforeCurrentPackage[0x18];
    ActorPackage CurrentPackage;
};

class TESObjectREFR {
public:
    void FUN_1403f4c10(bool);

protected:
    struct VTable {
        void* beforeSetPackage[0x7d0 / sizeof(void*)];
        void (*PutCreatedPackage)(Actor*, TESPackage*, bool, bool, bool);
        void* beforeIsInCombat[3];
        bool (*IsInCombat)(const Actor*);
    };
    const VTable* vtable;
};

class Actor : public TESObjectREFR {
public:
    bool InitiateAvoidPackage(TESObjectREFR*, float);
    void StopMoving(float);

private:
    char beforeCurrentProcess[0x300 - sizeof(TESObjectREFR)];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140d80c20
bool Actor::InitiateAvoidPackage(TESObjectREFR* obstacle, float waitTime)
{
    bool initiated = false;
    AutoMemContext context(kActorPackageMemory, false, __FILE__, __LINE__);
    const bool canAvoid = pCurrentProcess && !pCurrentProcess->IsRunningRunOnce() && !vtable->IsInCombat(this);
    if (canAvoid) {
        StopMoving(1.0f);
        TESPackage* package = TESPackage::CreatePackage(kAvoid);
        package->packFlags |= TESPackage::kMustReachLocation | TESPackage::kMustComplete;
        PackageLocation location;
        location.SetLocReference(this);
        package->SetPackageLocation(&location);
        PackageTarget target;
        package->SetPackageTarget(&target);
        package->target->SetTargType(kReferenceTarget);
        package->target->SetTargReference(obstacle);
        obstacle->FUN_1403f4c10(true);
        package->CalculateProcedureType(nullptr);
        if (TESPackage* currentPackage = pCurrentProcess->CurrentPackage.pPackage)
            package->CopyAllFlags(currentPackage);
        pCurrentProcess->SetAvoidWaitTimer(waitTime);
        vtable->PutCreatedPackage(this, package, true, true, false);
        initiated = true;
    }
    return initiated;
}
}   // namespace f4m_140d80c20
