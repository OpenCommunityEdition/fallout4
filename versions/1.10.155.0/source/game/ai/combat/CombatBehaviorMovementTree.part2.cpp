#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x1411846a0
// CheckShouldSearch   combatbehaviormovementtree.cpp:37
namespace f4m_1411846b0 {
class HandleManager;
class TESObjectCELL;

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

class CombatController;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};
// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; 4a virtual functions, none of them used here, each carries its
// slot number)
class TESForm
{
public:
    virtual ~TESForm();                     // 00
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (its own virtual functions fill slots 4a to c5 of the primary virtual table;
// none of them is used here, each carries its slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c(); virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b(); virtual void Virtual8c(); virtual void Virtual8d();
    virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0(); virtual void Virtuala1();
    virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4(); virtual void Virtuala5();
    virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8(); virtual void Virtuala9();
    virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac(); virtual void Virtualad();
    virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0(); virtual void Virtualb1();
    virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4(); virtual void Virtualb5();
    virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8(); virtual void Virtualb9();
    virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc(); virtual void Virtualbd();
    virtual void Virtualbe(); virtual void Virtualbf();
    virtual void Virtualc0(); virtual void Virtualc1();
    virtual void Virtualc2(); virtual void Virtualc3(); virtual void Virtualc4(); virtual void Virtualc5();

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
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
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    // src: PC_PDB_2019 (spExtraList, the reference's extra data)
    void* spExtraList;             // 100
    uint64_t unk108;                        // 108

};

// src: RTTI (MagicTarget: Actor base sub-object at 110, 0x18 bytes)
// src: modding-community layout (IsInvulnerable in virtual slot 4)
class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual bool IsInvulnerable() const;

    uint64_t unk08;                         // 08
    uint64_t unk10;                         // 10
};


// src: RTTI (ActorState: Actor base sub-object at 128, 0x10 bytes)
// src: modding-community layout (the weapon state is three bits at bit 1 of the second flag word)
class ActorState
{
public:
    virtual ~ActorState();


    uint32_t uiFlags1;                      // 08
    uint32_t uiFlags2;                      // 0c
};

// src: PC_PDB_2019 (BSTEventSource<...>, 0x58 bytes; its members are not used here)
struct ActorEventSource
{
    void* pSinks;                           // 00
    uint64_t unk08;                         // 08
    uint64_t unk10;                         // 10
    uint64_t unk18;                         // 18
    uint64_t unk20;                         // 20
    uint64_t unk28;                         // 28
    uint64_t unk30;                         // 30
    uint64_t unk38;                         // 38
    uint64_t unk40;                         // 40
    uint64_t unk48;                         // 48
    uint64_t unk50;                         // 50
};

// src: PC_PDB_2019 (ActorValueStorage, 0x38 bytes; its members are not used here)
struct ActorValueStorage
{
    void* pBaseValues;                      // 00
    uint64_t unk08;                         // 08
    uint64_t unk10;                         // 10
    void* pModifiers;                       // 18
    uint64_t unk20;                         // 20
    uint64_t unk28;                         // 28
    uint64_t unk30;                         // 30
};

// src: PC_PDB_2019 (Actor: TESObjectREFR at 0, MagicTarget at 110, ActorState at 128, pCombatController at 328)

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    // src: PC_PDB_2019 0x140daf800 (Actor::IsPathing)
    bool Actor_IsPathing() const;
    // src: PC_PDB_2019 0x140e00a20
    bool IsAttacking(BGSEquipIndex aEquipIndex) const;


    // src: PC_PDB_2019 (Actor base sub-objects: six event sinks, the animation channel functor, four event sources)
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationEventSink;      // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdate;       // 168  IPostAnimationChannelUpdateFunctor
    ActorEventSource movementMessageSource; // 170  BSTEventSource<MovementMessageUpdateRequestImmediate>
    ActorEventSource perkValueChangedSource;    // 1c8  BSTEventSource<PerkValueEvents::PerkValueChangedEvent>
    ActorEventSource perkEntryUpdatedSource;    // 220  BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>
    ActorEventSource actorCPMSource;        // 278  BSTEventSource<ActorCPMEvent>
    // src: PC_PDB_2019 (the members of Actor from 2d0 on, with simplified types)
    uint32_t m_uFlags;                      // 2d0
    float fUpdateTargetTimer;               // 2d4
    float EditorLocCoord[3];                // 2d8
    float EditorLocRot[3];                  // 2e4
    TESForm* pEditorLocForm;                // 2f0
    void* pEditorLocation;                  // 2f8
    void* pCurrentProcess;                  // 300
    void* pActorMover;                      // 308
    void* pSpeakingAnimArchType;            // 310
    void* spMovementController;             // 318
    void* pInitialPackage;                  // 320
    CombatController* pCombatController;          // 328
    void* pVendorFaction;                   // 330
    ActorValueStorage AVStorage;            // 338
    void* pExclusiveBranch;                 // 370
    uint32_t eCriticalStage;                // 378
    uint32_t hDialogueItemTarget;           // 37c
    uint32_t hCurrentCombatTarget;          // 380
    uint32_t hMyKiller;                     // 384
    float fCheckMyDeadBodyTimer;            // 388
    float fVoiceTimer;                      // 38c
    float fVoiceLengthTotal;                // 390
    float fUnderWaterTimer;                 // 394
    int32_t iThiefCrimeStamp;               // 398
    int32_t iActionValue;                   // 39c
    float fTimeronAction;                   // 3a0
    uint32_t fCalculateVendorFactionTimer;  // 3a4
    uint32_t iIntimidateBribeDayStamp;      // 3a8
    float fEquippedWeight;                  // 3ac
    void* AddedSpellsData;                  // 3b0  BSTSmallArray<SpellItem *,1>
    void* AddedSpellsSize;                  // 3b8
    void* AddedSpellsInline;                // 3c0
    void* pMagicCastersA[4];                // 3c8
    void* pSelectedSpell[4];                // 3e8
    void* pCastPowerItems;                  // 408
    TESForm* pSelectedPower;                // 410
    void* pRace;                            // 418
    void* pPerks;                           // 420
    void* spBiped;                          // 428
    uint32_t AddingToOrRemovingFromScene;   // 430  BSNonReentrantSpinLock
    uint32_t PerkArrayLockWriter;           // 434  BSReadWriteLock
    uint32_t PerkArrayLockCount;            // 438
    uint32_t uiFlags;                       // 43c
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry BSPointerHandleManager_HandleEntries[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(static_cast<TESObjectREFR*>(entry.m_pObject));
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_hNull : ahObject) {}

    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arProxy.pObject;
        }
    }

    // src: reasoned name (the object it stands for)
    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: reasoned name (the behavior tree data of a combat controller; the count of its entries at 98)
