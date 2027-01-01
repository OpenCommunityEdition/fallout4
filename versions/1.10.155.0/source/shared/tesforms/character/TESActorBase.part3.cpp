#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "ENUM_FORM_ID.h"
#include <stdint.h>
#include "Setting.h"
#include <string.h>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1405a2550
// TESActorBase::GetSex   tesactorbase.cpp:45
namespace f4m_1405a2560 {
// An actor's sex.  src: Fallout 3 twin (SEX)
enum SEX {
    SEX_NONE = -1,
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

// A non-player character form: form type at 0x1a, base data flags at 0x70.  src: modding community (F4SE TESNPC)
class TESNPC {
public:
    SEX GetSex();

    uint64_t unk00;
    uint64_t unk08;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint8_t actorBaseFlags;
};

// Female (1) or male (0) for an NPC form (type 0x2d), else none.  src: modding community (F4SE 0.6.23)
SEX TESNPC::GetSex()
{
    if (formType == 0x2D) {
        return static_cast<SEX>(actorBaseFlags & 1);
    }
    return SEX_NONE;
}
}   // namespace f4m_1405a2560

// @f4 0x1405a2570
// TESActorBase::IsAutoCalc   tesactorbase.cpp:56
namespace f4m_1405a2580 {
// Reasoned: a form of type 0x2D whose flag bit 4 (at 0x70) is set.
struct FUN_1405a2580_Form
{
    bool TESActorBase_IsAutoCalc() const;

    uint8_t  unk00[0x1a];
    uint8_t  formType; // 0x1a
    uint8_t  unk1B[0x55];
    uint32_t unk70Low : 4; // 0x70
    uint32_t flag4 : 1;
    uint32_t unk70High : 27;
    bool IsFlag4() const { return (bool)flag4; }
};

bool FUN_1405a2580_Form::TESActorBase_IsAutoCalc() const
{
    if (formType == 0x2D && IsFlag4())
        return true;
    return false;
}
}   // namespace f4m_1405a2580

// @f4 0x1405a25c0
// TESActorBase::GetActorValue   tesactorbase.cpp:73
namespace f4m_1405a25d0 {
struct ActorValueInfo1405a25d0;

// The actor value singletons (ActorValue global lists).
struct ActorValues1405a25d0 {
    char pad000[0x10];
    ActorValueInfo1405a25d0* value10;   // 010
    char pad018[0x28];
    ActorValueInfo1405a25d0* value40;   // 040
    char pad048[0x50];
    ActorValueInfo1405a25d0* value98;   // 098
    char pad0a0[0xb8];
    ActorValueInfo1405a25d0* value158;  // 158
    char pad160[0x1b0];
    ActorValueInfo1405a25d0* value310;  // 310
};
ActorValues1405a25d0* BSTSingletonImplicit_QInstance();

// TESActorBaseData queries (take the TESActorBaseData base at -0x38).
bool TESAIForm_GetAggression(void* actorData);
bool TESAIForm_GetAssistance(void* actorData);
bool TESAIForm_GetConfidence(void* actorData);
bool TESAIForm_GetEnergy(void* actorData);
// The base value from the actor value list at +0x70.
float BGSPropertySheet_GetPropertyValue(void* values, ActorValueInfo1405a25d0* actorValue);

// The ActorValueOwner interface of TESActorBase (0x38 bytes into the object).
struct ActorValueOwner1405a25d0 {
    void* vftable;          // 00
    char pad08[0x68];
    char baseValues[0x10];  // 70

    char* ActorData() { return reinterpret_cast<char*>(this) - 0x38; }

