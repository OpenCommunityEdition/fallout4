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

// @f4 0x1405a24b0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1405a24c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405a24c0

// @f4 0x1405a2500
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1405a2510 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405a2510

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

// @f4 0x1405a2590
// TESActorBase::SetAutoCalc   tesactorbase.cpp:64
namespace f4m_1405a25a0 {
extern "C" {
    extern void TESActorBaseData_SetFlagBit(void* rcx, int32_t rdx, uint8_t r8, uint8_t r9);
}

struct FUN_1405a25a0_Object
{
    uint8_t unk00[0x1a];
    uint8_t unk1a;
    uint8_t unk1b[0x4d];
};

extern "C" void TESActorBase_SetAutoCalc(FUN_1405a25a0_Object* self, uint8_t rdx)
{
    if (self->unk1a == 0x2d)
    {
        FUN_1405a25a0_Object* arg_rcx = (FUN_1405a25a0_Object*)((uint8_t*)self + 0x68);
        int32_t arg_rdx = rdx;
        uint8_t arg_r8 = rdx;
        uint8_t arg_r9 = 1;
        int32_t arg_edx = 0x10;
        TESActorBaseData_SetFlagBit(arg_rcx, arg_edx, arg_r8, arg_r9);
    }
}
}   // namespace f4m_1405a25a0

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

// @f4 0x1405a2940
// TESActorBase::AddChange   tesactorbase.cpp:152
namespace f4m_1405a2950 {
struct Object_1405a2950;

struct Object_1405a2950
{
    uint8_t pad0[0x14];
    int m14; // +0x14
    uint8_t pad18[0x50];
    unsigned char m68; // +0x68
};

extern void* DAT_1458cf080;
extern void* pSaveLoadGame;
unsigned char TESDataHandler_IsFormIDCreated(void*, int);
void TESActorBaseData_AddChangeFlags(void*, int);
bool TESForm_AddChange(Object_1405a2950*, int);
unsigned char BGSSaveLoadGame_ShouldAddChanges(void*, Object_1405a2950*, int);

bool TESActorBase_AddChange(Object_1405a2950* apArg1, int apArg2)
{
    if ((TESDataHandler_IsFormIDCreated(DAT_1458cf080, apArg1->m14)) != 0)
    {
        if ((BGSSaveLoadGame_ShouldAddChanges(pSaveLoadGame, apArg1, 0)) != 0)
        {
            TESActorBaseData_AddChangeFlags(&apArg1->m68, apArg2);
            return true;
        }
        return false;
    }
    return TESForm_AddChange(apArg1, apArg2);
}
}   // namespace f4m_1405a2950

// @f4 0x1405a29c0
// TESActorBase::RemoveChange   tesactorbase.cpp:168
namespace f4m_1405a29d0 {
extern "C" void* DAT_1458cf080;
extern "C" void* pSaveLoadGame;
extern "C" bool TESDataHandler_IsFormIDCreated(void* self, uint32_t id);
extern "C" bool BGSSaveLoadGame_ShouldRemoveChanges(void* self, void* obj);
extern "C" void TESActorBaseData_RemoveChangeFlags(void* self, uint32_t flags);
extern "C" void TESForm_RemoveChange(void* self, uint32_t flags);

struct Cls_1405a29d0 {
    uint8_t unk00[0x14];
    uint32_t id;
};

extern "C" void TESActorBase_RemoveChange(Cls_1405a29d0* self, uint32_t flags)
{
    if (TESDataHandler_IsFormIDCreated(DAT_1458cf080, self->id)) {
        if (BGSSaveLoadGame_ShouldRemoveChanges(pSaveLoadGame, self)) {
            TESActorBaseData_RemoveChangeFlags(reinterpret_cast<uint8_t*>(self) + 0x68, flags);
            return;
        }
    }
    TESForm_RemoveChange(self, flags);
}
}   // namespace f4m_1405a29d0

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

// @f4 0x1405a2b70
// TESActorBase::Revert   tesactorbase.cpp:222
namespace f4m_1405a2b80 {
void TESForm_Revert();

void TESActorBase_Revert(void)
{
    TESForm_Revert();
    return;
}
}   // namespace f4m_1405a2b80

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

// @f4 0x1405a2c30
// <lambda_5e745c74c7ff4f22f4b5b59668fe7b6e>::operator()   aiprocess.h:1380
namespace f4m_1405a2c40 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_5e745c74_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1405a2c40

// @f4 0x1405a2c60
// <lambda_7af89d58f864395cb55f44db92aa6090>::operator()   aiprocess.h:1395
namespace f4m_1405a2c70 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_7af89d58_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1405a2c70