struct CombatBehaviorTreeData
{
    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    uint64_t unk68;                     // 68
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint32_t uiCount;                   // 98
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the behavior tree data at 40, the attacker handle at 68, the combat state at 78 and the
// cached attacker pointer at 178)
class CombatController
{
public:
    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(pAttacker, hAttacker);
    }

    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    CombatBehaviorTreeData* pTreeData;  // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    BSPointerHandle<Actor> hAttacker;   // 68
    uint32_t unk6c;                     // 6c
    uint64_t unk70;                     // 70
    uint32_t eState;                    // 78
    uint32_t unk7c;                     // 7c
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t unk158;                    // 158
    uint64_t unk160;                    // 160
    uint64_t unk168;                    // 168
    uint64_t unk170;                    // 170
    Actor* pAttacker;                   // 178
};

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString(const char* apString);                    // src: PC_PDB_2019 0x141b41d40
    ~BSFixedString();                                       // src: PC_PDB_2019 0x141b41e60

    // src: reasoned name (pooled strings are equal when they are the same entry)
    bool operator==(const BSFixedString& arOther) const { return pString == arOther.pString; }

    const char* pString;
};

// src: PC_PDB_2019 (CombatBehaviorTreeNode)
// src: reasoned layout (its name getter in virtual slot 1)
class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual const BSFixedString& GetName() const;
};

class ConditionalChildSelector;

// src: PC_PDB_2019 (CombatBehaviorDynamicSelector<ConditionalChildSelector>)
template <class T>
class CombatBehaviorDynamicSelector
{
public:
    // src: PC_PDB_2019 0x141187ef0
    static const CombatBehaviorTreeNode* GetSelectedNode();
};

// src: PC_PDB_2019 (the default equip index)
extern BGSEquipIndex BGSEquipIndex_INVALID;

// src: PC_PDB_2019 (searchLinkName, the function-local name of the search link node, and its guard bits)
extern BSFixedString searchLinkName_f;
extern unsigned int DAT_145ad9d08;
// src: PC_PDB_2019 (the exit function that destroys searchLinkName)
void __cdecl CheckShouldSearch_5_destroy_searchLinkName();

// src: PC_PDB_2019 0x1411846b0
bool CheckShouldSearch(Actor* apActor)
{
    bool bResult = false;
    CombatController* pController = apActor->pCombatController;
    if (pController && pController->pTreeData->uiCount > 0) {
        const CombatBehaviorTreeNode* pNode = CombatBehaviorDynamicSelector<ConditionalChildSelector>::GetSelectedNode();
        if (!(DAT_145ad9d08 & 1)) {
            DAT_145ad9d08 |= 1;
            ::new (&searchLinkName_f) BSFixedString("Search Link");
            atexit(CheckShouldSearch_5_destroy_searchLinkName);
        }
        if (pNode && !(pNode->GetName() == searchLinkName_f)) {
            CombatHandlePtr<Actor> spattacker(pController->GetAttacker());
            if (pController->eState != 3) {
                Actor* pAttacker = spattacker.GetPointer();
                if (!pAttacker->Actor_IsPathing() && !pAttacker->IsAttacking(BGSEquipIndex_INVALID))
                    bResult = true;
            }
        } else {
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1411846b0