    float TESActorBase_GetActorValue(ActorValueInfo1405a25d0* actorValue);
};

// src: RTTI - TESActorBase, virtual function slot 1 (ActorValueOwner): the base value of an actor value.
float ActorValueOwner1405a25d0::TESActorBase_GetActorValue(ActorValueInfo1405a25d0* actorValue)
{
    if (actorValue == BSTSingletonImplicit_QInstance()->value10)
    {
        return static_cast<float>(TESAIForm_GetAggression(ActorData()));
    }
    if (actorValue == BSTSingletonImplicit_QInstance()->value40)
    {
        return static_cast<float>(TESAIForm_GetAssistance(ActorData()));
    }
    if (actorValue == BSTSingletonImplicit_QInstance()->value98)
    {
        return static_cast<float>(TESAIForm_GetConfidence(ActorData()));
    }
    if (actorValue == BSTSingletonImplicit_QInstance()->value310)
    {
        return static_cast<float>(TESAIForm_GetEnergy(ActorData()));
    }
    if (actorValue == BSTSingletonImplicit_QInstance()->value158)
    {
        uint32_t flags = *reinterpret_cast<uint32_t*>(ActorData() + 8);
        return static_cast<float>(static_cast<uint8_t>((flags >> 13) & 3));
    }
    return BGSPropertySheet_GetPropertyValue(baseValues, actorValue);
}
}   // namespace f4m_1405a25d0

// @f4 0x1405a2820
// TESActorBase::GetIsPlayerOwner   tesactorbase.cpp:265
namespace f4m_1405a2830 {
// Reasoned: the record that holds this part at 0x11c; its state word is at 0x00.
struct FUN_1405a2830_Outer
{
    int32_t state; // 0x00
};

struct FUN_1405a2830_Inner
{
    bool TESActorBase_GetIsPlayerOwner() const;
};

bool FUN_1405a2830_Inner::TESActorBase_GetIsPlayerOwner() const
{
    const FUN_1405a2830_Outer* outer = reinterpret_cast<const FUN_1405a2830_Outer*>(reinterpret_cast<const char*>(this) - 0x11c);
    return outer->state == 7;
}
}   // namespace f4m_1405a2830

// @f4 0x1405a2840
// TESActorBase::ShouldRunInitDefaultWorn   tesactorbase.cpp:123
namespace f4m_1405a2850 {
// src: PC_PDB_2019 0x1405a2850

class Actor;
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class MovementControllerNPC;
class BipedAnim;
class SpellItem;

class BGSChangeFlags {
public:
    BGSChangeFlags() : uiChangeFlags(0) {}
    explicit BGSChangeFlags(uint32_t auiFlags) : uiChangeFlags(auiFlags) {}

    uint32_t uiChangeFlags;
};

class BGSSaveLoadReferencesMap {
public:
    uint8_t aReferencesMapData[0x98];
};

class BGSSaveLoadChangesMap;

class BGSSaveLoadGame {
public:
    bool GetChange(TESForm* apForm, BGSChangeFlags aChangeFlags) const;

    uint8_t aPreReferencesData[0xe0];
    BGSSaveLoadReferencesMap ReferencesMap;
    uint8_t aMidSaveGameData[0x1d8];
    BGSSaveLoadChangesMap* pChangesMap;
    BGSSaveLoadChangesMap* pOldChangesMap;
    uint32_t iGlobalFlags;
};

extern BGSSaveLoadGame* pSaveLoadGame;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    uint32_t uiRefCount;
};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
    struct Event;
}

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class T>
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*> pSinksA;
    BSTArray<BSTEventSink<T>*> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*> pPendingUnregistersA;
    uint8_t cNotifying;
};

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
};

struct OBJ_REFR {
    uint8_t aObjRefData[0x30];
};

class TESObjectREFR
    : public TESForm
    , public BSHandleRefObject
    , public BSTEventSink<BSActiveGraphIfInactiveEvent>
    , public BSTEventSink<BSAnimationGraphEvent>
    , public BSTEventSink<BGSInventoryListEvent::Event>
    , public IAnimationGraphManagerHolder
    , public IKeywordFormBase
    , public ActorValueOwner
    , public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Slot176();
    virtual void Slot177();
    virtual void Slot178();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void Slot183();
    virtual void Slot184();
    virtual void Slot185();
    virtual void Slot186();
    virtual void Slot187();
    virtual void Slot188();
    virtual void Slot189();
    virtual void Slot190();
    virtual void Slot191();
    virtual bool IsDead(bool abNotEssential) const;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

class MagicTarget {
public:
    virtual ~MagicTarget();

    void* pPostUpdateDispelList;
    uint8_t ucFlags;
};

class IMovementState {
public:
    virtual ~IMovementState();
};

class ActorState : public IMovementState {
public:
    uint32_t uiMoveFlags;
    uint32_t uiActionFlags;
};

struct BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
struct BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;