// @f4 0x1405a2c90
// <lambda_6b663f30fb0ff8875d41ef6bba554a12>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1405a2ca0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_6b663f30_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1405a2ca0

// @f4 0x1405a2d10
// <lambda_1cea00ad2a72781d52ad20e485e99251>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1405a2d20 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_1cea00ad_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405a2d20

// @f4 0x1405a2da0
// <lambda_085ea7375cbbfec9c4fcb2d2709d7ced>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1405a2db0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_085ea737_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1405a2db0

// @f4 0x1405a2dc0
// <lambda_085ea7375cbbfec9c4fcb2d2709d7ced>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1405a2dd0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_085ea737(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1405a2dd0

// @f4 0x1405a2e10
// <lambda_b317bde4715aa5dc79aa73c4eb75b255>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1405a2e20 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_b317bde4_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405a2e20

// @f4 0x1405a2e60
// <lambda_b317bde4715aa5dc79aa73c4eb75b255>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1405a2e70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b317bde4(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1405a2e70

// @f4 0x1405a2f00
// <lambda_dde97562af1ad477ecd5d941e6877240>::operator()   aiprocess.h:1441
namespace f4m_1405a2f10 {
class TESForm;
class FormEntryArray;

struct FormEntry1405a2f10 {
    TESForm* form;
};

struct FormTypeCollector1405a2f10 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry1405a2f10* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1405a2f10(FormTypeCollector1405a2f10* collector, const FormEntry1405a2f10& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1405a2f10

// @f4 0x1405a2f40
// <lambda_0ca6ef309bb3c15bbeccbb5bba68b877>::operator()   aiprocess.h:1453
namespace f4m_1405a2f50 {
void BSTArray_Add_2(void* apArg1);

int lambda_0ca6ef30_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1405a2f50

// @f4 0x1405a2f80
// <lambda_f086e72f8229a42d1325f7d20a3ea3dd>::operator()   aiprocess.h:1441
namespace f4m_1405a2f90 {
struct Form_1405a2f90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1405a2f90
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_1405a2f90** form);

struct Functor_1405a2f90
{
    const uint8_t* formType;
    Collector_1405a2f90** collector;

    uint32_t operator()(Form_1405a2f90** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_f086e72f_op_call(Functor_1405a2f90* self, Form_1405a2f90** form)
{
    return (*self)(form);
}
}   // namespace f4m_1405a2f90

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

// @f4 0x1405a3040
// Reset3DMobIterator::Operate   tesactorbase.cpp:231
namespace f4m_1405a3050 {
uint64_t AIProcess_Set3DUpdateFlag(uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t Reset3DMobIterator_Operate(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0xe0);
    if (value2 != value1) {
        return value1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x300);
    if (value3 == 0) {
        return value1;
    }
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg1 + 0x18);
    return AIProcess_Set3DUpdateFlag(value3, static_cast<uint32_t>(value4), arg1, arg4);
}
}   // namespace f4m_1405a3050

// @f4 0x1405a3070
// ActorValue::QASSISTANCE   actorvalue.h:199
namespace f4m_1405a3080 {
struct Ret {
    char m_pad_0x0[0x40];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_QInstance();
void* ActorValue_QASSISTANCE() { return *(void**)((char*)BSTSingletonImplicit_QInstance() + 0x40); }
}   // namespace f4m_1405a3080

// @f4 0x1405a3090
// ActorValue::QENERGY   actorvalue.h:290
namespace f4m_1405a30a0 {
// ActorValue_QENERGY: the pointer at +0x310 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_1405a30a0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    void*    value;  // 310
};

Inner_1405a30a0* BSTSingletonImplicit_QInstance();

void* ActorValue_QENERGY()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_1405a30a0

// @f4 0x1429d57d0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429d57e0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429d57e0

// @f4 0x1429d57f0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429d5800 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429d5800

// @f4 0x1429d5810
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d5820 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d5820

// @f4 0x1429d5820
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d5830 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d5830

// @f4 0x1429d5840
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d5850 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d5850

// @f4 0x1429d5860
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429d5870 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429d5870

// @f4 0x1429d5880
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d5890 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d5890

// @f4 0x1429d58a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d58b0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d58b0

// @f4 0x1429d58c0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d58d0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459dac34;
extern float DAT_1459dac38;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459dac34 = fBS2HkScaleSC_f;
	DAT_1459dac38 = fBS2HkScaleSC_f;
}
}   // namespace f4m_1429d58d0

// @f4 0x1429d58f0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d5900 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459dac24;
extern float DAT_1459dac28;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459dac24 = fHk2BSScaleSC;
	DAT_1459dac28 = fHk2BSScaleSC;
}
}   // namespace f4m_1429d5900

// @f4 0x142b6e160
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6e170 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142b6e170() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142b6e170