class IPostAnimationChannelUpdateFunctor {
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

struct MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents {
    struct PerkValueChangedEvent;
    struct PerkEntryUpdatedEvent;
}
struct ActorCPMEvent;

template <class T, class Owner>
struct NiTFlags {
    T m_uFlags;
};

class ActorValueStorage {
public:
    uint8_t aStorageData[0x38];
};

struct BSPointerHandleBase {
    uint32_t uiHandle;
};

struct AITimeStamp {
    float fTimeStamp;
};

template <class T, uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union {
        T* pData;
        uint8_t localData[sizeof(T) * N];
    };
};

template <class T, uint32_t N>
class BSTSmallArray {
public:
    BSTSmallArrayHeapAllocator<T, N> allocator;
    BSTArrayBase base;
};

class BSNonReentrantSpinLock {
public:
    uint32_t uiLock;
};

class BSReadWriteLock {
public:
    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

class Actor
    : public TESObjectREFR
    , public MagicTarget
    , public ActorState
    , public BSTEventSink<BSMovementDataChangedEvent>
    , public BSTEventSink<BSTransformDeltaEvent>
    , public BSTEventSink<BSSubGraphActivationUpdate>
    , public BSTEventSink<bhkCharacterMoveFinishEvent>
    , public BSTEventSink<bhkNonSupportContactEvent>
    , public BSTEventSink<bhkCharacterStateChangeEvent>
    , public IPostAnimationChannelUpdateFunctor
    , public BSTEventSource<MovementMessageUpdateRequestImmediate>
    , public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>
    , public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>
    , public BSTEventSource<ActorCPMEvent> {
public:
    NiTFlags<uint32_t, Actor> m_uFlags;
    uint8_t aPreMovementData[0x44];
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spMovementController;
    uint8_t aPostMovementData[0x18];
    ActorValueStorage AVStorage;
    uint8_t aPreTargetHandlesData[0x0c];
    BSPointerHandleBase hDialogueItemTarget;
    BSPointerHandleBase hCurrentCombatTarget;
    BSPointerHandleBase hMyKiller;
    uint8_t aPostKillerData[0x1c];
    AITimeStamp fCalculateVendorFactionTimer;
    uint8_t aPreAddedSpellsData[0x08];
    BSTSmallArray<SpellItem*, 1> AddedSpellsA;
    uint8_t aPostAddedSpellsData[0x60];
    BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> spBiped;
    BSNonReentrantSpinLock AddingToOrRemovingFromScene;
    BSReadWriteLock PerkArrayLock;
    uint32_t uiFlags;
    uint32_t uiMoreFlags;
};

class TESActorBase {
public:
    bool ShouldRunInitDefaultWorn(TESObjectREFR* apRef);
};

bool TESActorBase::ShouldRunInitDefaultWorn(TESObjectREFR* apRef) {
    bool bResult = true;
    Actor* pActor = apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : nullptr;
    if (pActor && ((unsigned char)(pActor->uiMoreFlags >> 12) & 1)) {
        bResult = false;
    } else if ((unsigned char)(pSaveLoadGame->iGlobalFlags >> 1) & 1) {
        if (((unsigned char)(apRef->iFormFlags >> 21) & 1) &&
            pSaveLoadGame->GetChange(apRef, BGSChangeFlags(0x8000020))) {
            bResult = false;
        }
    } else if (pActor &&
               ((unsigned char)(pActor->m_uFlags.m_uFlags >> 26) & 1) &&
               pSaveLoadGame->GetChange(apRef, BGSChangeFlags(0x8000020))) {
        bResult = false;
    } else if (apRef->IsDead(true)) {
        if (pSaveLoadGame->GetChange(apRef, BGSChangeFlags(0x400))) {
            bResult = false;
        }
    }
    return bResult;
}
}   // namespace f4m_1405a2850

// @f4 0x1405a2a30
// TESActorBase::SaveGame   tesactorbase.cpp:183
namespace f4m_1405a2a40 {
uint64_t TESForm_SaveGame();
uint64_t TESActorBaseData_SaveGame(uint64_t, uint64_t);
uint64_t TESSpellList_SaveGame(uint64_t, uint64_t);
uint64_t TESAIForm_SaveGame(uint64_t, uint64_t);
class DispatchInterface1405a2a40_53 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BGSSaveGameBuffer_SaveString(uint64_t, uint64_t, uint32_t);

void TESActorBase_SaveGame(uint64_t arg1, uint64_t arg2)
{
    TESForm_SaveGame();
    TESActorBaseData_SaveGame(arg1 + 0x68, arg2);
    TESSpellList_SaveGame(arg1 + 0xe8, arg2);
    TESAIForm_SaveGame(arg1 + 0xf8, arg2);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x1b);
    if ((static_cast<uint8_t>((value5 >> 5)) & 1) == 0) {
        return;
    }
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface1405a2a40_53*>(arg1 + 0x120)->Invoke();
    BGSSaveGameBuffer_SaveString(arg2, callResult5, 0);
    return;
}
}   // namespace f4m_1405a2a40

// @f4 0x1405a2ab0
// TESActorBase::LoadGame   tesactorbase.cpp:202
namespace f4m_1405a2ac0 {
extern __declspec(thread) uint32_t etMemContextS;

struct SourceFile1405a2ac0
{
    char pad00[0x40];
    uint32_t flags;

    bool HasExtraData() const { return ((flags >> 5) & 1) != 0; }
};

struct LoadedForm1405a2ac0
{
    char base00[0x68];
    char component68[0x80];
    char componentE8[0x10];
    char componentF8[0x30];
    char extraData128[8];
};

void TESForm_LoadGame(LoadedForm1405a2ac0* form, SourceFile1405a2ac0* file);
void TESActorBaseData_LoadGame(void* component, SourceFile1405a2ac0* file);
void TESSpellList_LoadGame(void* component, SourceFile1405a2ac0* file);
void TESAIForm_LoadGame(void* component, SourceFile1405a2ac0* file);
void BGSLoadGameBuffer_LoadStringA(SourceFile1405a2ac0* file, char* buffer);
void BGSLocalizedString_SetString(void* extraData, char* buffer);

// Loads the form's base data and components, then its extra data when the file has it.
void TESActorBase_LoadGame(LoadedForm1405a2ac0* form, SourceFile1405a2ac0* file)
{
    TESForm_LoadGame(form, file);
    TESActorBaseData_LoadGame(form->component68, file);
    TESSpellList_LoadGame(form->componentE8, file);
    TESAIForm_LoadGame(form->componentF8, file);
    if (file->HasExtraData()) {
        char buffer[0x110];
        BGSLoadGameBuffer_LoadStringA(file, buffer);
        uint32_t savedContext = etMemContextS;
        etMemContextS = 0x62;
        BGSLocalizedString_SetString(form->extraData128, buffer);
        etMemContextS = savedContext;
    }
}
}   // namespace f4m_1405a2ac0

// @f4 0x1405a2b80
// TESActorBase::Reset3DForLoadedActors   tesactorbase.cpp:243
namespace f4m_1405a2b90 {
extern "C" {
extern void* DAT_1458cee98;
extern void* pPlayer;
extern char DAT_142cb82d8;

void ProcessLists_IterateMobs(void* queue, void* iterator);
void* Actor_GetActorBase(void* state);
void AIProcess_Set3DUpdateFlag(void* target, bool reset);
}

// Stack iterator whose vtable is the Reset3DMobIterator RTTI class.
// src: RTTI (Reset3DMobIterator vtable at 0x142cb82d8)
struct Reset3DMobIterator {
    void* vtable;
    int32_t phase;
    void* owner;
    bool reset;
};

// Global state; the reset callback lives at +0x300.
struct GlobalMobState {
    uint8_t reservedBytes[0x300];
    void* resetHandler;
};

void TESActorBase_Reset3DForLoadedActors(void* owner, bool reset)
{
    if (!reset)
        return;

    Reset3DMobIterator iterator;
    iterator.vtable = &DAT_142cb82d8;
    iterator.phase = 0;
    iterator.owner = owner;
    iterator.reset = reset;

    ProcessLists_IterateMobs(DAT_1458cee98, &iterator);
    iterator.phase = 1;
    ProcessLists_IterateMobs(DAT_1458cee98, &iterator);

    if (Actor_GetActorBase(pPlayer) == owner) {
        void* handler = ((GlobalMobState*)pPlayer)->resetHandler;
        if (handler)
            AIProcess_Set3DUpdateFlag(handler, reset);
    }
}
}   // namespace f4m_1405a2b90

// @f4 0x1405a2ff0
// Reset3DMobIterator::`scalar deleting destructor'
namespace f4m_1405a3000 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c9c130;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* Reset3DMobIterator_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c9c130;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1405a3000
