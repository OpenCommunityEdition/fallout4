#include "f4_common.h"
#include <intrin.h>
#include <functional>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"
#include "BSScrapArray.h"
#include <utility>
#include "Setting.h"
#include <string.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <cstdint>
#include <atomic>
#include "hkPlanarPrelude.h"

// @f4 0x141457210
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_141457220 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_141457220

// @f4 0x141457230
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_141457240 {
extern char BSTSmartPointerPrivate_IfHelperDummy;

struct Node_141457240 { void* ptr; };

struct Ptr_141457240
{
    void* ptr;
    char* Bool() const { return ptr ? &BSTSmartPointerPrivate_IfHelperDummy : 0; }
    bool operator!() const { return ptr == 0; }
};

struct Holder_141457240
{
    Ptr_141457240* first;      // 0x00
    Ptr_141457240** second;    // 0x08

    bool lambda_3763db3e_op_call(Ptr_141457240* other);
};

bool Holder_141457240::lambda_3763db3e_op_call(Ptr_141457240* other)
{
    char* a = &BSTSmartPointerPrivate_IfHelperDummy;
    if (!first->ptr) a = 0;
    char* b = &BSTSmartPointerPrivate_IfHelperDummy;
    if (!other->ptr) b = 0;
    if (b == a)
        *second = other;
    return *second == 0;
}
}   // namespace f4m_141457240

// @f4 0x141457270
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_141457280 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_141457280

// @f4 0x141457280
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141457290 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141457290

// @f4 0x1414572d0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1414572e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1414572e0

// @f4 0x141457320
// <lambda_8055682906787b89203b5813b6a87cf4>::operator()   bgsbasealias.h:166
namespace f4m_141457330 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_80556829_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_141457330

// @f4 0x141457350
// <lambda_8055682906787b89203b5813b6a87cf4>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_141457360 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_80556829(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_141457360

// @f4 0x1414573b0
// GameScript::BasicEventHandler::BasicEventHandler   bgsgamescriptbasiceventhandler.cpp:122
namespace f4m_1414573c0 {
// src: GameScript::BasicEventHandler base classes from RTTI.
// GameVM and handler member names follow the public CommonLibF4 GameScript layout.
struct BGSLocationLoadedEvent;
struct BGSOnPlayerCompanionDismiss;
struct BGSOnPlayerEnterVertibirdEvent;
struct BGSOnPlayerFallLongDistances;
struct BGSOnPlayerFireWeaponEvent;
struct BGSOnPlayerHealTeammateEvent;
struct BGSOnPlayerModArmorWeaponEvent;
struct BGSOnPlayerCreateRobotEvent;
struct BGSOnPlayerModRobotEvent;
struct BGSOnPlayerSwimmingEvent;
struct BGSOnPlayerUseWorkBenchEvent;
struct BGSOnSpeechChallengeAvailable;
namespace PlayerDifficultySettingChanged { struct Event; }
namespace RadioManager { struct PipboyTransmitterDetectionEvent; }
struct TESActiveEffectApplyRemoveEvent;
struct TESActivateEvent;
struct TESActorLocationChangeEvent;
struct TESBookReadEvent;
struct TESCellAttachDetachEvent;
struct TESCellFullyLoadedEvent;
struct TESCombatEvent;
struct TESCommandModeCompleteCommandEvent;
struct TESCommandModeEnterEvent;
struct TESCommandModeExitEvent;
struct TESCommandModeGiveCommandEvent;
struct TESDeathEvent;
struct TESDeferredKillEvent;
struct TESDestructionStageChangedEvent;
struct TESEnterBleedoutEvent;
struct TESEnterSneakingEvent;
struct TESEscortWaitStartEvent;
struct TESEscortWaitStopEvent;
struct TESExitFurnitureEvent;
struct TESFurnitureEvent;
struct TESGrabReleaseEvent;
struct TESConsciousnessEvent;
struct TESLimbCrippleEvent;
struct TESLoadGameEvent;
struct TESLocationClearedEvent;
struct TESLockChangedEvent;
struct TESObjectLoadedEvent;
struct TESObjectREFRTranslationEvent;
struct TESOnPCDialogueTargetEvent;
struct TESOpenCloseEvent;
struct TESPickpocketFailedEvent;
struct TESQuestInitEvent;
struct TESResetEvent;
struct TESSellEvent;
struct TESSpellCastEvent;
struct TESSwitchRaceCompleteEvent;
struct TESTrapHitEvent;
struct TESTriggerEnterEvent;
struct TESTriggerLeaveEvent;
namespace Workshop { struct ItemDestroyedEvent; }
namespace Workshop { struct ItemMovedEvent; }
namespace Workshop { struct ItemPlacedEvent; }
namespace Workshop { struct ItemRepairedEvent; }
namespace Workshop { struct ItemGrabbedEvent; }
namespace Workshop { struct PowerOffEvent; }
namespace Workshop { struct PowerOnEvent; }
struct WorkshopNPCTransferEvent;
namespace Workshop { struct WorkshopModeEvent; }

enum BSEventNotifyControl { kContinue, kStop };
template<class Event> class BSTEventSource;
template<class Event>
class __declspec(novtable) BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*) = 0;
};

namespace GameScript {
    class BasicEventHandler;
    struct FragmentSystem { uint8_t data[1]; };
    struct HandlePolicy { uint8_t data[0xa8]; };
    struct ObjectBindPolicy { uint8_t data[0xe0]; };
}

extern GameScript::BasicEventHandler* DAT_145add3b8;
template<class T> struct BSTSingletonSDMOpStaticBuffer {};
template<class T, class Buffer> struct BSTSDMTraits { typedef T value_type; };
template<class Traits>
struct BSTSingletonSDMBase : Traits, BSTSingletonSDMOpStaticBuffer<typename Traits::value_type> {};
template<class T, template<class> class Buffer = BSTSingletonSDMOpStaticBuffer>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Buffer<T> > > {
    BSTSingletonSDM() { DAT_145add3b8 = static_cast<T*>(this); }
};

namespace BSScript {
    class IVirtualMachine {
    public:
        virtual ~IVirtualMachine();
        long refCount;
    };
}

template<class T>
struct BSTSmartPointer {
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
};

class GameVM {
public:
    uint8_t beforeImpl[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine> impl;
    uint8_t beforePolicies[0x1e0 - 0xb8];
    GameScript::HandlePolicy handlePolicy;
    GameScript::ObjectBindPolicy objectBindPolicy;
    GameScript::FragmentSystem fragmentSystem;
};
extern GameVM* DAT_1458d3308;

namespace GameScript {
class BasicEventHandler :
    public BSTSingletonSDM<BasicEventHandler>,
    public BSTEventSink<BGSLocationLoadedEvent>,
    public BSTEventSink<BGSOnPlayerCompanionDismiss>,
    public BSTEventSink<BGSOnPlayerEnterVertibirdEvent>,
    public BSTEventSink<BGSOnPlayerFallLongDistances>,
    public BSTEventSink<BGSOnPlayerFireWeaponEvent>,
    public BSTEventSink<BGSOnPlayerHealTeammateEvent>,
    public BSTEventSink<BGSOnPlayerModArmorWeaponEvent>,
    public BSTEventSink<BGSOnPlayerCreateRobotEvent>,
    public BSTEventSink<BGSOnPlayerModRobotEvent>,
    public BSTEventSink<BGSOnPlayerSwimmingEvent>,
    public BSTEventSink<BGSOnPlayerUseWorkBenchEvent>,
    public BSTEventSink<BGSOnSpeechChallengeAvailable>,
    public BSTEventSink<PlayerDifficultySettingChanged::Event>,
    public BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>,
    public BSTEventSink<TESActiveEffectApplyRemoveEvent>,
    public BSTEventSink<TESActivateEvent>,
    public BSTEventSink<TESActorLocationChangeEvent>,
    public BSTEventSink<TESBookReadEvent>,
    public BSTEventSink<TESCellAttachDetachEvent>,
    public BSTEventSink<TESCellFullyLoadedEvent>,
    public BSTEventSink<TESCombatEvent>,
    public BSTEventSink<TESCommandModeCompleteCommandEvent>,
    public BSTEventSink<TESCommandModeEnterEvent>,
    public BSTEventSink<TESCommandModeExitEvent>,
    public BSTEventSink<TESCommandModeGiveCommandEvent>,
    public BSTEventSink<TESDeathEvent>,
    public BSTEventSink<TESDeferredKillEvent>,
    public BSTEventSink<TESDestructionStageChangedEvent>,
    public BSTEventSink<TESEnterBleedoutEvent>,
    public BSTEventSink<TESEnterSneakingEvent>,
    public BSTEventSink<TESEscortWaitStartEvent>,
    public BSTEventSink<TESEscortWaitStopEvent>,
    public BSTEventSink<TESExitFurnitureEvent>,
    public BSTEventSink<TESFurnitureEvent>,
    public BSTEventSink<TESGrabReleaseEvent>,
    public BSTEventSink<TESConsciousnessEvent>,
    public BSTEventSink<TESLimbCrippleEvent>,
    public BSTEventSink<TESLoadGameEvent>,
    public BSTEventSink<TESLocationClearedEvent>,
    public BSTEventSink<TESLockChangedEvent>,
    public BSTEventSink<TESObjectLoadedEvent>,
    public BSTEventSink<TESObjectREFRTranslationEvent>,
    public BSTEventSink<TESOnPCDialogueTargetEvent>,
    public BSTEventSink<TESOpenCloseEvent>,
    public BSTEventSink<TESPickpocketFailedEvent>,
    public BSTEventSink<TESQuestInitEvent>,
    public BSTEventSink<TESResetEvent>,
    public BSTEventSink<TESSellEvent>,
    public BSTEventSink<TESSpellCastEvent>,
    public BSTEventSink<TESSwitchRaceCompleteEvent>,
    public BSTEventSink<TESTrapHitEvent>,
    public BSTEventSink<TESTriggerEnterEvent>,
    public BSTEventSink<TESTriggerLeaveEvent>,
    public BSTEventSink<Workshop::ItemDestroyedEvent>,
    public BSTEventSink<Workshop::ItemMovedEvent>,
    public BSTEventSink<Workshop::ItemPlacedEvent>,
    public BSTEventSink<Workshop::ItemRepairedEvent>,
    public BSTEventSink<Workshop::ItemGrabbedEvent>,
    public BSTEventSink<Workshop::PowerOffEvent>,
    public BSTEventSink<Workshop::PowerOnEvent>,
    public BSTEventSink<WorkshopNPCTransferEvent>,
    public BSTEventSink<Workshop::WorkshopModeEvent>
{
public:
    BasicEventHandler(GameVM& owner);
    virtual ~BasicEventHandler();
    virtual BSEventNotifyControl ProcessEvent(const BGSLocationLoadedEvent&, BSTEventSource<BGSLocationLoadedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerCompanionDismiss&, BSTEventSource<BGSOnPlayerCompanionDismiss>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerEnterVertibirdEvent&, BSTEventSource<BGSOnPlayerEnterVertibirdEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerFallLongDistances&, BSTEventSource<BGSOnPlayerFallLongDistances>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerFireWeaponEvent&, BSTEventSource<BGSOnPlayerFireWeaponEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerHealTeammateEvent&, BSTEventSource<BGSOnPlayerHealTeammateEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerModArmorWeaponEvent&, BSTEventSource<BGSOnPlayerModArmorWeaponEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerCreateRobotEvent&, BSTEventSource<BGSOnPlayerCreateRobotEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerModRobotEvent&, BSTEventSource<BGSOnPlayerModRobotEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerSwimmingEvent&, BSTEventSource<BGSOnPlayerSwimmingEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerUseWorkBenchEvent&, BSTEventSource<BGSOnPlayerUseWorkBenchEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnSpeechChallengeAvailable&, BSTEventSource<BGSOnSpeechChallengeAvailable>*);
    virtual BSEventNotifyControl ProcessEvent(const PlayerDifficultySettingChanged::Event&, BSTEventSource<PlayerDifficultySettingChanged::Event>*);
    virtual BSEventNotifyControl ProcessEvent(const RadioManager::PipboyTransmitterDetectionEvent&, BSTEventSource<RadioManager::PipboyTransmitterDetectionEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESActiveEffectApplyRemoveEvent&, BSTEventSource<TESActiveEffectApplyRemoveEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESActivateEvent&, BSTEventSource<TESActivateEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESActorLocationChangeEvent&, BSTEventSource<TESActorLocationChangeEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESBookReadEvent&, BSTEventSource<TESBookReadEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESCellAttachDetachEvent&, BSTEventSource<TESCellAttachDetachEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESCellFullyLoadedEvent&, BSTEventSource<TESCellFullyLoadedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESCombatEvent&, BSTEventSource<TESCombatEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESCommandModeCompleteCommandEvent&, BSTEventSource<TESCommandModeCompleteCommandEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESCommandModeEnterEvent&, BSTEventSource<TESCommandModeEnterEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESCommandModeExitEvent&, BSTEventSource<TESCommandModeExitEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESCommandModeGiveCommandEvent&, BSTEventSource<TESCommandModeGiveCommandEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESDeathEvent&, BSTEventSource<TESDeathEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESDeferredKillEvent&, BSTEventSource<TESDeferredKillEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESDestructionStageChangedEvent&, BSTEventSource<TESDestructionStageChangedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESEnterBleedoutEvent&, BSTEventSource<TESEnterBleedoutEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESEnterSneakingEvent&, BSTEventSource<TESEnterSneakingEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESEscortWaitStartEvent&, BSTEventSource<TESEscortWaitStartEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESEscortWaitStopEvent&, BSTEventSource<TESEscortWaitStopEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESExitFurnitureEvent&, BSTEventSource<TESExitFurnitureEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESFurnitureEvent&, BSTEventSource<TESFurnitureEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESGrabReleaseEvent&, BSTEventSource<TESGrabReleaseEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESConsciousnessEvent&, BSTEventSource<TESConsciousnessEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESLimbCrippleEvent&, BSTEventSource<TESLimbCrippleEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESLoadGameEvent&, BSTEventSource<TESLoadGameEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESLocationClearedEvent&, BSTEventSource<TESLocationClearedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESLockChangedEvent&, BSTEventSource<TESLockChangedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESObjectLoadedEvent&, BSTEventSource<TESObjectLoadedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESObjectREFRTranslationEvent&, BSTEventSource<TESObjectREFRTranslationEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESOnPCDialogueTargetEvent&, BSTEventSource<TESOnPCDialogueTargetEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESOpenCloseEvent&, BSTEventSource<TESOpenCloseEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESPickpocketFailedEvent&, BSTEventSource<TESPickpocketFailedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESQuestInitEvent&, BSTEventSource<TESQuestInitEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESResetEvent&, BSTEventSource<TESResetEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESSellEvent&, BSTEventSource<TESSellEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESSpellCastEvent&, BSTEventSource<TESSpellCastEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESSwitchRaceCompleteEvent&, BSTEventSource<TESSwitchRaceCompleteEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESTrapHitEvent&, BSTEventSource<TESTrapHitEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESTriggerEnterEvent&, BSTEventSource<TESTriggerEnterEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESTriggerLeaveEvent&, BSTEventSource<TESTriggerLeaveEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::ItemDestroyedEvent&, BSTEventSource<Workshop::ItemDestroyedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::ItemMovedEvent&, BSTEventSource<Workshop::ItemMovedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::ItemPlacedEvent&, BSTEventSource<Workshop::ItemPlacedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::ItemRepairedEvent&, BSTEventSource<Workshop::ItemRepairedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::ItemGrabbedEvent&, BSTEventSource<Workshop::ItemGrabbedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::PowerOffEvent&, BSTEventSource<Workshop::PowerOffEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::PowerOnEvent&, BSTEventSource<Workshop::PowerOnEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const WorkshopNPCTransferEvent&, BSTEventSource<WorkshopNPCTransferEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::WorkshopModeEvent&, BSTEventSource<Workshop::WorkshopModeEvent>*);

    GameVM* gameVM;
    FragmentSystem* fragmentSystem;
    HandlePolicy* handlePolicy;
    ObjectBindPolicy* objectBindPolicy;
    BSTSmartPointer<BSScript::IVirtualMachine> vm;
};

static_assert(sizeof(BasicEventHandler) == 0x220, "event handler layout");

BasicEventHandler::BasicEventHandler(GameVM& owner) :
    gameVM(&owner),
    fragmentSystem(&owner.fragmentSystem),
    handlePolicy(&owner.handlePolicy),
    objectBindPolicy(&owner.objectBindPolicy),
    vm()
{
    BSScript::IVirtualMachine* implementation = DAT_1458d3308->impl.ptr;
    if (implementation) {
        _InterlockedIncrement(&implementation->refCount);
        vm.ptr = implementation;
    }
}
}
}   // namespace f4m_1414573c0

// @f4 0x141457770
// GameScript::BasicEventHandler::~BasicEventHandler   bgsgamescriptbasiceventhandler.cpp:128
namespace f4m_141457780 {
class EventHandlerReference {
public:
    virtual ~EventHandlerReference();
    volatile long referenceCount;
};

extern const void* const DAT_142db43f0[];
extern const void* const DAT_142db4408[];
extern const void* const DAT_142db4420[];
extern const void* const DAT_142db4438[];
extern const void* const DAT_142db4450[];
extern const void* const DAT_142db4468[];
extern const void* const DAT_142db4480[];
extern const void* const DAT_142db4498[];
extern const void* const DAT_142db44b0[];
extern const void* const DAT_142db44c8[];
extern const void* const DAT_142db44e0[];
extern const void* const DAT_142db44f8[];
extern const void* const DAT_142db4510[];
extern const void* const DAT_142db4528[];
extern const void* const DAT_142db4540[];
extern const void* const DAT_142db4558[];
extern const void* const DAT_142db4570[];
extern const void* const DAT_142db4588[];
extern const void* const DAT_142db45a0[];
extern const void* const DAT_142db45b8[];
extern const void* const DAT_142db45d0[];
extern const void* const DAT_142db45e8[];
extern const void* const DAT_142db4600[];
extern const void* const DAT_142db4618[];
extern const void* const DAT_142db4630[];
extern const void* const DAT_142db4648[];
extern const void* const DAT_142db4660[];
extern const void* const DAT_142db4678[];
extern const void* const DAT_142db4690[];
extern const void* const DAT_142db46a8[];
extern const void* const DAT_142db46c0[];
extern const void* const DAT_142db46d8[];
extern const void* const DAT_142db46f0[];
extern const void* const DAT_142db4708[];
extern const void* const DAT_142db4720[];
extern const void* const DAT_142db4738[];
extern const void* const DAT_142db4750[];
extern const void* const DAT_142db4768[];
extern const void* const DAT_142db4780[];
extern const void* const DAT_142db4798[];
extern const void* const DAT_142db47b0[];
extern const void* const DAT_142db47c8[];
extern const void* const DAT_142db47e0[];
extern const void* const DAT_142db47f8[];
extern const void* const DAT_142db4810[];
extern const void* const DAT_142db4828[];
extern const void* const DAT_142db4840[];
extern const void* const DAT_142db4858[];
extern const void* const DAT_142db4870[];
extern const void* const DAT_142db4888[];
extern const void* const DAT_142db48a0[];
extern const void* const DAT_142db48b8[];
extern const void* const DAT_142db48d0[];
extern const void* const DAT_142db48e8[];
extern const void* const DAT_142db4900[];
extern const void* const DAT_142db4918[];
extern const void* const DAT_142db4930[];
extern const void* const DAT_142db4948[];
extern const void* const DAT_142db4960[];
extern const void* const DAT_142db4978[];
extern const void* const DAT_142db4990[];
extern const void* const DAT_142db49a8[];
extern const void* const DAT_142d2a440[];
extern const void* const DAT_142db43d8[];
extern const void* const DAT_142db43c0[];
extern const void* const DAT_142db43a8[];
extern const void* const DAT_142db4390[];
extern const void* const DAT_142db4378[];
extern const void* const DAT_142d3e8f0[];
extern const void* const DAT_142db4360[];
extern const void* const DAT_142d358b0[];
extern const void* const DAT_142d11228[];
extern const void* const DAT_142d11210[];
extern const void* const DAT_142db4348[];
extern const void* const DAT_142db4330[];
extern const void* const DAT_142cfa168[];
extern const void* const DAT_142db4318[];
extern const void* const DAT_142db4300[];
extern const void* const DAT_142db42e8[];
extern const void* const DAT_142db42d0[];
extern const void* const DAT_142c66350[];
extern const void* const DAT_142db42b8[];
extern const void* const DAT_142db42a0[];
extern const void* const DAT_142db4288[];
extern const void* const DAT_142db4270[];
extern const void* const DAT_142d2a338[];
extern const void* const DAT_142d33ea0[];
extern const void* const DAT_142db4258[];
extern const void* const DAT_142db4240[];
extern const void* const DAT_142db4228[];
extern const void* const DAT_142cf2490[];
extern const void* const DAT_142db4210[];
extern const void* const DAT_142db41f8[];
extern const void* const DAT_142db41e0[];
extern const void* const DAT_142db41c8[];
extern const void* const DAT_142db41b0[];
extern const void* const DAT_142c66368[];
extern const void* const DAT_142db4198[];
extern const void* const DAT_142d58b40[];
extern const void* const DAT_142db4180[];
extern const void* const DAT_142d19608[];
extern const void* const DAT_142d195f0[];
extern const void* const DAT_142db4168[];
extern const void* const DAT_142db4150[];
extern const void* const DAT_142db4138[];
extern const void* const DAT_142db4120[];
extern const void* const DAT_142db4108[];
extern const void* const DAT_142db40f0[];
extern const void* const DAT_142db40d8[];
extern const void* const DAT_142db40c0[];
extern const void* const DAT_142db40a8[];
extern const void* const DAT_142d2a248[];
extern const void* const DAT_142db4090[];
extern const void* const DAT_142db4078[];
extern const void* const DAT_142db4060[];
extern const void* const DAT_142db4048[];
extern const void* const DAT_142db4030[];
extern const void* const DAT_142db4018[];
extern const void* const DAT_142db4000[];
extern const void* const DAT_142db3fe8[];
extern const void* const DAT_142db3fd0[];
extern const void* const DAT_142db3fb8[];
extern const void* const DAT_142db3fa0[];
extern const void* const DAT_142db3f88[];
extern void* DAT_145add3b8;

// src: RTTI GameScript::BasicEventHandler; resets event interfaces and releases the owned reference.
void DestroyBasicEventHandler(void* object) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[0] = DAT_142db43f0;
    vtables[1] = DAT_142db4408;
    vtables[2] = DAT_142db4420;
    vtables[3] = DAT_142db4438;
    vtables[4] = DAT_142db4450;
    vtables[5] = DAT_142db4468;
    vtables[6] = DAT_142db4480;
    vtables[7] = DAT_142db4498;
    vtables[8] = DAT_142db44b0;
    vtables[9] = DAT_142db44c8;
    vtables[10] = DAT_142db44e0;
    vtables[11] = DAT_142db44f8;
    vtables[12] = DAT_142db4510;
    vtables[13] = DAT_142db4528;
    vtables[14] = DAT_142db4540;
    vtables[15] = DAT_142db4558;
    vtables[16] = DAT_142db4570;
    vtables[17] = DAT_142db4588;
    vtables[18] = DAT_142db45a0;
    vtables[19] = DAT_142db45b8;
    vtables[20] = DAT_142db45d0;
    vtables[21] = DAT_142db45e8;
    vtables[22] = DAT_142db4600;
    vtables[23] = DAT_142db4618;
    vtables[24] = DAT_142db4630;
    vtables[25] = DAT_142db4648;
    vtables[26] = DAT_142db4660;
    vtables[27] = DAT_142db4678;
    vtables[28] = DAT_142db4690;
    vtables[29] = DAT_142db46a8;
    vtables[30] = DAT_142db46c0;
    vtables[31] = DAT_142db46d8;
    vtables[32] = DAT_142db46f0;
    vtables[33] = DAT_142db4708;
    vtables[34] = DAT_142db4720;
    vtables[35] = DAT_142db4738;
    vtables[36] = DAT_142db4750;
    vtables[37] = DAT_142db4768;
    vtables[38] = DAT_142db4780;
    vtables[39] = DAT_142db4798;
    vtables[40] = DAT_142db47b0;
    vtables[41] = DAT_142db47c8;
    vtables[42] = DAT_142db47e0;
    vtables[43] = DAT_142db47f8;
    vtables[44] = DAT_142db4810;
    vtables[45] = DAT_142db4828;
    vtables[46] = DAT_142db4840;
    vtables[47] = DAT_142db4858;
    vtables[48] = DAT_142db4870;
    vtables[49] = DAT_142db4888;
    vtables[50] = DAT_142db48a0;
    vtables[51] = DAT_142db48b8;
    vtables[52] = DAT_142db48d0;
    vtables[53] = DAT_142db48e8;
    vtables[54] = DAT_142db4900;
    vtables[55] = DAT_142db4918;
    vtables[56] = DAT_142db4930;
    vtables[57] = DAT_142db4948;
    vtables[58] = DAT_142db4960;
    vtables[59] = DAT_142db4978;
    vtables[60] = DAT_142db4990;
    vtables[61] = DAT_142db49a8;
    auto ref = *reinterpret_cast<EventHandlerReference**>(static_cast<unsigned char*>(object) + 0x218);
    if (ref && _InterlockedDecrement(&ref->referenceCount) == 0) {
        delete ref;
    }
    vtables[61] = DAT_142d2a440;
    vtables[60] = DAT_142db43d8;
    vtables[59] = DAT_142db43c0;
    vtables[58] = DAT_142db43a8;
    vtables[57] = DAT_142db4390;
    vtables[56] = DAT_142db4378;
    vtables[55] = DAT_142d3e8f0;
    vtables[54] = DAT_142db4360;
    vtables[53] = DAT_142d358b0;
    vtables[52] = DAT_142d11228;
    vtables[51] = DAT_142d11210;
    vtables[50] = DAT_142db4348;
    vtables[49] = DAT_142db4330;
    vtables[48] = DAT_142cfa168;
    vtables[47] = DAT_142db4318;
    vtables[46] = DAT_142db4300;
    vtables[45] = DAT_142db42e8;
    vtables[44] = DAT_142db42d0;
    vtables[43] = DAT_142c66350;
    vtables[42] = DAT_142db42b8;
    vtables[41] = DAT_142db42a0;
    vtables[40] = DAT_142db4288;
    vtables[39] = DAT_142db4270;
    vtables[38] = DAT_142d2a338;
    vtables[37] = DAT_142d33ea0;
    vtables[36] = DAT_142db4258;
    vtables[35] = DAT_142db4240;
    vtables[34] = DAT_142db4228;
    vtables[33] = DAT_142cf2490;
    vtables[32] = DAT_142db4210;
    vtables[31] = DAT_142db41f8;
    vtables[30] = DAT_142db41e0;
    vtables[29] = DAT_142db41c8;
    vtables[28] = DAT_142db41b0;
    vtables[27] = DAT_142c66368;
    vtables[26] = DAT_142db4198;
    vtables[25] = DAT_142d58b40;
    vtables[24] = DAT_142db4180;
    vtables[23] = DAT_142d19608;
    vtables[22] = DAT_142d195f0;
    vtables[21] = DAT_142db4168;
    vtables[20] = DAT_142db4150;
    vtables[19] = DAT_142db4138;
    vtables[18] = DAT_142db4120;
    vtables[17] = DAT_142db4108;
    vtables[16] = DAT_142db40f0;
    vtables[15] = DAT_142db40d8;
    vtables[14] = DAT_142db40c0;
    vtables[13] = DAT_142db40a8;
    vtables[12] = DAT_142d2a248;
    vtables[11] = DAT_142db4090;
    vtables[10] = DAT_142db4078;
    vtables[9] = DAT_142db4060;
    vtables[8] = DAT_142db4048;
    vtables[7] = DAT_142db4030;
    vtables[6] = DAT_142db4018;
    vtables[5] = DAT_142db4000;
    vtables[4] = DAT_142db3fe8;
    vtables[3] = DAT_142db3fd0;
    vtables[2] = DAT_142db3fb8;
    vtables[1] = DAT_142db3fa0;
    vtables[0] = DAT_142db3f88;
    DAT_145add3b8 = nullptr;
}
}   // namespace f4m_141457780

// @f4 0x141457e20
// GameScript::BasicEventHandler::RegisterForAllGameEvents   bgsgamescriptbasiceventhandler.cpp:134
namespace f4m_141457e30 {
struct BGSLocationLoadedEvent;
struct BGSOnPlayerCompanionDismiss;
struct BGSOnPlayerEnterVertibirdEvent;
struct BGSOnPlayerFallLongDistances;
struct BGSOnPlayerFireWeaponEvent;
struct BGSOnPlayerHealTeammateEvent;
struct BGSOnPlayerModArmorWeaponEvent;
struct BGSOnPlayerCreateRobotEvent;
struct BGSOnPlayerModRobotEvent;
struct BGSOnPlayerSwimmingEvent;
struct BGSOnPlayerUseWorkBenchEvent;
struct BGSOnSpeechChallengeAvailable;
namespace PlayerDifficultySettingChanged { struct Event; }
namespace RadioManager { struct PipboyTransmitterDetectionEvent; }
struct TESActiveEffectApplyRemoveEvent;
struct TESActivateEvent;
struct TESActorLocationChangeEvent;
struct TESBookReadEvent;
struct TESCellAttachDetachEvent;
struct TESCellFullyLoadedEvent;
struct TESCombatEvent;
struct TESCommandModeCompleteCommandEvent;
struct TESCommandModeEnterEvent;
struct TESCommandModeExitEvent;
struct TESCommandModeGiveCommandEvent;
struct TESDeathEvent;
struct TESDeferredKillEvent;
struct TESDestructionStageChangedEvent;
struct TESEnterBleedoutEvent;
struct TESEnterSneakingEvent;
struct TESEscortWaitStartEvent;
struct TESEscortWaitStopEvent;
struct TESExitFurnitureEvent;
struct TESFurnitureEvent;
struct TESGrabReleaseEvent;
struct TESConsciousnessEvent;
struct TESLimbCrippleEvent;
struct TESLoadGameEvent;
struct TESLocationClearedEvent;
struct TESLockChangedEvent;
struct TESObjectLoadedEvent;
struct TESObjectREFRTranslationEvent;
struct TESOnPCDialogueTargetEvent;
struct TESOpenCloseEvent;
struct TESPickpocketFailedEvent;
struct TESQuestInitEvent;
struct TESResetEvent;
struct TESSellEvent;
struct TESSpellCastEvent;
struct TESSwitchRaceCompleteEvent;
struct TESTrapHitEvent;
struct TESTriggerEnterEvent;
struct TESTriggerLeaveEvent;
namespace Workshop { struct ItemDestroyedEvent; }
namespace Workshop { struct ItemMovedEvent; }
namespace Workshop { struct ItemPlacedEvent; }
namespace Workshop { struct ItemRepairedEvent; }
namespace Workshop { struct ItemGrabbedEvent; }
namespace Workshop { struct PowerOffEvent; }
namespace Workshop { struct PowerOnEvent; }
struct WorkshopNPCTransferEvent;
namespace Workshop { struct WorkshopModeEvent; }

// Each event has its own sink interface.
template<class Event>
struct BSTEventSink {
    virtual ~BSTEventSink();
};

namespace GameScript {
// src: RTTI for BasicEventHandler and its event sink base classes.
struct BasicEventHandler :
    BSTEventSink<BGSLocationLoadedEvent>,
    BSTEventSink<BGSOnPlayerCompanionDismiss>,
    BSTEventSink<BGSOnPlayerEnterVertibirdEvent>,
    BSTEventSink<BGSOnPlayerFallLongDistances>,
    BSTEventSink<BGSOnPlayerFireWeaponEvent>,
    BSTEventSink<BGSOnPlayerHealTeammateEvent>,
    BSTEventSink<BGSOnPlayerModArmorWeaponEvent>,
    BSTEventSink<BGSOnPlayerCreateRobotEvent>,
    BSTEventSink<BGSOnPlayerModRobotEvent>,
    BSTEventSink<BGSOnPlayerSwimmingEvent>,
    BSTEventSink<BGSOnPlayerUseWorkBenchEvent>,
    BSTEventSink<BGSOnSpeechChallengeAvailable>,
    BSTEventSink<PlayerDifficultySettingChanged::Event>,
    BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>,
    BSTEventSink<TESActiveEffectApplyRemoveEvent>,
    BSTEventSink<TESActivateEvent>,
    BSTEventSink<TESActorLocationChangeEvent>,
    BSTEventSink<TESBookReadEvent>,
    BSTEventSink<TESCellAttachDetachEvent>,
    BSTEventSink<TESCellFullyLoadedEvent>,
    BSTEventSink<TESCombatEvent>,
    BSTEventSink<TESCommandModeCompleteCommandEvent>,
    BSTEventSink<TESCommandModeEnterEvent>,
    BSTEventSink<TESCommandModeExitEvent>,
    BSTEventSink<TESCommandModeGiveCommandEvent>,
    BSTEventSink<TESDeathEvent>,
    BSTEventSink<TESDeferredKillEvent>,
    BSTEventSink<TESDestructionStageChangedEvent>,
    BSTEventSink<TESEnterBleedoutEvent>,
    BSTEventSink<TESEnterSneakingEvent>,
    BSTEventSink<TESEscortWaitStartEvent>,
    BSTEventSink<TESEscortWaitStopEvent>,
    BSTEventSink<TESExitFurnitureEvent>,
    BSTEventSink<TESFurnitureEvent>,
    BSTEventSink<TESGrabReleaseEvent>,
    BSTEventSink<TESConsciousnessEvent>,
    BSTEventSink<TESLimbCrippleEvent>,
    BSTEventSink<TESLoadGameEvent>,
    BSTEventSink<TESLocationClearedEvent>,
    BSTEventSink<TESLockChangedEvent>,
    BSTEventSink<TESObjectLoadedEvent>,
    BSTEventSink<TESObjectREFRTranslationEvent>,
    BSTEventSink<TESOnPCDialogueTargetEvent>,
    BSTEventSink<TESOpenCloseEvent>,
    BSTEventSink<TESPickpocketFailedEvent>,
    BSTEventSink<TESQuestInitEvent>,
    BSTEventSink<TESResetEvent>,
    BSTEventSink<TESSellEvent>,
    BSTEventSink<TESSpellCastEvent>,
    BSTEventSink<TESSwitchRaceCompleteEvent>,
    BSTEventSink<TESTrapHitEvent>,
    BSTEventSink<TESTriggerEnterEvent>,
    BSTEventSink<TESTriggerLeaveEvent>,
    BSTEventSink<Workshop::ItemDestroyedEvent>,
    BSTEventSink<Workshop::ItemMovedEvent>,
    BSTEventSink<Workshop::ItemPlacedEvent>,
    BSTEventSink<Workshop::ItemRepairedEvent>,
    BSTEventSink<Workshop::ItemGrabbedEvent>,
    BSTEventSink<Workshop::PowerOffEvent>,
    BSTEventSink<Workshop::PowerOnEvent>,
    BSTEventSink<WorkshopNPCTransferEvent>,
    BSTEventSink<Workshop::WorkshopModeEvent>
{};
}

void RadioManager_RegisterPipboyTransmitterDetectionSink(BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>* sink);
void PlayerDifficultySettingChanged_RegisterSink(BSTEventSink<PlayerDifficultySettingChanged::Event>* sink);
void TESObjectREFR_Events_RegisterForActivate(BSTEventSink<TESActivateEvent>* sink);
void TESObjectREFR_Events_RegisterForActiveEffectApplyRemoveEvent(BSTEventSink<TESActiveEffectApplyRemoveEvent>* sink);
void TESObjectREFR_Events_RegisterForActorLocationChange(BSTEventSink<TESActorLocationChangeEvent>* sink);
void TESObjectREFR_Events_RegisterForBookRead(BSTEventSink<TESBookReadEvent>* sink);
void TESObjectREFR_Events_RegisterForCellAttachDetach(BSTEventSink<TESCellAttachDetachEvent>* sink);
void TESObjectREFR_Events_RegisterForCellFullyLoaded(BSTEventSink<TESCellFullyLoadedEvent>* sink);
void TESObjectREFR_Events_RegisterForCombat(BSTEventSink<TESCombatEvent>* sink);
void TESObjectREFR_Events_RegisterForCommandModeCompleteCommand(BSTEventSink<TESCommandModeCompleteCommandEvent>* sink);
void TESObjectREFR_Events_RegisterForCommandModeEnter(BSTEventSink<TESCommandModeEnterEvent>* sink);
void TESObjectREFR_Events_RegisterForCommandModeExit(BSTEventSink<TESCommandModeExitEvent>* sink);
void TESObjectREFR_Events_RegisterForCommandModeGiveCommand(BSTEventSink<TESCommandModeGiveCommandEvent>* sink);
void TESObjectREFR_Events_RegisterForDeath(BSTEventSink<TESDeathEvent>* sink);
void TESObjectREFR_Events_RegisterForDeferredKill(BSTEventSink<TESDeferredKillEvent>* sink);
void TESObjectREFR_Events_RegisterForDestructionStageChanged(BSTEventSink<TESDestructionStageChangedEvent>* sink);
void TESObjectREFR_Events_RegisterForEnterBleedout(BSTEventSink<TESEnterBleedoutEvent>* sink);
void TESObjectREFR_Events_RegisterForEnterSneaking(BSTEventSink<TESEnterSneakingEvent>* sink);
void TESObjectREFR_Events_RegisterForEscortWaitStart(BSTEventSink<TESEscortWaitStartEvent>* sink);
void TESObjectREFR_Events_RegisterForEscortWaitStop(BSTEventSink<TESEscortWaitStopEvent>* sink);
void TESObjectREFR_Events_RegisterForFurniture(BSTEventSink<TESFurnitureEvent>* sink);
void TESObjectREFR_Events_RegisterForGrabReleaseEvent(BSTEventSink<TESGrabReleaseEvent>* sink);
void TESObjectREFR_Events_RegisterForConsciousnessEvent(BSTEventSink<TESConsciousnessEvent>* sink);
void TESObjectREFR_Events_RegisterForLimbCrippleEvent(BSTEventSink<TESLimbCrippleEvent>* sink);
void TESObjectREFR_Events_RegisterForLoadGame(BSTEventSink<TESLoadGameEvent>* sink);
void TESObjectREFR_Events_RegisterForLocationCleared(BSTEventSink<TESLocationClearedEvent>* sink);
void TESObjectREFR_Events_RegisterForLocationLoaded(BSTEventSink<BGSLocationLoadedEvent>* sink);
void TESObjectREFR_Events_RegisterForLockChanged(BSTEventSink<TESLockChangedEvent>* sink);
void TESObjectREFR_Events_RegisterForObjectLoaded(BSTEventSink<TESObjectLoadedEvent>* sink);
void TESObjectREFR_Events_RegisterForOnPCDialogueTarget(BSTEventSink<TESOnPCDialogueTargetEvent>* sink);
void TESObjectREFR_Events_RegisterForOnPlayerCompanionDismiss(BSTEventSink<BGSOnPlayerCompanionDismiss>* sink);
void TESObjectREFR_Events_RegisterForOnPlayerCreateRobot(BSTEventSink<BGSOnPlayerCreateRobotEvent>* sink);
void TESObjectREFR_Events_RegisterForOnPlayerEnterVertibird(BSTEventSink<BGSOnPlayerEnterVertibirdEvent>* sink);
void TESObjectREFR_Events_RegisterForOnPlayerFallLongDistance(BSTEventSink<BGSOnPlayerFallLongDistances>* sink);
void TESObjectREFR_Events_RegisterForOnPlayerFireWeapon(BSTEventSink<BGSOnPlayerFireWeaponEvent>* sink);
void TESObjectREFR_Events_RegisterForOnPlayerHealTeammate(BSTEventSink<BGSOnPlayerHealTeammateEvent>* sink);
void TESObjectREFR_Events_RegisterForOnPlayerModArmorWeapon(BSTEventSink<BGSOnPlayerModArmorWeaponEvent>* sink);
void TESObjectREFR_Events_RegisterForOnPlayerModRobot(BSTEventSink<BGSOnPlayerModRobotEvent>* sink);
void TESObjectREFR_Events_RegisterForOnPlayerSwimming(BSTEventSink<BGSOnPlayerSwimmingEvent>* sink);
void TESObjectREFR_Events_RegisterForOnPlayerUseWorkBench(BSTEventSink<BGSOnPlayerUseWorkBenchEvent>* sink);
void TESObjectREFR_Events_RegisterForOnSpeechChallengeAvailable(BSTEventSink<BGSOnSpeechChallengeAvailable>* sink);
void TESObjectREFR_Events_RegisterForOpenCloseEvent(BSTEventSink<TESOpenCloseEvent>* sink);
void TESObjectREFR_Events_RegisterForPickpocketFailed(BSTEventSink<TESPickpocketFailedEvent>* sink);
void TESObjectREFR_Events_RegisterForQuestInit(BSTEventSink<TESQuestInitEvent>* sink);
void TESObjectREFR_Events_RegisterForReset(BSTEventSink<TESResetEvent>* sink);
void TESObjectREFR_Events_RegisterForSellEvent(BSTEventSink<TESSellEvent>* sink);
void TESObjectREFR_Events_RegisterForSpellCast(BSTEventSink<TESSpellCastEvent>* sink);
void TESObjectREFR_Events_RegisterForSwitchRaceCompleteEvent(BSTEventSink<TESSwitchRaceCompleteEvent>* sink);
void TESObjectREFR_Events_RegisterForTranslationEvent(BSTEventSink<TESObjectREFRTranslationEvent>* sink);
void TESObjectREFR_Events_RegisterForTrapHit(BSTEventSink<TESTrapHitEvent>* sink);
void TESObjectREFR_Events_RegisterForTriggerEnter(BSTEventSink<TESTriggerEnterEvent>* sink);
void TESObjectREFR_Events_RegisterForTriggerLeave(BSTEventSink<TESTriggerLeaveEvent>* sink);
void Workshop_RegisterForItemDestroyed(BSTEventSink<Workshop::ItemDestroyedEvent>* sink);
void Workshop_RegisterForItemMoved(BSTEventSink<Workshop::ItemMovedEvent>* sink);
void Workshop_RegisterForItemPlaced(BSTEventSink<Workshop::ItemPlacedEvent>* sink);
void Workshop_RegisterForItemRepaired(BSTEventSink<Workshop::ItemRepairedEvent>* sink);
void Workshop_RegisterForItemGrabbed(BSTEventSink<Workshop::ItemGrabbedEvent>* sink);
void Workshop_RegisterForPowerOff(BSTEventSink<Workshop::PowerOffEvent>* sink);
void Workshop_RegisterForPowerOn(BSTEventSink<Workshop::PowerOnEvent>* sink);
void Workshop_RegisterForWorkshopModeEvent(BSTEventSink<Workshop::WorkshopModeEvent>* sink);
void TESObjectREFR_Events_RegisterForWNPCTransfer(BSTEventSink<WorkshopNPCTransferEvent>* sink);
void TESObjectREFR_Events_RegisterForExitFurniture(BSTEventSink<TESExitFurnitureEvent>* sink);

// Registers the script handler with the individual game event sources.
void GameScript_BasicEventHandler_RegisterForAllGameEvents(GameScript::BasicEventHandler* handler)
{
    RadioManager_RegisterPipboyTransmitterDetectionSink(handler); // RadioManager::PipboyTransmitterDetectionEvent
    PlayerDifficultySettingChanged_RegisterSink(handler); // PlayerDifficultySettingChanged::Event
    TESObjectREFR_Events_RegisterForActivate(handler); // TESActivateEvent
    TESObjectREFR_Events_RegisterForActiveEffectApplyRemoveEvent(handler); // TESActiveEffectApplyRemoveEvent
    TESObjectREFR_Events_RegisterForActorLocationChange(handler); // TESActorLocationChangeEvent
    TESObjectREFR_Events_RegisterForBookRead(handler); // TESBookReadEvent
    TESObjectREFR_Events_RegisterForCellAttachDetach(handler); // TESCellAttachDetachEvent
    TESObjectREFR_Events_RegisterForCellFullyLoaded(handler); // TESCellFullyLoadedEvent
    TESObjectREFR_Events_RegisterForCombat(handler); // TESCombatEvent
    TESObjectREFR_Events_RegisterForCommandModeCompleteCommand(handler); // TESCommandModeCompleteCommandEvent
    TESObjectREFR_Events_RegisterForCommandModeEnter(handler); // TESCommandModeEnterEvent
    TESObjectREFR_Events_RegisterForCommandModeExit(handler); // TESCommandModeExitEvent
    TESObjectREFR_Events_RegisterForCommandModeGiveCommand(handler); // TESCommandModeGiveCommandEvent
    TESObjectREFR_Events_RegisterForDeath(handler); // TESDeathEvent
    TESObjectREFR_Events_RegisterForDeferredKill(handler); // TESDeferredKillEvent
    TESObjectREFR_Events_RegisterForDestructionStageChanged(handler); // TESDestructionStageChangedEvent
    TESObjectREFR_Events_RegisterForEnterBleedout(handler); // TESEnterBleedoutEvent
    TESObjectREFR_Events_RegisterForEnterSneaking(handler); // TESEnterSneakingEvent
    TESObjectREFR_Events_RegisterForEscortWaitStart(handler); // TESEscortWaitStartEvent
    TESObjectREFR_Events_RegisterForEscortWaitStop(handler); // TESEscortWaitStopEvent
    TESObjectREFR_Events_RegisterForFurniture(handler); // TESFurnitureEvent
    TESObjectREFR_Events_RegisterForGrabReleaseEvent(handler); // TESGrabReleaseEvent
    TESObjectREFR_Events_RegisterForConsciousnessEvent(handler); // TESConsciousnessEvent
    TESObjectREFR_Events_RegisterForLimbCrippleEvent(handler); // TESLimbCrippleEvent
    TESObjectREFR_Events_RegisterForLoadGame(handler); // TESLoadGameEvent
    TESObjectREFR_Events_RegisterForLocationCleared(handler); // TESLocationClearedEvent
    TESObjectREFR_Events_RegisterForLocationLoaded(handler); // BGSLocationLoadedEvent
    TESObjectREFR_Events_RegisterForLockChanged(handler); // TESLockChangedEvent
    TESObjectREFR_Events_RegisterForObjectLoaded(handler); // TESObjectLoadedEvent
    TESObjectREFR_Events_RegisterForOnPCDialogueTarget(handler); // TESOnPCDialogueTargetEvent
    TESObjectREFR_Events_RegisterForOnPlayerCompanionDismiss(handler); // BGSOnPlayerCompanionDismiss
    TESObjectREFR_Events_RegisterForOnPlayerCreateRobot(handler); // BGSOnPlayerCreateRobotEvent
    TESObjectREFR_Events_RegisterForOnPlayerEnterVertibird(handler); // BGSOnPlayerEnterVertibirdEvent
    TESObjectREFR_Events_RegisterForOnPlayerFallLongDistance(handler); // BGSOnPlayerFallLongDistances
    TESObjectREFR_Events_RegisterForOnPlayerFireWeapon(handler); // BGSOnPlayerFireWeaponEvent
    TESObjectREFR_Events_RegisterForOnPlayerHealTeammate(handler); // BGSOnPlayerHealTeammateEvent
    TESObjectREFR_Events_RegisterForOnPlayerModArmorWeapon(handler); // BGSOnPlayerModArmorWeaponEvent
    TESObjectREFR_Events_RegisterForOnPlayerModRobot(handler); // BGSOnPlayerModRobotEvent
    TESObjectREFR_Events_RegisterForOnPlayerSwimming(handler); // BGSOnPlayerSwimmingEvent
    TESObjectREFR_Events_RegisterForOnPlayerUseWorkBench(handler); // BGSOnPlayerUseWorkBenchEvent
    TESObjectREFR_Events_RegisterForOnSpeechChallengeAvailable(handler); // BGSOnSpeechChallengeAvailable
    TESObjectREFR_Events_RegisterForOpenCloseEvent(handler); // TESOpenCloseEvent
    TESObjectREFR_Events_RegisterForPickpocketFailed(handler); // TESPickpocketFailedEvent
    TESObjectREFR_Events_RegisterForQuestInit(handler); // TESQuestInitEvent
    TESObjectREFR_Events_RegisterForReset(handler); // TESResetEvent
    TESObjectREFR_Events_RegisterForSellEvent(handler); // TESSellEvent
    TESObjectREFR_Events_RegisterForSpellCast(handler); // TESSpellCastEvent
    TESObjectREFR_Events_RegisterForSwitchRaceCompleteEvent(handler); // TESSwitchRaceCompleteEvent
    TESObjectREFR_Events_RegisterForTranslationEvent(handler); // TESObjectREFRTranslationEvent
    TESObjectREFR_Events_RegisterForTrapHit(handler); // TESTrapHitEvent
    TESObjectREFR_Events_RegisterForTriggerEnter(handler); // TESTriggerEnterEvent
    TESObjectREFR_Events_RegisterForTriggerLeave(handler); // TESTriggerLeaveEvent
    Workshop_RegisterForItemDestroyed(handler); // Workshop::ItemDestroyedEvent
    Workshop_RegisterForItemMoved(handler); // Workshop::ItemMovedEvent
    Workshop_RegisterForItemPlaced(handler); // Workshop::ItemPlacedEvent
    Workshop_RegisterForItemRepaired(handler); // Workshop::ItemRepairedEvent
    Workshop_RegisterForItemGrabbed(handler); // Workshop::ItemGrabbedEvent
    Workshop_RegisterForPowerOff(handler); // Workshop::PowerOffEvent
    Workshop_RegisterForPowerOn(handler); // Workshop::PowerOnEvent
    Workshop_RegisterForWorkshopModeEvent(handler); // Workshop::WorkshopModeEvent
    TESObjectREFR_Events_RegisterForWNPCTransfer(handler); // WorkshopNPCTransferEvent
    TESObjectREFR_Events_RegisterForExitFurniture(handler); // TESExitFurnitureEvent
}
}   // namespace f4m_141457e30

// @f4 0x1414582e0
// GameScript::BasicEventHandler::UnregisterForAllGameEvents   bgsgamescriptbasiceventhandler.cpp:201
namespace f4m_1414582f0 {
struct BGSLocationLoadedEvent;
struct BGSOnPlayerCompanionDismiss;
struct BGSOnPlayerEnterVertibirdEvent;
struct BGSOnPlayerFallLongDistances;
struct BGSOnPlayerFireWeaponEvent;
struct BGSOnPlayerHealTeammateEvent;
struct BGSOnPlayerModArmorWeaponEvent;
struct BGSOnPlayerCreateRobotEvent;
struct BGSOnPlayerModRobotEvent;
struct BGSOnPlayerSwimmingEvent;
struct BGSOnPlayerUseWorkBenchEvent;
struct BGSOnSpeechChallengeAvailable;
namespace PlayerDifficultySettingChanged { struct Event; }
namespace RadioManager { struct PipboyTransmitterDetectionEvent; }
struct TESActiveEffectApplyRemoveEvent;
struct TESActivateEvent;
struct TESActorLocationChangeEvent;
struct TESBookReadEvent;
struct TESCellAttachDetachEvent;
struct TESCellFullyLoadedEvent;
struct TESCombatEvent;
struct TESCommandModeCompleteCommandEvent;
struct TESCommandModeEnterEvent;
struct TESCommandModeExitEvent;
struct TESCommandModeGiveCommandEvent;
struct TESDeathEvent;
struct TESDeferredKillEvent;
struct TESDestructionStageChangedEvent;
struct TESEnterBleedoutEvent;
struct TESEnterSneakingEvent;
struct TESEscortWaitStartEvent;
struct TESEscortWaitStopEvent;
struct TESExitFurnitureEvent;
struct TESFurnitureEvent;
struct TESGrabReleaseEvent;
struct TESConsciousnessEvent;
struct TESLimbCrippleEvent;
struct TESLoadGameEvent;
struct TESLocationClearedEvent;
struct TESLockChangedEvent;
struct TESObjectLoadedEvent;
struct TESObjectREFRTranslationEvent;
struct TESOnPCDialogueTargetEvent;
struct TESOpenCloseEvent;
struct TESPickpocketFailedEvent;
struct TESQuestInitEvent;
struct TESResetEvent;
struct TESSellEvent;
struct TESSpellCastEvent;
struct TESSwitchRaceCompleteEvent;
struct TESTrapHitEvent;
struct TESTriggerEnterEvent;
struct TESTriggerLeaveEvent;
namespace Workshop { struct ItemDestroyedEvent; }
namespace Workshop { struct ItemMovedEvent; }
namespace Workshop { struct ItemPlacedEvent; }
namespace Workshop { struct ItemRepairedEvent; }
namespace Workshop { struct ItemGrabbedEvent; }
namespace Workshop { struct PowerOffEvent; }
namespace Workshop { struct PowerOnEvent; }
struct WorkshopNPCTransferEvent;
namespace Workshop { struct WorkshopModeEvent; }

// Each event has its own sink interface.
template<class Event>
struct BSTEventSink {
    virtual ~BSTEventSink();
};

namespace GameScript {
// src: RTTI for BasicEventHandler and its event sink base classes.
struct BasicEventHandler :
    BSTEventSink<BGSLocationLoadedEvent>,
    BSTEventSink<BGSOnPlayerCompanionDismiss>,
    BSTEventSink<BGSOnPlayerEnterVertibirdEvent>,
    BSTEventSink<BGSOnPlayerFallLongDistances>,
    BSTEventSink<BGSOnPlayerFireWeaponEvent>,
    BSTEventSink<BGSOnPlayerHealTeammateEvent>,
    BSTEventSink<BGSOnPlayerModArmorWeaponEvent>,
    BSTEventSink<BGSOnPlayerCreateRobotEvent>,
    BSTEventSink<BGSOnPlayerModRobotEvent>,
    BSTEventSink<BGSOnPlayerSwimmingEvent>,
    BSTEventSink<BGSOnPlayerUseWorkBenchEvent>,
    BSTEventSink<BGSOnSpeechChallengeAvailable>,
    BSTEventSink<PlayerDifficultySettingChanged::Event>,
    BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>,
    BSTEventSink<TESActiveEffectApplyRemoveEvent>,
    BSTEventSink<TESActivateEvent>,
    BSTEventSink<TESActorLocationChangeEvent>,
    BSTEventSink<TESBookReadEvent>,
    BSTEventSink<TESCellAttachDetachEvent>,
    BSTEventSink<TESCellFullyLoadedEvent>,
    BSTEventSink<TESCombatEvent>,
    BSTEventSink<TESCommandModeCompleteCommandEvent>,
    BSTEventSink<TESCommandModeEnterEvent>,
    BSTEventSink<TESCommandModeExitEvent>,
    BSTEventSink<TESCommandModeGiveCommandEvent>,
    BSTEventSink<TESDeathEvent>,
    BSTEventSink<TESDeferredKillEvent>,
    BSTEventSink<TESDestructionStageChangedEvent>,
    BSTEventSink<TESEnterBleedoutEvent>,
    BSTEventSink<TESEnterSneakingEvent>,
    BSTEventSink<TESEscortWaitStartEvent>,
    BSTEventSink<TESEscortWaitStopEvent>,
    BSTEventSink<TESExitFurnitureEvent>,
    BSTEventSink<TESFurnitureEvent>,
    BSTEventSink<TESGrabReleaseEvent>,
    BSTEventSink<TESConsciousnessEvent>,
    BSTEventSink<TESLimbCrippleEvent>,
    BSTEventSink<TESLoadGameEvent>,
    BSTEventSink<TESLocationClearedEvent>,
    BSTEventSink<TESLockChangedEvent>,
    BSTEventSink<TESObjectLoadedEvent>,
    BSTEventSink<TESObjectREFRTranslationEvent>,
    BSTEventSink<TESOnPCDialogueTargetEvent>,
    BSTEventSink<TESOpenCloseEvent>,
    BSTEventSink<TESPickpocketFailedEvent>,
    BSTEventSink<TESQuestInitEvent>,
    BSTEventSink<TESResetEvent>,
    BSTEventSink<TESSellEvent>,
    BSTEventSink<TESSpellCastEvent>,
    BSTEventSink<TESSwitchRaceCompleteEvent>,
    BSTEventSink<TESTrapHitEvent>,
    BSTEventSink<TESTriggerEnterEvent>,
    BSTEventSink<TESTriggerLeaveEvent>,
    BSTEventSink<Workshop::ItemDestroyedEvent>,
    BSTEventSink<Workshop::ItemMovedEvent>,
    BSTEventSink<Workshop::ItemPlacedEvent>,
    BSTEventSink<Workshop::ItemRepairedEvent>,
    BSTEventSink<Workshop::ItemGrabbedEvent>,
    BSTEventSink<Workshop::PowerOffEvent>,
    BSTEventSink<Workshop::PowerOnEvent>,
    BSTEventSink<WorkshopNPCTransferEvent>,
    BSTEventSink<Workshop::WorkshopModeEvent>
{};
}

void RadioManager_UnregisterPipboyTransmitterDetectionSink(BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>* sink);
void PlayerDifficultySettingChanged_UnregisterSink(BSTEventSink<PlayerDifficultySettingChanged::Event>* sink);
void TESObjectREFR_Events_UnregisterForActivate(BSTEventSink<TESActivateEvent>* sink);
void TESObjectREFR_Events_UnregisterForActiveEffectApplyRemoveEvent(BSTEventSink<TESActiveEffectApplyRemoveEvent>* sink);
void TESObjectREFR_Events_UnregisterForActorLocationChange(BSTEventSink<TESActorLocationChangeEvent>* sink);
void TESObjectREFR_Events_UnregisterForBookRead(BSTEventSink<TESBookReadEvent>* sink);
void TESObjectREFR_Events_UnregisterForCellAttachDetach(BSTEventSink<TESCellAttachDetachEvent>* sink);
void TESObjectREFR_Events_UnregisterForCellFullyLoaded(BSTEventSink<TESCellFullyLoadedEvent>* sink);
void TESObjectREFR_Events_UnregisterForCombat(BSTEventSink<TESCombatEvent>* sink);
void TESObjectREFR_Events_UnregisterForCommandModeCompleteCommand(BSTEventSink<TESCommandModeCompleteCommandEvent>* sink);
void TESObjectREFR_Events_UnregisterForCommandModeEnter(BSTEventSink<TESCommandModeEnterEvent>* sink);
void TESObjectREFR_Events_UnregisterForCommandModeExit(BSTEventSink<TESCommandModeExitEvent>* sink);
void TESObjectREFR_Events_UnregisterForCommandModeGiveCommand(BSTEventSink<TESCommandModeGiveCommandEvent>* sink);
void TESObjectREFR_Events_UnregisterForDeath(BSTEventSink<TESDeathEvent>* sink);
void TESObjectREFR_Events_UnregisterForDeferredKill(BSTEventSink<TESDeferredKillEvent>* sink);
void TESObjectREFR_Events_UnregisterForDestructionStageChanged(BSTEventSink<TESDestructionStageChangedEvent>* sink);
void TESObjectREFR_Events_UnregisterForEnterBleedout(BSTEventSink<TESEnterBleedoutEvent>* sink);
void TESObjectREFR_Events_UnregisterForEnterSneaking(BSTEventSink<TESEnterSneakingEvent>* sink);
void TESObjectREFR_Events_UnregisterForEscortWaitStart(BSTEventSink<TESEscortWaitStartEvent>* sink);
void TESObjectREFR_Events_UnregisterForEscortWaitStop(BSTEventSink<TESEscortWaitStopEvent>* sink);
void TESObjectREFR_Events_UnregisterForFurniture(BSTEventSink<TESFurnitureEvent>* sink);
void TESObjectREFR_Events_UnregisterForGrabReleaseEvent(BSTEventSink<TESGrabReleaseEvent>* sink);
void TESObjectREFR_Events_UnregisterForConsciousnessEvent(BSTEventSink<TESConsciousnessEvent>* sink);
void TESObjectREFR_Events_UnregisterForLimbCrippleEvent(BSTEventSink<TESLimbCrippleEvent>* sink);
void TESObjectREFR_Events_UnregisterForLoadGame(BSTEventSink<TESLoadGameEvent>* sink);
void TESObjectREFR_Events_UnregisterForLocationCleared(BSTEventSink<TESLocationClearedEvent>* sink);
void TESObjectREFR_Events_UnregisterForLocationLoaded(BSTEventSink<BGSLocationLoadedEvent>* sink);
void TESObjectREFR_Events_UnregisterForLockChanged(BSTEventSink<TESLockChangedEvent>* sink);
void TESObjectREFR_Events_UnregisterForObjectLoaded(BSTEventSink<TESObjectLoadedEvent>* sink);
void TESObjectREFR_Events_UnregisterForOnPCDialogueTarget(BSTEventSink<TESOnPCDialogueTargetEvent>* sink);
void TESObjectREFR_Events_UnregisterForOnPlayerCompanionDismiss(BSTEventSink<BGSOnPlayerCompanionDismiss>* sink);
void TESObjectREFR_Events_UnregisterForOnPlayerCreateRobot(BSTEventSink<BGSOnPlayerCreateRobotEvent>* sink);
void TESObjectREFR_Events_UnregisterForOnPlayerEnterVertibird(BSTEventSink<BGSOnPlayerEnterVertibirdEvent>* sink);
void TESObjectREFR_Events_UnregisterForOnPlayerFallLongDistance(BSTEventSink<BGSOnPlayerFallLongDistances>* sink);
void TESObjectREFR_Events_UnregisterForOnPlayerFireWeapon(BSTEventSink<BGSOnPlayerFireWeaponEvent>* sink);
void TESObjectREFR_Events_UnregisterForOnPlayerHealTeammate(BSTEventSink<BGSOnPlayerHealTeammateEvent>* sink);
void TESObjectREFR_Events_UnregisterForOnPlayerModArmorWeapon(BSTEventSink<BGSOnPlayerModArmorWeaponEvent>* sink);
void TESObjectREFR_Events_UnregisterForOnPlayerModRobot(BSTEventSink<BGSOnPlayerModRobotEvent>* sink);
void TESObjectREFR_Events_UnregisterForOnPlayerSwimming(BSTEventSink<BGSOnPlayerSwimmingEvent>* sink);
void TESObjectREFR_Events_UnregisterForOnPlayerUseWorkBench(BSTEventSink<BGSOnPlayerUseWorkBenchEvent>* sink);
void TESObjectREFR_Events_UnregisterForOnSpeechChallengeAvailable(BSTEventSink<BGSOnSpeechChallengeAvailable>* sink);
void TESObjectREFR_Events_UnregisterForOpenCloseEvent(BSTEventSink<TESOpenCloseEvent>* sink);
void TESObjectREFR_Events_UnregisterForPickpocketFailed(BSTEventSink<TESPickpocketFailedEvent>* sink);
void TESObjectREFR_Events_UnregisterForQuestInit(BSTEventSink<TESQuestInitEvent>* sink);
void TESObjectREFR_Events_UnregisterForReset(BSTEventSink<TESResetEvent>* sink);
void TESObjectREFR_Events_UnregisterForSellEvent(BSTEventSink<TESSellEvent>* sink);
void TESObjectREFR_Events_UnregisterForSpellCast(BSTEventSink<TESSpellCastEvent>* sink);
void TESObjectREFR_Events_UnregisterForSwitchRaceCompleteEvent(BSTEventSink<TESSwitchRaceCompleteEvent>* sink);
void TESObjectREFR_Events_UnregisterForTranslationEvent(BSTEventSink<TESObjectREFRTranslationEvent>* sink);
void TESObjectREFR_Events_UnregisterForTrapHit(BSTEventSink<TESTrapHitEvent>* sink);
void TESObjectREFR_Events_UnregisterForTriggerEnter(BSTEventSink<TESTriggerEnterEvent>* sink);
void TESObjectREFR_Events_UnregisterForTriggerLeave(BSTEventSink<TESTriggerLeaveEvent>* sink);
void Workshop_UnregisterForItemDestroyed(BSTEventSink<Workshop::ItemDestroyedEvent>* sink);
void Workshop_UnregisterForItemMoved(BSTEventSink<Workshop::ItemMovedEvent>* sink);
void Workshop_UnregisterForItemPlaced(BSTEventSink<Workshop::ItemPlacedEvent>* sink);
void Workshop_UnregisterForItemRepaired(BSTEventSink<Workshop::ItemRepairedEvent>* sink);
void Workshop_UnregisterForItemGrabbed(BSTEventSink<Workshop::ItemGrabbedEvent>* sink);
void Workshop_UnregisterForPowerOff(BSTEventSink<Workshop::PowerOffEvent>* sink);
void Workshop_UnregisterForPowerOn(BSTEventSink<Workshop::PowerOnEvent>* sink);
void Workshop_UnregisterForWorkshopModeEvent(BSTEventSink<Workshop::WorkshopModeEvent>* sink);
void TESObjectREFR_Events_UnregisterForWNPCTransfer(BSTEventSink<WorkshopNPCTransferEvent>* sink);
void TESObjectREFR_Events_UnregisterForExitFurniture(BSTEventSink<TESExitFurnitureEvent>* sink);

// Unregisters the script handler with the individual game event sources.
void GameScript_BasicEventHandler_UnregisterForAllGameEvents(GameScript::BasicEventHandler* handler)
{
    RadioManager_UnregisterPipboyTransmitterDetectionSink(handler); // RadioManager::PipboyTransmitterDetectionEvent
    PlayerDifficultySettingChanged_UnregisterSink(handler); // PlayerDifficultySettingChanged::Event
    TESObjectREFR_Events_UnregisterForActivate(handler); // TESActivateEvent
    TESObjectREFR_Events_UnregisterForActiveEffectApplyRemoveEvent(handler); // TESActiveEffectApplyRemoveEvent
    TESObjectREFR_Events_UnregisterForActorLocationChange(handler); // TESActorLocationChangeEvent
    TESObjectREFR_Events_UnregisterForBookRead(handler); // TESBookReadEvent
    TESObjectREFR_Events_UnregisterForCellAttachDetach(handler); // TESCellAttachDetachEvent
    TESObjectREFR_Events_UnregisterForCellFullyLoaded(handler); // TESCellFullyLoadedEvent
    TESObjectREFR_Events_UnregisterForCombat(handler); // TESCombatEvent
    TESObjectREFR_Events_UnregisterForCommandModeCompleteCommand(handler); // TESCommandModeCompleteCommandEvent
    TESObjectREFR_Events_UnregisterForCommandModeEnter(handler); // TESCommandModeEnterEvent
    TESObjectREFR_Events_UnregisterForCommandModeExit(handler); // TESCommandModeExitEvent
    TESObjectREFR_Events_UnregisterForCommandModeGiveCommand(handler); // TESCommandModeGiveCommandEvent
    TESObjectREFR_Events_UnregisterForDeath(handler); // TESDeathEvent
    TESObjectREFR_Events_UnregisterForDeferredKill(handler); // TESDeferredKillEvent
    TESObjectREFR_Events_UnregisterForDestructionStageChanged(handler); // TESDestructionStageChangedEvent
    TESObjectREFR_Events_UnregisterForEnterBleedout(handler); // TESEnterBleedoutEvent
    TESObjectREFR_Events_UnregisterForEnterSneaking(handler); // TESEnterSneakingEvent
    TESObjectREFR_Events_UnregisterForEscortWaitStart(handler); // TESEscortWaitStartEvent
    TESObjectREFR_Events_UnregisterForEscortWaitStop(handler); // TESEscortWaitStopEvent
    TESObjectREFR_Events_UnregisterForFurniture(handler); // TESFurnitureEvent
    TESObjectREFR_Events_UnregisterForGrabReleaseEvent(handler); // TESGrabReleaseEvent
    TESObjectREFR_Events_UnregisterForConsciousnessEvent(handler); // TESConsciousnessEvent
    TESObjectREFR_Events_UnregisterForLimbCrippleEvent(handler); // TESLimbCrippleEvent
    TESObjectREFR_Events_UnregisterForLoadGame(handler); // TESLoadGameEvent
    TESObjectREFR_Events_UnregisterForLocationCleared(handler); // TESLocationClearedEvent
    TESObjectREFR_Events_UnregisterForLocationLoaded(handler); // BGSLocationLoadedEvent
    TESObjectREFR_Events_UnregisterForLockChanged(handler); // TESLockChangedEvent
    TESObjectREFR_Events_UnregisterForObjectLoaded(handler); // TESObjectLoadedEvent
    TESObjectREFR_Events_UnregisterForOnPCDialogueTarget(handler); // TESOnPCDialogueTargetEvent
    TESObjectREFR_Events_UnregisterForOnPlayerCompanionDismiss(handler); // BGSOnPlayerCompanionDismiss
    TESObjectREFR_Events_UnregisterForOnPlayerCreateRobot(handler); // BGSOnPlayerCreateRobotEvent
    TESObjectREFR_Events_UnregisterForOnPlayerEnterVertibird(handler); // BGSOnPlayerEnterVertibirdEvent
    TESObjectREFR_Events_UnregisterForOnPlayerFallLongDistance(handler); // BGSOnPlayerFallLongDistances
    TESObjectREFR_Events_UnregisterForOnPlayerFireWeapon(handler); // BGSOnPlayerFireWeaponEvent
    TESObjectREFR_Events_UnregisterForOnPlayerHealTeammate(handler); // BGSOnPlayerHealTeammateEvent
    TESObjectREFR_Events_UnregisterForOnPlayerModArmorWeapon(handler); // BGSOnPlayerModArmorWeaponEvent
    TESObjectREFR_Events_UnregisterForOnPlayerModRobot(handler); // BGSOnPlayerModRobotEvent
    TESObjectREFR_Events_UnregisterForOnPlayerSwimming(handler); // BGSOnPlayerSwimmingEvent
    TESObjectREFR_Events_UnregisterForOnPlayerUseWorkBench(handler); // BGSOnPlayerUseWorkBenchEvent
    TESObjectREFR_Events_UnregisterForOnSpeechChallengeAvailable(handler); // BGSOnSpeechChallengeAvailable
    TESObjectREFR_Events_UnregisterForOpenCloseEvent(handler); // TESOpenCloseEvent
    TESObjectREFR_Events_UnregisterForPickpocketFailed(handler); // TESPickpocketFailedEvent
    TESObjectREFR_Events_UnregisterForQuestInit(handler); // TESQuestInitEvent
    TESObjectREFR_Events_UnregisterForReset(handler); // TESResetEvent
    TESObjectREFR_Events_UnregisterForSellEvent(handler); // TESSellEvent
    TESObjectREFR_Events_UnregisterForSpellCast(handler); // TESSpellCastEvent
    TESObjectREFR_Events_UnregisterForSwitchRaceCompleteEvent(handler); // TESSwitchRaceCompleteEvent
    TESObjectREFR_Events_UnregisterForTranslationEvent(handler); // TESObjectREFRTranslationEvent
    TESObjectREFR_Events_UnregisterForTrapHit(handler); // TESTrapHitEvent
    TESObjectREFR_Events_UnregisterForTriggerEnter(handler); // TESTriggerEnterEvent
    TESObjectREFR_Events_UnregisterForTriggerLeave(handler); // TESTriggerLeaveEvent
    Workshop_UnregisterForItemDestroyed(handler); // Workshop::ItemDestroyedEvent
    Workshop_UnregisterForItemMoved(handler); // Workshop::ItemMovedEvent
    Workshop_UnregisterForItemPlaced(handler); // Workshop::ItemPlacedEvent
    Workshop_UnregisterForItemRepaired(handler); // Workshop::ItemRepairedEvent
    Workshop_UnregisterForItemGrabbed(handler); // Workshop::ItemGrabbedEvent
    Workshop_UnregisterForPowerOff(handler); // Workshop::PowerOffEvent
    Workshop_UnregisterForPowerOn(handler); // Workshop::PowerOnEvent
    Workshop_UnregisterForWorkshopModeEvent(handler); // Workshop::WorkshopModeEvent
    TESObjectREFR_Events_UnregisterForWNPCTransfer(handler); // WorkshopNPCTransferEvent
    TESObjectREFR_Events_UnregisterForExitFurniture(handler); // TESExitFurnitureEvent
}
}   // namespace f4m_1414582f0

// @f4 0x141458a50
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:271
namespace f4m_141458a60 {
struct FuncBase_141458a60 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_141458a60 {
    ~SmallBufGuard_141458a60() {}
};

struct ScrapFunc_141458a60 {
    void* storage[3];
    FuncBase_141458a60* impl;

    ScrapFunc_141458a60() : impl(0) {}
    ScrapFunc_141458a60(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_141458a60() : SmallBufGuard_141458a60());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_141458a60*>(storage);
    }
    ~ScrapFunc_141458a60() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_141458a60*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnLocationLoadedEventC_f;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker_141458a60 {
    uint32_t prev;
    MemoryContextTracker_141458a60(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_141458a60() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_141458a60 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_141458a60 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_141458a60 {
    CallbackObj_141458a60* ptr;
    SmartPtr_141458a60() : ptr(0) {}
    ~SmartPtr_141458a60() {
        CallbackObj_141458a60* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_141458a60 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_141458a60 {
    Form_141458a60* form;
};

struct BasicEventHandler_141458a60 {
    uint8_t pad00[0x1f8];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_141458a60* handlePolicy;

    uint32_t ProcessEvent(const Event_141458a60& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x141458a60
uint32_t BasicEventHandler_141458a60::ProcessEvent(const Event_141458a60& ev, void* source) {
    (void)source;
    MemoryContextTracker_141458a60 tracker(0x12);
    Form_141458a60* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_141458a60 filterFunc;
    ScrapFunc_141458a60 argFunc(&DAT_142ca2408, &BSScript_ZeroFunctionArguments);
    SmartPtr_141458a60 callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnLocationLoadedEventC_f, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_141458a60

// @f4 0x141458b80
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:283
namespace f4m_141458b90 {
struct FuncBase_141458b90 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_141458b90 {
    ~SmallBufGuard_141458b90() {}
};

struct ScrapFunc_141458b90 {
    void* storage[3];
    FuncBase_141458b90* impl;

    ScrapFunc_141458b90() : impl(0) {}
    ScrapFunc_141458b90(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_141458b90() : SmallBufGuard_141458b90());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_141458b90*>(storage);
    }
    ~ScrapFunc_141458b90() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_141458b90*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnCompanionDismissEventC_f;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker_141458b90 {
    uint32_t prev;
    MemoryContextTracker_141458b90(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_141458b90() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_141458b90 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_141458b90 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_141458b90 {
    CallbackObj_141458b90* ptr;
    SmartPtr_141458b90() : ptr(0) {}
    ~SmartPtr_141458b90() {
        CallbackObj_141458b90* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_141458b90 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_141458b90 {
    Form_141458b90* form;
};

struct BasicEventHandler_141458b90 {
    uint8_t pad00[0x1f0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_141458b90* handlePolicy;

    uint32_t ProcessEvent(const Event_141458b90& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x141458b90
uint32_t BasicEventHandler_141458b90::ProcessEvent(const Event_141458b90& ev, void* source) {
    (void)source;
    MemoryContextTracker_141458b90 tracker(0x12);
    Form_141458b90* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_141458b90 filterFunc;
    ScrapFunc_141458b90 argFunc(&DAT_142ca2408, &BSScript_ZeroFunctionArguments);
    SmartPtr_141458b90 callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnCompanionDismissEventC_f, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_141458b90

// @f4 0x141458e30
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:323
namespace f4m_141458e40 {
struct FuncBase_141458e40 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc_141458e40 {
    void* storage[3];
    FuncBase_141458e40* impl;

    ScrapFunc_141458e40() : impl(0) {}
    ~ScrapFunc_141458e40() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_141458e40*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget_141458e40 {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg_141458e40;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* pPlayer;
    extern void* sOnPlayerEnterVertibirdEventC_f;
    extern SingleArg_141458e40* GameScript_SingleObjectRefrHandleArgument_ctor(SingleArg_141458e40* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc_141458e40 BSCore_CreateThreadScrapFunction(SingleArg_141458e40* arg);

// src: reasoned name
struct MemoryContextTracker_141458e40 {
    uint32_t prev;
    MemoryContextTracker_141458e40(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_141458e40() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_141458e40 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg_141458e40 {
    uint8_t* refr;
    void* ivm;

    ~SingleArg_141458e40() {
        uint8_t* p = refr;
        if (p) {
            RefTarget_141458e40* rc = reinterpret_cast<RefTarget_141458e40*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj_141458e40 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_141458e40 {
    CallbackObj_141458e40* ptr;
    SmartPtr_141458e40() : ptr(0) {}
    ~SmartPtr_141458e40() {
        CallbackObj_141458e40* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_141458e40 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct BasicEventHandler_141458e40 {
    uint8_t pad00[0x1e8];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_141458e40* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x141458e40
    uint32_t ProcessEvent(const void* ev, void* source);
};

// src: PC_PDB_2019 0x141458e40
uint32_t BasicEventHandler_141458e40::ProcessEvent(const void* ev, void* source) {
    (void)source;
    MemoryContextTracker_141458e40 tracker(0x12);
    Form_141458e40* obj = static_cast<Form_141458e40*>(pPlayer);
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_141458e40 filterFunc;
    SingleArg_141458e40 arg;
    ScrapFunc_141458e40 argFunc = BSCore_CreateThreadScrapFunction(GameScript_SingleObjectRefrHandleArgument_ctor(&arg, ev, ivm));
    SmartPtr_141458e40 callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnPlayerEnterVertibirdEventC_f, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_141458e40

// @f4 0x1414592a0
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:375
namespace f4m_1414592b0 {
struct FuncBase_1414592b0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc_1414592b0 {
    void* storage[3];
    FuncBase_1414592b0* impl;

    ScrapFunc_1414592b0() : impl(0) {}
    ~ScrapFunc_1414592b0() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_1414592b0*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget_1414592b0 {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg_1414592b0;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* pPlayer;
    extern void* sOnPlayerHealTeammateEventC_f;
    extern SingleArg_1414592b0* GameScript_SingleActorArgument_ctor(SingleArg_1414592b0* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc_1414592b0 BSCore_CreateThreadScrapFunction_2(SingleArg_1414592b0* arg);

// src: reasoned name
struct MemoryContextTracker_1414592b0 {
    uint32_t prev;
    MemoryContextTracker_1414592b0(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_1414592b0() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_1414592b0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg_1414592b0 {
    uint8_t* refr;
    void* ivm;

    ~SingleArg_1414592b0() {
        uint8_t* p = refr;
        if (p) {
            RefTarget_1414592b0* rc = reinterpret_cast<RefTarget_1414592b0*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj_1414592b0 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_1414592b0 {
    CallbackObj_1414592b0* ptr;
    SmartPtr_1414592b0() : ptr(0) {}
    ~SmartPtr_1414592b0() {
        CallbackObj_1414592b0* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_1414592b0 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct BasicEventHandler_1414592b0 {
    uint8_t pad00[0x1d0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_1414592b0* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x1414592b0
    uint32_t ProcessEvent(const void* ev, void* source);
};

// src: PC_PDB_2019 0x1414592b0
uint32_t BasicEventHandler_1414592b0::ProcessEvent(const void* ev, void* source) {
    (void)source;
    MemoryContextTracker_1414592b0 tracker(0x12);
    Form_1414592b0* obj = static_cast<Form_1414592b0*>(pPlayer);
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_1414592b0 filterFunc;
    SingleArg_1414592b0 arg;
    ScrapFunc_1414592b0 argFunc = BSCore_CreateThreadScrapFunction_2(GameScript_SingleActorArgument_ctor(&arg, ev, ivm));
    SmartPtr_1414592b0 callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnPlayerHealTeammateEventC_f, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_1414592b0

// @f4 0x141459710
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:439
namespace f4m_141459720 {
struct FuncBase_141459720 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_141459720 {
    ~SmallBufGuard_141459720() {}
};

struct ScrapFunc_141459720 {
    void* storage[3];
    FuncBase_141459720* impl;

    ScrapFunc_141459720() : impl(0) {}
    ScrapFunc_141459720(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_141459720() : SmallBufGuard_141459720());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_141459720*>(storage);
    }
    ~ScrapFunc_141459720() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_141459720*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnPlayerSwimmingEventC_f;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t BSScript_ZeroFunctionArguments;
    extern void* pPlayer;
}

struct MemoryContextTracker_141459720 {
    uint32_t prev;
    MemoryContextTracker_141459720(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_141459720() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_141459720 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_141459720 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_141459720 {
    CallbackObj_141459720* ptr;
    SmartPtr_141459720() : ptr(0) {}
    ~SmartPtr_141459720() {
        CallbackObj_141459720* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_141459720 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_141459720 {
    Form_141459720* form;
};

struct BasicEventHandler_141459720 {
    uint8_t pad00[0x1b0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_141459720* handlePolicy;

    uint32_t ProcessEvent(const Event_141459720& ev, void* source);
};

// Dispatches a player Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x141459720
uint32_t BasicEventHandler_141459720::ProcessEvent(const Event_141459720& ev, void* source) {
    (void)source;
    (void)ev;
    MemoryContextTracker_141459720 tracker(0x12);
    Form_141459720* obj = static_cast<Form_141459720*>(pPlayer);
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_141459720 filterFunc;
    ScrapFunc_141459720 argFunc(&DAT_142ca2408, &BSScript_ZeroFunctionArguments);
    SmartPtr_141459720 callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnPlayerSwimmingEventC_f, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_141459720

// @f4 0x141459850
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:451
namespace f4m_141459860 {
struct FuncBase_141459860 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc_141459860 {
    void* storage[3];
    FuncBase_141459860* impl;

    ScrapFunc_141459860() : impl(0) {}
    ~ScrapFunc_141459860() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_141459860*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget_141459860 {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg_141459860;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* pPlayer;
    extern void* sOnPlayerUseWorkBenchEventC_f;
    extern SingleArg_141459860* GameScript_SingleObjectRefrHandleArgument_ctor(SingleArg_141459860* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc_141459860 BSCore_CreateThreadScrapFunction(SingleArg_141459860* arg);

// src: reasoned name
struct MemoryContextTracker_141459860 {
    uint32_t prev;
    MemoryContextTracker_141459860(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_141459860() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_141459860 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg_141459860 {
    uint8_t* refr;
    void* ivm;

    ~SingleArg_141459860() {
        uint8_t* p = refr;
        if (p) {
            RefTarget_141459860* rc = reinterpret_cast<RefTarget_141459860*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj_141459860 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_141459860 {
    CallbackObj_141459860* ptr;
    SmartPtr_141459860() : ptr(0) {}
    ~SmartPtr_141459860() {
        CallbackObj_141459860* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_141459860 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct BasicEventHandler_141459860 {
    uint8_t pad00[0x1a8];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_141459860* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x141459860
    uint32_t ProcessEvent(const void* ev, void* source);
};

// src: PC_PDB_2019 0x141459860
uint32_t BasicEventHandler_141459860::ProcessEvent(const void* ev, void* source) {
    (void)source;
    MemoryContextTracker_141459860 tracker(0x12);
    Form_141459860* obj = static_cast<Form_141459860*>(pPlayer);
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_141459860 filterFunc;
    SingleArg_141459860 arg;
    ScrapFunc_141459860 argFunc = BSCore_CreateThreadScrapFunction(GameScript_SingleObjectRefrHandleArgument_ctor(&arg, ev, ivm));
    SmartPtr_141459860 callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnPlayerUseWorkBenchEventC_f, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_141459860

// @f4 0x1414599c0
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:463
namespace f4m_1414599d0 {
struct FuncBase_1414599d0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc_1414599d0 {
    void* storage[3];
    FuncBase_1414599d0* impl;

    ScrapFunc_1414599d0() : impl(0) {}
    ~ScrapFunc_1414599d0() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_1414599d0*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget_1414599d0 {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg_1414599d0;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* pPlayer;
    extern void* sOnSpeechChallengeAvailableC_f;
    extern SingleArg_1414599d0* GameScript_SingleObjectRefrHandleArgument_ctor(SingleArg_1414599d0* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc_1414599d0 BSCore_CreateThreadScrapFunction(SingleArg_1414599d0* arg);

// src: reasoned name
struct MemoryContextTracker_1414599d0 {
    uint32_t prev;
    MemoryContextTracker_1414599d0(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_1414599d0() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_1414599d0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg_1414599d0 {
    uint8_t* refr;
    void* ivm;

    ~SingleArg_1414599d0() {
        uint8_t* p = refr;
        if (p) {
            RefTarget_1414599d0* rc = reinterpret_cast<RefTarget_1414599d0*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj_1414599d0 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_1414599d0 {
    CallbackObj_1414599d0* ptr;
    SmartPtr_1414599d0() : ptr(0) {}
    ~SmartPtr_1414599d0() {
        CallbackObj_1414599d0* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_1414599d0 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct BasicEventHandler_1414599d0 {
    uint8_t pad00[0x1a0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_1414599d0* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x1414599d0
    uint32_t ProcessEvent(const void* ev, void* source);
};

// src: PC_PDB_2019 0x1414599d0
uint32_t BasicEventHandler_1414599d0::ProcessEvent(const void* ev, void* source) {
    (void)source;
    MemoryContextTracker_1414599d0 tracker(0x12);
    Form_1414599d0* obj = static_cast<Form_1414599d0*>(pPlayer);
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_1414599d0 filterFunc;
    SingleArg_1414599d0 arg;
    ScrapFunc_1414599d0 argFunc = BSCore_CreateThreadScrapFunction(GameScript_SingleObjectRefrHandleArgument_ctor(&arg, ev, ivm));
    SmartPtr_1414599d0 callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnSpeechChallengeAvailableC_f, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_1414599d0

// @f4 0x141459cb0
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:475
namespace f4m_141459cc0 {
class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap() throw();
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char sOnPipboyRadioDetectionEventC_f;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state) throw();
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t alignment) throw();

namespace BSScript { class Variable; }

template <class T>
class BSScrapArray;

// STL allocator drawing from the calling thread's scrap heap.
template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef size_t size_type;

    template <class U>
    struct rebind
    {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };

    BSTThreadScrapSTLAllocator() throw() {}
    template <class U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) throw() {}

    pointer allocate(size_type count)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return (pointer)ScrapHeap_Allocate(DAT_1438cc980.GetThreadScrapHeap(), count * sizeof(T), __alignof(T));
    }
    void deallocate(pointer p, size_type count);
    void destroy(pointer p) { p->~T(); }
    ~BSTThreadScrapSTLAllocator() throw() {}
};

namespace GameScript
{
    template <class T>
    class SingleSimpleArgument
    {
    public:
        SingleSimpleArgument(T value, void* context) : value(value), context(context) {}
        SingleSimpleArgument(const SingleSimpleArgument& other) : value(other.value), context(other.context) {}
        bool operator()(BSScrapArray<BSScript::Variable>& args);

        T value;
        void* context;
    };
}

typedef std::function<bool (BSScrapArray<BSScript::Variable>&)> ScriptArgumentFunction;

class RefCountedResult_141459cc0
{
public:
    virtual ~RefCountedResult_141459cc0() throw();

    volatile long refCount;   // 0x08
};

struct ResultPtr_141459cc0
{
    ResultPtr_141459cc0() throw() : ptr(0) {}
    ~ResultPtr_141459cc0() throw()
    {
        RefCountedResult_141459cc0* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            delete p;
    }

    RefCountedResult_141459cc0* ptr;
};


void GameVM_SendEventToObjectAndRelated(void* vm, void* object, void* eventName, const ScriptArgumentFunction& args,
                   const ScriptArgumentFunction& callback, ResultPtr_141459cc0* result) throw();

class Form_141459cc0
{
public:
    uint8_t GetFormType() const { return formType; }

    char pad00[0x1a];
    uint8_t formType;   // 0x1a
};

struct Event_141459cc0
{
    Form_141459cc0* form;   // 0x00
    bool flag;              // 0x08
};

class HandlePolicy_141459cc0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void* GetObject(uint8_t type, Form_141459cc0* form) throw();
};

class BasicEventHandler_141459cc0
{
public:
    int GameScript_BasicEventHandler_ProcessEvent(const Event_141459cc0& event);

    char pad000[0x190];
    void* vm;                           // 0x190
    char pad198[0x1a0 - 0x198];
    HandlePolicy_141459cc0* policy;     // 0x1a0
    char pad1a8[0x1b0 - 0x1a8];
    void* context;                      // 0x1b0
};

// Sets the thread's memory context for the lifetime of the object.
struct ScopedMemoryContext_141459cc0
{
    explicit ScopedMemoryContext_141459cc0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141459cc0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

int BasicEventHandler_141459cc0::GameScript_BasicEventHandler_ProcessEvent(const Event_141459cc0& event)
{
    ScopedMemoryContext_141459cc0 memoryContext(0x12);
    {
        void* object = policy->GetObject(event.form->GetFormType(), event.form);
        ScriptArgumentFunction callback;
        GameScript::SingleSimpleArgument<bool> argument(event.flag, context);
        ScriptArgumentFunction args(argument, BSTThreadScrapSTLAllocator<void>());
        ResultPtr_141459cc0 result;
        GameVM_SendEventToObjectAndRelated(vm, object, &sOnPipboyRadioDetectionEventC_f, args, callback, &result);
    }
    return 0;
}
}   // namespace f4m_141459cc0

// @f4 0x141459e40
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:487
namespace f4m_141459e50 {
struct FuncBase_141459e50 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc_141459e50 {
    void* storage[3];
    FuncBase_141459e50* impl;

    ScrapFunc_141459e50() : impl(0) {}
    ~ScrapFunc_141459e50() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_141459e50*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget_141459e50 {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg_141459e50;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnActivateEventC_f;
    extern SingleArg_141459e50* GameScript_SingleObjectRefrHandleArgument_ctor(SingleArg_141459e50* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc_141459e50 BSCore_CreateThreadScrapFunction(SingleArg_141459e50* arg);

// src: reasoned name
struct MemoryContextTracker_141459e50 {
    uint32_t prev;
    MemoryContextTracker_141459e50(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_141459e50() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_141459e50 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg_141459e50 {
    uint8_t* refr;
    void* ivm;

    ~SingleArg_141459e50() {
        uint8_t* p = refr;
        if (p) {
            RefTarget_141459e50* rc = reinterpret_cast<RefTarget_141459e50*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj_141459e50 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_141459e50 {
    CallbackObj_141459e50* ptr;
    SmartPtr_141459e50() : ptr(0) {}
    ~SmartPtr_141459e50() {
        CallbackObj_141459e50* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_141459e50 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_141459e50 {
    Form_141459e50* form;
    void* arg;
};
struct BasicEventHandler_141459e50 {
    uint8_t pad00[0x180];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_141459e50* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x141459e50
    uint32_t ProcessEvent(const Event_141459e50& ev, void* source);
};

// src: PC_PDB_2019 0x141459e50
uint32_t BasicEventHandler_141459e50::ProcessEvent(const Event_141459e50& ev, void* source) {
    (void)source;
    MemoryContextTracker_141459e50 tracker(0x12);
    Form_141459e50* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_141459e50 filterFunc;
    SingleArg_141459e50 arg;
    ScrapFunc_141459e50 argFunc = BSCore_CreateThreadScrapFunction(GameScript_SingleObjectRefrHandleArgument_ctor(&arg, &ev.arg, ivm));
    SmartPtr_141459e50 callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnActivateEventC_f, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_141459e50

// @f4 0x14145a130
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:592
namespace f4m_14145a140 {
struct TESForm {
  void *methods;
  void *sourceFiles;
  unsigned formFlags;
  unsigned formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};
struct TESBookReadEvent {
  TESForm *reference;
  unsigned ownerID;
  unsigned short uniqueID;
};
struct HandlePolicy;
struct HandleMethods {
  void (*precedingMethods[7])();
  uint64_t (*getHandle)(const HandlePolicy *, unsigned, const TESForm *);
};
struct HandlePolicy {
  const HandleMethods *methods;
};
struct GameVM;
// Secondary event-sink subobject in GameScript::BasicEventHandler.
struct BookReadEventSink {
  void *eventSinks[46];
  GameVM *gameVM;
  void *fragmentSystem;
  HandlePolicy *handles;
  void *bindPolicy;
  struct VirtualMachine *vm;
};
namespace BSScript {
class Variable;
}
template <class T> class BSScrapArray;
typedef BSScrapArray<BSScript::Variable> Arguments;
namespace BSScript {
class Object;
}
struct ScriptObjectPtr {
  BSScript::Object *ptr;
};
struct FixedString {
  const char *data;
};
extern FixedString sOnReadEventC_f;
extern bool BSScript_ZeroFunctionArguments_2(Arguments &);

struct ScrapHeap {
  void *ScrapHeap_Allocate(size_t, size_t);
  void ScrapHeap_Deallocate(void *);
};
struct MemoryManager {
  void MemoryManager_UpdateInitState(int *);
  ScrapHeap *MemoryManager_GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
inline ScrapHeap *currentScrapHeap() {
  if (DAT_1438cce00 != 2)
    DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
  return DAT_1438cc980.MemoryManager_GetThreadScrapHeap();
}
template <class T> class BSTThreadScrapSTLAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
  T *allocate(size_t count) {
    return static_cast<T *>(
        currentScrapHeap()->ScrapHeap_Allocate(count * sizeof(T), __alignof(T)));
  }
  void deallocate(T *ptr, size_t) { currentScrapHeap()->ScrapHeap_Deallocate(ptr); }
};
template <>
class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
};
template <class F> class ScrapFunction : public std::function<F> {
public:
  ScrapFunction() throw() {}
  ScrapFunction(F *fn) throw()
      : std::function<F>(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(),
                         fn) {}
};
typedef ScrapFunction<bool(Arguments &)> ArgumentBuilder;
typedef ScrapFunction<bool(const ScriptObjectPtr &)> EventFilter;
struct StackCallback {
  virtual ~StackCallback();
  volatile long references;
};
struct CallbackPtr {
  StackCallback *ptr;
  CallbackPtr() : ptr(0) {}
  ~CallbackPtr() throw() {
    StackCallback *callback = ptr;
    if (callback && !_InterlockedDecrement(&callback->references))
      delete callback;
  }
};
extern void GameVM_SendEventToObjectAndRelated(GameVM *, uint64_t, const FixedString &,
                          const ArgumentBuilder &, const EventFilter &,
                          const CallbackPtr &) throw();
extern void GameVM_SendEventToRelated(GameVM *, uint64_t, const FixedString &,
                          const ArgumentBuilder &, const EventFilter &,
                          const CallbackPtr &) throw();
extern uint64_t GameScript_HandlePolicy_GetHandleForInventoryID(unsigned short, unsigned);
struct VirtualMachineMethods {
  void (*precedingMethods[43])();
  void (*sendEvent)(VirtualMachine *, uint64_t, const FixedString &,
                    const ArgumentBuilder &, const EventFilter &,
                    const CallbackPtr &);
};
struct VirtualMachine {
  VirtualMachineMethods *methods;
};
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  void restore() const { etMemContextS = previous; }
};
template <class T> class BSTEventSource;
enum BSEventNotifyControl { Continue, Stop };

// src: RTTI GameScript::BasicEventHandler, event string "OnRead".
BSEventNotifyControl GameScript_BasicEventHandler_ProcessEvent_2(BookReadEventSink *sink,
                                   const TESBookReadEvent &event,
                                   BSTEventSource<TESBookReadEvent> *) {
  MemoryContext context(18);
  bool hasInstance = event.uniqueID != 0;
  if (hasInstance) {
    uint64_t instanceHandle = GameScript_HandlePolicy_GetHandleForInventoryID(event.uniqueID, event.ownerID);
    EventFilter filter;
    ArgumentBuilder arguments(BSScript_ZeroFunctionArguments_2);
    sink->vm->methods->sendEvent(sink->vm, instanceHandle, sOnReadEventC_f,
                                 arguments, filter, CallbackPtr());
  }
  if (event.reference) {
    uint64_t handle = sink->handles->methods->getHandle(
        sink->handles, event.reference->formType, event.reference);
    if (hasInstance) {
      EventFilter filter;
      ArgumentBuilder arguments(BSScript_ZeroFunctionArguments_2);
      GameVM_SendEventToRelated(sink->gameVM, handle, sOnReadEventC_f, arguments, filter,
                    CallbackPtr());
    } else {
      EventFilter filter;
      ArgumentBuilder arguments(BSScript_ZeroFunctionArguments_2);
      GameVM_SendEventToObjectAndRelated(sink->gameVM, handle, sOnReadEventC_f, arguments, filter,
                    CallbackPtr());
    }
  }
  context.restore();
  return Continue;
}
}   // namespace f4m_14145a140

// @f4 0x14145a3d0
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:619
namespace f4m_14145a3e0 {
struct FuncBase_14145a3e0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145a3e0 {
    ~SmallBufGuard_14145a3e0() {}
};

struct ScrapFunc_14145a3e0 {
    void* storage[3];
    FuncBase_14145a3e0* impl;

    ScrapFunc_14145a3e0() : impl(0) {}
    ScrapFunc_14145a3e0(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145a3e0() : SmallBufGuard_14145a3e0());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145a3e0*>(storage);
    }
    ~ScrapFunc_14145a3e0() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145a3e0*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnCellDetachEventC_f;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern void* sOnCellAttachEventC_f;
    extern uint8_t DAT_142ca2408;
    extern uint8_t BSScript_ZeroFunctionArguments;
    extern void GameScript_HandlePolicy_UpdatePersistence(void* policy);
}

struct MemoryContextTracker_14145a3e0 {
    uint32_t prev;
    MemoryContextTracker_14145a3e0(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_14145a3e0() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_14145a3e0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145a3e0 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145a3e0 {
    CallbackObj_14145a3e0* ptr;
    SmartPtr_14145a3e0() : ptr(0) {}
    ~SmartPtr_14145a3e0() {
        CallbackObj_14145a3e0* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145a3e0 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145a3e0 {
    Form_14145a3e0* form;
    uint8_t flag;
};

struct BasicEventHandler_14145a3e0 {
    uint8_t pad00[0x168];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145a3e0* handlePolicy;

    uint32_t ProcessEvent(const Event_14145a3e0& ev, void* source);
};

// Dispatches a cell attach or detach Papyrus event and updates policy on detach.
// src: PC_PDB_2019 0x14145a3e0
uint32_t BasicEventHandler_14145a3e0::ProcessEvent(const Event_14145a3e0& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145a3e0 tracker(0x12);
    Form_14145a3e0* obj = ev.form;
    if (obj) {
        uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
        {
            const void* evName = ev.flag ? &sOnCellAttachEventC_f : &sOnCellDetachEventC_f;
            ScrapFunc_14145a3e0 filterFunc;
            ScrapFunc_14145a3e0 argFunc(&DAT_142ca2408, &BSScript_ZeroFunctionArguments);
            SmartPtr_14145a3e0 callback;
            GameVM_SendEventToObjectAndRelated(vm, handle, evName, &argFunc, &filterFunc, &callback);
        }
        if (!ev.flag) {
            GameScript_HandlePolicy_UpdatePersistence(handlePolicy);
        }
    }
    return 0;
}
}   // namespace f4m_14145a3e0

// @f4 0x14145a530
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:637
namespace f4m_14145a540 {
extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct ScopedAllocatorContext {
    ScopedAllocatorContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedAllocatorContext() { etMemContextS = saved; }
    uint32_t saved;
};

struct NotifiedItem;

struct NotifyingContainer {
    char pad0[0x70];
    BSTArrayHeapAllocator items;
    BSTArrayBase itemCount;
    char pad84[0x3c];
    BSSpinLock lock;
};

struct NotifyEvent {
    NotifyingContainer* container;
};

struct HandlerPrimary {
    virtual ~HandlerPrimary();
    char data[0x90];
};

struct HandlerSink {
    virtual int GameScript_BasicEventHandler_ProcessEvent_3(const NotifyEvent& event) = 0;
};

struct EventHandler : HandlerPrimary, HandlerSink {
    int GameScript_BasicEventHandler_ProcessEvent_3(const NotifyEvent& event);
};

struct HandlerVisitor {
    EventHandler* handler;
};

int lambda_cf63525a_op_call(HandlerVisitor* visitor, NotifiedItem* item) throw();

// Visits the container's items from last to first while the visitor asks to continue
// src: placeholder name (an event sink override of an unidentified class)
int EventHandler::GameScript_BasicEventHandler_ProcessEvent_3(const NotifyEvent& event)
{
    ScopedAllocatorContext context(0x12);
    NotifyingContainer* container = event.container;
    if (container) {
        HandlerVisitor visitor = {this};
        BSAutoLock guard(&container->lock);
        int result = 1;
        for (int64_t i = static_cast<int>(container->itemCount.size - 1); i >= 0 && result == 1; --i) {
            NotifiedItem* item = static_cast<NotifiedItem**>(container->items.data)[i];
            result = lambda_cf63525a_op_call(&visitor, item);
        }
    }
    return 0;
}
}   // namespace f4m_14145a540

// @f4 0x14145a900
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:716
namespace f4m_14145a910 {
struct FuncBase_14145a910 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145a910 {
    ~SmallBufGuard_14145a910() {}
};

struct ScrapFunc_14145a910 {
    void* storage[3];
    FuncBase_14145a910* impl;

    ScrapFunc_14145a910() : impl(0) {}
    ScrapFunc_14145a910(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145a910() : SmallBufGuard_14145a910());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145a910*>(storage);
    }
    ~ScrapFunc_14145a910() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145a910*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnCommandModeEnterEventC_f;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker_14145a910 {
    uint32_t prev;
    MemoryContextTracker_14145a910(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_14145a910() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_14145a910 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145a910 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145a910 {
    CallbackObj_14145a910* ptr;
    SmartPtr_14145a910() : ptr(0) {}
    ~SmartPtr_14145a910() {
        CallbackObj_14145a910* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145a910 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145a910 {
    Form_14145a910* form;
};

struct BasicEventHandler_14145a910 {
    uint8_t pad00[0x148];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145a910* handlePolicy;

    uint32_t ProcessEvent(const Event_14145a910& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145a910
uint32_t BasicEventHandler_14145a910::ProcessEvent(const Event_14145a910& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145a910 tracker(0x12);
    Form_14145a910* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145a910 filterFunc;
    ScrapFunc_14145a910 argFunc(&DAT_142ca2408, &BSScript_ZeroFunctionArguments);
    SmartPtr_14145a910 callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnCommandModeEnterEventC_f, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145a910

// @f4 0x14145aa30
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:728
namespace f4m_14145aa40 {
struct FuncBase_14145aa40 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145aa40 {
    ~SmallBufGuard_14145aa40() {}
};

struct ScrapFunc_14145aa40 {
    void* storage[3];
    FuncBase_14145aa40* impl;

    ScrapFunc_14145aa40() : impl(0) {}
    ScrapFunc_14145aa40(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145aa40() : SmallBufGuard_14145aa40());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145aa40*>(storage);
    }
    ~ScrapFunc_14145aa40() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145aa40*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnCommandModeExitEventC_f;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker_14145aa40 {
    uint32_t prev;
    MemoryContextTracker_14145aa40(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_14145aa40() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_14145aa40 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145aa40 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145aa40 {
    CallbackObj_14145aa40* ptr;
    SmartPtr_14145aa40() : ptr(0) {}
    ~SmartPtr_14145aa40() {
        CallbackObj_14145aa40* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145aa40 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145aa40 {
    Form_14145aa40* form;
};

struct BasicEventHandler_14145aa40 {
    uint8_t pad00[0x140];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145aa40* handlePolicy;

    uint32_t ProcessEvent(const Event_14145aa40& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145aa40
uint32_t BasicEventHandler_14145aa40::ProcessEvent(const Event_14145aa40& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145aa40 tracker(0x12);
    Form_14145aa40* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145aa40 filterFunc;
    ScrapFunc_14145aa40 argFunc(&DAT_142ca2408, &BSScript_ZeroFunctionArguments);
    SmartPtr_14145aa40 callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnCommandModeExitEventC_f, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145aa40

// @f4 0x14145ab60
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:740
namespace f4m_14145ab70 {
class HeapManager;
class ScrapHeap;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(HeapManager* manager);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t alignment);

// Thread-local memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// BSTThreadScrapSTLAllocator: allocates from the calling thread's scrap heap.
struct ScrapAllocator
{
    ScrapAllocator() {}
    ScrapAllocator(const ScrapAllocator&) {}
    ~ScrapAllocator() {}
    template <class T>
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), count * sizeof(T), 8);
    }
};

class TESForm
{
public:
    const void* const* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t formType;
    uint8_t GetFormType() const { return formType; }
};

struct TESCommandModeGiveCommandEvent
{
    TESForm* reference;
};

class IObjectHandlePolicy
{
public:
    virtual ~IObjectHandlePolicy();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual uint64_t GetHandleForObject(uint8_t type, const TESForm* object);
};

// Type-erased callable behind a std::function.
class FunctionImpl
{
public:
    virtual void* Copy(void* where);
    virtual void* Move(void* where);
    virtual bool Call(void* arguments);
    virtual const void* TargetType() const;
    virtual void DeleteThis(bool deallocate);
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)>: small-object storage and the implementation pointer.
struct ArgumentFunction
{
    void* space[3];
    FunctionImpl* impl;

    // Stores a copy of the callable, in place when it fits, otherwise on the allocator's heap.
    template <class Impl, class Callable>
    void Assign(const Callable& value, ScrapAllocator allocator)
    {
        void* where = 0;
        Impl* created = 0;
        if (sizeof(Impl) <= sizeof(space))
        {
            where = space;
            created = ::new (where) Impl(value);
        }
        else
        {
            ScrapAllocator implAllocator = allocator;
            where = implAllocator.allocate<Impl>(1);
            created = ::new (where) Impl(value, implAllocator);
        }
        impl = reinterpret_cast<FunctionImpl*>(created);
    }

    void Tidy()
    {
        if (impl)
        {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl*>(space));
            impl = 0;
        }
    }
};

class BasicEventHandler;

// std::_Func_impl<lambda, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&> vtable.
extern const void* DAT_142db51b8[];

struct FunctionBase
{
    const void* const* vtable;
    FunctionBase(const void* const* table) : vtable(table) {}
};

// Lambda that fills the script arguments: captures the event and the handler.
struct SendArguments
{
    const TESCommandModeGiveCommandEvent* event;
    BasicEventHandler* handler;
    SendArguments(const TESCommandModeGiveCommandEvent* e, BasicEventHandler* h) : event(e), handler(h) {}
};

template <class T>
struct CallableObject
{
    T object;
    CallableObject(const T& value) : object(value) {}
};

// Function implementation holding the lambda and its allocator.
struct SendArgumentsImpl : FunctionBase
{
    CallableObject<SendArguments> callee;
    ScrapAllocator allocator;
    SendArgumentsImpl(const SendArguments& value, const ScrapAllocator& a = ScrapAllocator())
        : FunctionBase(DAT_142db51b8), callee(value), allocator(a)
    {
    }
};

class IStackCallbackFunctor
{
public:
    virtual ~IStackCallbackFunctor();
    long refCount;
};

// BSTSmartPointer<IStackCallbackFunctor>.
struct CallbackPointer
{
    IStackCallbackFunctor* object;
    void Release()
    {
        IStackCallbackFunctor* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            delete current;
    }
};

class BSFixedString;
// Script event name sent to the handle's scripts.
extern BSFixedString sOnCommandModeGiveCommandEventC_f;

class VirtualMachine;
void GameVM_SendEventToObjectAndRelated(VirtualMachine* vm, uint64_t handle, const BSFixedString& eventName, const ArgumentFunction& arguments,
                   const ArgumentFunction& filter, const CallbackPointer& callback);

struct SavedContext
{
    uint32_t value;
};

// BSTEventSink<TESCommandModeGiveCommandEvent>, the base at +0xC0 of GameScript::BasicEventHandler.
struct CommandModeGiveCommandSink
{
    const void* const* vtable;
    uint32_t GameScript_BasicEventHandler_ProcessEvent_4(const TESCommandModeGiveCommandEvent& event, void* source);
};

// Sends the event to the scripts of the event's reference: the handler's virtual machine (+0x1F8 of the handler)
// and handle policy (+0x208) sit 0x138 and 0x148 bytes past this sink.
uint32_t CommandModeGiveCommandSink::GameScript_BasicEventHandler_ProcessEvent_4(const TESCommandModeGiveCommandEvent& event, void* source)
{
    SavedContext saved = {etMemContextS};
    etMemContextS = 0x12;
    IObjectHandlePolicy* policy = *reinterpret_cast<IObjectHandlePolicy**>(reinterpret_cast<char*>(this) + 0x148);
    uint64_t handle = policy->GetHandleForObject(event.reference->GetFormType(), event.reference);
    ArgumentFunction filter;
    filter.impl = 0;
    BasicEventHandler* handler = reinterpret_cast<BasicEventHandler*>(reinterpret_cast<char*>(this) - 0xc0);
    ArgumentFunction arguments;
    arguments.Assign<SendArgumentsImpl>(SendArguments(&event, handler), ScrapAllocator());
    CallbackPointer callback;
    callback.object = 0;
    VirtualMachine* vm = *reinterpret_cast<VirtualMachine**>(reinterpret_cast<char*>(this) + 0x138);
    GameVM_SendEventToObjectAndRelated(vm, handle, sOnCommandModeGiveCommandEventC_f, arguments, filter, callback);
    callback.Release();
    arguments.Tidy();
    filter.Tidy();
    etMemContextS = saved.value;
    return 0;
}
}   // namespace f4m_14145ab70

// @f4 0x14145ace0
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:761
namespace f4m_14145acf0 {
struct HandleRefObject {
  virtual ~HandleRefObject();
  virtual void deleteThis() throw();
  volatile long references;
};
struct Actor : TESForm, HandleRefObject {};
struct ActorPtr {
  Actor *ptr;
};
struct TESDeathEvent {
  ActorPtr dying, killer;
  bool dead;
};
struct HandlePolicy;
struct HandleMethods {
  void (*precedingMethods[7])();
  uint64_t (*getHandle)(const HandlePolicy *, unsigned, const TESForm *);
};
struct HandlePolicy {
  const HandleMethods *methods;
};
struct GameVM;
// Secondary event-sink subobject in GameScript::BasicEventHandler.
struct DeathEventSink {
  void *eventSinks[38];
  GameVM *gameVM;
  void *fragmentSystem;
  HandlePolicy *handles;
  void *bindPolicy;
  struct VirtualMachine *vm;
};
namespace BSScript {
class Variable;
}
template <class T> class BSScrapArray;
typedef BSScrapArray<BSScript::Variable> Arguments;
namespace BSScript {
class Object;
}
struct ScriptObjectPtr {
  BSScript::Object *ptr;
};
struct FixedString {
  const char *data;
};
extern FixedString sOnDeathEventC_f, sOnDyingEventC_f, sOnKillEventC_f;
typedef std::function<bool(Arguments &)> BuilderFunction;
struct EventFilter : std::function<bool(const ScriptObjectPtr &)> {
  EventFilter() throw() {}
};
struct SingleActorArgument {
  Actor *actor;
  VirtualMachine *vm;
  ~SingleActorArgument() throw() {
    if (actor) {
      HandleRefObject *ref = actor;
      if ((_InterlockedDecrement(&ref->references) & 0x3ff) == 0)
        ref->deleteThis();
    }
  }
};
extern SingleActorArgument GameScript_SingleActorArgument_ctor(const ActorPtr &,
                                         VirtualMachine *) throw();
extern BuilderFunction BSCore_CreateThreadScrapFunction_2(const SingleActorArgument &) throw();
struct ArgumentBuilder {
  BuilderFunction function;
  ArgumentBuilder(const SingleActorArgument &actor) throw()
      : function(BSCore_CreateThreadScrapFunction_2(actor)) {}
};
struct StackCallback {
  virtual ~StackCallback() throw();
  volatile long references;
};
struct CallbackPtr {
  StackCallback *ptr;
  CallbackPtr() throw() : ptr(0) {}
  ~CallbackPtr() throw() {
    StackCallback *callback = ptr;
    if (callback && !_InterlockedDecrement(&callback->references))
      delete callback;
  }
};
extern void GameVM_SendEventToObjectAndRelated(GameVM *, uint64_t, const FixedString &,
                          const ArgumentBuilder &, const EventFilter &,
                          const CallbackPtr &) throw();
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  void restore() const { etMemContextS = previous; }
};
template <class T> class BSTEventSource;
enum BSEventNotifyControl { Continue, Stop };

inline void sendEvent(DeathEventSink *sink, uint64_t handle,
                      const FixedString &name, const ArgumentBuilder &arg,
                      const EventFilter &filter) throw() {
  GameVM_SendEventToObjectAndRelated(sink->gameVM, handle, name, arg, filter, CallbackPtr());
}
// src: RTTI GameScript::BasicEventHandler and event names OnDeath, OnDying and
// OnKill
BSEventNotifyControl GameScript_BasicEventHandler_ProcessEvent_5(DeathEventSink *sink,
                                   const TESDeathEvent &event,
                                   BSTEventSource<TESDeathEvent> *) {
  MemoryContext context(18);
  if (event.dying.ptr) {
    uint64_t handle = sink->handles->methods->getHandle(
        sink->handles, event.dying.ptr->cFormType, event.dying.ptr);
    if (event.dead) {
      EventFilter filter;
      sendEvent(sink, handle, sOnDeathEventC_f,
                ArgumentBuilder(GameScript_SingleActorArgument_ctor(event.killer, sink->vm)), filter);
    } else {
      EventFilter filter;
      sendEvent(sink, handle, sOnDyingEventC_f,
                ArgumentBuilder(GameScript_SingleActorArgument_ctor(event.killer, sink->vm)), filter);
    }
  }
  if (event.dead && event.killer.ptr) {
    uint64_t handle = sink->handles->methods->getHandle(
        sink->handles, event.killer.ptr->cFormType, event.killer.ptr);
    EventFilter filter;
    sendEvent(sink, handle, sOnKillEventC_f,
              ArgumentBuilder(GameScript_SingleActorArgument_ctor(event.dying, sink->vm)), filter);
  }
  context.restore();
  return Continue;
}
}   // namespace f4m_14145acf0

// @f4 0x14145c060
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:962
namespace f4m_14145c070 {
struct FuncBase_14145c070 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145c070 {
    ~SmallBufGuard_14145c070() {}
};

struct ScrapFunc_14145c070 {
    void* storage[3];
    FuncBase_14145c070* impl;

    ScrapFunc_14145c070() : impl(0) {}
    ScrapFunc_14145c070(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145c070() : SmallBufGuard_14145c070());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145c070*>(storage);
    }
    ~ScrapFunc_14145c070() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145c070*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnLocationClearedEventC_f;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker_14145c070 {
    uint32_t prev;
    MemoryContextTracker_14145c070(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_14145c070() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_14145c070 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145c070 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145c070 {
    CallbackObj_14145c070* ptr;
    SmartPtr_14145c070() : ptr(0) {}
    ~SmartPtr_14145c070() {
        CallbackObj_14145c070* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145c070 {
    uint8_t pad00[0x1a];
    uint8_t formType;
    uint8_t pad1b[0x119];
    uint8_t cleared;
};

struct Event_14145c070 {
    Form_14145c070* form;
};

struct BasicEventHandler_14145c070 {
    uint8_t pad00[0xc8];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145c070* handlePolicy;

    uint32_t ProcessEvent(const Event_14145c070& ev, void* source);
};

// Dispatches a location cleared Papyrus event when the location flag is set.
// src: PC_PDB_2019 0x14145c070
uint32_t BasicEventHandler_14145c070::ProcessEvent(const Event_14145c070& ev, void* source) {
    (void)source;
    if (ev.form->cleared != 0) {
        MemoryContextTracker_14145c070 tracker(0x12);
        Form_14145c070* obj = ev.form;
        uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
        ScrapFunc_14145c070 filterFunc;
        ScrapFunc_14145c070 argFunc(&DAT_142ca2408, &BSScript_ZeroFunctionArguments);
        SmartPtr_14145c070 callback;
        GameVM_SendEventToObjectAndRelated(vm, handle, &sOnLocationClearedEventC_f, &argFunc, &filterFunc, &callback);
    }
    return 0;
}
}   // namespace f4m_14145c070

// @f4 0x14145c1b0
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:977
namespace f4m_14145c1c0 {
struct FuncBase_14145c1c0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145c1c0 {
    ~SmallBufGuard_14145c1c0() {}
};

struct ScrapFunc_14145c1c0 {
    void* storage[3];
    FuncBase_14145c1c0* impl;

    ScrapFunc_14145c1c0() : impl(0) {}
    ScrapFunc_14145c1c0(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145c1c0() : SmallBufGuard_14145c1c0());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145c1c0*>(storage);
    }
    ~ScrapFunc_14145c1c0() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145c1c0*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnLockStateChangedEventC_f;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker_14145c1c0 {
    uint32_t prev;
    MemoryContextTracker_14145c1c0(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_14145c1c0() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_14145c1c0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145c1c0 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145c1c0 {
    CallbackObj_14145c1c0* ptr;
    SmartPtr_14145c1c0() : ptr(0) {}
    ~SmartPtr_14145c1c0() {
        CallbackObj_14145c1c0* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145c1c0 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145c1c0 {
    Form_14145c1c0* form;
};

struct BasicEventHandler_14145c1c0 {
    uint8_t pad00[0xc0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145c1c0* handlePolicy;

    uint32_t ProcessEvent(const Event_14145c1c0& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145c1c0
uint32_t BasicEventHandler_14145c1c0::ProcessEvent(const Event_14145c1c0& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145c1c0 tracker(0x12);
    Form_14145c1c0* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145c1c0 filterFunc;
    ScrapFunc_14145c1c0 argFunc(&DAT_142ca2408, &BSScript_ZeroFunctionArguments);
    SmartPtr_14145c1c0 callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnLockStateChangedEventC_f, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145c1c0

// @f4 0x14145c2e0
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:989
namespace f4m_14145c2f0 {
class BSFixedString;
class ArgumentArray;
class EventSource;

extern __declspec(thread) uint32_t etMemContextS;
extern const void* DAT_142ca2408[];
extern BSFixedString sOnLoadEventC_f;
extern BSFixedString sOnUnloadEventC_f;

typedef bool (*ArgumentFiller)(ArgumentArray& arguments);
bool BSScript_ZeroFunctionArguments_2(ArgumentArray& arguments);
uint64_t GameScript_HandlePolicy_GetHandleForFormID(uint32_t formId);

// Base of an in-place stored callable (std::function implementation object).
struct FunctionImpl
{
    virtual void* Copy(void* where) const = 0;
    virtual void* Move(void* where) = 0;
    virtual bool Call(ArgumentArray& arguments) = 0;
    virtual const void* TargetType() const = 0;
    virtual void DeleteThis(bool deallocate) = 0;
};

struct ScrapAllocator
{
    ScrapAllocator() {}
    ScrapAllocator(const ScrapAllocator&) {}
    ~ScrapAllocator() {}
};

struct FillerImpl
{
    const void* const* vtable;
    ArgumentFiller filler;
    ScrapAllocator allocator;

    FillerImpl(ArgumentFiller f, const ScrapAllocator& a = ScrapAllocator()) :
        vtable(DAT_142ca2408), filler(f), allocator(a)
    {
    }
};

struct ArgumentFunction
{
    void* space[3];
    FunctionImpl* impl;

    void Destroy()
    {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl*>(this));
            impl = 0;
        }
    }
};

struct StackCallback
{
    virtual ~StackCallback();
    long refCount;
};

struct CallbackPointer
{
    StackCallback* object;

    void Release()
    {
        StackCallback* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            delete current;
    }
};

struct ScriptDispatcher
{
    void GameVM_SendEventToObjectAndRelated(uint64_t handle, const BSFixedString& name, const ArgumentFunction& arguments,
        const ArgumentFunction& filter, CallbackPointer& result);
};

struct Updater
{
    void GameScript_HandlePolicy_UpdatePersistence();
};

struct SavedContext
{
    uint32_t value;
};

struct ChangeEvent
{
    uint32_t formId;
    bool started;
};

struct EventHandler
{
    uint8_t pad00[0xb8];
    ScriptDispatcher* dispatcher;
    void* unkc0;
    Updater* updater;

    int GameScript_BasicEventHandler_ProcessEvent_6(const ChangeEvent& event, EventSource* source);
};

// Sends one of two script events for the form under the script memory context; the second one also
// triggers an update.
int EventHandler::GameScript_BasicEventHandler_ProcessEvent_6(const ChangeEvent& event, EventSource* source)
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x12;
    uint64_t handle = GameScript_HandlePolicy_GetHandleForFormID(event.formId);
    if (event.started) {
        ArgumentFunction arguments;
        ::new (static_cast<void*>(&arguments)) FillerImpl(BSScript_ZeroFunctionArguments_2);
        arguments.impl = reinterpret_cast<FunctionImpl*>(&arguments);
        ArgumentFunction filter;
        filter.impl = 0;
        CallbackPointer result;
        result.object = 0;
        dispatcher->GameVM_SendEventToObjectAndRelated(handle, sOnLoadEventC_f, arguments, filter, result);
        result.Release();
        arguments.Destroy();
        filter.Destroy();
    } else {
        {
            ArgumentFunction arguments;
            ::new (static_cast<void*>(&arguments)) FillerImpl(BSScript_ZeroFunctionArguments_2);
            arguments.impl = reinterpret_cast<FunctionImpl*>(&arguments);
            ArgumentFunction filter;
            filter.impl = 0;
            CallbackPointer result;
            result.object = 0;
            dispatcher->GameVM_SendEventToObjectAndRelated(handle, sOnUnloadEventC_f, arguments, filter, result);
            result.Release();
            arguments.Destroy();
            filter.Destroy();
        }
        updater->GameScript_HandlePolicy_UpdatePersistence();
    }
    etMemContextS = saved.value;
    return 0;
}
}   // namespace f4m_14145c2f0

// @f4 0x14145c4b0
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:1009
namespace f4m_14145c4c0 {
struct TESForm {
  void *methods;
  void *sourceFiles;
  unsigned formFlags;
  unsigned formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};
struct TESObjectREFRTranslationEvent {
  TESForm *reference;
  enum State { Failed, Complete, AlmostComplete } state;
};
struct HandlePolicy;
struct HandleMethods {
  void (*precedingMethods[7])();
  uint64_t (*getHandle)(const HandlePolicy *, unsigned, const TESForm *);
};
struct HandlePolicy {
  const HandleMethods *methods;
};
struct GameVM;
// Secondary event-sink subobject in GameScript::BasicEventHandler.
struct TranslationEventSink {
  void *eventSinks[22];
  GameVM *gameVM;
  void *fragmentSystem;
  HandlePolicy *handles;
};
namespace BSScript {
class Variable;
}
template <class T> class BSScrapArray;
typedef BSScrapArray<BSScript::Variable> Arguments;
namespace BSScript {
class Object;
}
struct ScriptObjectPtr {
  BSScript::Object *ptr;
};
struct FixedString {
  const char *data;
};
extern FixedString sOnTranslationFailedEventC_f, sOnTranslationCompleteEventC_f, sOnTranslationAlmostCompleteEventC_f;
extern bool BSScript_ZeroFunctionArguments_2(Arguments &);

struct ScrapHeap {
  void *ScrapHeap_Allocate(size_t, size_t);
  void ScrapHeap_Deallocate(void *);
};
struct MemoryManager {
  void MemoryManager_UpdateInitState(int *);
  ScrapHeap *MemoryManager_GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
inline ScrapHeap *currentScrapHeap() {
  if (DAT_1438cce00 != 2)
    DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
  return DAT_1438cc980.MemoryManager_GetThreadScrapHeap();
}
template <class T> class BSTThreadScrapSTLAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
  T *allocate(size_t count) {
    return static_cast<T *>(
        currentScrapHeap()->ScrapHeap_Allocate(count * sizeof(T), __alignof(T)));
  }
  void deallocate(T *ptr, size_t) { currentScrapHeap()->ScrapHeap_Deallocate(ptr); }
};
template <>
class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
};
template <class F> class ScrapFunction : public std::function<F> {
public:
  ScrapFunction() throw() {}
  ScrapFunction(F *fn) throw()
      : std::function<F>(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(),
                         fn) {}
};
typedef ScrapFunction<bool(Arguments &)> ArgumentBuilder;
typedef ScrapFunction<bool(const ScriptObjectPtr &)> EventFilter;
struct StackCallback {
  virtual ~StackCallback();
  volatile long references;
};
struct CallbackPtr {
  StackCallback *ptr;
  CallbackPtr() : ptr(0) {}
  ~CallbackPtr() throw() {
    StackCallback *callback = ptr;
    if (callback && !_InterlockedDecrement(&callback->references))
      delete callback;
  }
};
extern void GameVM_SendEventToObjectAndRelated(GameVM *, uint64_t, const FixedString &,
                          const ArgumentBuilder &, const EventFilter &,
                          const CallbackPtr &) throw();
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  void restore() const { etMemContextS = previous; }
};
template <class T> class BSTEventSource;
enum BSEventNotifyControl { Continue, Stop };

// src: RTTI GameScript::BasicEventHandler, OnTranslationFailed and
// OnTranslationComplete
BSEventNotifyControl
GameScript_BasicEventHandler_ProcessEvent_7(TranslationEventSink *sink,
              const TESObjectREFRTranslationEvent &event,
              BSTEventSource<TESObjectREFRTranslationEvent> *) {
  MemoryContext context(18);
  const uint64_t handle = sink->handles->methods->getHandle(
      sink->handles, event.reference->formType, event.reference);
  switch (event.state) {
  case TESObjectREFRTranslationEvent::Failed: {
    EventFilter filter;
    GameVM_SendEventToObjectAndRelated(sink->gameVM, handle, sOnTranslationFailedEventC_f, BSScript_ZeroFunctionArguments_2, filter,
                  CallbackPtr());
    break;
  }
  case TESObjectREFRTranslationEvent::Complete: {
    EventFilter filter;
    GameVM_SendEventToObjectAndRelated(sink->gameVM, handle, sOnTranslationCompleteEventC_f, BSScript_ZeroFunctionArguments_2, filter,
                  CallbackPtr());
    break;
  }
  case TESObjectREFRTranslationEvent::AlmostComplete: {
    EventFilter filter;
    GameVM_SendEventToObjectAndRelated(sink->gameVM, handle, sOnTranslationAlmostCompleteEventC_f, BSScript_ZeroFunctionArguments_2, filter,
                  CallbackPtr());
    break;
  }
  }
  context.restore();
  return Continue;
}
}   // namespace f4m_14145c4c0

// @f4 0x14145c740
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:1035
namespace f4m_14145c750 {
struct FuncBase_14145c750 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145c750 {
    ~SmallBufGuard_14145c750() {}
};

struct ScrapFunc_14145c750 {
    void* storage[3];
    FuncBase_14145c750* impl;

    ScrapFunc_14145c750() : impl(0) {}
    ScrapFunc_14145c750(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145c750() : SmallBufGuard_14145c750());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145c750*>(storage);
    }
    ~ScrapFunc_14145c750() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145c750*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnPlayerDialogueTargetEventC_f;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker_14145c750 {
    uint32_t prev;
    MemoryContextTracker_14145c750(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_14145c750() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_14145c750 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145c750 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145c750 {
    CallbackObj_14145c750* ptr;
    SmartPtr_14145c750() : ptr(0) {}
    ~SmartPtr_14145c750() {
        CallbackObj_14145c750* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145c750 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145c750 {
    Form_14145c750* form;
};

struct BasicEventHandler_14145c750 {
    uint8_t pad00[0xa8];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145c750* handlePolicy;

    uint32_t ProcessEvent(const Event_14145c750& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145c750
uint32_t BasicEventHandler_14145c750::ProcessEvent(const Event_14145c750& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145c750 tracker(0x12);
    Form_14145c750* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145c750 filterFunc;
    ScrapFunc_14145c750 argFunc(&DAT_142ca2408, &BSScript_ZeroFunctionArguments);
    SmartPtr_14145c750 callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnPlayerDialogueTargetEventC_f, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145c750

// @f4 0x14145c870
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:1049
namespace f4m_14145c880 {
struct FuncBase_14145c880 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc_14145c880 {
    void* storage[3];
    FuncBase_14145c880* impl;

    ScrapFunc_14145c880() : impl(0) {}
    ~ScrapFunc_14145c880() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145c880*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget_14145c880 {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg_14145c880;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint64_t sOnOpenEventC_f;
    extern uint64_t sOnCloseEventC_f;
    extern SingleArg_14145c880* GameScript_SingleObjectRefrHandleArgument_ctor(SingleArg_14145c880* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void* vm, uint64_t handle, const void* evName, const void* argFunc, const void* filterFunc, const void* callback);
}
extern ScrapFunc_14145c880 BSCore_CreateThreadScrapFunction(SingleArg_14145c880* arg);

struct MemoryContextTracker_14145c880 {
    uint32_t prev;
    MemoryContextTracker_14145c880(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_14145c880() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_14145c880 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg_14145c880 {
    uint8_t* refr;
    void* ivm;

    ~SingleArg_14145c880() {
        uint8_t* p = refr;
        if (p) {
            RefTarget_14145c880* rc = reinterpret_cast<RefTarget_14145c880*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj_14145c880 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145c880 {
    CallbackObj_14145c880* ptr;
    SmartPtr_14145c880() : ptr(0) {}
    ~SmartPtr_14145c880() {
        CallbackObj_14145c880* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct Form_14145c880 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145c880 {
    Form_14145c880* form;
    void* arg;
    uint8_t bFlag;
};

struct BasicEventHandler_14145c880 {
    uint8_t pad00[0xa0];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145c880* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    uint32_t ProcessEvent(const Event_14145c880& ev, void* source);
};

// Dispatches a Papyrus basic event with a single object handle argument.
// src: reasoned name
uint32_t BasicEventHandler_14145c880::ProcessEvent(const Event_14145c880& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145c880 tracker(0x12);
    Form_14145c880* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145c880 filterFunc;
    SingleArg_14145c880 arg;
    ScrapFunc_14145c880 argFunc = BSCore_CreateThreadScrapFunction(GameScript_SingleObjectRefrHandleArgument_ctor(&arg, &ev.arg, ivm));
    SmartPtr_14145c880 callback;
    const uint64_t* evName = ev.bFlag ? &sOnOpenEventC_f : &sOnCloseEventC_f;
    GameVM_SendEventToObjectAndRelated(vm, handle, evName, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145c880

// @f4 0x14145c9f0
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:1061
namespace f4m_14145ca00 {
struct FuncBase_14145ca00 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145ca00 {
    ~SmallBufGuard_14145ca00() {}
};

struct ScrapFunc_14145ca00 {
    void* storage[3];
    FuncBase_14145ca00* impl;

    ScrapFunc_14145ca00() : impl(0) {}
    ScrapFunc_14145ca00(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145ca00() : SmallBufGuard_14145ca00());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145ca00*>(storage);
    }
    ~ScrapFunc_14145ca00() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145ca00*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* PickPocketFailedEventC_f;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker_14145ca00 {
    uint32_t prev;
    MemoryContextTracker_14145ca00(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_14145ca00() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_14145ca00 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145ca00 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145ca00 {
    CallbackObj_14145ca00* ptr;
    SmartPtr_14145ca00() : ptr(0) {}
    ~SmartPtr_14145ca00() {
        CallbackObj_14145ca00* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145ca00 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145ca00 {
    Form_14145ca00* form;
};

struct BasicEventHandler_14145ca00 {
    uint8_t pad00[0x98];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145ca00* handlePolicy;

    uint32_t ProcessEvent(const Event_14145ca00& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145ca00
uint32_t BasicEventHandler_14145ca00::ProcessEvent(const Event_14145ca00& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145ca00 tracker(0x12);
    Form_14145ca00* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145ca00 filterFunc;
    ScrapFunc_14145ca00 argFunc(&DAT_142ca2408, &BSScript_ZeroFunctionArguments);
    SmartPtr_14145ca00 callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &PickPocketFailedEventC_f, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145ca00

// @f4 0x14145cb20
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:1073
namespace f4m_14145cb30 {
struct TESForm {
  void *methods;
  void *sourceFiles;
  unsigned formFlags;
  unsigned formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};
struct HandlePolicy;
struct HandleMethods {
  void (*precedingMethods[7])();
  uint64_t (*getHandle)(const HandlePolicy *, unsigned, const void *);
};
struct HandlePolicy {
  const HandleMethods *methods;
};
struct GameVM;
namespace BSScript {
class Variable;
}
template <class T> class BSScrapArray;
typedef BSScrapArray<BSScript::Variable> Arguments;
namespace BSScript {
class Object;
}
struct ScriptObjectPtr {
  BSScript::Object *ptr;
};
struct FixedString {
  const char *data;
};
extern FixedString sOnQuestInitEventC_f, sOnResetEventC_f;
extern bool BSScript_ZeroFunctionArguments_2(Arguments &);

struct ScrapHeap {
  void *ScrapHeap_Allocate(size_t, size_t);
  void ScrapHeap_Deallocate(void *);
};
struct MemoryManager {
  void MemoryManager_UpdateInitState(int *);
  ScrapHeap *MemoryManager_GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
inline ScrapHeap *currentScrapHeap() {
  if (DAT_1438cce00 != 2)
    DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
  return DAT_1438cc980.MemoryManager_GetThreadScrapHeap();
}
template <class T> class BSTThreadScrapSTLAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
  T *allocate(size_t count) {
    return static_cast<T *>(
        currentScrapHeap()->ScrapHeap_Allocate(count * sizeof(T), __alignof(T)));
  }
  void deallocate(T *ptr, size_t) { currentScrapHeap()->ScrapHeap_Deallocate(ptr); }
};
template <>
class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
};
template <class F> class ScrapFunction : public std::function<F> {
public:
  ScrapFunction() throw() {}
  ScrapFunction(F *fn) throw()
      : std::function<F>(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(),
                         fn) {}
};
typedef ScrapFunction<bool(Arguments &)> ArgumentBuilder;
typedef ScrapFunction<bool(const ScriptObjectPtr &)> EventFilter;
struct StackCallback {
  virtual ~StackCallback();
  volatile long references;
};
struct CallbackPtr {
  StackCallback *ptr;
  CallbackPtr() : ptr(0) {}
  ~CallbackPtr() throw() {
    StackCallback *callback = ptr;
    if (callback && !_InterlockedDecrement(&callback->references))
      delete callback;
  }
};
extern void GameVM_SendEventToObjectAndRelated(GameVM *, uint64_t, const FixedString &,
                          const ArgumentBuilder &, const EventFilter &,
                          const CallbackPtr &) throw();
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  void restore() const { etMemContextS = previous; }
};
template <class T> class BSTEventSource;
enum BSEventNotifyControl { Continue, Stop };

struct TESQuestInitEvent {
  unsigned questID;
};
struct TESQuest;
extern TESForm *TESForm_GetFormByNumericID(unsigned);
struct QuestAlias;
template <class T> struct AliasIterator {
  T *current;
  AliasIterator(T *value) : current(value) {}

  AliasIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const AliasIterator &other) const {
    return current != other.current;
  }
  T &operator*() const { return *current; }
};
template <class T> struct AliasArray : BSTArrayHeapAllocator, BSTArrayBase {
  typedef AliasIterator<T> iterator;
  T *entries() const { return static_cast<T *>(data); }
  bool empty() const { return size == 0; }
  iterator begin() const { return empty() ? 0 : entries(); }
  iterator end() const { return empty() ? 0 : entries() + size; }
};

struct TESQuest : TESForm {
  char questData[0x50];
  AliasArray<QuestAlias *> pAliasesA;
  char journalData[0x6d];
  unsigned char initFlags;
  char storyData[0x1d2];
  void *pStartEventData;
};
struct VirtualMachine;
struct VirtualMethods {
  void (*other[33])();
  void (*reset)(VirtualMachine *, uint64_t);
};
struct VirtualMachine {
  VirtualMethods *methods;
};
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(E const &, BSTEventSource<E> *) = 0;
};
struct EarlierQuestSinks {
  virtual ~EarlierQuestSinks();
  char sinks[352];
};
namespace GameScript {
class BasicEventHandler : public EarlierQuestSinks,
                          public BSTEventSink<TESQuestInitEvent> {
public:
  void *otherSinks[17];
  GameVM *rGameVM;
  void *rFragmentSystem;
  HandlePolicy *rHandlePolicy;
  void *rObjectBindPolicy;
  VirtualMachine *pVM;
  virtual BSEventNotifyControl
  ProcessEvent(TESQuestInitEvent const &, BSTEventSource<TESQuestInitEvent> *);
};
} // namespace GameScript
struct AliasCallback {
  GameScript::BasicEventHandler *handler;
  bool &reset;
};
extern int lambda_2311f1ee_op_call(const AliasCallback *, QuestAlias *);
extern void GameScript_TranslateAndDispatchStoryEvent(uint64_t, void *, VirtualMachine *);
// src: PC_PDB_2019 0x14145cb30
BSEventNotifyControl GameScript::BasicEventHandler::ProcessEvent(
    TESQuestInitEvent const &arEvt, BSTEventSource<TESQuestInitEvent> *) {
  MemoryContext context(18);
  TESForm *form = TESForm_GetFormByNumericID(arEvt.questID);
  if (form && form->formType == 80) {
    TESQuest *quest = static_cast<TESQuest *>(form);
    uint64_t handle =
        rHandlePolicy->methods->getHandle(rHandlePolicy, 80, quest);
    bool breset = !(quest->initFlags & 1);
    if (breset) {
      pVM->methods->reset(pVM, handle);
      for (auto iter = quest->pAliasesA.begin(), last = quest->pAliasesA.end();
           iter != last; ++iter) {
        uint64_t alias =
            rHandlePolicy->methods->getHandle(rHandlePolicy, 160, *iter);
        pVM->methods->reset(pVM, alias);
      }
    }
    {
      EventFilter filter;
      ArgumentBuilder builder(BSScript_ZeroFunctionArguments_2);
      GameVM_SendEventToObjectAndRelated(rGameVM, handle, sOnQuestInitEventC_f, builder, filter,
                    CallbackPtr());
    }
    if (breset) {
      EventFilter filter;
      ArgumentBuilder builder(BSScript_ZeroFunctionArguments_2);
      GameVM_SendEventToObjectAndRelated(rGameVM, handle, sOnResetEventC_f, builder, filter,
                    CallbackPtr());
    }
    AliasCallback callback = {this, breset};
    for (auto iter = quest->pAliasesA.begin(), last = quest->pAliasesA.end();
         iter != last; ++iter)
      if (lambda_2311f1ee_op_call(&callback, *iter) != 1)
        break;
    if (quest->pStartEventData)
      GameScript_TranslateAndDispatchStoryEvent(handle, quest->pStartEventData, pVM);
  }
  context.restore();
  return Continue;
}
}   // namespace f4m_14145cb30

// @f4 0x14145ce50
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:1122
namespace f4m_14145ce60 {
struct FuncBase_14145ce60 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145ce60 {
    ~SmallBufGuard_14145ce60() {}
};

struct ScrapFunc_14145ce60 {
    void* storage[3];
    FuncBase_14145ce60* impl;

    ScrapFunc_14145ce60() : impl(0) {}
    ScrapFunc_14145ce60(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145ce60() : SmallBufGuard_14145ce60());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145ce60*>(storage);
    }
    ~ScrapFunc_14145ce60() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145ce60*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnResetEventC_f;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker_14145ce60 {
    uint32_t prev;
    MemoryContextTracker_14145ce60(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_14145ce60() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_14145ce60 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145ce60 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145ce60 {
    CallbackObj_14145ce60* ptr;
    SmartPtr_14145ce60() : ptr(0) {}
    ~SmartPtr_14145ce60() {
        CallbackObj_14145ce60* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct IVM_14145ce60 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void OnReset(uint64_t handle) = 0;
};

struct Form_14145ce60 {
    uint8_t pad00[0x10];
    uint32_t flags;
    uint8_t pad14[6];
    uint8_t formType;
    bool IsDeleted() const { return (flags >> 5) & 1; }
};

struct Event_14145ce60 {
    Form_14145ce60* form;
};

struct BasicEventHandler_14145ce60 {
    uint8_t pad00[0x88];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145ce60* handlePolicy;
    uint8_t pad_ivm[0x8];
    IVM_14145ce60* ivm;

    uint32_t ProcessEvent(const Event_14145ce60& ev, void* source);
};

// Notifies the VM and dispatches a reset Papyrus event for non-deleted forms.
// src: PC_PDB_2019 0x14145ce60
uint32_t BasicEventHandler_14145ce60::ProcessEvent(const Event_14145ce60& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145ce60 tracker(0x12);
    Form_14145ce60* obj = ev.form;
    if (!obj->IsDeleted()) {
        uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
        ivm->OnReset(handle);
        ScrapFunc_14145ce60 filterFunc;
        ScrapFunc_14145ce60 argFunc(&DAT_142ca2408, &BSScript_ZeroFunctionArguments);
        SmartPtr_14145ce60 callback;
        GameVM_SendEventToObjectAndRelated(vm, handle, &sOnResetEventC_f, &argFunc, &filterFunc, &callback);
    }
    return 0;
}
}   // namespace f4m_14145ce60

// @f4 0x14145cfb0
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:1143
namespace f4m_14145cfc0 {
extern __declspec(thread) uint32_t etMemContextS;

struct Unknown14145cfc0ContextScope {
    Unknown14145cfc0ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown14145cfc0ContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The callable held by an Unknown14145cfc0Function; slot 4 destroys it.
class Unknown14145cfc0Callable {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20(bool deallocate);
};

// A function object with small inline storage; the callable lives in the storage or on the heap.
struct Unknown14145cfc0Function {
    ~Unknown14145cfc0Function()
    {
        if (unk18) {
            unk18->Unk20(unk18 != reinterpret_cast<Unknown14145cfc0Callable*>(this));
            unk18 = nullptr;
        }
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Unknown14145cfc0Callable* unk18;
};

struct Unknown14145cfc0EmptyFunction : Unknown14145cfc0Function {
    Unknown14145cfc0EmptyFunction() { unk18 = nullptr; }
};

class Unknown14145cfc0Counted {
public:
    virtual void Unk00();
    virtual void Unk08();

    uint32_t unk08;

    void Release()
    {
        uint32_t count = _InterlockedExchangeAdd(reinterpret_cast<long*>(&unk08), -1) - 1;
        if (!(count & 0x3ff)) {
            Unk08();
        }
    }
};

class Unknown14145cfc0ObjectBase {
public:
    virtual ~Unknown14145cfc0ObjectBase();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class Unknown14145cfc0Object : public Unknown14145cfc0ObjectBase, public Unknown14145cfc0Counted {
};

struct Unknown14145cfc0ObjectPtr {
    ~Unknown14145cfc0ObjectPtr()
    {
        if (unk00) {
            static_cast<Unknown14145cfc0Counted*>(unk00)->Release();
        }
    }

    Unknown14145cfc0Object* unk00;
    uint64_t unk08;
};

class Unknown14145cfc0Result {
public:
    virtual ~Unknown14145cfc0Result();

    uint32_t unk08;
};

struct Unknown14145cfc0ResultPtr {
    Unknown14145cfc0ResultPtr() : unk00(nullptr) {}
    ~Unknown14145cfc0ResultPtr()
    {
        Unknown14145cfc0Result* result = unk00;
        if (result && !_InterlockedDecrement(reinterpret_cast<long*>(&result->unk08))) {
            delete result;
        }
    }

    Unknown14145cfc0Result* unk00;
};

struct Unknown14145cfc0Arg {
    uint64_t unk00;
    uint32_t unk08;
    uint16_t unk0C;
};

class Unknown14145cfc0Type;
class Unknown14145cfc0Source;
class Unknown14145cfc0Handler;
class Unknown145adf4c8;
extern Unknown145adf4c8 sOnSellEventC_f;

Unknown14145cfc0Type* GameScript_HandlePolicy_GetHandleForInventoryID(uint16_t kind, uint32_t id);
Unknown14145cfc0ObjectPtr* GameScript_SingleActorArgument_ctor(Unknown14145cfc0ObjectPtr* result, Unknown14145cfc0Arg* arg, Unknown14145cfc0Source* source);
void BSCore_CreateThreadScrapFunction_2(Unknown14145cfc0Function* function, Unknown14145cfc0ObjectPtr* object);
void GameVM_SendEventToObjectAndRelated(Unknown14145cfc0Handler* handler, Unknown14145cfc0Type* type, Unknown145adf4c8* name, Unknown14145cfc0Function* function, Unknown14145cfc0Function* callback, Unknown14145cfc0ResultPtr* result);

class Unknown14145cfc0 {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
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
    uint64_t unk70;
    uint64_t unk78;
    Unknown14145cfc0Handler* unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    Unknown14145cfc0Source* unkA0;

    uint32_t GameScript_BasicEventHandler_ProcessEvent_8(Unknown14145cfc0Arg* arg);
};

uint32_t Unknown14145cfc0::GameScript_BasicEventHandler_ProcessEvent_8(Unknown14145cfc0Arg* arg)
{
    Unknown14145cfc0ContextScope context(0x12);
    Unknown14145cfc0Type* type = GameScript_HandlePolicy_GetHandleForInventoryID(arg->unk0C, arg->unk08);
    Unknown14145cfc0EmptyFunction callback;
    Unknown14145cfc0ObjectPtr object;
    Unknown14145cfc0Function function;
    BSCore_CreateThreadScrapFunction_2(&function, GameScript_SingleActorArgument_ctor(&object, arg, unkA0));
    Unknown14145cfc0ResultPtr result;
    GameVM_SendEventToObjectAndRelated(unk80, type, &sOnSellEventC_f, &function, &callback, &result);
    return 0;
}
}   // namespace f4m_14145cfc0

// @f4 0x14145d290
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:1188
namespace f4m_14145d2a0 {
struct FuncBase_14145d2a0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct SmallBufGuard_14145d2a0 {
    ~SmallBufGuard_14145d2a0() {}
};

struct ScrapFunc_14145d2a0 {
    void* storage[3];
    FuncBase_14145d2a0* impl;

    ScrapFunc_14145d2a0() : impl(0) {}
    ScrapFunc_14145d2a0(void* vt, void* fn) {
        if (sizeof(void*) * 4 <= sizeof(storage)) {
            (void)(fn ? SmallBufGuard_14145d2a0() : SmallBufGuard_14145d2a0());
        }
        storage[0] = vt;
        storage[1] = fn;
        impl = reinterpret_cast<FuncBase_14145d2a0*>(storage);
    }
    ~ScrapFunc_14145d2a0() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145d2a0*>(storage));
            impl = 0;
        }
    }
};

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnRaceSwitchCompleteEventC_f;
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
    extern uint8_t DAT_142ca2408;
    extern uint8_t BSScript_ZeroFunctionArguments;
}

struct MemoryContextTracker_14145d2a0 {
    uint32_t prev;
    MemoryContextTracker_14145d2a0(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_14145d2a0() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_14145d2a0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct CallbackObj_14145d2a0 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145d2a0 {
    CallbackObj_14145d2a0* ptr;
    SmartPtr_14145d2a0() : ptr(0) {}
    ~SmartPtr_14145d2a0() {
        CallbackObj_14145d2a0* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145d2a0 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145d2a0 {
    Form_14145d2a0* form;
};

struct BasicEventHandler_14145d2a0 {
    uint8_t pad00[0x70];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145d2a0* handlePolicy;

    uint32_t ProcessEvent(const Event_14145d2a0& ev, void* source);
};

// Dispatches a Papyrus basic event with a zero-argument functor.
// src: PC_PDB_2019 0x14145d2a0
uint32_t BasicEventHandler_14145d2a0::ProcessEvent(const Event_14145d2a0& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145d2a0 tracker(0x12);
    Form_14145d2a0* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145d2a0 filterFunc;
    ScrapFunc_14145d2a0 argFunc(&DAT_142ca2408, &BSScript_ZeroFunctionArguments);
    SmartPtr_14145d2a0 callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnRaceSwitchCompleteEventC_f, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145d2a0

// @f4 0x14145d650
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:1260
namespace f4m_14145d660 {
struct FuncBase_14145d660 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc_14145d660 {
    void* storage[3];
    FuncBase_14145d660* impl;

    ScrapFunc_14145d660() : impl(0) {}
    ~ScrapFunc_14145d660() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145d660*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget_14145d660 {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg_14145d660;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnTriggerEnterEventC_f;
    extern SingleArg_14145d660* GameScript_SingleObjectRefrHandleArgument_ctor(SingleArg_14145d660* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc_14145d660 BSCore_CreateThreadScrapFunction(SingleArg_14145d660* arg);

// src: reasoned name
struct MemoryContextTracker_14145d660 {
    uint32_t prev;
    MemoryContextTracker_14145d660(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_14145d660() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_14145d660 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg_14145d660 {
    uint8_t* refr;
    void* ivm;

    ~SingleArg_14145d660() {
        uint8_t* p = refr;
        if (p) {
            RefTarget_14145d660* rc = reinterpret_cast<RefTarget_14145d660*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj_14145d660 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145d660 {
    CallbackObj_14145d660* ptr;
    SmartPtr_14145d660() : ptr(0) {}
    ~SmartPtr_14145d660() {
        CallbackObj_14145d660* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145d660 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145d660 {
    Form_14145d660* form;
    void* arg;
};
struct BasicEventHandler_14145d660 {
    uint8_t pad00[0x60];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145d660* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x14145d660
    uint32_t ProcessEvent(const Event_14145d660& ev, void* source);
};

// src: PC_PDB_2019 0x14145d660
uint32_t BasicEventHandler_14145d660::ProcessEvent(const Event_14145d660& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145d660 tracker(0x12);
    Form_14145d660* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145d660 filterFunc;
    SingleArg_14145d660 arg;
    ScrapFunc_14145d660 argFunc = BSCore_CreateThreadScrapFunction(GameScript_SingleObjectRefrHandleArgument_ctor(&arg, &ev.arg, ivm));
    SmartPtr_14145d660 callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnTriggerEnterEventC_f, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145d660

// @f4 0x14145d7b0
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:1272
namespace f4m_14145d7c0 {
struct FuncBase_14145d7c0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Delete_this(bool dealloc) = 0;
};

struct ScrapFunc_14145d7c0 {
    void* storage[3];
    FuncBase_14145d7c0* impl;

    ScrapFunc_14145d7c0() : impl(0) {}
    ~ScrapFunc_14145d7c0() {
        if (impl) {
            impl->Delete_this(impl != reinterpret_cast<FuncBase_14145d7c0*>(storage));
            impl = 0;
        }
    }
};

struct RefTarget_14145d7c0 {
    virtual void v0() = 0;
    virtual void DeleteThis() = 0;
    volatile long refCount;
};

struct SingleArg_14145d7c0;

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern void* sOnTriggerLeaveEventC_f;
    extern SingleArg_14145d7c0* GameScript_SingleObjectRefrHandleArgument_ctor(SingleArg_14145d7c0* self, const void* ev, void* ivm);
    extern void GameVM_SendEventToObjectAndRelated(void*, uint64_t, const void*, const void*, const void*, const void*);
}
extern ScrapFunc_14145d7c0 BSCore_CreateThreadScrapFunction(SingleArg_14145d7c0* arg);

// src: reasoned name
struct MemoryContextTracker_14145d7c0 {
    uint32_t prev;
    MemoryContextTracker_14145d7c0(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemoryContextTracker_14145d7c0() {
        etMemContextS = prev;
    }
};

struct HandlePolicy_14145d7c0 {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* obj) = 0;
};

struct SingleArg_14145d7c0 {
    uint8_t* refr;
    void* ivm;

    ~SingleArg_14145d7c0() {
        uint8_t* p = refr;
        if (p) {
            RefTarget_14145d7c0* rc = reinterpret_cast<RefTarget_14145d7c0*>(p + 0x20);
            if ((_InterlockedDecrement(&rc->refCount) & 0x3ff) == 0) {
                rc->DeleteThis();
            }
        }
    }
};

struct CallbackObj_14145d7c0 {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct SmartPtr_14145d7c0 {
    CallbackObj_14145d7c0* ptr;
    SmartPtr_14145d7c0() : ptr(0) {}
    ~SmartPtr_14145d7c0() {
        CallbackObj_14145d7c0* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
        }
    }
};

struct Form_14145d7c0 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct Event_14145d7c0 {
    Form_14145d7c0* form;
    void* arg;
};
struct BasicEventHandler_14145d7c0 {
    uint8_t pad00[0x58];
    void* vm;
    uint8_t pad_pol[0x8];
    HandlePolicy_14145d7c0* handlePolicy;
    uint8_t pad_ivm[0x8];
    void* ivm;

    // Dispatches a Papyrus basic event with a single argument functor.
    // src: PC_PDB_2019 0x14145d7c0
    uint32_t ProcessEvent(const Event_14145d7c0& ev, void* source);
};

// src: PC_PDB_2019 0x14145d7c0
uint32_t BasicEventHandler_14145d7c0::ProcessEvent(const Event_14145d7c0& ev, void* source) {
    (void)source;
    MemoryContextTracker_14145d7c0 tracker(0x12);
    Form_14145d7c0* obj = ev.form;
    uint64_t handle = handlePolicy->GetHandleForObject(obj->formType, obj);
    ScrapFunc_14145d7c0 filterFunc;
    SingleArg_14145d7c0 arg;
    ScrapFunc_14145d7c0 argFunc = BSCore_CreateThreadScrapFunction(GameScript_SingleObjectRefrHandleArgument_ctor(&arg, &ev.arg, ivm));
    SmartPtr_14145d7c0 callback;
    GameVM_SendEventToObjectAndRelated(vm, handle, &sOnTriggerLeaveEventC_f, &argFunc, &filterFunc, &callback);
    return 0;
}
}   // namespace f4m_14145d7c0

// @f4 0x14145d910
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:1284
namespace f4m_14145d920 {
typedef unsigned __int64 VMHandle;
enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSource;
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &, BSTEventSource<E> *);
};
class BSFixedString;
class GameVM;
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
};
struct RefCountBase {
  virtual ~RefCountBase();
  virtual void DeleteThis();
  long refs;
};
class TESObjectREFR : public TESForm {
public:
  char formLinks[5];
  RefCountBase handleRef;
};
template <class T> class NiPointer {
public:
  T *ptr;
};
namespace BSScript {
class Object;
class Variable;
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor();
  long refs;
  unsigned DecRefCount() { return _InterlockedDecrement(&refs); }
};
} // namespace BSScript
template <class T> class BSScrapArray;
template <class T> class ScriptPointer {
  T *ptr;
  static void ReleaseIfSet(T *p) {
    if (p && p->DecRefCount() == 0)
      delete p;
  }

public:
  ScriptPointer() : ptr(0) {}
  ~ScriptPointer() { ReleaseIfSet(ptr); }
};
namespace GameScript {
class SingleObjectRefrHandleArgument;
}
using GameScript::SingleObjectRefrHandleArgument;
typedef std::function<bool(BSScrapArray<BSScript::Variable> &)> ArgFunction;
extern ArgFunction BSCore_CreateThreadScrapFunction(SingleObjectRefrHandleArgument &&);
struct Arguments {
  ArgFunction fn;
  Arguments(SingleObjectRefrHandleArgument &&a)
      : fn(BSCore_CreateThreadScrapFunction(static_cast<SingleObjectRefrHandleArgument &&>(a))) {}
};
struct Filter {
  std::function<bool(const ScriptPointer<BSScript::Object> &)> fn;
};
typedef ScriptPointer<BSScript::IStackCallbackFunctor> Callback;
namespace BSScript {
class IVirtualMachine;
} // namespace BSScript
using BSScript::IVirtualMachine;
struct HandlePolicy {
  void **methods;
  VMHandle GetHandle(unsigned type, const TESForm *form) {
    typedef VMHandle (*Get)(HandlePolicy *, unsigned, const TESForm *);
    return reinterpret_cast<Get>(methods[7])(this, type, form);
  }
};
namespace GameScript {
class SingleObjectRefrHandleArgument {
public:
  TESObjectREFR *object;
  IVirtualMachine *vm;
  SingleObjectRefrHandleArgument(const NiPointer<TESObjectREFR> &,
                                 IVirtualMachine &);
  ~SingleObjectRefrHandleArgument() {
    if (object) {
      RefCountBase *base = &object->handleRef;
      long count = _InterlockedExchangeAdd(&base->refs, -1) - 1;
      if ((count & 0x3ff) == 0)
        base->DeleteThis();
    }
  }
};
} // namespace GameScript

extern void GameVM_SendEventToObjectAndRelated(const GameVM *, VMHandle, const BSFixedString &,
                          const Arguments &, const Filter &, const Callback &);
extern void GameScript_HandlePolicy_UpdatePersistence(void *self);
extern BSFixedString sOnWorkshopObjectDestroyedEventC_f;
extern __declspec(thread) unsigned etMemContextS;

struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(etMemContextS) { etMemContextS = 18; }
  ~ScriptContext() { etMemContextS = previous; }
};

namespace Workshop {
struct ItemDestroyedEvent;
struct ItemMovedEvent;
struct ItemRepairedEvent;
struct ItemGrabbedEvent;
struct PowerOffEvent;
struct PowerOnEvent;
struct ItemPlacedEvent {
  NiPointer<TESObjectREFR> workshop, item;
};
struct ItemDestroyedEvent {
  NiPointer<TESObjectREFR> workshop, item;
};
} // namespace Workshop
struct PriorEventSinks {
  virtual ~PriorEventSinks();
  char sinks[416];
};
namespace GameScript {
class BasicEventHandler : public PriorEventSinks,
                          public BSTEventSink<Workshop::ItemDestroyedEvent>,
                          public BSTEventSink<Workshop::ItemMovedEvent>,
                          public BSTEventSink<Workshop::ItemPlacedEvent>,
                          public BSTEventSink<Workshop::ItemRepairedEvent>,
                          public BSTEventSink<Workshop::ItemGrabbedEvent>,
                          public BSTEventSink<Workshop::PowerOffEvent>,
                          public BSTEventSink<Workshop::PowerOnEvent> {
  void *transferAndModeSinks[2];
  char singleton;
  GameVM &rGameVM;
  void *rFragmentSystem;
  HandlePolicy &rHandlePolicy;
  void *rObjectBindPolicy;
  IVirtualMachine *pVM;

public:
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemDestroyedEvent &arEvt,
               BSTEventSource<Workshop::ItemDestroyedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemMovedEvent &arEvt,
               BSTEventSource<Workshop::ItemMovedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemPlacedEvent &arEvt,
               BSTEventSource<Workshop::ItemPlacedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemRepairedEvent &arEvt,
               BSTEventSource<Workshop::ItemRepairedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemGrabbedEvent &arEvt,
               BSTEventSource<Workshop::ItemGrabbedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOffEvent &arEvt,
               BSTEventSource<Workshop::PowerOffEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOnEvent &arEvt,
               BSTEventSource<Workshop::PowerOnEvent> *);
};

// src: PC_PDB_2019 0x14145d920
BSEventNotifyControl
BasicEventHandler::ProcessEvent(const Workshop::ItemDestroyedEvent &arEvt,
                                BSTEventSource<Workshop::ItemDestroyedEvent> *) {
  ScriptContext context;
  if (arEvt.workshop.ptr) {
    VMHandle workshop = rHandlePolicy.GetHandle(arEvt.workshop.ptr->formType,
                                                arEvt.workshop.ptr);
    {
      Filter filter;
      GameVM_SendEventToObjectAndRelated(&rGameVM, workshop, sOnWorkshopObjectDestroyedEventC_f,
                    SingleObjectRefrHandleArgument(arEvt.item, *pVM), filter,
                    Callback());
    }
    VMHandle item =
        rHandlePolicy.GetHandle(arEvt.item.ptr->formType, arEvt.item.ptr);
    {
      Filter filter;
      GameVM_SendEventToObjectAndRelated(&rGameVM, item, sOnWorkshopObjectDestroyedEventC_f,
                    SingleObjectRefrHandleArgument(arEvt.workshop, *pVM),
                    filter, Callback());
    }
    GameScript_HandlePolicy_UpdatePersistence(&rHandlePolicy);
  }
  return kContinue;
}
} // namespace GameScript
}   // namespace f4m_14145d920

// @f4 0x14145db60
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:1305
namespace f4m_14145db70 {
typedef unsigned __int64 VMHandle;
enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSource;
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &, BSTEventSource<E> *);
};
class BSFixedString;
class GameVM;
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
};
struct RefCountBase {
  virtual ~RefCountBase();
  virtual void DeleteThis();
  long refs;
};
class TESObjectREFR : public TESForm {
public:
  char formLinks[5];
  RefCountBase handleRef;
};
template <class T> class NiPointer {
public:
  T *ptr;
};
namespace BSScript {
class Object;
class Variable;
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor();
  long refs;
  unsigned DecRefCount() { return _InterlockedDecrement(&refs); }
};
} // namespace BSScript
template <class T> class BSScrapArray;
template <class T> class ScriptPointer {
  T *ptr;
  static void ReleaseIfSet(T *p) {
    if (p && p->DecRefCount() == 0)
      delete p;
  }

public:
  ScriptPointer() : ptr(0) {}
  ~ScriptPointer() { ReleaseIfSet(ptr); }
};
namespace GameScript {
class SingleObjectRefrHandleArgument;
}
using GameScript::SingleObjectRefrHandleArgument;
typedef std::function<bool(BSScrapArray<BSScript::Variable> &)> ArgFunction;
extern ArgFunction BSCore_CreateThreadScrapFunction(SingleObjectRefrHandleArgument &&);
struct Arguments {
  ArgFunction fn;
  Arguments(SingleObjectRefrHandleArgument &&a)
      : fn(BSCore_CreateThreadScrapFunction(static_cast<SingleObjectRefrHandleArgument &&>(a))) {}
};
struct Filter {
  std::function<bool(const ScriptPointer<BSScript::Object> &)> fn;
};
typedef ScriptPointer<BSScript::IStackCallbackFunctor> Callback;
namespace BSScript {
class IVirtualMachine;
} // namespace BSScript
using BSScript::IVirtualMachine;
struct HandlePolicy {
  void **methods;
  VMHandle GetHandle(unsigned type, const TESForm *form) {
    typedef VMHandle (*Get)(HandlePolicy *, unsigned, const TESForm *);
    return reinterpret_cast<Get>(methods[7])(this, type, form);
  }
};
namespace GameScript {
class SingleObjectRefrHandleArgument {
public:
  TESObjectREFR *object;
  IVirtualMachine *vm;
  SingleObjectRefrHandleArgument(const NiPointer<TESObjectREFR> &,
                                 IVirtualMachine &);
  ~SingleObjectRefrHandleArgument() {
    if (object) {
      RefCountBase *base = &object->handleRef;
      long count = _InterlockedExchangeAdd(&base->refs, -1) - 1;
      if ((count & 0x3ff) == 0)
        base->DeleteThis();
    }
  }
};
} // namespace GameScript

extern void GameVM_SendEventToObjectAndRelated(const GameVM *, VMHandle, const BSFixedString &,
                          const Arguments &, const Filter &, const Callback &);
extern BSFixedString sOnWorkshopObjectMovedEventC_f;
extern __declspec(thread) unsigned etMemContextS;

struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(etMemContextS) { etMemContextS = 18; }
  ~ScriptContext() { etMemContextS = previous; }
};

namespace Workshop {
struct ItemDestroyedEvent;
struct ItemPlacedEvent;
struct ItemRepairedEvent;
struct ItemGrabbedEvent;
struct PowerOffEvent;
struct PowerOnEvent;
struct ItemMovedEvent {
  NiPointer<TESObjectREFR> workshop, item;
};
} // namespace Workshop
struct PriorEventSinks {
  virtual ~PriorEventSinks();
  char sinks[416];
};
namespace GameScript {
class BasicEventHandler : public PriorEventSinks,
                          public BSTEventSink<Workshop::ItemDestroyedEvent>,
                          public BSTEventSink<Workshop::ItemMovedEvent>,
                          public BSTEventSink<Workshop::ItemPlacedEvent>,
                          public BSTEventSink<Workshop::ItemRepairedEvent>,
                          public BSTEventSink<Workshop::ItemGrabbedEvent>,
                          public BSTEventSink<Workshop::PowerOffEvent>,
                          public BSTEventSink<Workshop::PowerOnEvent> {
  void *transferAndModeSinks[2];
  char singleton;
  GameVM &rGameVM;
  void *rFragmentSystem;
  HandlePolicy &rHandlePolicy;
  void *rObjectBindPolicy;
  IVirtualMachine *pVM;

public:
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemDestroyedEvent &arEvt,
               BSTEventSource<Workshop::ItemDestroyedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemMovedEvent &arEvt,
               BSTEventSource<Workshop::ItemMovedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemPlacedEvent &arEvt,
               BSTEventSource<Workshop::ItemPlacedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemRepairedEvent &arEvt,
               BSTEventSource<Workshop::ItemRepairedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemGrabbedEvent &arEvt,
               BSTEventSource<Workshop::ItemGrabbedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOffEvent &arEvt,
               BSTEventSource<Workshop::PowerOffEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOnEvent &arEvt,
               BSTEventSource<Workshop::PowerOnEvent> *);
};

// src: PC_PDB_2019 0x14145db70
BSEventNotifyControl
BasicEventHandler::ProcessEvent(const Workshop::ItemMovedEvent &arEvt,
                                BSTEventSource<Workshop::ItemMovedEvent> *) {
  ScriptContext context;
  if (arEvt.workshop.ptr) {
    VMHandle workshop = rHandlePolicy.GetHandle(arEvt.workshop.ptr->formType,
                                                arEvt.workshop.ptr);
    {
      Filter filter;
      GameVM_SendEventToObjectAndRelated(&rGameVM, workshop, sOnWorkshopObjectMovedEventC_f,
                    SingleObjectRefrHandleArgument(arEvt.item, *pVM), filter,
                    Callback());
    }
    VMHandle item =
        rHandlePolicy.GetHandle(arEvt.item.ptr->formType, arEvt.item.ptr);
    {
      Filter filter;
      GameVM_SendEventToObjectAndRelated(&rGameVM, item, sOnWorkshopObjectMovedEventC_f,
                    SingleObjectRefrHandleArgument(arEvt.workshop, *pVM),
                    filter, Callback());
    }
  }
  return kContinue;
}
} // namespace GameScript
}   // namespace f4m_14145db70

// @f4 0x14145dda0
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:1324
namespace f4m_14145ddb0 {
typedef unsigned __int64 VMHandle;
enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSource;
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &, BSTEventSource<E> *);
};
class BSFixedString;
class GameVM;
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
};
struct RefCountBase {
  virtual ~RefCountBase();
  virtual void DeleteThis();
  long refs;
};
class TESObjectREFR : public TESForm {
public:
  char formLinks[5];
  RefCountBase handleRef;
};
template <class T> class NiPointer {
public:
  T *ptr;
};
namespace BSScript {
class Object;
class Variable;
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor();
  long refs;
  unsigned DecRefCount() { return _InterlockedDecrement(&refs); }
};
} // namespace BSScript
template <class T> class BSScrapArray;
template <class T> class ScriptPointer {
  T *ptr;
  static void ReleaseIfSet(T *p) {
    if (p && p->DecRefCount() == 0)
      delete p;
  }

public:
  ScriptPointer() : ptr(0) {}
  ~ScriptPointer() { ReleaseIfSet(ptr); }
};
namespace GameScript {
class SingleObjectRefrHandleArgument;
}
using GameScript::SingleObjectRefrHandleArgument;
typedef std::function<bool(BSScrapArray<BSScript::Variable> &)> ArgFunction;
extern ArgFunction BSCore_CreateThreadScrapFunction(SingleObjectRefrHandleArgument &&);
struct Arguments {
  ArgFunction fn;
  Arguments(SingleObjectRefrHandleArgument &&a)
      : fn(BSCore_CreateThreadScrapFunction(static_cast<SingleObjectRefrHandleArgument &&>(a))) {}
};
struct Filter {
  std::function<bool(const ScriptPointer<BSScript::Object> &)> fn;
};
typedef ScriptPointer<BSScript::IStackCallbackFunctor> Callback;
namespace BSScript {
class IVirtualMachine;
} // namespace BSScript
using BSScript::IVirtualMachine;
struct HandlePolicy {
  void **methods;
  VMHandle GetHandle(unsigned type, const TESForm *form) {
    typedef VMHandle (*Get)(HandlePolicy *, unsigned, const TESForm *);
    return reinterpret_cast<Get>(methods[7])(this, type, form);
  }
};
namespace GameScript {
class SingleObjectRefrHandleArgument {
public:
  TESObjectREFR *object;
  IVirtualMachine *vm;
  SingleObjectRefrHandleArgument(const NiPointer<TESObjectREFR> &,
                                 IVirtualMachine &);
  ~SingleObjectRefrHandleArgument() {
    if (object) {
      RefCountBase *base = &object->handleRef;
      long count = _InterlockedExchangeAdd(&base->refs, -1) - 1;
      if ((count & 0x3ff) == 0)
        base->DeleteThis();
    }
  }
};
} // namespace GameScript

extern void GameVM_SendEventToObjectAndRelated(const GameVM *, VMHandle, const BSFixedString &,
                          const Arguments &, const Filter &, const Callback &);
extern BSFixedString sOnWorkshopObjectPlacedEventC_f;
extern __declspec(thread) unsigned etMemContextS;

struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(etMemContextS) { etMemContextS = 18; }
  ~ScriptContext() { etMemContextS = previous; }
};

namespace Workshop {
struct ItemDestroyedEvent;
struct ItemMovedEvent;
struct ItemRepairedEvent;
struct ItemGrabbedEvent;
struct PowerOffEvent;
struct PowerOnEvent;
struct ItemPlacedEvent {
  NiPointer<TESObjectREFR> workshop, item;
};
} // namespace Workshop
struct PriorEventSinks {
  virtual ~PriorEventSinks();
  char sinks[416];
};
namespace GameScript {
class BasicEventHandler : public PriorEventSinks,
                          public BSTEventSink<Workshop::ItemDestroyedEvent>,
                          public BSTEventSink<Workshop::ItemMovedEvent>,
                          public BSTEventSink<Workshop::ItemPlacedEvent>,
                          public BSTEventSink<Workshop::ItemRepairedEvent>,
                          public BSTEventSink<Workshop::ItemGrabbedEvent>,
                          public BSTEventSink<Workshop::PowerOffEvent>,
                          public BSTEventSink<Workshop::PowerOnEvent> {
  void *transferAndModeSinks[2];
  char singleton;
  GameVM &rGameVM;
  void *rFragmentSystem;
  HandlePolicy &rHandlePolicy;
  void *rObjectBindPolicy;
  IVirtualMachine *pVM;

public:
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemDestroyedEvent &arEvt,
               BSTEventSource<Workshop::ItemDestroyedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemMovedEvent &arEvt,
               BSTEventSource<Workshop::ItemMovedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemPlacedEvent &arEvt,
               BSTEventSource<Workshop::ItemPlacedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemRepairedEvent &arEvt,
               BSTEventSource<Workshop::ItemRepairedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemGrabbedEvent &arEvt,
               BSTEventSource<Workshop::ItemGrabbedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOffEvent &arEvt,
               BSTEventSource<Workshop::PowerOffEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOnEvent &arEvt,
               BSTEventSource<Workshop::PowerOnEvent> *);
};

// src: PC_PDB_2019 0x14145ddb0
BSEventNotifyControl
BasicEventHandler::ProcessEvent(const Workshop::ItemPlacedEvent &arEvt,
                                BSTEventSource<Workshop::ItemPlacedEvent> *) {
  ScriptContext context;
  if (arEvt.workshop.ptr) {
    VMHandle workshop = rHandlePolicy.GetHandle(arEvt.workshop.ptr->formType,
                                                arEvt.workshop.ptr);
    {
      Filter filter;
      GameVM_SendEventToObjectAndRelated(&rGameVM, workshop, sOnWorkshopObjectPlacedEventC_f,
                    SingleObjectRefrHandleArgument(arEvt.item, *pVM), filter,
                    Callback());
    }
    VMHandle item =
        rHandlePolicy.GetHandle(arEvt.item.ptr->formType, arEvt.item.ptr);
    {
      Filter filter;
      GameVM_SendEventToObjectAndRelated(&rGameVM, item, sOnWorkshopObjectPlacedEventC_f,
                    SingleObjectRefrHandleArgument(arEvt.workshop, *pVM),
                    filter, Callback());
    }
  }
  return kContinue;
}
} // namespace GameScript
}   // namespace f4m_14145ddb0

// @f4 0x14145dfe0
// GameScript::BasicEventHandler::ProcessEvent   bgsgamescriptbasiceventhandler.cpp:1345
namespace f4m_14145dff0 {
typedef unsigned __int64 VMHandle;
enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSource;
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const E &, BSTEventSource<E> *);
};
class BSFixedString;
class GameVM;
class TESForm {
public:
  char formData[0x1a];
  unsigned char formType;
};
struct RefCountBase {
  virtual ~RefCountBase();
  virtual void DeleteThis();
  long refs;
};
class TESObjectREFR : public TESForm {
public:
  char formLinks[5];
  RefCountBase handleRef;
};
template <class T> class NiPointer {
public:
  T *ptr;
};
namespace BSScript {
class Object;
class Variable;
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor();
  long refs;
  unsigned DecRefCount() { return _InterlockedDecrement(&refs); }
};
} // namespace BSScript
template <class T> class BSScrapArray;
template <class T> class ScriptPointer {
  T *ptr;
  static void ReleaseIfSet(T *p) {
    if (p && p->DecRefCount() == 0)
      delete p;
  }

public:
  ScriptPointer() : ptr(0) {}
  ~ScriptPointer() { ReleaseIfSet(ptr); }
};
namespace GameScript {
class SingleObjectRefrHandleArgument;
}
using GameScript::SingleObjectRefrHandleArgument;
typedef std::function<bool(BSScrapArray<BSScript::Variable> &)> ArgFunction;
extern ArgFunction BSCore_CreateThreadScrapFunction(SingleObjectRefrHandleArgument &&);
struct Arguments {
  ArgFunction fn;
  Arguments(SingleObjectRefrHandleArgument &&a)
      : fn(BSCore_CreateThreadScrapFunction(static_cast<SingleObjectRefrHandleArgument &&>(a))) {}
};
struct Filter {
  std::function<bool(const ScriptPointer<BSScript::Object> &)> fn;
};
typedef ScriptPointer<BSScript::IStackCallbackFunctor> Callback;
namespace BSScript {
class IVirtualMachine;
} // namespace BSScript
using BSScript::IVirtualMachine;
struct HandlePolicy {
  void **methods;
  VMHandle GetHandle(unsigned type, const TESForm *form) {
    typedef VMHandle (*Get)(HandlePolicy *, unsigned, const TESForm *);
    return reinterpret_cast<Get>(methods[7])(this, type, form);
  }
};
namespace GameScript {
class SingleObjectRefrHandleArgument {
public:
  TESObjectREFR *object;
  IVirtualMachine *vm;
  SingleObjectRefrHandleArgument(const NiPointer<TESObjectREFR> &,
                                 IVirtualMachine &);
  ~SingleObjectRefrHandleArgument() {
    if (object) {
      RefCountBase *base = &object->handleRef;
      long count = _InterlockedExchangeAdd(&base->refs, -1) - 1;
      if ((count & 0x3ff) == 0)
        base->DeleteThis();
    }
  }
};
} // namespace GameScript

extern void GameVM_SendEventToObjectAndRelated(const GameVM *, VMHandle, const BSFixedString &,
                          const Arguments &, const Filter &, const Callback &);
extern BSFixedString sOnWorkshopObjectRepairedEventC_f;
extern __declspec(thread) unsigned etMemContextS;

struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(etMemContextS) { etMemContextS = 18; }
  ~ScriptContext() { etMemContextS = previous; }
};

namespace Workshop {
struct ItemDestroyedEvent;
struct ItemMovedEvent;
struct ItemPlacedEvent;
struct ItemGrabbedEvent;
struct PowerOffEvent;
struct PowerOnEvent;
struct ItemRepairedEvent {
  NiPointer<TESObjectREFR> workshop, item;
};
} // namespace Workshop
struct PriorEventSinks {
  virtual ~PriorEventSinks();
  char sinks[416];
};
namespace GameScript {
class BasicEventHandler : public PriorEventSinks,
                          public BSTEventSink<Workshop::ItemDestroyedEvent>,
                          public BSTEventSink<Workshop::ItemMovedEvent>,
                          public BSTEventSink<Workshop::ItemPlacedEvent>,
                          public BSTEventSink<Workshop::ItemRepairedEvent>,
                          public BSTEventSink<Workshop::ItemGrabbedEvent>,
                          public BSTEventSink<Workshop::PowerOffEvent>,
                          public BSTEventSink<Workshop::PowerOnEvent> {
  void *transferAndModeSinks[2];
  char singleton;
  GameVM &rGameVM;
  void *rFragmentSystem;
  HandlePolicy &rHandlePolicy;
  void *rObjectBindPolicy;
  IVirtualMachine *pVM;

public:
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemDestroyedEvent &arEvt,
               BSTEventSource<Workshop::ItemDestroyedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemMovedEvent &arEvt,
               BSTEventSource<Workshop::ItemMovedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemPlacedEvent &arEvt,
               BSTEventSource<Workshop::ItemPlacedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemRepairedEvent &arEvt,
               BSTEventSource<Workshop::ItemRepairedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::ItemGrabbedEvent &arEvt,
               BSTEventSource<Workshop::ItemGrabbedEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOffEvent &arEvt,
               BSTEventSource<Workshop::PowerOffEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const Workshop::PowerOnEvent &arEvt,
               BSTEventSource<Workshop::PowerOnEvent> *);
};

// src: PC_PDB_2019 0x14145dff0
BSEventNotifyControl
BasicEventHandler::ProcessEvent(const Workshop::ItemRepairedEvent &arEvt,
                                BSTEventSource<Workshop::ItemRepairedEvent> *) {
  ScriptContext context;
  if (arEvt.workshop.ptr) {
    VMHandle workshop = rHandlePolicy.GetHandle(arEvt.workshop.ptr->formType,
                                                arEvt.workshop.ptr);
    {
      Filter filter;
      GameVM_SendEventToObjectAndRelated(&rGameVM, workshop, sOnWorkshopObjectRepairedEventC_f,
                    SingleObjectRefrHandleArgument(arEvt.item, *pVM), filter,
                    Callback());
    }
    VMHandle item =
        rHandlePolicy.GetHandle(arEvt.item.ptr->formType, arEvt.item.ptr);
    {
      Filter filter;
      GameVM_SendEventToObjectAndRelated(&rGameVM, item, sOnWorkshopObjectRepairedEventC_f,
                    SingleObjectRefrHandleArgument(arEvt.workshop, *pVM),
                    filter, Callback());
    }
  }
  return kContinue;
}
} // namespace GameScript
}   // namespace f4m_14145dff0

// @f4 0x14145ea40
// <lambda_2f5dbdab527b375862b772755a0f8758>::operator()   bgsgamescriptbasiceventhandler.cpp:299
namespace f4m_14145ea50 {
extern __declspec(thread) int32_t etMemContextS;

class Actor : public TESForm
{
};

namespace BSScript
{
    struct TypeInfo
    {
        uint64_t raw;
    };

    union VariableValue
    {
        uint64_t raw;
        void* ptr;
    };

    class Variable
    {
    public:
        ~Variable() { Cleanup(); }
        void InitNone()
        {
            varType.raw = 0;
            value.raw = 0;
            *reinterpret_cast<uint32_t*>(&varType) = 0;
        }
        void CopyFrom(const Variable& other) { Assign(other); }
        void Swap(Variable& other)
        {
            TypeInfo tmpType = varType;
            varType = other.varType;
            other.varType = tmpType;

            uint64_t tmpVal = value.raw;
            value.raw = other.value.raw;
            other.value.raw = tmpVal;
        }

        TypeInfo varType;
        VariableValue value;

    private:
        void Cleanup();
        void Assign(const Variable& other);
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

struct EventHandlerInfo
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    void* vmHandle;
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

BSScript::Variable BSScript_Internal_CreateVarFromValue(Actor* actor, void* vmHandle);
extern "C" int atexit(void (*fn)(void));
extern "C" void QNoneValue_2_destroy_noneVar(void);
extern BSScript::Variable DAT_145a69250;
extern uint32_t DAT_145a69260;

struct EventCallback
{
    TESForm** formRef;
    EventHandlerInfo* handlerInfo;

    bool lambda_2f5dbdab_op_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;
};

// src: PC_PDB_2019 0x14145ea50
bool EventCallback::lambda_2f5dbdab_op_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
{
    AllocationContextScope scope;
    scope.Enter(0x12);

    arArgs.SetSize(1);

    TESForm* form = *formRef;
    Actor* actor = 0;
    if (form != 0)
    {
        actor = (form->cFormType == 0x41) ? static_cast<Actor*>(form) : 0;
    }
    if (actor != 0)
    {
        BSScript::Variable createdVar = BSScript_Internal_CreateVarFromValue(static_cast<Actor*>(form), handlerInfo->vmHandle);
        createdVar.Swap(arArgs[0]);
    }
    else
    {
        if ((DAT_145a69260 & 1) == 0)
        {
            DAT_145a69250.InitNone();
            DAT_145a69260 |= 1;
            atexit(&QNoneValue_2_destroy_noneVar);
        }
        arArgs[0].CopyFrom(DAT_145a69250);
    }

    scope.Leave();
    return true;
}
}   // namespace f4m_14145ea50

// @f4 0x14145ec80
// <lambda_ba86ef1f92ecd3d9fd739fbaa19fede0>::operator()   bgsgamescriptbasiceventhandler.cpp:359
namespace f4m_14145ec90 {
struct TypeInfo
{
    uint64_t v;
};

struct Variable
{
    TypeInfo m0;
    void* m8;

    ~Variable()
    {
        void BSScript_Variable_Cleanup(Variable*) throw();
        BSScript_Variable_Cleanup(this);
    }
};

struct Object3
{
    void* m0;
};

struct Object2
{
    uint8_t pad0[0x218];
    void* m218;
};

struct Object4
{
    uint8_t pad0[0x8];
    Variable* m8;
};

extern "C" __declspec(thread) int etMemContextS;
bool BSTArray_SetSize(void*, uint32_t) throw();
Variable* BSScript_Internal_CreateVarFromValue_2(Variable*, void*, void*) throw();
void BSScript_Variable_Cleanup(Variable*) throw();

struct Guard
{
    int oldValue;

    Guard(int val)
    {
        oldValue = etMemContextS;
        etMemContextS = val;
    }

    ~Guard()
    {
        etMemContextS = oldValue;
    }
};

struct Object
{
    Object3* m0;
    Object2* m8;

    bool lambda_ba86ef1f_op_call(Object4* apArg2);
};

bool Object::lambda_ba86ef1f_op_call(Object4* apArg2)
{
    Guard guard(0x12);
    BSTArray_SetSize(apArg2, 1);
    Variable tmp;
    BSScript_Internal_CreateVarFromValue_2(&tmp, m0->m0, m8->m218);
    Variable* value2 = apArg2->m8;
    std::swap(tmp.m0, value2->m0);
    std::swap(tmp.m8, value2->m8);
    return true;
}
}   // namespace f4m_14145ec90

// @f4 0x14145ed60
// <lambda_1a447c76d8c737033622fe11b6950011>::operator()   bgsgamescriptbasiceventhandler.cpp:391
namespace f4m_14145ed70 {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
void __fastcall BSTArray_SetSize(void* arr, uint32_t newSize);
void __fastcall BSScript_Variable_Cleanup(void* var);
void __fastcall BSScript_Internal_CreateVarFromValue_2(void* var, const void* a1, const void* a2);
void __fastcall BSScript_Internal_CreateVarFromValue_3(void* var, const void* a1, const void* a2);
}

struct MemCtx_14145ed70 {
    uint32_t saved;
    MemCtx_14145ed70(uint32_t ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemCtx_14145ed70() { etMemContextS = saved; }
};

struct TypeInfo_14145ed70 {
    uint64_t raw;
    TypeInfo_14145ed70() {}
    TypeInfo_14145ed70(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable_14145ed70 {
    TypeInfo_14145ed70 type;
    uint64_t value;
    Variable_14145ed70() {}
    Variable_14145ed70(TypeInfo_14145ed70 ty) : type(ty), value(0) {}
    ~Variable_14145ed70() { BSScript_Variable_Cleanup(this); }
    void Swap(Variable_14145ed70& other) {
        TypeInfo_14145ed70 ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray_14145ed70 {
    uint64_t pad;
    Variable_14145ed70* data;
};

struct Inner0_14145ed70 {
    const void* f0;
    const void* f8;
};
struct Inner1_14145ed70 {
    uint8_t pad[0x218];
    const void* vm;
};
struct Src_14145ed70 {
    const Inner0_14145ed70* p0;
    const Inner1_14145ed70* p1;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x14145ed70
bool PackStruct_14145ed70(const Src_14145ed70& src, VarArray_14145ed70& outArr) {
    MemCtx_14145ed70 ctx(0x12);
    BSTArray_SetSize(&outArr, 2);
    {
        Variable_14145ed70 tmp;
        BSScript_Internal_CreateVarFromValue_2(&tmp, src.p0->f0, src.p1->vm);
        tmp.Swap(outArr.data[0]);
    }
    {
        Variable_14145ed70 tmp;
        BSScript_Internal_CreateVarFromValue_3(&tmp, src.p0->f8, src.p1->vm);
        tmp.Swap(outArr.data[1]);
    }
    return true;
}
}   // namespace f4m_14145ed70

// @f4 0x14145f470
// <lambda_1e19f6a5dec586b6dd5a59f75ceb0d67>::operator()   bgsgamescriptbasiceventhandler.cpp:664
namespace f4m_14145f480 {
extern __declspec(thread) int32_t etMemContextS;

struct CombatGroup_14145f480;
struct Actor_14145f480;

struct BGSWorldLocation_14145f480 {
    uint8_t unk00[0x20];                           
};

struct VTable_14145f480 {
    uint8_t unk00[0x790];                          
    CombatGroup_14145f480* (*unk790)(void* actor); 
};

struct Actor_14145f480 {
    VTable_14145f480* vtable;                      
    uint8_t unk08[0x12];                           
    uint8_t formType;                              
    BGSWorldLocation_14145f480 TESObjectREFR_GetWorldLocation();
    Actor_14145f480* AsActor() { return formType == 0x41 ? this : 0; }
};

struct Source_14145f480 {
    Actor_14145f480* second;                       
    Actor_14145f480* first;                        
    uint32_t unk10;                                
};

struct Script_14145f480 {
    uint8_t unk00[0x218];                          
    void* unk218;                                  
};

struct Context_14145f480 {
    Source_14145f480* source;                      
    Script_14145f480* script;                      
};

struct TypeInfo_14145f480 {
    union {
        uint32_t rawType;
        void* complexType;
    };
    TypeInfo_14145f480() {}
    explicit TypeInfo_14145f480(uint32_t aeType) { complexType = 0; rawType = aeType; }
};

struct Variable_14145f480 {
    TypeInfo_14145f480 type;                       
    uint64_t value;                                
};

struct VariableArray_14145f480 {
    uint64_t unk00;                                
    Variable_14145f480* data;                      
};

struct AllocationContextScope_14145f480 {
    int32_t previous;                              

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

bool CombatGroup_IsEmpty(CombatGroup_14145f480* group);
Actor_14145f480* CombatGroup_FindClosestTargetToLocation(CombatGroup_14145f480* group, const BGSWorldLocation_14145f480& location, void* preferred, bool usePreferred);
void BSScript_Internal_CreateVarFromValue(Variable_14145f480* variable, Actor_14145f480* actor, void* scriptData);
void BSScript_Variable_Cleanup(Variable_14145f480* variable);
uint32_t BSScript_TypeInfo_GetRawType(TypeInfo_14145f480* info);
void BSTArray_SetSize(VariableArray_14145f480* array, uint32_t count);

static inline void AssignVariable_14145f480(Variable_14145f480* data, int index, Variable_14145f480& variable)
{
    TypeInfo_14145f480 type = variable.type;
    variable.type = data[index].type;
    data[index].type = type;
    uint64_t value = variable.value;
    variable.value = data[index].value;
    data[index].value = value;
    BSScript_Variable_Cleanup(&variable);
}

bool lambda_1e19f6a5_op_call(Context_14145f480* context, VariableArray_14145f480* args)
{
    AllocationContextScope_14145f480 scope;
    scope.Enter(0x12);

    BSTArray_SetSize(args, 2);

    Variable_14145f480 variable;
    Source_14145f480* source = context->source;
    Actor_14145f480* target = source->first ? source->first->AsActor() : 0;

    if (target == 0)
    {
        if (source->unk10 != 0)
        {
            Actor_14145f480* second = source->second;
            Actor_14145f480* chosen = second->AsActor();
            if (chosen != 0)
            {
                VTable_14145f480* vtable = chosen->vtable;
                CombatGroup_14145f480* group = vtable->unk790(chosen);
                if (group != 0 && !CombatGroup_IsEmpty(group))
                    target = CombatGroup_FindClosestTargetToLocation(group, chosen->TESObjectREFR_GetWorldLocation(), 0, false);
            }
        }
    }

    BSScript_Internal_CreateVarFromValue(&variable, target, context->script->unk218);
    AssignVariable_14145f480(args->data, 0, variable);

    uint32_t extra = context->source->unk10;
    variable.type = TypeInfo_14145f480(3);
    variable.value = 0;
    if (BSScript_TypeInfo_GetRawType(&variable.type) == 3)
        variable.value = extra;
    AssignVariable_14145f480(args->data, 1, variable);

    scope.Leave();
    return true;
}
}   // namespace f4m_14145f480

// @f4 0x14145f650
// <lambda_c442c15a60c255d7a2bd9f9d1c05158d>::operator()   bgsgamescriptbasiceventhandler.cpp:699
namespace f4m_14145f660 {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
void __fastcall BSTArray_SetSize(void* arr, uint32_t newSize);
void __fastcall BSScript_Variable_Cleanup(void* var);
uint32_t __fastcall BSScript_TypeInfo_GetRawType(const void* var);
void __fastcall BSScript_Internal_CreateVarFromValue_4(void* var, const void* a1, const void* a2);
}

struct MemCtx_14145f660 {
    uint32_t saved;
    MemCtx_14145f660(uint32_t ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemCtx_14145f660() { etMemContextS = saved; }
};

struct TypeInfo_14145f660 {
    uint64_t raw;
    TypeInfo_14145f660() {}
    TypeInfo_14145f660(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable_14145f660 {
    TypeInfo_14145f660 type;
    uint64_t value;
    Variable_14145f660() {}
    Variable_14145f660(TypeInfo_14145f660 ty) : type(ty), value(0) {}
    ~Variable_14145f660() { BSScript_Variable_Cleanup(this); }
    void Swap(Variable_14145f660& other) {
        TypeInfo_14145f660 ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray_14145f660 {
    uint64_t pad;
    Variable_14145f660* data;
};

struct Inner0_14145f660 {
    uint64_t f0;
    const void* f8;
    uint32_t f10;
};
struct Inner1_14145f660 {
    uint8_t pad[0x218];
    const void* vm;
};
struct Src_14145f660 {
    const Inner0_14145f660* p0;
    const Inner1_14145f660* p1;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x14145f660
bool PackStruct_14145f660(const Src_14145f660& src, VarArray_14145f660& outArr) {
    MemCtx_14145f660 ctx(0x12);
    BSTArray_SetSize(&outArr, 2);
    {
        uint32_t v0 = src.p0->f10;
        Variable_14145f660 tmp(TypeInfo_14145f660(3));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 3) {
            tmp.value = v0;
        }
        tmp.Swap(outArr.data[0]);
    }
    {
        Variable_14145f660 tmp;
        BSScript_Internal_CreateVarFromValue_4(&tmp, src.p0->f8, src.p1->vm);
        tmp.Swap(outArr.data[1]);
    }
    return true;
}
}   // namespace f4m_14145f660

// @f4 0x14145f790
// <lambda_ebeec7fcb09a1d6d16a3aa7dfd103a48>::operator()   bgsgamescriptbasiceventhandler.cpp:744
namespace f4m_14145f7a0 {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
void __fastcall BSTArray_SetSize(void* arr, uint32_t newSize);
void __fastcall BSScript_Variable_Cleanup(void* var);
uint32_t __fastcall BSScript_TypeInfo_GetRawType(const void* var);
void __fastcall BSScript_Internal_CreateVarFromValue_4(void* var, const void* a1, const void* a2);
}

struct MemCtx_14145f7a0 {
    uint32_t saved;
    MemCtx_14145f7a0(uint32_t ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemCtx_14145f7a0() { etMemContextS = saved; }
};

struct TypeInfo_14145f7a0 {
    uint64_t raw;
    TypeInfo_14145f7a0() {}
    TypeInfo_14145f7a0(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable_14145f7a0 {
    TypeInfo_14145f7a0 type;
    uint64_t value;
    Variable_14145f7a0() {}
    Variable_14145f7a0(TypeInfo_14145f7a0 ty) : type(ty), value(0) {}
    ~Variable_14145f7a0() { BSScript_Variable_Cleanup(this); }
    void Swap(Variable_14145f7a0& other) {
        TypeInfo_14145f7a0 ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray_14145f7a0 {
    uint64_t pad;
    Variable_14145f7a0* data;
};

struct Inner0_14145f7a0 {
    uint64_t f0;
    const void* f8;
    uint32_t f10;
};
struct Inner1_14145f7a0 {
    uint8_t pad[0x218];
    const void* vm;
};
struct Src_14145f7a0 {
    const Inner0_14145f7a0* p0;
    const Inner1_14145f7a0* p1;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x14145f7a0
bool PackStruct_14145f7a0(const Src_14145f7a0& src, VarArray_14145f7a0& outArr) {
    MemCtx_14145f7a0 ctx(0x12);
    BSTArray_SetSize(&outArr, 2);
    {
        uint32_t v0 = src.p0->f10;
        Variable_14145f7a0 tmp(TypeInfo_14145f7a0(3));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 3) {
            tmp.value = v0;
        }
        tmp.Swap(outArr.data[0]);
    }
    {
        Variable_14145f7a0 tmp;
        BSScript_Internal_CreateVarFromValue_4(&tmp, src.p0->f8, src.p1->vm);
        tmp.Swap(outArr.data[1]);
    }
    return true;
}
}   // namespace f4m_14145f7a0

// @f4 0x14145f8d0
// <lambda_eccc8916bf1950f378565b7cb531f575>::operator()   bgsgamescriptbasiceventhandler.cpp:808
namespace f4m_14145f8e0 {
extern __declspec(thread) int32_t etMemContextS;

struct ThreadAllocContext {
    int32_t previous;
    void Enter(int32_t context) {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() {
        etMemContextS = previous;
    }
};

namespace BSScript {

class TypeInfo {
public:
    enum RawType {
        kType_None = 0,
        kType_Object = 1,
        kType_String = 2,
        kType_Int = 3,
        kType_Float = 4,
        kType_Bool = 5
    };

    union {
        uint64_t raw;
        RawType type;
    };

    TypeInfo() {}
    TypeInfo(RawType aType) : raw(0) { type = aType; }
    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    uint64_t value;

    Variable() {}
    void SetUInt(uint32_t aVal) {
        TypeInfo t(TypeInfo::kType_Int);
        value = 0;
        varType = t;
        if (varType.GetRawType() == TypeInfo::kType_Int) {
            value = aVal;
        }
    }

    void Swap(Variable& arOther) {
        TypeInfo tmpType = varType;
        varType = arOther.varType;
        arOther.varType = tmpType;
        uint64_t tmpVal = value;
        value = arOther.value;
        arOther.value = tmpVal;
    }

    void Destroy() { Cleanup(); }

private:
    void Cleanup();
};

} // namespace BSScript

template <typename T, typename Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t auiNewSize);
    T& operator[](uint32_t auiIndex) {
        return static_cast<T*>(this->data)[auiIndex];
    }
};

struct EventData {
    uint64_t unk00;
    uint32_t field08;
    uint32_t field0c;
};

struct LambdaCapture {
    EventData* pEvent;
    bool lambda_eccc8916_op_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;
};

bool LambdaCapture::lambda_eccc8916_op_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const {
    ThreadAllocContext allocContext;
    allocContext.Enter(0x12);

    arArgs.SetSize(2);

    {
        BSScript::Variable temp;
        temp.SetUInt(pEvent->field08);
        temp.Swap(arArgs[0]);
        temp.Destroy();
    }
    {
        BSScript::Variable temp;
        temp.SetUInt(pEvent->field0c);
        temp.Swap(arArgs[1]);
        temp.Destroy();
    }

    allocContext.Leave();
    return true;
}
}   // namespace f4m_14145f8e0

// @f4 0x14145fb20
// <lambda_00842126f1bbffa3508825ec58c727d1>::operator()   bgsgamescriptbasiceventhandler.cpp:928
namespace f4m_14145fb30 {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
void __fastcall BSTArray_SetSize(void* arr, uint32_t newSize);
void __fastcall BSScript_Variable_Cleanup(void* var);
void __fastcall BSScript_Internal_CreateVarFromValue_5(void* var, const void* a1, const void* a2);
uint32_t __fastcall BSScript_TypeInfo_GetRawType(const void* var);
}

struct MemCtx_14145fb30 {
    uint32_t saved;
    MemCtx_14145fb30(uint32_t ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemCtx_14145fb30() { etMemContextS = saved; }
};

struct TypeInfo_14145fb30 {
    uint64_t raw;
    TypeInfo_14145fb30() {}
    TypeInfo_14145fb30(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable_14145fb30 {
    TypeInfo_14145fb30 type;
    uint64_t value;
    Variable_14145fb30() {}
    Variable_14145fb30(TypeInfo_14145fb30 ty) : type(ty), value(0) {}
    ~Variable_14145fb30() { BSScript_Variable_Cleanup(this); }
    void Swap(Variable_14145fb30& other) {
        TypeInfo_14145fb30 ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray_14145fb30 {
    uint64_t pad;
    Variable_14145fb30* data;
};

struct Inner0_14145fb30 {
    uint64_t f0;
    const void* f8;
    bool f10;
};
struct Inner1_14145fb30 {
    uint8_t pad[0x218];
    const void* vm;
};
struct Src_14145fb30 {
    const Inner0_14145fb30* p0;
    const Inner1_14145fb30* p1;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x14145fb30
bool PackStruct_14145fb30(const Src_14145fb30& src, VarArray_14145fb30& outArr) {
    MemCtx_14145fb30 ctx(0x12);
    BSTArray_SetSize(&outArr, 2);
    {
        Variable_14145fb30 tmp;
        BSScript_Internal_CreateVarFromValue_5(&tmp, src.p0->f8, src.p1->vm);
        tmp.Swap(outArr.data[0]);
    }
    {
        bool b1 = src.p0->f10;
        Variable_14145fb30 tmp(TypeInfo_14145fb30(5));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 5) {
            tmp.value = b1 ? 1ull : 0ull;
        }
        tmp.Swap(outArr.data[1]);
    }
    return true;
}
}   // namespace f4m_14145fb30

// @f4 0x14145fc60
// <lambda_f84effd3b931da7e09b324113b63d21a>::operator()   bgsgamescriptbasiceventhandler.cpp:1088
namespace f4m_14145fc70 {
struct Allocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void* unknown038(uint64_t size, void* value);
};

struct Target
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108(void* value);
};

struct Inner
{
    uint8_t unknown000[0x208];
    Allocator* allocator;
    uint8_t unknown210[0x8];
    Target* target;
};

struct Object
{
    Inner* inner;
};

int lambda_f84effd3_op_call(Object* object, void* value)
{
    Allocator* allocator = object->inner->allocator;
    void* allocated = allocator->unknown038(0xa0, value);
    Target* target = object->inner->target;
    target->unknown108(allocated);
    return 1;
}
}   // namespace f4m_14145fc70

// @f4 0x14145fcd0
// <lambda_2311f1ee735cf75988b615332cd971d5>::operator()   bgsgamescriptbasiceventhandler.cpp:1102
namespace f4m_14145fce0 {
class BSFixedString;

template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
    ~BSTThreadScrapSTLAllocator() {}

    pointer allocate(size_type n);
    void deallocate(pointer p, size_type n);
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <>
class BSTThreadScrapSTLAllocator<void>
{
public:
    typedef void value_type;
    typedef void* pointer;
    typedef const void* const_pointer;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
};

template <class F>
class BSTThreadScrapFunction : public std::function<F>
{
public:
    BSTThreadScrapFunction() {}
    template <class Fx>
    BSTThreadScrapFunction(Fx f) : std::function<F>(f, BSTThreadScrapSTLAllocator<void>()) {}
};

template <class T>
class BSScrapArray;

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
        {
            if (_InterlockedDecrement(&p->iRefCount) == 0)
                delete p;
        }
    }
    T* pObject;
};

namespace BSScript
{
    class Variable;
    class Object;
    class IVirtualMachine;
    class IStackCallbackFunctor
    {
    public:
        virtual ~IStackCallbackFunctor();
        void DecRef()
        {
            if (_InterlockedDecrement(&iRefCount) == 0)
                delete this;
        }
        volatile long iRefCount;
    };
    bool ZeroFunctionArguments(BSScrapArray<Variable>& arArgs);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

extern const BSFixedString sOnAliasInitEventC_f;    // sOnAliasInitEventC
extern const BSFixedString sOnAliasResetEventC_f;    // sOnAliasResetEventC

class BGSBaseAlias;

class GameVM
{
public:
    void SendEventToObjectAndRelated(uint64_t aHandle, const BSFixedString& arEventName, const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& arArgs,
                                     const BSTThreadScrapFunction<bool(const BSTSmartPointer<BSScript::Object>&)>& arFilter, const BSTSmartPointer<BSScript::IStackCallbackFunctor>& arCallback) const;
};

namespace BSScript
{
    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual uint64_t EmptyHandle() const;
        virtual uint64_t GetHandleForObject(uint32_t auiType, const void* apObject) const;
    };
}

namespace GameScript
{
    class BasicEventHandler;
}

// the alias lambda of BasicEventHandler: sends the alias init (and reset) events
struct AliasInitLambda
{
    BSContainer::ForEachResult lambda_2311f1ee_op_call(BGSBaseAlias* apAlias) const throw();

    GameScript::BasicEventHandler* pThis;
    const bool& rbReset;
};

namespace GameScript
{
    class BasicEventHandler
    {
    public:
        void* pUnk000;    // +0x000
        void* pUnk008;    // +0x008
        void* pUnk010;    // +0x010
        void* pUnk018;    // +0x018
        void* pUnk020;    // +0x020
        void* pUnk028;    // +0x028
        void* pUnk030;    // +0x030
        void* pUnk038;    // +0x038
        void* pUnk040;    // +0x040
        void* pUnk048;    // +0x048
        void* pUnk050;    // +0x050
        void* pUnk058;    // +0x058
        void* pUnk060;    // +0x060
        void* pUnk068;    // +0x068
        void* pUnk070;    // +0x070
        void* pUnk078;    // +0x078
        void* pUnk080;    // +0x080
        void* pUnk088;    // +0x088
        void* pUnk090;    // +0x090
        void* pUnk098;    // +0x098
        void* pUnk0A0;    // +0x0a0
        void* pUnk0A8;    // +0x0a8
        void* pUnk0B0;    // +0x0b0
        void* pUnk0B8;    // +0x0b8
        void* pUnk0C0;    // +0x0c0
        void* pUnk0C8;    // +0x0c8
        void* pUnk0D0;    // +0x0d0
        void* pUnk0D8;    // +0x0d8
        void* pUnk0E0;    // +0x0e0
        void* pUnk0E8;    // +0x0e8
        void* pUnk0F0;    // +0x0f0
        void* pUnk0F8;    // +0x0f8
        void* pUnk100;    // +0x100
        void* pUnk108;    // +0x108
        void* pUnk110;    // +0x110
        void* pUnk118;    // +0x118
        void* pUnk120;    // +0x120
        void* pUnk128;    // +0x128
        void* pUnk130;    // +0x130
        void* pUnk138;    // +0x138
        void* pUnk140;    // +0x140
        void* pUnk148;    // +0x148
        void* pUnk150;    // +0x150
        void* pUnk158;    // +0x158
        void* pUnk160;    // +0x160
        void* pUnk168;    // +0x168
        void* pUnk170;    // +0x170
        void* pUnk178;    // +0x178
        void* pUnk180;    // +0x180
        void* pUnk188;    // +0x188
        void* pUnk190;    // +0x190
        void* pUnk198;    // +0x198
        void* pUnk1A0;    // +0x1a0
        void* pUnk1A8;    // +0x1a8
        void* pUnk1B0;    // +0x1b0
        void* pUnk1B8;    // +0x1b8
        void* pUnk1C0;    // +0x1c0
        void* pUnk1C8;    // +0x1c8
        void* pUnk1D0;    // +0x1d0
        void* pUnk1D8;    // +0x1d8
        void* pUnk1E0;    // +0x1e0
        void* pUnk1E8;    // +0x1e8
        void* pUnk1F0;    // +0x1f0
        const GameVM* pGameVM;                              // +0x1f8
        void* pUnk200;                                      // +0x200
        BSScript::IObjectHandlePolicy* pHandlePolicy;       // +0x208
    };
}

// src: PC_PDB_2019 0x14145fce0
BSContainer::ForEachResult AliasInitLambda::lambda_2311f1ee_op_call(BGSBaseAlias* apAlias) const throw()
{
    uint64_t hAlias = pThis->pHandlePolicy->GetHandleForObject(0xa0, apAlias);
    {
        BSTThreadScrapFunction<bool(const BSTSmartPointer<BSScript::Object>&)> kNoFilter;
        BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)> kArgs(&BSScript::ZeroFunctionArguments);
        pThis->pGameVM->SendEventToObjectAndRelated(hAlias, sOnAliasInitEventC_f, kArgs, kNoFilter, BSTSmartPointer<BSScript::IStackCallbackFunctor>());
    }
    if (rbReset)
    {
        BSTThreadScrapFunction<bool(const BSTSmartPointer<BSScript::Object>&)> kNoFilter;
        BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)> kArgs(&BSScript::ZeroFunctionArguments);
        pThis->pGameVM->SendEventToObjectAndRelated(hAlias, sOnAliasResetEventC_f, kArgs, kNoFilter, BSTSmartPointer<BSScript::IStackCallbackFunctor>());
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_14145fce0

// @f4 0x14145ffc0
// <lambda_184a234d8f4f5896e118ec502d1c0a8a>::operator()   bgsgamescriptbasiceventhandler.cpp:1212
namespace f4m_14145ffd0 {
union TypeInfo {
    unsigned long long encoding;
    unsigned kind;
    TypeInfo() {}
    explicit TypeInfo(unsigned raw) { encoding = 0; kind = raw; }
};
struct Variable { TypeInfo type; unsigned long long payload; };
struct Arguments { void* owner; Variable* values; };
struct Registry {
    void* GetVM() const {
        const char* base = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<void* const*>(base + 0x218);
    }
};
struct EventData {
    void* sender;
    void* reference;
    void* source;
    void* target;
    float position[4];
    float normal[4];
    unsigned material;
    unsigned index;
    bool active;
};
struct Event { Registry* registry; EventData* data; };
extern __declspec(thread) int etMemContextS;
extern void BSTArray_SetSize(Arguments*, unsigned);
extern void BSScript_Internal_CreateVarFromValue_4(Variable*, void*, void*);
extern unsigned BSScript_TypeInfo_GetRawType(const TypeInfo*);
extern void BSScript_Variable_Cleanup(Variable*);

struct AllocationContext {
    int previous;
    void Enter() { previous = etMemContextS; etMemContextS = 18; }
    void Leave() { etMemContextS = previous; }
};

// Move the new value into the argument array and release the displaced value.
inline void Replace(Variable& dest, Variable& temporary) {
    TypeInfo incoming = temporary.type;
    temporary.type = dest.type;
    dest.type = incoming;
    unsigned long long payload = temporary.payload;
    temporary.payload = dest.payload;
    dest.payload = payload;
    BSScript_Variable_Cleanup(&temporary);
}
inline void MakeFloat(Variable& v, float input) {
    v.type = TypeInfo(4);
    v.payload = 0;
    float number = input;
    if (BSScript_TypeInfo_GetRawType(&v.type) == 4) {
        unsigned bits;
        memcpy(&bits, &number, sizeof(bits));
        v.payload = bits;
    }
}
inline void MakeUnsigned(Variable& v, unsigned number) {
    v.type = TypeInfo(3);
    v.payload = 0;
    if (BSScript_TypeInfo_GetRawType(&v.type) == 3) v.payload = number;
}
inline void MakeBool(Variable& v, bool enabled) {
    v.type = TypeInfo(5);
    v.payload = 0;
    if (BSScript_TypeInfo_GetRawType(&v.type) == 5) v.payload = enabled?1u:0u;
}

// Pack the event reference, position, normal and three scalar fields as script arguments.
bool lambda_184a234d_op_call(Event* event, Arguments* args) {
    AllocationContext context;
    context.Enter();
    BSTArray_SetSize(args, 10);
    {
        Variable reference;
        BSScript_Internal_CreateVarFromValue_4(&reference, event->data->reference, event->registry->GetVM());
        Replace(args->values[0], reference);
    }
    {
        Variable value;
        MakeFloat(value, event->data->position[0]);
        Replace(args->values[1], value);
    }
    {
        Variable value;
        MakeFloat(value, event->data->position[1]);
        Replace(args->values[2], value);
    }
    {
        Variable value;
        MakeFloat(value, event->data->position[2]);
        Replace(args->values[3], value);
    }
    {
        Variable value;
        MakeFloat(value, event->data->normal[0]);
        Replace(args->values[4], value);
    }
    {
        Variable value;
        MakeFloat(value, event->data->normal[1]);
        Replace(args->values[5], value);
    }
    {
        Variable value;
        MakeFloat(value, event->data->normal[2]);
        Replace(args->values[6], value);
    }
    {
        Variable value;
        MakeUnsigned(value, event->data->material);
        Replace(args->values[7], value);
    }
    {
        Variable value;
        MakeBool(value, event->data->active);
        Replace(args->values[8], value);
    }
    {
        Variable value;
        MakeUnsigned(value, event->data->index);
        Replace(args->values[9], value);
    }
    context.Leave();
    return true;
}
}   // namespace f4m_14145ffd0

// @f4 0x141460450
// <lambda_88f19725b3d7fe760b64ee2fd2821de0>::operator()   bgsgamescriptbasiceventhandler.cpp:1419
namespace f4m_141460460 {
struct _141461560_VM;
struct Variable;

struct TypeInfo_141460460
{
    union
    {
        uint32_t rawType;
        uint64_t data;
    };
};

struct _141461560_Variable
{
    void Swap(_141461560_Variable& other)
    {
        std::swap(type, other.type);
        std::swap(value, other.value);
    }

    TypeInfo_141460460 type;    // 0x00
    uint64_t value;   // 0x08
};

struct ResultSlots_141460460
{
    _141461560_Variable first;    // 0x00
    _141461560_Variable second;   // 0x10
};

struct ResultBuffer_141460460
{
    uint64_t unk00;
    ResultSlots_141460460* slots;   // 0x08
};

struct VMOwner_141460460
{
    uint8_t pad00[0x218];
    _141461560_VM* vm;              // 0x218
};

struct Sources_141460460
{
    uint64_t unk00;
    void* firstObject;              // 0x08
    void* secondObject;             // 0x10
};

struct Functor_141460460
{
    Sources_141460460* sources;     // 0x00
    VMOwner_141460460* owner;       // 0x08
};

extern __declspec(thread) int32_t etMemContextS;  // this thread's allocation context

void BSTArray_SetSize(ResultBuffer_141460460* results, int32_t count);
void BSScript_Variable_Cleanup(Variable* variable);
_141461560_Variable* BSScript_Internal_CreateVarFromValue_6(_141461560_Variable* out, void* object, _141461560_VM* vm);
_141461560_Variable* BindScriptObject_141461560(_141461560_Variable* out, void* object, _141461560_VM* vm);

struct ContextScope_141460460
{
    ContextScope_141460460(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    ~ContextScope_141460460() { etMemContextS = previous; }

    int32_t previous;
};

bool lambda_88f19725_op_call(Functor_141460460* functor, ResultBuffer_141460460* results)
{
    ContextScope_141460460 scope(0x12);
    BSTArray_SetSize(results, 2);

    _141461560_Variable bound;
    BSScript_Internal_CreateVarFromValue_6(&bound, functor->sources->firstObject, functor->owner->vm);
    bound.Swap(results->slots->first);
    BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(&bound));

    BindScriptObject_141461560(&bound, functor->sources->secondObject, functor->owner->vm);
    bound.Swap(results->slots->second);
    BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(&bound));

    return true;
}
}   // namespace f4m_141460460

// @f4 0x141460580
// <lambda_de53ae0526549b9b00c33bdb878e18ca>::operator()   bgsgamescriptbasiceventhandler.cpp:1458
namespace f4m_141460590 {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
void __fastcall BSTArray_SetSize(void* arr, uint32_t newSize);
void __fastcall BSScript_Variable_Cleanup(void* var);
uint32_t __fastcall BSScript_TypeInfo_GetRawType(const void* var);
}

struct MemCtx_141460590 {
    uint32_t saved;
    MemCtx_141460590(uint32_t ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemCtx_141460590() { etMemContextS = saved; }
};

struct TypeInfo_141460590 {
    uint64_t raw;
    TypeInfo_141460590() {}
    TypeInfo_141460590(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable_141460590 {
    TypeInfo_141460590 type;
    uint64_t value;
    Variable_141460590() {}
    Variable_141460590(TypeInfo_141460590 ty) : type(ty), value(0) {}
    ~Variable_141460590() { BSScript_Variable_Cleanup(this); }
    void Swap(Variable_141460590& other) {
        TypeInfo_141460590 ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray_141460590 {
    uint64_t pad;
    Variable_141460590* data;
};

struct Inner0_141460590 {
    uint32_t f0;
    uint32_t f4;
};
struct Src_141460590 {
    const Inner0_141460590* p0;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x141460590
bool PackStruct_141460590(const Src_141460590& src, VarArray_141460590& outArr) {
    MemCtx_141460590 ctx(0x12);
    BSTArray_SetSize(&outArr, 2);
    {
        uint32_t v0 = src.p0->f0;
        Variable_141460590 tmp(TypeInfo_141460590(3));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 3) {
            tmp.value = v0;
        }
        tmp.Swap(outArr.data[0]);
    }
    {
        uint32_t v1 = src.p0->f4;
        Variable_141460590 tmp(TypeInfo_141460590(3));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 3) {
            tmp.value = v1;
        }
        tmp.Swap(outArr.data[1]);
    }
    return true;
}
}   // namespace f4m_141460590

// @f4 0x1414606c0
// <lambda_5e0556e429ffd416fabf38c89714a814>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1414606d0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_5e0556e4_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1414606d0

// @f4 0x141460740
// <lambda_5afbf860ec49fc8d226dbeba84d63424>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141460750 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5afbf860_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141460750

// @f4 0x1414607c0
// <lambda_97933dc8333af68727c45803cff8a971>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1414607d0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_97933dc8_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1414607d0

// @f4 0x141460830
// BSScript::Internal::CreateVarFromValue<Actor>   bsscripttypetraitsobject.inl:44
namespace f4m_141460840 {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_2(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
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
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x41: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0x41, typeInfo))
                source = BSScript_TypeInfo_ctor(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x41, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            BSScript_Internal_BindCObject(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_2(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace f4m_141460840

// @f4 0x141460a60
// BSScript::Internal::CreateVarFromValue<TESForm>   bsscripttypetraitsobject.inl:44
namespace f4m_141460a70 {
struct _141460a70_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141460a70_TypePtr {
    _141460a70_TypeInfo* ptr;
    _141460a70_TypePtr() : ptr(0) {}
    ~_141460a70_TypePtr() {
        _141460a70_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141460a70_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141460a70_Variable {
    _141460a70_VarType type;
    uint64_t value;
};

struct _141460a70_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141460a70_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141460a70_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _141460a70_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_141460a70_VarType* BSScript_TypeInfo_ctor(_141460a70_VarType* out, _141460a70_TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(_141460a70_VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_2(void** objPtr, void* obj, _141460a70_Policy* pol, _141460a70_VM* vm);
_141460a70_VarType* BSScript_TypeInfo_ctor_2(_141460a70_VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(_141460a70_Variable* v);
void BSScript_Variable_FromObject(_141460a70_Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_141460a70() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141460a70_ObjPtr {
    void* ptr;
    _141460a70_ObjPtr() : ptr(0) {}
    ~_141460a70_ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr_141460a70(), p, false);
        }
    }
};

static inline void InitType_141460a70(_141460a70_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_141460a70(_141460a70_Variable* v, const _141460a70_VarType& t) {
    _141460a70_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x0 and stores it in the output variable.
// src: reasoned name
_141460a70_Variable* BindScriptObject_141460a70(_141460a70_Variable* out, void* obj, _141460a70_VM* vm) {
    InitType_141460a70(&out->type);
    out->value = 0;
    if (obj) {
        _141460a70_VarType vt;
        {
            _141460a70_TypePtr tp;
            _141460a70_VarType tmp;
            _141460a70_VarType def;
            _141460a70_VarType* p;
            if (vm->ResolveType(0x0, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        _141460a70_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x0, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_2(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141460a70_VarType tmp2;
            ResetVar_141460a70(out, *BSScript_TypeInfo_ctor_2(&tmp2, info, false));
            BSScript_Variable_FromObject(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_141460a70

// @f4 0x141460c90
// BSScript::Internal::CreateVarFromValue<BGSMod::Attachment::Mod>   bsscripttypetraitsobject.inl:44
namespace f4m_141460ca0 {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_2(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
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
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject_3(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x90: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_3(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0x90, typeInfo))
                source = BSScript_TypeInfo_ctor(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x90, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            BSScript_Internal_BindCObject_3(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_2(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace f4m_141460ca0

// @f4 0x141460ec0
// BSScript::Internal::CreateVarFromValue<BGSLocation>   bsscripttypetraitsobject.inl:44
namespace f4m_141460ed0 {
struct RefCounted {
    virtual void DeleteThis(uint32_t flag);

    long refCount;

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }
};

// An eight byte type descriptor: the type code and a reserved word.
union TypeDesc {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    TypeDesc() {}

    explicit TypeDesc(uint32_t code) { Init(code); }

    void Init(uint32_t code) {
        raw = 0;
        value.type = code;
    }
};

// A script variable: type descriptor and an eight byte value.
struct Variable {
    TypeDesc type;
    uint64_t data;

    Variable() : type(0) { data = 0; }
};

struct VariableValue {
    TypeDesc type;
    uint64_t data;
};

struct Info {
    uint8_t field_00[0x10];
    uint8_t field_10[8];
};

struct Factory {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void* slot_07(uint32_t code, void* name);
};

struct Context {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual bool slot_09(uint32_t code, RefCounted** out);
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void slot_0c();
    virtual void slot_0d();
    virtual void slot_0e();
    virtual void slot_0f();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual bool slot_17(void* key, RefCounted** out);
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_1a();
    virtual void slot_1b();
    virtual void slot_1c();
    virtual void slot_1d();
    virtual void slot_1e();
    virtual bool slot_1f(void* handle, void* key, void* arg, RefCounted** out, bool flag);
    virtual void slot_20();
    virtual void slot_21();
    virtual void slot_22();
    virtual void slot_23();
    virtual void slot_24();
    virtual void slot_25();
    virtual void slot_26();
    virtual void slot_27();
    virtual void slot_28();
    virtual void slot_29();
    virtual void slot_2a();
    virtual void slot_2b();
    virtual void slot_2c();
    virtual void slot_2d();
    virtual void slot_2e();
    virtual void slot_2f();
    virtual void slot_30();
    virtual void slot_31();
    virtual void slot_32();
    virtual Factory* slot_33();
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

TypeDesc* BSScript_TypeInfo_ctor(TypeDesc* result, RefCounted** object, int flag);
Info* BSScript_TypeInfo_GetObjectTypeInfo(TypeDesc* type);
void* BSFixedString_QString(void* key);
void BSScript_Internal_BindCObject_4(RefCounted** object, void* name, Factory* factory, Context* context);
TypeDesc* BSScript_TypeInfo_ctor_2(TypeDesc* result, Info* info, int flag);
void BSScript_Variable_Cleanup(VariableValue* variable);
void BSScript_Variable_FromObject(Variable* variable, RefCounted** object);
int BSScript_Object_DecRef(RefCounted* object);
void BSScript_Object_dtor(RefCounted* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Drops one reference and frees the object when it was the last.
inline void ReleaseObject(RefCounted* object)
{
    if (object != 0) {
        if (BSScript_Object_DecRef(object) == 0) {
            BSScript_Object_dtor(object);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, object, false);
        }
    }
}
// Finds or builds an object for a name and stores it in a variable.
Variable BSScript_Internal_CreateVarFromValue_6(void* name, Context* context)
{
    Variable result;
    if (name != 0) {
        RefCounted* owner = 0;
        TypeDesc buffer;
        TypeDesc one;
        TypeDesc* source;
        if (context->slot_09(0x6b, &owner)) {
            source = BSScript_TypeInfo_ctor(&buffer, &owner, 0);
        } else {
            one.Init(1);
            source = &one;
        }
        TypeDesc type = *source;
        if (owner != 0)
            owner->DecRef();
        Info* info = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        RefCounted* found = 0;
        void* handle = context->slot_33()->slot_07(0x6b, name);
        void* key = BSFixedString_QString(&info->field_10);
        if (!context->slot_1f(handle, key, 0, &found, false)) {
            if (context->slot_17(&info->field_10, &found)) {
                if (found != 0)
                    BSScript_Internal_BindCObject_4(&found, name, context->slot_33(), context);
            }
        }
        if (found != 0) {
            TypeDesc other;
            TypeDesc newType = *BSScript_TypeInfo_ctor_2(&other, info, 0);
            VariableValue old;
            old.type = result.type;
            result.type = newType;
            old.data = result.data;
            result.data = 0;
            BSScript_Variable_Cleanup(&old);
            BSScript_Variable_FromObject(&result, &found);
        }
        ReleaseObject(found);
    }
    return result;
}
}   // namespace f4m_141460ed0

// @f4 0x1414610f0
// BSScript::Internal::CreateVarFromValue<TESObjectREFR>   bsscripttypetraitsobject.inl:44
namespace f4m_141461100 {
struct _141461100_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141461100_TypePtr {
    _141461100_TypeInfo* ptr;
    _141461100_TypePtr() : ptr(0) {}
    ~_141461100_TypePtr() {
        _141461100_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141461100_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141461100_Variable {
    _141461100_VarType type;
    uint64_t value;
};

struct _141461100_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141461100_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141461100_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _141461100_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_141461100_VarType* BSScript_TypeInfo_ctor(_141461100_VarType* out, _141461100_TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(_141461100_VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_5(void** objPtr, void* obj, _141461100_Policy* pol, _141461100_VM* vm);
_141461100_VarType* BSScript_TypeInfo_ctor_2(_141461100_VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(_141461100_Variable* v);
void BSScript_Variable_FromObject(_141461100_Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_141461100() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141461100_ObjPtr {
    void* ptr;
    _141461100_ObjPtr() : ptr(0) {}
    ~_141461100_ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr_141461100(), p, false);
        }
    }
};

static inline void InitType_141461100(_141461100_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_141461100(_141461100_Variable* v, const _141461100_VarType& t) {
    _141461100_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x40 and stores it in the output variable.
// src: reasoned name
_141461100_Variable* BindScriptObject_141461100(_141461100_Variable* out, void* obj, _141461100_VM* vm) {
    InitType_141461100(&out->type);
    out->value = 0;
    if (obj) {
        _141461100_VarType vt;
        {
            _141461100_TypePtr tp;
            _141461100_VarType tmp;
            _141461100_VarType def;
            _141461100_VarType* p;
            if (vm->ResolveType(0x40, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        _141461100_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x40, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_5(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141461100_VarType tmp2;
            ResetVar_141461100(out, *BSScript_TypeInfo_ctor_2(&tmp2, info, false));
            BSScript_Variable_FromObject(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_141461100

// @f4 0x141461320
// BSScript::Internal::CreateVarFromValue<ActorValueInfo>   bsscripttypetraitsobject.inl:44
namespace f4m_141461330 {
struct _141461330_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141461330_TypePtr {
    _141461330_TypeInfo* ptr;
    _141461330_TypePtr() : ptr(0) {}
    ~_141461330_TypePtr() {
        _141461330_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141461330_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141461330_Variable {
    _141461330_VarType type;
    uint64_t value;
};

struct _141461330_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141461330_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141461330_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _141461330_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_141461330_VarType* BSScript_TypeInfo_ctor(_141461330_VarType* out, _141461330_TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(_141461330_VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_6(void** objPtr, void* obj, _141461330_Policy* pol, _141461330_VM* vm);
_141461330_VarType* BSScript_TypeInfo_ctor_2(_141461330_VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(_141461330_Variable* v);
void BSScript_Variable_FromObject(_141461330_Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_141461330() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141461330_ObjPtr {
    void* ptr;
    _141461330_ObjPtr() : ptr(0) {}
    ~_141461330_ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr_141461330(), p, false);
        }
    }
};

static inline void InitType_141461330(_141461330_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_141461330(_141461330_Variable* v, const _141461330_VarType& t) {
    _141461330_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x62 and stores it in the output variable.
// src: reasoned name
_141461330_Variable* BindScriptObject_141461330(_141461330_Variable* out, void* obj, _141461330_VM* vm) {
    InitType_141461330(&out->type);
    out->value = 0;
    if (obj) {
        _141461330_VarType vt;
        {
            _141461330_TypePtr tp;
            _141461330_VarType tmp;
            _141461330_VarType def;
            _141461330_VarType* p;
            if (vm->ResolveType(0x62, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        _141461330_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x62, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_6(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141461330_VarType tmp2;
            ResetVar_141461330(out, *BSScript_TypeInfo_ctor_2(&tmp2, info, false));
            BSScript_Variable_FromObject(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_141461330

// @f4 0x141461550
// BSScript::Internal::CreateVarFromValue<BGSKeyword>   bsscripttypetraitsobject.inl:44
namespace f4m_141461560 {
struct _141461560_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141461560_TypePtr {
    _141461560_TypeInfo* ptr;
    _141461560_TypePtr() : ptr(0) {}
    ~_141461560_TypePtr() {
        _141461560_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141461560_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141461560_Variable {
    _141461560_VarType type;
    uint64_t value;
};

struct _141461560_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141461560_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141461560_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _141461560_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_141461560_VarType* BSScript_TypeInfo_ctor(_141461560_VarType* out, _141461560_TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(_141461560_VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_7(void** objPtr, void* obj, _141461560_Policy* pol, _141461560_VM* vm);
_141461560_VarType* BSScript_TypeInfo_ctor_2(_141461560_VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(_141461560_Variable* v);
void BSScript_Variable_FromObject(_141461560_Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_141461560() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141461560_ObjPtr {
    void* ptr;
    _141461560_ObjPtr() : ptr(0) {}
    ~_141461560_ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr_141461560(), p, false);
        }
    }
};

static inline void InitType_141461560(_141461560_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_141461560(_141461560_Variable* v, const _141461560_VarType& t) {
    _141461560_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x4 and stores it in the output variable.
// src: reasoned name
_141461560_Variable* BindScriptObject_141461560(_141461560_Variable* out, void* obj, _141461560_VM* vm) {
    InitType_141461560(&out->type);
    out->value = 0;
    if (obj) {
        _141461560_VarType vt;
        {
            _141461560_TypePtr tp;
            _141461560_VarType tmp;
            _141461560_VarType def;
            _141461560_VarType* p;
            if (vm->ResolveType(0x4, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        _141461560_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x4, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_7(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141461560_VarType tmp2;
            ResetVar_141461560(out, *BSScript_TypeInfo_ctor_2(&tmp2, info, false));
            BSScript_Variable_FromObject(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_141461560

// @f4 0x1414617a0
// <lambda_49f26e00ce3d8eeca38983cc88a756fd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1414617b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_49f26e00_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1414617b0

// @f4 0x1414617c0
// <lambda_49f26e00ce3d8eeca38983cc88a756fd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1414617d0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_49f26e00(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1414617d0

// @f4 0x1414617f0
// <lambda_680ea244a13d96af653e6c44166dfcf3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141461800 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_680ea244_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141461800

// @f4 0x141461840
// <lambda_680ea244a13d96af653e6c44166dfcf3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141461850 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_680ea244(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141461850

// @f4 0x141461900
// <lambda_d6da2abad082ead32bcdcbdf1409af20>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141461910 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d6da2aba_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141461910

// @f4 0x141461950
// <lambda_d6da2abad082ead32bcdcbdf1409af20>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141461960 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d6da2aba(ManagedObject* const& object)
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
}   // namespace f4m_141461960

// @f4 0x1414619b0
// BSScript::Internal::BindCObject<Actor>   bsscripttypetraitsobject.inl:21
namespace f4m_1414619c0 {
struct SharedCounted;
struct SharedCountedVTable {
    void (*destroy)(SharedCounted* self, uint32_t flags);
};
struct SharedCounted {
    SharedCountedVTable* vtable;
    uint32_t refCount;
    uint32_t field_0c;
    void* payload;
};

struct Pair {
    void* field_00;
    SharedCounted* shared;
};

struct Holder {
    Pair* pair;
};

struct Sink;
struct SinkVTable {
    void* slot_00;
    bool (*accept)(Sink* self, uint32_t value, void* item);
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* (*current)(Sink* self);
    void* (*open)(Sink* self, uint32_t kind, void* context);
};
struct Sink {
    SinkVTable* vtable;
};

struct Source;
struct SourceVTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* slot_30;
    void* slot_38;
    void* slot_40;
    void* slot_48;
    void* slot_50;
    void* slot_58;
    bool (*probe)(Source* self, void* payload, uint32_t* result);
    void* slot_0x68;
    void* slot_70;
    void* slot_78;
    void* slot_80;
    void* slot_88;
    void* slot_90;
    void* slot_98;
    void* slot_a0;
    void* slot_a8;
    void* slot_b0;
    void* slot_b8;
    void* slot_c0;
    void* slot_c8;
    void* slot_d0;
    void* slot_d8;
    void* slot_e0;
    void* slot_e8;
    void* slot_f0;
    void* slot_f8;
    void* slot_100;
    void* slot_108;
    void* slot_110;
    void* slot_118;
    void* slot_120;
    void* slot_128;
    void* slot_130;
    void* slot_138;
    void* slot_140;
    void* slot_148;
    void* slot_150;
    void* slot_158;
    void* slot_160;
    void* slot_168;
    void* slot_170;
    void* slot_178;
    void* slot_180;
    void* slot_188;
    void* slot_190;
    void* slot_198;
    void* slot_1a0;
    void* (*target)(Source* self);
};
struct Source {
    SourceVTable* vtable;
};

void BSScript_ObjectBindPolicy_BindObject(void* object, Holder* holder, void* item);

// Generic: forwards a shared item through a sink when the probe accepts it.
void BSScript_Internal_BindCObject(Holder* holder, void* context, Sink* sink, Source* source)
{
    SharedCounted* held = 0;
    uint32_t value = 0;
    if (holder->pair->shared) {
        held = holder->pair->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&held->refCount));
    }
    if (source->vtable->probe(source, &held->payload, &value)) {
        void* item = sink->vtable->open(sink, 0x41, context);
        if (sink->vtable->accept(sink, value, item) || item == sink->vtable->current(sink)) {
            BSScript_ObjectBindPolicy_BindObject(source->vtable->target(source), holder, item);
        }
    }
    if (held) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            held->vtable->destroy(held, 1);
        }
    }
}
}   // namespace f4m_1414619c0

// @f4 0x141461a80
// BSScript::Internal::BindCObject<TESForm>   bsscripttypetraitsobject.inl:21
namespace f4m_141461a90 {
struct BSFixedString {
    const char* data;
};

struct NiRefObject {
    virtual ~NiRefObject();
    volatile long refCount;  // 08
};

struct NiObjectNET : NiRefObject {
    BSFixedString name;  // 10
};

struct OwnerData_141461a90 {
    void* unk00;          // 00
    NiObjectNET* object;  // 08
};

struct Owner {
    OwnerData_141461a90* data;  // 00
};

struct Container {
    virtual void Unk00();
    virtual bool IsValidIndex(uint32_t index, void* item);  // 08
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void* GetEnd();                       // 30
    virtual void* Find(void* key, void* value);   // 38
};

struct Registry {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual bool Lookup(BSFixedString* name, uint32_t* index);  // 60
};

struct RegistryEx_141461a90 : Registry {
    virtual void Unk68(); virtual void Unk70(); virtual void Unk78(); virtual void Unk80();
    virtual void Unk88(); virtual void Unk90(); virtual void Unk98(); virtual void UnkA0();
    virtual void UnkA8(); virtual void UnkB0(); virtual void UnkB8(); virtual void UnkC0();
    virtual void UnkC8(); virtual void UnkD0(); virtual void UnkD8(); virtual void UnkE0();
    virtual void UnkE8(); virtual void UnkF0(); virtual void UnkF8(); virtual void Unk100();
    virtual void Unk108(); virtual void Unk110(); virtual void Unk118(); virtual void Unk120();
    virtual void Unk128(); virtual void Unk130(); virtual void Unk138(); virtual void Unk140();
    virtual void Unk148(); virtual void Unk150(); virtual void Unk158(); virtual void Unk160();
    virtual void Unk168(); virtual void Unk170(); virtual void Unk178(); virtual void Unk180();
    virtual void Unk188(); virtual void Unk190(); virtual void Unk198(); virtual void Unk1A0();
    virtual void* GetManager();  // 1A8
};

void BSScript_ObjectBindPolicy_BindObject(void* manager, Owner* owner, void* item);

void BSScript_Internal_BindCObject_2(Owner* owner, void* key, Container* container, RegistryEx_141461a90* registry)
{
    uint32_t index = 0;
    NiObjectNET* object = 0;
    if (owner->data->object) {
        object = owner->data->object;
        _InterlockedIncrement(&object->refCount);
    }
    if (registry->Lookup(&object->name, &index)) {
        void* item = container->Find(0, key);
        if (container->IsValidIndex(index, item) || item == container->GetEnd()) {
            BSScript_ObjectBindPolicy_BindObject(registry->GetManager(), owner, item);
        }
    }
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }
}
}   // namespace f4m_141461a90

// @f4 0x141461b50
// BSScript::Internal::BindCObject<BGSMod::Attachment::Mod>   bsscripttypetraitsobject.inl:21
namespace f4m_141461b60 {
// src: reasoned from the code. Reference-counted payload: the vtable pointer sits at +0,
// the atomic reference count at +0x08 and the value the source validates at +0x10.
struct Payload {
    virtual ~Payload();
    volatile long references;   // +0x08
    int pad0c;
    void* value;                // +0x10
};

// src: reasoned from the code. The owner's link keeps the payload pointer at +0x08.
struct PayloadLink {
    void* unk00;
    Payload* payload;           // +0x08
};

// src: reasoned from the code. Resolver: slot 1 accepts an id plus a payload handle,
// slot 6 returns the default handle, slot 7 resolves a payload id (0x2B here).
struct PayloadResolver {
    virtual void vm00();
    virtual bool vm01(int id, void* payload);   // +0x08
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void* vm06();                        // +0x30
    virtual void* vm07(int kind, void* key);     // +0x38
};

// src: reasoned from the code. Source: slot 12 reads the payload value into an id,
// slot 53 returns the service the dispatch is forwarded to.
struct PayloadSource {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual bool vm12(void* value, int* id);     // +0x60
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void* vm53();                        // +0x1a8
};

extern void BSScript_ObjectBindPolicy_BindObject(void* service, PayloadLink** owner, void* handle);

// src: reasoned name. Resolves the payload held by the owner's link, validates it against
// the owning object, and forwards the resolved handle to the service when it is accepted.
void BSScript_Internal_BindCObject_3(PayloadLink** self, void* key, PayloadResolver* resolver,
                   PayloadSource* source)
{
    int id = 0;
    Payload* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (source->vm12(&held->value, &id)) {
        void* handle = resolver->vm07(0x90, key);
        if (resolver->vm01(id, handle) || handle == resolver->vm06()) {
            BSScript_ObjectBindPolicy_BindObject(source->vm53(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace f4m_141461b60

// @f4 0x141461c20
// BSScript::Internal::BindCObject<BGSLocation>   bsscripttypetraitsobject.inl:21
namespace f4m_141461c30 {
namespace BSScript {

class ObjectTypeInfo {
public:
    virtual ~ObjectTypeInfo();

    volatile long refCount; // 08
    BSFixedString name;     // 10
};

class Object {
public:
    void* unk00;              // 00
    ObjectTypeInfo* typeInfo; // 08
};

class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t typeId, uint64_t handle);
    virtual bool IsHandleObjectAvailable(uint64_t handle);
    virtual bool Unk03();
    virtual bool Unk04();
    virtual bool Unk05();
    virtual uint64_t EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t typeId, const void* object);
};

class IObjectBindPolicy;

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual bool GetTypeIDForScriptObject(const BSFixedString& className, uint32_t& typeId);
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual IObjectBindPolicy* GetObjectBindPolicy();
};

} // namespace BSScript

void BSScript_ObjectBindPolicy_BindObject(BSScript::IObjectBindPolicy* policy, BSScript::Object** object, uint64_t handle);

// src: reasoned name (binds a script object to the handle of its native object when the handle fits the script type)
void BindScriptObjectToNative_141461c30(BSScript::Object** object, const void* native, BSScript::IObjectHandlePolicy* handlePolicy,
                              BSScript::IVirtualMachine* vm)
{
    uint32_t typeId = 0;
    BSScript::ObjectTypeInfo* typeInfo = 0;
    if ((*object)->typeInfo) {
        typeInfo = (*object)->typeInfo;
        _InterlockedIncrement(&typeInfo->refCount);
    }
    if (vm->GetTypeIDForScriptObject(typeInfo->name, typeId)) {
        uint64_t handle = handlePolicy->GetHandleForObject(0x6b, native);
        if (handlePolicy->HandleIsType(typeId, handle) || handle == handlePolicy->EmptyHandle()) {
            BSScript_ObjectBindPolicy_BindObject(vm->GetObjectBindPolicy(), object, handle);
        }
    }
    if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0) {
        delete typeInfo;
    }
}
}   // namespace f4m_141461c30

// @f4 0x141461cf0
// BSScript::Internal::BindCObject<TESObjectREFR>   bsscripttypetraitsobject.inl:21
namespace f4m_141461d00 {
struct Shared
{
    virtual void* destroy(uint32_t flags);
    uint32_t refCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Node
{
    void* field_00;
    Shared* shared;
};

struct Wrapper
{
    Node* node;
};

struct Allocator
{
    virtual void slot_00();
    virtual bool slot_08(uint32_t value, void* item);
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void* slot_30();
    virtual void* slot_38(uint32_t size, void* owner);
};

struct Registry;
extern void BSScript_ObjectBindPolicy_BindObject(Registry* registry, void* owner, void* item);

struct Query
{
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool slot_60(void* key, uint32_t* result);
    virtual void slot_68();
    virtual void slot_70();
    virtual void slot_78();
    virtual void slot_80();
    virtual void slot_88();
    virtual void slot_90();
    virtual void slot_98();
    virtual void slot_a0();
    virtual void slot_a8();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void slot_c0();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void slot_d8();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void slot_f0();
    virtual void slot_f8();
    virtual void slot_100();
    virtual void slot_108();
    virtual void slot_110();
    virtual void slot_118();
    virtual void slot_120();
    virtual void slot_128();
    virtual void slot_130();
    virtual void slot_138();
    virtual void slot_140();
    virtual void slot_148();
    virtual void slot_150();
    virtual void slot_158();
    virtual void slot_160();
    virtual void slot_168();
    virtual void slot_170();
    virtual void slot_178();
    virtual void slot_180();
    virtual void slot_188();
    virtual void slot_190();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void BSScript_Internal_BindCObject_5(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
{
    Shared* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->shared) {
        shared = wrapper->node->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->refCount));
    }
    if (query->slot_60(&shared->field_10, &value)) {
        void* item = allocator->slot_38(0x40, owner);
        if (allocator->slot_08(value, item) || item == allocator->slot_30()) {
            BSScript_ObjectBindPolicy_BindObject(query->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->refCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace f4m_141461d00

// @f4 0x141461dc0
// BSScript::Internal::BindCObject<ActorValueInfo>   bsscripttypetraitsobject.inl:21
namespace f4m_141461dd0 {
// src: reasoned from the code. Reference-counted payload: the vtable pointer sits at +0,
// the atomic reference count at +0x08 and the value the source validates at +0x10.
struct Payload {
    virtual ~Payload();
    volatile long references;   // +0x08
    int pad0c;
    void* value;                // +0x10
};

// src: reasoned from the code. The owner's link keeps the payload pointer at +0x08.
struct PayloadLink {
    void* unk00;
    Payload* payload;           // +0x08
};

// src: reasoned from the code. Resolver: slot 1 accepts an id plus a payload handle,
// slot 6 returns the default handle, slot 7 resolves a payload id (0x2B here).
struct PayloadResolver {
    virtual void vm00();
    virtual bool vm01(int id, void* payload);   // +0x08
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void* vm06();                        // +0x30
    virtual void* vm07(int kind, void* key);     // +0x38
};

// src: reasoned from the code. Source: slot 12 reads the payload value into an id,
// slot 53 returns the service the dispatch is forwarded to.
struct PayloadSource {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual bool vm12(void* value, int* id);     // +0x60
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void* vm53();                        // +0x1a8
};

extern void BSScript_ObjectBindPolicy_BindObject(void* service, PayloadLink** owner, void* handle);

// src: reasoned name. Resolves the payload held by the owner's link, validates it against
// the owning object, and forwards the resolved handle to the service when it is accepted.
void BSScript_Internal_BindCObject_6(PayloadLink** self, void* key, PayloadResolver* resolver,
                   PayloadSource* source)
{
    int id = 0;
    Payload* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (source->vm12(&held->value, &id)) {
        void* handle = resolver->vm07(0x62, key);
        if (resolver->vm01(id, handle) || handle == resolver->vm06()) {
            BSScript_ObjectBindPolicy_BindObject(source->vm53(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace f4m_141461dd0

// @f4 0x141461e90
// BSScript::Internal::BindCObject<BGSKeyword>   bsscripttypetraitsobject.inl:21
namespace f4m_141461ea0 {
// src: reasoned from the code. Reference-counted payload: the vtable pointer sits at +0,
// the atomic reference count at +0x08 and the value the source validates at +0x10.
struct Payload {
    virtual ~Payload();
    volatile long references;   // +0x08
    int pad0c;
    void* value;                // +0x10
};

// src: reasoned from the code. The owner's link keeps the payload pointer at +0x08.
struct PayloadLink {
    void* unk00;
    Payload* payload;           // +0x08
};

// src: reasoned from the code. Resolver: slot 1 accepts an id plus a payload handle,
// slot 6 returns the default handle, slot 7 resolves a payload id (0x2B here).
struct PayloadResolver {
    virtual void vm00();
    virtual bool vm01(int id, void* payload);   // +0x08
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void* vm06();                        // +0x30
    virtual void* vm07(int kind, void* key);     // +0x38
};

// src: reasoned from the code. Source: slot 12 reads the payload value into an id,
// slot 53 returns the service the dispatch is forwarded to.
struct PayloadSource {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual bool vm12(void* value, int* id);     // +0x60
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void* vm53();                        // +0x1a8
};

extern void BSScript_ObjectBindPolicy_BindObject(void* service, PayloadLink** owner, void* handle);

// src: reasoned name. Resolves the payload held by the owner's link, validates it against
// the owning object, and forwards the resolved handle to the service when it is accepted.
void BSScript_Internal_BindCObject_7(PayloadLink** self, void* key, PayloadResolver* resolver,
                   PayloadSource* source)
{
    int id = 0;
    Payload* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (source->vm12(&held->value, &id)) {
        void* handle = resolver->vm07(0x4, key);
        if (resolver->vm01(id, handle) || handle == resolver->vm06()) {
            BSScript_ObjectBindPolicy_BindObject(source->vm53(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace f4m_141461ea0

// @f4 0x141463d00
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><<lambda_ebb4163806b7c3891829b7867c6fae15> >   bstscrapfunction.h:74
namespace f4m_141463d10 {
// The stored callable (std::_Func_impl for the captured lambda) lives on the
// thread's scrap heap.  src: RTTI (the lambda's _Func_impl vtable).
extern "C" {
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];
extern char DAT_142db52b8[];
void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, unsigned int bytes, unsigned int align);
}

// The two words captured by the lambda.  src: RTTI
struct CapturedState {
    void* first;
    void* second;
};

// The empty per-thread scrap allocator.  src: RTTI
struct ScrapAllocator {
    ScrapAllocator() {}
    ~ScrapAllocator() {}
};

// One allocated callable: vptr, captured state and the empty allocator.
struct StoredCallback {
    StoredCallback(const CapturedState& value, const ScrapAllocator& alloc)
        : vtable(DAT_142db52b8), captured(value), allocator(alloc)
    {
    }
    void* vtable;
    CapturedState captured;
    ScrapAllocator allocator;
};

struct FUN_141463d10_target {
    void* field0;
    void* field8;
    void* field10;
    StoredCallback* callback;
};

FUN_141463d10_target* BSTThreadScrapFunction_ctor(FUN_141463d10_target* self, const CapturedState* captured)
{
    __declspec(align(16)) CapturedState value = *captured;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    void* memory = ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0x20, 8);
    if (memory)
        self->callback = new (memory) StoredCallback(value, ScrapAllocator());
    else
        self->callback = 0;
    return self;
}
}   // namespace f4m_141463d10

// @f4 0x1414640f0
// BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)>::BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)><GameScript::SingleSimpleArgument<bool> >   bstscrapfunction.h:74
namespace f4m_141464100 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<SingleSimpleArgument<...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142db5078[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript SingleSimpleArgument<...>: the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct SingleSimpleArgumentCallable_141464100 {
    uint8_t field00;
    uint8_t unknown01[0x7];
    uint64_t field08;
    SingleSimpleArgumentCallable_141464100(const SingleSimpleArgumentCallable_141464100& other)
        : field00(other.field00), field08(other.field08) {}
};

// The stored function object for this callable.
struct SingleSimpleArgumentFunctionImpl_141464100 {
    const void* vtable;
    SingleSimpleArgumentCallable_141464100 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit SingleSimpleArgumentFunctionImpl_141464100(const SingleSimpleArgumentCallable_141464100& source) : vtable(DAT_142db5078), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* ThreadScrapFunction_SingleSimpleArgument_Construct_141464100(ScriptArrayCallbackFunction* function, const SingleSimpleArgumentCallable_141464100& source)
{
    ThreadScrapSTLAllocator allocator;
    SingleSimpleArgumentCallable_141464100 callable(source);
    void* block = allocator.allocate(sizeof(SingleSimpleArgumentFunctionImpl_141464100));
    function->impl = block ? new (block) SingleSimpleArgumentFunctionImpl_141464100(callable) : 0;
    return function;
}
}   // namespace f4m_141464100

// @f4 0x141464d10
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &),GameScript::SingleSimpleArgument<bool> >   bstscrapfunction.h:51
namespace f4m_141464d20 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<SingleSimpleArgument<...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const DAT_142db5078[];

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript SingleSimpleArgument<...>: the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct SingleSimpleArgumentCallable_141464d20 {
    uint8_t field00;
    uint8_t unknown01[0x7];
    uint64_t field08;
    SingleSimpleArgumentCallable_141464d20(const SingleSimpleArgumentCallable_141464d20& other)
        : field00(other.field00), field08(other.field08) {}
};

// The stored function object for this callable.
struct SingleSimpleArgumentFunctionImpl_141464d20 {
    const void* vtable;
    SingleSimpleArgumentCallable_141464d20 callable;
    ThreadScrapAllocatorCopy allocator;
    explicit SingleSimpleArgumentFunctionImpl_141464d20(const SingleSimpleArgumentCallable_141464d20& source) : vtable(DAT_142db5078), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* ThreadScrapFunction_SingleSimpleArgument_Construct_141464d20(ScriptArrayCallbackFunction* function, const SingleSimpleArgumentCallable_141464d20& source)
{
    ThreadScrapSTLAllocator allocator;
    SingleSimpleArgumentCallable_141464d20 callable(source);
    void* block = allocator.allocate(sizeof(SingleSimpleArgumentFunctionImpl_141464d20));
    function->impl = block ? new (block) SingleSimpleArgumentFunctionImpl_141464d20(callable) : 0;
    return function;
}
}   // namespace f4m_141464d20

// @f4 0x141464dc0
// BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator>::ForEach<<lambda_2311f1ee735cf75988b615332cd971d5> >   bstarray.h:712
namespace f4m_141464dd0 {
struct Item;
struct Visitor;

uint32_t lambda_2311f1ee_op_call(Visitor* visitor, Item* item);

struct ItemArray
{
    Item** entries;
    uint8_t reserved[8];
    uint32_t count;

    Item** GetIterator(uint32_t index)
    {
        Item** iterator = 0;
        if (count)
        {
            iterator = entries + index;
        }
        return iterator;
    }

    uint32_t BSTArray_ForEach(Visitor* visitor);
};

// Calls the visitor on each item; stops at the first result other than 1 and returns it.
uint32_t ItemArray::BSTArray_ForEach(Visitor* visitor)
{
    Item** begin = GetIterator(0);
    Item** end = GetIterator(count);
    Item** current = begin;
    uint32_t result = 1;
    while (current != end)
    {
        result = lambda_2311f1ee_op_call(visitor, *current);
        if (result != 1)
        {
            break;
        }
        ++current;
    }
    return result;
}
}   // namespace f4m_141464dd0

// @f4 0x141464e30
// BSTArray<BGSBaseAlias *,BSTArrayHeapAllocator>::ForEach<<lambda_f84effd3b931da7e09b324113b63d21a> >   bstarray.h:712
namespace f4m_141464e40 {
struct Item;
struct Record;

struct RecordFactory
{
    typedef Record* (*CreateRecord)(RecordFactory*, uint32_t, Item*);
    CreateRecord* dispatch;
};

struct RecordSink
{
    typedef void (*StoreRecord)(RecordSink*, Record*);
    StoreRecord* dispatch;
};

struct VisitorServices
{
    unsigned char state[0x208];
    RecordFactory* factory;
    void* registry;
    RecordSink* sink;
};

struct RecordVisitor
{
    VisitorServices* services;

    void Visit(Item* item)
    {
        RecordFactory* factory = services->factory;
        Record* record = factory->dispatch[7](factory, 0xa0, item);
        RecordSink* sink = services->sink;
        sink->dispatch[33](sink, record);
    }
};

struct ItemArray
{
    Item** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    Item** GetIterator(uint32_t index) const
    {
        Item** position = 0;
        if (count)
        {
            position = entries + index;
        }
        return position;
    }
};

uint32_t BSTArray_ForEach_2(const ItemArray* items, RecordVisitor* visitor)
{
    Item** begin = items->GetIterator(0);
    Item** end = items->GetIterator(items->count);
    for (; begin != end; ++begin)
    {
        visitor->Visit(*begin);
    }
    return 1;
}
}   // namespace f4m_141464e40

// @f4 0x141464ed0
// TESObjectCELL::ForEachReference<<lambda_cf63525a3d929db565d47aa54373a8f5> >   tesobjectcell.h:780
namespace f4m_141464ee0 {
void BSSpinLock_Lock(BSSpinLock* lock, int spinCount);
int lambda_cf63525a_op_call(void* context, void* item);

struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct LockedContainer {
    char field_00[0x70];
    ItemArray items;
    char field_88[0x38];
    BSSpinLock lock;
};

struct SpinLockGuard {
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Calls a function on each element, last to first, while it keeps returning one.
int TESObjectCELL_ForEachReference(LockedContainer* container, void* context)
{
    SpinLockGuard guard(&container->lock);
    int result = 1;
    for (int64_t index = static_cast<int>(container->items.base.size) - 1; index >= 0 && result == 1; --index) {
        void* item = static_cast<void**>(container->items.allocator.data)[index];
        result = lambda_cf63525a_op_call(context, item);
    }
    return result;
}
}   // namespace f4m_141464ee0

// @f4 0x141465ee0
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_20bd48cc4695620b1b9bf55287c67586> &,BSTThreadScrapSTLAllocat   functional:515
namespace f4m_141465ef0 {
// Installs a cached callback by allocating a _Func_impl-style wrapper for a
// lambda closure.  src: RTTI (vtable of std::_Func_impl over
// <lambda_20bd48cc4695620b1b9bf55287c67586>)
extern "C" {
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];
extern char DAT_142db4f78[];
void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* allocator, uint32_t bytes, uint32_t alignment);
}

typedef volatile uint32_t shared_word;

struct CallableObj {
    uint64_t callable0;
    uint64_t callable1;
};

struct FuncImplStorage {
    void* vftable;
    CallableObj callable;
    void* allocator;
};

struct CallbackHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    FuncImplStorage* callback;
};

void std_Func_class_Reset_alloc(CallbackHolder* self, CallableObj* closure)
{
    CallbackHolder* holder = self;
    CallableObj* captured = closure;
    uint32_t scratch = 0;
    *(shared_word*)&scratch = 0;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    const uint32_t bytes = sizeof(FuncImplStorage);
    FuncImplStorage* stored = static_cast<FuncImplStorage*>(ScrapHeap_Allocate(heap, bytes, bytes - 0x18));
    if (stored) {
        stored->vftable = &DAT_142db4f78;
        stored->callable = *captured;
        holder->callback = stored;
    } else {
        holder->callback = nullptr;
    }
    (void)scratch;
}
}   // namespace f4m_141465ef0

// @f4 0x141466020
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_2f5dbdab527b375862b772755a0f8758> &,BSTThreadScrapSTLAllocat   functional:515
namespace f4m_141466030 {
// The stored callback target for a std::function<bool(BSScrapArray<BSScript::Variable>&)>
// keeps its callable and allocator in a heap block taken from the engine's per-thread
// scrap memory.  src: RTTI (the target's vtable is std::_Func_impl with
// BSTThreadScrapSTLAllocator and the BSScrapArray argument).

extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;
extern "C" char DAT_142db4f38;

extern "C" void MemoryManager_UpdateInitState(void* memory, uint32_t* state);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* memory);
extern "C" void* ScrapHeap_Allocate(void* memory, uint64_t size, uint64_t align);

// Returns this thread's scrap memory, creating the shared one on first use.
inline void* GetScrapHeap()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
}

// Allocator for the stored callback target: the block comes from the scrap heap.
template <class T>
class ScrapFunctionAllocator {
public:
    ScrapFunctionAllocator() {}
    ~ScrapFunctionAllocator() {}
    template <class U>
    ScrapFunctionAllocator(const ScrapFunctionAllocator<U>&)
    {
    }
    T* allocate(uint64_t count)
    {
        return static_cast<T*>(ScrapHeap_Allocate(GetScrapHeap(), count * sizeof(T), 8));
    }
    void deallocate(T*, uint64_t) {}
};

// The two words a callback captures.
struct ScrapFunctionTarget {
    void* first;
    void* second;
};

// One allocated callback target: its vtable, the captured words and its allocator.
struct ScrapFunctionImpl {
    ScrapFunctionImpl(const ScrapFunctionTarget& value, const ScrapFunctionAllocator<ScrapFunctionImpl>& alloc)
        : vtable(&DAT_142db4f38), target(value), allocator(alloc)
    {
    }
    void* vtable;
    ScrapFunctionTarget target;
    ScrapFunctionAllocator<ScrapFunctionImpl> allocator;
};

// The function object: inline storage first, the allocated target at 0x18.
struct ScrapFunctionHolder {
    void* inlineStorage[3];
    ScrapFunctionImpl* impl;
};

void std_Func_class_Reset_alloc_2(ScrapFunctionHolder* holder, const ScrapFunctionTarget* target, ScrapFunctionAllocator<void> given)
{
    void* memory = 0;
    ScrapFunctionImpl* impl = 0;
    if (sizeof(ScrapFunctionImpl) <= sizeof(holder->inlineStorage)) {
        memory = holder->inlineStorage;
        impl = ::new (memory) ScrapFunctionImpl(*target, given);
    } else {
        ScrapFunctionAllocator<ScrapFunctionImpl> allocator = given;
        memory = allocator.allocate(1);
        impl = ::new (memory) ScrapFunctionImpl(*target, allocator);
    }
    holder->impl = impl;
}
}   // namespace f4m_141466030

// @f4 0x141467c40
// GameScript::SingleSimpleArgument<bool>::operator()   bgsgamescriptargumenthelpers.h:51
namespace f4m_141467c50 {
// src: PDB 1.10.155
extern unsigned tls_index;
extern __declspec(thread) int etMemContextS;

extern unsigned int BSScript_TypeInfo_GetRawType(const void* typeInfo);
extern void BSTArray_SetSize(void* array, unsigned int newSize);
extern void BSScript_Variable_Cleanup(void* variable);

struct AllocationTagScope
{
    int saved;
    AllocationTagScope(int tag) throw() : saved(etMemContextS) { etMemContextS = tag; }
    ~AllocationTagScope() throw() { etMemContextS = saved; }
};

struct BSScript_TypeInfo {
    union {
        void* pComplexTypeInfo;
        uint32_t eRawType;
    } uData;

    BSScript_TypeInfo(uint32_t rawType = 0) {
        uData.pComplexTypeInfo = 0;
        uData.eRawType = rawType;
    }

    uint32_t GetRawType() const {
        return BSScript_TypeInfo_GetRawType(this);
    }
};

struct BSScript_Variable {
    BSScript_TypeInfo VarType;
    uint64_t uiValue;

    void Swap(BSScript_Variable& other) {
        BSScript_TypeInfo tempType = VarType;
        VarType = other.VarType;
        other.VarType = tempType;

        uint64_t tempVal = uiValue;
        uiValue = other.uiValue;
        other.uiValue = tempVal;
    }
};

template <typename T>
struct TypeTraits;

template <>
struct TypeTraits<bool> {
    static BSScript_Variable* CreateVarFromValue(BSScript_Variable* result, bool value) {
        result->VarType = BSScript_TypeInfo(5);
        result->uiValue = 0;
        if (result->VarType.GetRawType() == 5) {
            result->uiValue = value ? 1 : 0;
        }
        return result;
    }
};

struct BSScrapArray_Variable {
    void* pScrapHeap;
    BSScript_Variable* pBuffer;
    uint32_t uiAllocSize;
    uint32_t pad14;
    uint32_t size;
};

namespace GameScript {
    template <typename T>
    struct SingleSimpleArgument {
        const T TheValue;
        void* rVM;

        bool operator()(BSScrapArray_Variable& arArgs);
    };
}

// GameScript::SingleSimpleArgument<bool>::operator()  // src: PDB 1.10.155
bool GameScript::SingleSimpleArgument<bool>::operator()(BSScrapArray_Variable& arArgs)
{
    AllocationTagScope scope(18);

    BSTArray_SetSize(&arArgs, 1);

    BSScript_Variable var;
    TypeTraits<bool>::CreateVarFromValue(&var, TheValue);

    var.Swap(arArgs.pBuffer[0]);

    BSScript_Variable_Cleanup(&var);

    return true;
}
}   // namespace f4m_141467c50

// @f4 0x141467ff0
// BSTEventSink<BGSLocationLoadedEvent>::`scalar deleting destructor'
namespace f4m_141468000 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSLocationLoadedEvent;

// src: RTTI (BSTEventSink<BGSLocationLoadedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSLocationLoadedEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468000

// @f4 0x141468040
// BSTEventSink<BGSOnPlayerCompanionDismiss>::`scalar deleting destructor'
namespace f4m_141468050 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSOnPlayerCompanionDismiss;

// src: RTTI (BSTEventSink<BGSOnPlayerCompanionDismiss>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* BSTEventSink<BGSOnPlayerCompanionDismiss>::BSTEventSink_scalar_deleting_destructor_2(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468050

// @f4 0x141468090
// BSTEventSink<BGSOnPlayerCreateRobotEvent>::`scalar deleting destructor'
namespace f4m_1414680a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSOnPlayerCreateRobotEvent;

// src: RTTI (BSTEventSink<BGSOnPlayerCreateRobotEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_3(unsigned int flags);
};

template <>
void* BSTEventSink<BGSOnPlayerCreateRobotEvent>::BSTEventSink_scalar_deleting_destructor_3(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1414680a0

// @f4 0x1414680e0
// BSTEventSink<BGSOnPlayerEnterVertibirdEvent>::`scalar deleting destructor'
namespace f4m_1414680f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSOnPlayerEnterVertibirdEvent;

// src: RTTI (BSTEventSink<BGSOnPlayerEnterVertibirdEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_4(unsigned int flags);
};

template <>
void* BSTEventSink<BGSOnPlayerEnterVertibirdEvent>::BSTEventSink_scalar_deleting_destructor_4(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1414680f0

// @f4 0x141468130
// BSTEventSink<BGSOnPlayerFallLongDistances>::`scalar deleting destructor'
namespace f4m_141468140 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSOnPlayerFallLongDistances;

// src: RTTI (BSTEventSink<BGSOnPlayerFallLongDistances>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_5(unsigned int flags);
};

template <>
void* BSTEventSink<BGSOnPlayerFallLongDistances>::BSTEventSink_scalar_deleting_destructor_5(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468140

// @f4 0x141468180
// BSTEventSink<BGSOnPlayerFireWeaponEvent>::`scalar deleting destructor'
namespace f4m_141468190 {
class MemoryManager;
struct BGSOnPlayerFireWeaponEvent;

template <class Event>
struct BSTEventSink {
    const void* const* dispatch;
};

typedef BSTEventSink<BGSOnPlayerFireWeaponEvent> PlayerFireEventSink;

extern const void* const DAT_142db3fe8[];
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: RTTI (the player fire event sink) and the optional storage release in its deleting destructor.
PlayerFireEventSink* DestroyPlayerFireEventSink(PlayerFireEventSink* sink, uint32_t flags)
{
    sink->dispatch = DAT_142db3fe8;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, sink, false);
    }
    return sink;
}
}   // namespace f4m_141468190

// @f4 0x1414681d0
// BSTEventSink<BGSOnPlayerHealTeammateEvent>::`scalar deleting destructor'
namespace f4m_1414681e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSOnPlayerHealTeammateEvent;

// src: RTTI (BSTEventSink<BGSOnPlayerHealTeammateEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_6(unsigned int flags);
};

template <>
void* BSTEventSink<BGSOnPlayerHealTeammateEvent>::BSTEventSink_scalar_deleting_destructor_6(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1414681e0

// @f4 0x141468220
// BSTEventSink<BGSOnPlayerModArmorWeaponEvent>::`scalar deleting destructor'
namespace f4m_141468230 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSOnPlayerModArmorWeaponEvent;

// src: RTTI (BSTEventSink<BGSOnPlayerModArmorWeaponEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_7(unsigned int flags);
};

template <>
void* BSTEventSink<BGSOnPlayerModArmorWeaponEvent>::BSTEventSink_scalar_deleting_destructor_7(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468230

// @f4 0x141468270
// BSTEventSink<BGSOnPlayerModRobotEvent>::`scalar deleting destructor'
namespace f4m_141468280 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

struct BGSOnPlayerModRobotEvent;
template <class Event> class BSTEventSource;

// src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Deleting destructor of the robot-mod event sink: destroys it and frees it when asked to.
BSTEventSink<BGSOnPlayerModRobotEvent>* BSTEventSink_scalar_deleting_destructor_8(BSTEventSink<BGSOnPlayerModRobotEvent>* sink, uint32_t flags)
{
    sink->BSTEventSink<BGSOnPlayerModRobotEvent>::~BSTEventSink();
    if (flags & 1)
        MemoryManager_Deallocate(GetMemoryManager(), sink, false);
    return sink;
}
}   // namespace f4m_141468280

// @f4 0x1414682c0
// BSTEventSink<BGSOnPlayerSwimmingEvent>::`scalar deleting destructor'
namespace f4m_1414682d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSOnPlayerSwimmingEvent;

// src: RTTI (BSTEventSink<BGSOnPlayerSwimmingEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_9(unsigned int flags);
};

template <>
void* BSTEventSink<BGSOnPlayerSwimmingEvent>::BSTEventSink_scalar_deleting_destructor_9(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1414682d0

// @f4 0x141468310
// BSTEventSink<BGSOnPlayerUseWorkBenchEvent>::`scalar deleting destructor'
namespace f4m_141468320 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSOnPlayerUseWorkBenchEvent;

// src: RTTI (BSTEventSink<BGSOnPlayerUseWorkBenchEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_10(unsigned int flags);
};

template <>
void* BSTEventSink<BGSOnPlayerUseWorkBenchEvent>::BSTEventSink_scalar_deleting_destructor_10(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468320

// @f4 0x141468360
// BSTEventSink<BGSOnSpeechChallengeAvailable>::`scalar deleting destructor'
namespace f4m_141468370 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSOnSpeechChallengeAvailable;

// src: RTTI (BSTEventSink<BGSOnSpeechChallengeAvailable>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_11(unsigned int flags);
};

template <>
void* BSTEventSink<BGSOnSpeechChallengeAvailable>::BSTEventSink_scalar_deleting_destructor_11(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468370

// @f4 0x1414683b0
// BSTEventSink<Workshop::ItemGrabbedEvent>::`scalar deleting destructor'
namespace f4m_1414683c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace Workshop {
    struct ItemGrabbedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UItemGrabbedEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::ItemGrabbedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<Workshop::ItemGrabbedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<Workshop::ItemGrabbedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<Workshop::ItemGrabbedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1414683c0

// @f4 0x141468400
// BSTEventSink<Workshop::ItemMovedEvent>::`scalar deleting destructor'
namespace f4m_141468410 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace Workshop {
    struct ItemMovedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UItemMovedEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::ItemMovedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<Workshop::ItemMovedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<Workshop::ItemMovedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<Workshop::ItemMovedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141468410

// @f4 0x141468450
// BSTEventSink<Workshop::ItemRepairedEvent>::`scalar deleting destructor'
namespace f4m_141468460 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace Workshop {
    struct ItemRepairedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UItemRepairedEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::ItemRepairedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<Workshop::ItemRepairedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<Workshop::ItemRepairedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<Workshop::ItemRepairedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141468460

// @f4 0x1414684a0
// BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>::`scalar deleting destructor'
namespace f4m_1414684b0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct PipboyTransmitterDetectionSink
{
    const void* const* dispatch;
    PipboyTransmitterDetectionSink* BSTEventSink_scalar_deleting_destructor_12(uint32_t flags);
};

extern const void* const DAT_142db40a8[];

PipboyTransmitterDetectionSink* PipboyTransmitterDetectionSink::BSTEventSink_scalar_deleting_destructor_12(uint32_t flags)
{
    dispatch = DAT_142db40a8;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1414684b0

// @f4 0x1414684f0
// BSTEventSink<Workshop::PowerOffEvent>::`scalar deleting destructor'
namespace f4m_141468500 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142db43a8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTEventSink_scalar_deleting_destructor_13(void** self, uint32_t flags) {
    *self = DAT_142db43a8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141468500

// @f4 0x141468540
// BSTEventSink<Workshop::PowerOnEvent>::`scalar deleting destructor'
namespace f4m_141468550 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142db43c0[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTEventSink_scalar_deleting_destructor_14(void** self, uint32_t flags) {
    *self = DAT_142db43c0;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141468550

// @f4 0x141468590
// BSTEventSink<TESActivateEvent>::`scalar deleting destructor'
namespace f4m_1414685a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESActivateEvent;

// src: RTTI (BSTEventSink<TESActivateEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_15(unsigned int flags);
};

template <>
void* BSTEventSink<TESActivateEvent>::BSTEventSink_scalar_deleting_destructor_15(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1414685a0

// @f4 0x1414685e0
// BSTEventSink<TESActiveEffectApplyRemoveEvent>::`scalar deleting destructor'
namespace f4m_1414685f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESActiveEffectApplyRemoveEvent;

// src: RTTI (BSTEventSink<TESActiveEffectApplyRemoveEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_16(unsigned int flags);
};

template <>
void* BSTEventSink<TESActiveEffectApplyRemoveEvent>::BSTEventSink_scalar_deleting_destructor_16(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1414685f0

// @f4 0x141468630
// BSTEventSink<TESActorLocationChangeEvent>::`scalar deleting destructor'
namespace f4m_141468640 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESActorLocationChangeEvent;

// src: RTTI (BSTEventSink<TESActorLocationChangeEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_17(unsigned int flags);
};

template <>
void* BSTEventSink<TESActorLocationChangeEvent>::BSTEventSink_scalar_deleting_destructor_17(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468640

// @f4 0x141468680
// BSTEventSink<TESBookReadEvent>::`scalar deleting destructor'
namespace f4m_141468690 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct TESBookReadEvent;

template<class Event>
struct BSTEventSink
{
    virtual ~BSTEventSink() {}
    virtual uint32_t ReceiveEvent(const Event& event, void* source);
};

struct BookReadSink : BSTEventSink<TESBookReadEvent>
{
    BookReadSink* BSTEventSink_scalar_deleting_destructor_18(uint32_t flags);
};

BookReadSink* BookReadSink::BSTEventSink_scalar_deleting_destructor_18(uint32_t flags)
{
    this->BSTEventSink<TESBookReadEvent>::~BSTEventSink();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }

    return this;
}
}   // namespace f4m_141468690

// @f4 0x1414686d0
// BSTEventSink<TESCellAttachDetachEvent>::`scalar deleting destructor'
namespace f4m_1414686e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESCellAttachDetachEvent;

// src: RTTI (BSTEventSink<TESCellAttachDetachEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_19(unsigned int flags);
};

template <>
void* BSTEventSink<TESCellAttachDetachEvent>::BSTEventSink_scalar_deleting_destructor_19(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1414686e0

// @f4 0x141468720
// BSTEventSink<TESCellFullyLoadedEvent>::`scalar deleting destructor'
namespace f4m_141468730 {
// vftable of BSTEventSink<TESCellFullyLoadedEvent>.  src: RTTI
extern const void* const DAT_142db4138[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for BSTEventSink<TESCellFullyLoadedEvent>.
struct EventSink141468730 {
    const void* const* vftable;

    EventSink141468730* BSTEventSink_scalar_deleting_destructor_20(uint32_t flags);
};

// src: RTTI - BSTEventSink<TESCellFullyLoadedEvent>, virtual function slot 0: scalar deleting destructor.
EventSink141468730* EventSink141468730::BSTEventSink_scalar_deleting_destructor_20(uint32_t flags)
{
    vftable = DAT_142db4138;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141468730

// @f4 0x141468770
// BSTEventSink<TESCombatEvent>::`scalar deleting destructor'
namespace f4m_141468780 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESCombatEvent;

// src: RTTI (BSTEventSink<TESCombatEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_21(unsigned int flags);
};

template <>
void* BSTEventSink<TESCombatEvent>::BSTEventSink_scalar_deleting_destructor_21(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468780

// @f4 0x1414687c0
// BSTEventSink<TESCommandModeCompleteCommandEvent>::`scalar deleting destructor'
namespace f4m_1414687d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESCommandModeCompleteCommandEvent;

// src: RTTI (BSTEventSink<TESCommandModeCompleteCommandEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_22(unsigned int flags);
};

template <>
void* BSTEventSink<TESCommandModeCompleteCommandEvent>::BSTEventSink_scalar_deleting_destructor_22(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1414687d0

// @f4 0x141468810
// BSTEventSink<TESCommandModeGiveCommandEvent>::`scalar deleting destructor'
namespace f4m_141468820 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESCommandModeGiveCommandEvent;

// src: RTTI (BSTEventSink<TESCommandModeGiveCommandEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_23(unsigned int flags);
};

template <>
void* BSTEventSink<TESCommandModeGiveCommandEvent>::BSTEventSink_scalar_deleting_destructor_23(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468820

// @f4 0x141468860
// BSTEventSink<TESConsciousnessEvent>::`scalar deleting destructor'
namespace f4m_141468870 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142db4240[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ConsciousnessEventSink
{
    const void** vtable;

    ConsciousnessEventSink* BSTEventSink_scalar_deleting_destructor_24(uint8_t deleteFlags);
};

ConsciousnessEventSink* ConsciousnessEventSink::BSTEventSink_scalar_deleting_destructor_24(uint8_t deleteFlags)
{
    vtable = DAT_142db4240;
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141468870

// @f4 0x1414688b0
// BSTEventSink<TESDeferredKillEvent>::`scalar deleting destructor'
namespace f4m_1414688c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESDeferredKillEvent;

// src: RTTI (BSTEventSink<TESDeferredKillEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_25(unsigned int flags);
};

template <>
void* BSTEventSink<TESDeferredKillEvent>::BSTEventSink_scalar_deleting_destructor_25(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1414688c0

// @f4 0x141468900
// BSTEventSink<TESEnterBleedoutEvent>::`scalar deleting destructor'
namespace f4m_141468910 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESEnterBleedoutEvent;

// src: RTTI (BSTEventSink<TESEnterBleedoutEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_26(unsigned int flags);
};

template <>
void* BSTEventSink<TESEnterBleedoutEvent>::BSTEventSink_scalar_deleting_destructor_26(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468910

// @f4 0x141468950
// BSTEventSink<TESEnterSneakingEvent>::`scalar deleting destructor'
namespace f4m_141468960 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESEnterSneakingEvent;

// src: RTTI (BSTEventSink<TESEnterSneakingEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_27(unsigned int flags);
};

template <>
void* BSTEventSink<TESEnterSneakingEvent>::BSTEventSink_scalar_deleting_destructor_27(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468960

// @f4 0x1414689a0
// BSTEventSink<TESEscortWaitStartEvent>::`scalar deleting destructor'
namespace f4m_1414689b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESEscortWaitStartEvent;

// src: RTTI (BSTEventSink<TESEscortWaitStartEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_28(unsigned int flags);
};

template <>
void* BSTEventSink<TESEscortWaitStartEvent>::BSTEventSink_scalar_deleting_destructor_28(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1414689b0

// @f4 0x1414689f0
// BSTEventSink<TESEscortWaitStopEvent>::`scalar deleting destructor'
namespace f4m_141468a00 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESEscortWaitStopEvent;

// src: RTTI (BSTEventSink<TESEscortWaitStopEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_29(unsigned int flags);
};

template <>
void* BSTEventSink<TESEscortWaitStopEvent>::BSTEventSink_scalar_deleting_destructor_29(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468a00

// @f4 0x141468a40
// BSTEventSink<TESExitFurnitureEvent>::`scalar deleting destructor'
namespace f4m_141468a50 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESExitFurnitureEvent;

// src: RTTI (BSTEventSink<TESExitFurnitureEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_30(unsigned int flags);
};

template <>
void* BSTEventSink<TESExitFurnitureEvent>::BSTEventSink_scalar_deleting_destructor_30(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468a50

// @f4 0x141468a90
// BSTEventSink<TESGrabReleaseEvent>::`scalar deleting destructor'
namespace f4m_141468aa0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

struct TESGrabReleaseEvent;

template <class Event>
class BSTEventSource;

// Receiver of one event type.  src: RTTI
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// A sink for grab/release events.
class GrabReleaseSink : public BSTEventSink<TESGrabReleaseEvent>
{
public:
    int ProcessEvent(const TESGrabReleaseEvent& event, BSTEventSource<TESGrabReleaseEvent>* source);

    GrabReleaseSink* BSTEventSink_scalar_deleting_destructor_31(uint32_t flags);
};

// Deleting destructor: tears down to the sink interface and frees the object when asked to.
GrabReleaseSink* GrabReleaseSink::BSTEventSink_scalar_deleting_destructor_31(uint32_t flags)
{
    this->BSTEventSink<TESGrabReleaseEvent>::~BSTEventSink();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_141468aa0

// @f4 0x141468ae0
// BSTEventSink<TESLimbCrippleEvent>::`scalar deleting destructor'
namespace f4m_141468af0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESLimbCrippleEvent;

// src: RTTI (BSTEventSink<TESLimbCrippleEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_32(unsigned int flags);
};

template <>
void* BSTEventSink<TESLimbCrippleEvent>::BSTEventSink_scalar_deleting_destructor_32(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468af0

// @f4 0x141468b30
// BSTEventSink<TESLockChangedEvent>::`scalar deleting destructor'
namespace f4m_141468b40 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESLockChangedEvent;

// src: RTTI (BSTEventSink<TESLockChangedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_33(unsigned int flags);
};

template <>
void* BSTEventSink<TESLockChangedEvent>::BSTEventSink_scalar_deleting_destructor_33(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468b40

// @f4 0x141468b80
// BSTEventSink<TESObjectLoadedEvent>::`scalar deleting destructor'
namespace f4m_141468b90 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESObjectLoadedEvent;

// src: RTTI (BSTEventSink<TESObjectLoadedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_34(unsigned int flags);
};

template <>
void* BSTEventSink<TESObjectLoadedEvent>::BSTEventSink_scalar_deleting_destructor_34(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468b90

// @f4 0x141468bd0
// BSTEventSink<TESObjectREFRTranslationEvent>::`scalar deleting destructor'
namespace f4m_141468be0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESObjectREFRTranslationEvent;

// src: RTTI (BSTEventSink<TESObjectREFRTranslationEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_35(unsigned int flags);
};

template <>
void* BSTEventSink<TESObjectREFRTranslationEvent>::BSTEventSink_scalar_deleting_destructor_35(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468be0

// @f4 0x141468c20
// BSTEventSink<TESOnPCDialogueTargetEvent>::`scalar deleting destructor'
namespace f4m_141468c30 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESOnPCDialogueTargetEvent;

// src: RTTI (BSTEventSink<TESOnPCDialogueTargetEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_36(unsigned int flags);
};

template <>
void* BSTEventSink<TESOnPCDialogueTargetEvent>::BSTEventSink_scalar_deleting_destructor_36(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468c30

// @f4 0x141468c70
// BSTEventSink<TESPickpocketFailedEvent>::`scalar deleting destructor'
namespace f4m_141468c80 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESPickpocketFailedEvent;

// src: RTTI (BSTEventSink<TESPickpocketFailedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_37(unsigned int flags);
};

template <>
void* BSTEventSink<TESPickpocketFailedEvent>::BSTEventSink_scalar_deleting_destructor_37(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468c80

// @f4 0x141468cc0
// BSTEventSink<TESQuestInitEvent>::`scalar deleting destructor'
namespace f4m_141468cd0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESQuestInitEvent;

// src: RTTI (BSTEventSink<TESQuestInitEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_38(unsigned int flags);
};

template <>
void* BSTEventSink<TESQuestInitEvent>::BSTEventSink_scalar_deleting_destructor_38(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468cd0

// @f4 0x141468d10
// BSTEventSink<TESResetEvent>::`scalar deleting destructor'
namespace f4m_141468d20 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESResetEvent;

// src: RTTI (BSTEventSink<TESResetEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_39(unsigned int flags);
};

template <>
void* BSTEventSink<TESResetEvent>::BSTEventSink_scalar_deleting_destructor_39(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468d20

// @f4 0x141468d60
// BSTEventSink<TESSellEvent>::`scalar deleting destructor'
namespace f4m_141468d70 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESSellEvent;

// src: RTTI (BSTEventSink<TESSellEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_40(unsigned int flags);
};

template <>
void* BSTEventSink<TESSellEvent>::BSTEventSink_scalar_deleting_destructor_40(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468d70

// @f4 0x141468db0
// BSTEventSink<TESSwitchRaceCompleteEvent>::`scalar deleting destructor'
namespace f4m_141468dc0 {
struct MemoryManager;
struct TESSwitchRaceCompleteEvent;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, int32_t alignment);

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual void ProcessEvent(const Event& event) = 0;

    BSTEventSink* BSTEventSink_scalar_deleting_destructor_41(uint32_t flags);
};

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Scalar deleting destructor: destroys the sink and frees it when bit 0 of the flags is set.
template <class Event>
BSTEventSink<Event>* BSTEventSink<Event>::BSTEventSink_scalar_deleting_destructor_41(uint32_t flags)
{
    this->BSTEventSink<Event>::~BSTEventSink();
    if (flags & 1)
    {
        FreeMemory(this);
    }
    return this;
}

template class BSTEventSink<TESSwitchRaceCompleteEvent>;
}   // namespace f4m_141468dc0

// @f4 0x141468e00
// BSTEventSink<TESTrapHitEvent>::`scalar deleting destructor'
namespace f4m_141468e10 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESTrapHitEvent;

// src: RTTI (BSTEventSink<TESTrapHitEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_42(unsigned int flags);
};

template <>
void* BSTEventSink<TESTrapHitEvent>::BSTEventSink_scalar_deleting_destructor_42(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141468e10

// @f4 0x141468e50
// BSTEventSink<WorkshopNPCTransferEvent>::`scalar deleting destructor'
namespace f4m_141468e60 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

struct WorkshopNPCTransferEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    BSTEventSink* BSTEventSink_scalar_deleting_destructor_43(uint32_t deletionFlags);
};

template <>
BSTEventSink<WorkshopNPCTransferEvent>*
BSTEventSink<WorkshopNPCTransferEvent>::BSTEventSink_scalar_deleting_destructor_43(uint32_t deletionFlags)
{
    this->BSTEventSink::~BSTEventSink();
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141468e60

// @f4 0x141468ea0
// std::_Func_impl<std::_Callable_obj<<lambda_00842126f1bbffa3508825ec58c727d1>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_141468eb0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141468eb0

// @f4 0x141468ef0
// std::_Func_impl<std::_Callable_obj<<lambda_0bc91e0ed7f0805edf36c7aa85993e84>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_141468f00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141468f00

// @f4 0x141468f40
// std::_Func_impl<std::_Callable_obj<<lambda_184a234d8f4f5896e118ec502d1c0a8a>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_141468f50 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141468f50

// @f4 0x141468f90
// std::_Func_impl<std::_Callable_obj<<lambda_1a447c76d8c737033622fe11b6950011>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_141468fa0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_4(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141468fa0

// @f4 0x141468fe0
// std::_Func_impl<std::_Callable_obj<<lambda_1e19f6a5dec586b6dd5a59f75ceb0d67>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_141468ff0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_5(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141468ff0

// @f4 0x141469030
// std::_Func_impl<std::_Callable_obj<<lambda_20bd48cc4695620b1b9bf55287c67586>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_141469040 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_6(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141469040

// @f4 0x141469080
// std::_Func_impl<std::_Callable_obj<<lambda_2111e863258cf77e7ca2cbf1665b88c4>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_141469090 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142ca2068[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink141469090 {
    const void* const* vftable;

    EventSink141469090* std_Func_impl_scalar_deleting_destructor_7(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink141469090* EventSink141469090::std_Func_impl_scalar_deleting_destructor_7(uint32_t flags)
{
    vftable = DAT_142ca2068;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141469090

// @f4 0x1414690d0
// std::_Func_impl<std::_Callable_obj<<lambda_2f5dbdab527b375862b772755a0f8758>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_1414690e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_8(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1414690e0

// @f4 0x141469120
// std::_Func_impl<std::_Callable_obj<<lambda_88f19725b3d7fe760b64ee2fd2821de0>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_141469130 {
// Deleting destructor (vtable slot 5) of the std::function implementation that holds a script-variable callback
// lambda with the thread scrap allocator: resets the object to std::_Func_base and frees it to the game heap when
// asked to.  The derived class is a stand-in for the std::_Func_impl specialisation (the lambda type is unnamed).

template <class T>
class BSScrapArray;  // src: RTTI

namespace BSScript
{
	class Variable;  // src: RTTI
}

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

typedef std::_Func_base<bool, BSScrapArray<BSScript::Variable>&> VariableCallbackBase;

template <class Callable>
class ScrapFuncImpl : public VariableCallbackBase
{
public:
	ScrapFuncImpl() {}

	virtual VariableCallbackBase* _Copy(void* a_where);
	virtual VariableCallbackBase* _Move(void* a_where);
	virtual bool _Do_call(BSScrapArray<BSScript::Variable>& a_args);
	virtual const std::type_info& _Target_type() const;
	virtual void _Delete_this(bool a_dealloc);
	virtual const void* _Get() const;

	static void operator delete(void* a_memory)
	{
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
		DAT_1438cc980.MemoryManager_Deallocate(a_memory, false);
	}
};

// Instantiating the constructor emits the vtable and with it the deleting destructor.
template ScrapFuncImpl<void>::ScrapFuncImpl();
}   // namespace f4m_141469130

// @f4 0x141469170
// std::_Func_impl<std::_Callable_obj<<lambda_92df1e715e43ea341101b09934dbe1ee>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_141469180 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_9(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141469180

// @f4 0x1414691c0
// std::_Func_impl<std::_Callable_obj<<lambda_a7f34831f1a4f8719fb3c49ce8627133>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_1414691d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_10(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1414691d0

// @f4 0x141469210
// std::_Func_impl<std::_Callable_obj<<lambda_ba86ef1f92ecd3d9fd739fbaa19fede0>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_141469220 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_11(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141469220

// @f4 0x141469260
// std::_Func_impl<std::_Callable_obj<<lambda_c442c15a60c255d7a2bd9f9d1c05158d>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_141469270 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_12(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141469270

// @f4 0x1414692b0
// std::_Func_impl<std::_Callable_obj<<lambda_de53ae0526549b9b00c33bdb878e18ca>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_1414692c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_13(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1414692c0

// @f4 0x141469300
// std::_Func_impl<std::_Callable_obj<<lambda_ebb4163806b7c3891829b7867c6fae15>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_141469310 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_14(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141469310

// @f4 0x141469350
// std::_Func_impl<std::_Callable_obj<<lambda_ebeec7fcb09a1d6d16a3aa7dfd103a48>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_141469360 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_15(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141469360

// @f4 0x1414693a0
// std::_Func_impl<std::_Callable_obj<<lambda_eccc8916bf1950f378565b7cb531f575>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_1414693b0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_16(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1414693b0

// @f4 0x1414693f0
// std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,
namespace f4m_141469400 {
struct MemoryManager;
struct ScriptArgumentResolverOperations;

struct ScriptArgumentResolver
{
    const ScriptArgumentResolverOperations* operations;
};

extern const ScriptArgumentResolverOperations DAT_142ca2068;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

ScriptArgumentResolver* std_Func_impl_scalar_deleting_destructor_17(ScriptArgumentResolver* resolver, unsigned int flags)
{
    resolver->operations = &DAT_142ca2068;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(&DAT_1438cc980, resolver, false);
    }
    return resolver;
}
}   // namespace f4m_141469400

// @f4 0x141469440
// GameScript::BasicEventHandler::`scalar deleting destructor'
namespace f4m_141469450 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void GameScript_BasicEventHandler_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_BasicEventHandler_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GameScript_BasicEventHandler_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141469450

// @f4 0x1414694a0
// BSScript::TypeTraits<BGSMod::Attachment::Mod *>::CreateVarFromValue   bsscripttypetraitsobject.inl:349
namespace f4m_1414694b0 {
void BSScript_Internal_CreateVarFromValue_3(void* apThis);

void* BSScript_TypeTraits_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_3(apThis);
	return apThis;
}
}   // namespace f4m_1414694b0

// @f4 0x1414694c0
// BSScript::TypeTraits<BGSMod::Attachment::Mod const *>::QTypeInfo   bsscripttypetraitsobject.inl:371
namespace f4m_1414694d0 {
extern "C" uint64_t* BSScript_TypeInfo_ctor(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_QTypeInfo(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 144, &p)) {
        src = BSScript_TypeInfo_ctor(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_1414694d0

// @f4 0x141469540
// std::_Func_impl<std::_Callable_obj<<lambda_00842126f1bbffa3508825ec58c727d1>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141469550 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db5278;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_00842126f1bbffa3508825ec58c727d1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_00842126_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db5278;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141469550

// @f4 0x1414695c0
// std::_Func_impl<std::_Callable_obj<<lambda_0bc91e0ed7f0805edf36c7aa85993e84>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1414695d0 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142db50b8[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	void* f0;
	void* f8;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142db50b8), kCallable(a) {}
};

void* std_Func_impl_Copy(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_1414695d0

// @f4 0x141469640
// std::_Func_impl<std::_Callable_obj<<lambda_184a234d8f4f5896e118ec502d1c0a8a>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141469650 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db52f8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_184a234d8f4f5896e118ec502d1c0a8a>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_184a234d_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db52f8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141469650

// @f4 0x1414696c0
// std::_Func_impl<std::_Callable_obj<<lambda_1a447c76d8c737033622fe11b6950011>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1414696d0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db4ff8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_1a447c76d8c737033622fe11b6950011>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_1a447c76_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db4ff8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1414696d0

// @f4 0x141469740
// std::_Func_impl<std::_Callable_obj<<lambda_1e19f6a5dec586b6dd5a59f75ceb0d67>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141469750 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db5138;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_1e19f6a5dec586b6dd5a59f75ceb0d67>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_1e19f6a5_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db5138;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141469750

// @f4 0x1414697c0
// std::_Func_impl<std::_Callable_obj<<lambda_20bd48cc4695620b1b9bf55287c67586>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1414697d0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db4f78;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_20bd48cc4695620b1b9bf55287c67586>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_20bd48cc_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db4f78;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1414697d0

// @f4 0x141469840
// std::_Func_impl<std::_Callable_obj<<lambda_2111e863258cf77e7ca2cbf1665b88c4>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141469850 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db50f8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_2111e863258cf77e7ca2cbf1665b88c4>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_2111e863_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db50f8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141469850

// @f4 0x1414698c0
// std::_Func_impl<std::_Callable_obj<<lambda_2f5dbdab527b375862b772755a0f8758>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1414698d0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db4f38;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_2f5dbdab527b375862b772755a0f8758>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_2f5dbdab_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db4f38;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1414698d0

// @f4 0x141469940
// std::_Func_impl<std::_Callable_obj<<lambda_88f19725b3d7fe760b64ee2fd2821de0>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141469950 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db5338;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_88f19725b3d7fe760b64ee2fd2821de0>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_88f19725_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db5338;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141469950

// @f4 0x1414699c0
// std::_Func_impl<std::_Callable_obj<<lambda_92df1e715e43ea341101b09934dbe1ee>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1414699d0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db5238;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_92df1e715e43ea341101b09934dbe1ee>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_92df1e71_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db5238;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1414699d0

// @f4 0x141469a40
// std::_Func_impl<std::_Callable_obj<<lambda_a7f34831f1a4f8719fb3c49ce8627133>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141469a50 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db5038;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_a7f34831f1a4f8719fb3c49ce8627133>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_a7f34831_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db5038;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141469a50

// @f4 0x141469ac0
// std::_Func_impl<std::_Callable_obj<<lambda_ba86ef1f92ecd3d9fd739fbaa19fede0>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141469ad0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db4fb8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ba86ef1f92ecd3d9fd739fbaa19fede0>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ba86ef1f_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db4fb8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141469ad0

// @f4 0x141469b40
// std::_Func_impl<std::_Callable_obj<<lambda_c442c15a60c255d7a2bd9f9d1c05158d>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1414453a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db0fe8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_95c29fd74c394f17289570afade20edc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_95c29fd7_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db0fe8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1414453a0

// @f4 0x141469bc0
// std::_Func_impl<std::_Callable_obj<<lambda_de53ae0526549b9b00c33bdb878e18ca>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141445420 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db5378;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ad0c2d3e69eab858a59adca35b18951f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ad0c2d3e_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db5378;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141445420

// @f4 0x141469c40
// std::_Func_impl<std::_Callable_obj<<lambda_ebb4163806b7c3891829b7867c6fae15>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1414454a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db1028;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_c385c76f111362317b339a3f01aaffac>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_c385c76f_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db1028;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1414454a0

// @f4 0x141469cc0
// std::_Func_impl<std::_Callable_obj<<lambda_ebeec7fcb09a1d6d16a3aa7dfd103a48>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141445520 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db0ee8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_cb557151c02e694f8fbfcbca8873445d>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_cb557151_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db0ee8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141445520

// @f4 0x141469d40
// std::_Func_impl<std::_Callable_obj<<lambda_eccc8916bf1950f378565b7cb531f575>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141469d50 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db51f8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_eccc8916bf1950f378565b7cb531f575>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_eccc8916_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db51f8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141469d50

// @f4 0x141469dc0
// std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:239
namespace f4m_141469dd0 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* DAT_142db5078[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); return DAT_1438cc980.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	char f0;
	void* f8;
	Lambda(const Lambda& o) : f0(o.f0), f8(o.f8) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(DAT_142db5078), kCallable(a) {}
};

void* std_Func_impl_Copy_2(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace f4m_141469dd0

// @f4 0x141469e40
// std::_Func_impl<std::_Callable_obj<<lambda_00842126f1bbffa3508825ec58c727d1>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141469e50 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_00842126...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda00842126FuncImpl
{
    virtual Lambda00842126FuncImpl* _Copy(void* where) = 0;
    virtual Lambda00842126FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda00842126FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda00842126FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141469e50

// @f4 0x141469ea0
// std::_Func_impl<std::_Callable_obj<<lambda_0bc91e0ed7f0805edf36c7aa85993e84>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141469eb0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_0bc91e0e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda0bc91e0eFuncImpl
{
    virtual Lambda0bc91e0eFuncImpl* _Copy(void* where) = 0;
    virtual Lambda0bc91e0eFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda0bc91e0eFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda0bc91e0eFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141469eb0

// @f4 0x141469f00
// std::_Func_impl<std::_Callable_obj<<lambda_184a234d8f4f5896e118ec502d1c0a8a>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141469f10 {
extern int DAT_1438cce00;
extern int DAT_1438cc980;

void MemoryManager_UpdateInitState(int*, int*);

// Stand-in for the RTTI owner of virtual slot 4 (Q5 flagged until include/ has the class).
class FuncImpl_141469f10 {
public:
    virtual ~FuncImpl_141469f10();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void vd();
    virtual void v3(int);

    void std_Func_impl_Delete_this(bool flag);
};

void* MemoryManager_GetThreadScrapHeap(int*);
void ScrapHeap_Deallocate(void*, FuncImpl_141469f10*);

void FuncImpl_141469f10::std_Func_impl_Delete_this(bool flag)
{
    v3(0);
    if (!flag)
        return;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* result = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(result, this);
}
}   // namespace f4m_141469f10

// @f4 0x141469f60
// std::_Func_impl<std::_Callable_obj<<lambda_1a447c76d8c737033622fe11b6950011>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141469f70 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_1a447c76...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda1a447c76FuncImpl
{
    virtual Lambda1a447c76FuncImpl* _Copy(void* where) = 0;
    virtual Lambda1a447c76FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda1a447c76FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda1a447c76FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141469f70

// @f4 0x141469fc0
// std::_Func_impl<std::_Callable_obj<<lambda_1e19f6a5dec586b6dd5a59f75ceb0d67>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141469fd0 {
struct MemoryManager;
struct ThreadScrapHeap;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ThreadScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void ScrapHeap_Deallocate(ThreadScrapHeap* heap, void* storage);

struct ScriptCallable
{
    enum { kDestroySlot = 5 };
    void** dispatch;

    void Destroy()
    {
        typedef void (*DestroyFunction)(ScriptCallable*, unsigned);
        reinterpret_cast<DestroyFunction>(dispatch[kDestroySlot])(this, 0);
    }

    void std_Func_impl_Delete_this_2(bool releaseStorage);
};

void ScriptCallable::std_Func_impl_Delete_this_2(bool releaseStorage)
{
    Destroy();
    if (releaseStorage)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ThreadScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
        ScrapHeap_Deallocate(heap, this);
    }
}
}   // namespace f4m_141469fd0

// @f4 0x14146a020
// std::_Func_impl<std::_Callable_obj<<lambda_20bd48cc4695620b1b9bf55287c67586>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a030 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_20bd48cc...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda20bd48ccFuncImpl
{
    virtual Lambda20bd48ccFuncImpl* _Copy(void* where) = 0;
    virtual Lambda20bd48ccFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda20bd48ccFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda20bd48ccFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14146a030

// @f4 0x14146a080
// std::_Func_impl<std::_Callable_obj<<lambda_2111e863258cf77e7ca2cbf1665b88c4>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a090 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_2111e863...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda2111e863FuncImpl
{
    virtual Lambda2111e863FuncImpl* _Copy(void* where) = 0;
    virtual Lambda2111e863FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda2111e863FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda2111e863FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14146a090

// @f4 0x14146a0e0
// std::_Func_impl<std::_Callable_obj<<lambda_2f5dbdab527b375862b772755a0f8758>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141445640 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_08aeb2b6...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda08aeb2b6FuncImpl
{
    virtual Lambda08aeb2b6FuncImpl* _Copy(void* where) = 0;
    virtual Lambda08aeb2b6FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda08aeb2b6FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda08aeb2b6FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141445640

// @f4 0x14146a140
// std::_Func_impl<std::_Callable_obj<<lambda_88f19725b3d7fe760b64ee2fd2821de0>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1414456a0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_2836ae45...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda2836ae45FuncImpl
{
    virtual Lambda2836ae45FuncImpl* _Copy(void* where) = 0;
    virtual Lambda2836ae45FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda2836ae45FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda2836ae45FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1414456a0

// @f4 0x14146a1a0
// std::_Func_impl<std::_Callable_obj<<lambda_92df1e715e43ea341101b09934dbe1ee>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141445700 {
struct Callable;
struct CallableDispatch {
    void* callableMethods[5];
    void (*destroy)(Callable*, bool);
};

struct Callable {
    const CallableDispatch* dispatch;
};

struct MemoryManager;
struct ScrapHeap;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager*);
void ScrapHeap_Deallocate(ScrapHeap*, void*);

void std_Func_impl_Delete_this_3(Callable* callable, bool releaseStorage)
{
    callable->dispatch->destroy(callable, false);
    if (releaseStorage) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), callable);
    }
}
}   // namespace f4m_141445700

// @f4 0x14146a200
// std::_Func_impl<std::_Callable_obj<<lambda_a7f34831f1a4f8719fb3c49ce8627133>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141445760 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_95c29fd7...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda95c29fd7FuncImpl
{
    virtual Lambda95c29fd7FuncImpl* _Copy(void* where) = 0;
    virtual Lambda95c29fd7FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda95c29fd7FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda95c29fd7FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141445760

// @f4 0x14146a260
// std::_Func_impl<std::_Callable_obj<<lambda_ba86ef1f92ecd3d9fd739fbaa19fede0>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1414457c0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ad0c2d3e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaad0c2d3eFuncImpl
{
    virtual Lambdaad0c2d3eFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaad0c2d3eFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaad0c2d3eFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaad0c2d3eFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1414457c0

// @f4 0x14146a2c0
// std::_Func_impl<std::_Callable_obj<<lambda_c442c15a60c255d7a2bd9f9d1c05158d>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141445820 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c385c76f...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdac385c76fFuncImpl
{
    virtual Lambdac385c76fFuncImpl* _Copy(void* where) = 0;
    virtual Lambdac385c76fFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdac385c76fFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdac385c76fFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141445820

// @f4 0x14146a320
// std::_Func_impl<std::_Callable_obj<<lambda_de53ae0526549b9b00c33bdb878e18ca>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141445880 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_cb557151...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdacb557151FuncImpl
{
    virtual Lambdacb557151FuncImpl* _Copy(void* where) = 0;
    virtual Lambdacb557151FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdacb557151FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdacb557151FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141445880

// @f4 0x14146a380
// std::_Func_impl<std::_Callable_obj<<lambda_ebb4163806b7c3891829b7867c6fae15>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1414458e0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_d82ec403...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdad82ec403FuncImpl
{
    virtual Lambdad82ec403FuncImpl* _Copy(void* where) = 0;
    virtual Lambdad82ec403FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdad82ec403FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdad82ec403FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1414458e0

// @f4 0x14146a3e0
// std::_Func_impl<std::_Callable_obj<<lambda_ebeec7fcb09a1d6d16a3aa7dfd103a48>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a3f0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ebeec7fc...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaebeec7fcFuncImpl
{
    virtual Lambdaebeec7fcFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaebeec7fcFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaebeec7fcFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaebeec7fcFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14146a3f0

// @f4 0x14146a440
// std::_Func_impl<std::_Callable_obj<<lambda_eccc8916bf1950f378565b7cb531f575>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a450 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_eccc8916...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaeccc8916FuncImpl
{
    virtual Lambdaeccc8916FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaeccc8916FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaeccc8916FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaeccc8916FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14146a450

// @f4 0x14146a4a0
// std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:239
namespace f4m_14146a4b0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>,
// BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>, virtual slot 4: _Delete_this
// (VS2012 <functional>: destroy through the virtual destructor, then hand the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct SingleSimpleArgumentBoolFuncImpl
{
    virtual SingleSimpleArgumentBoolFuncImpl* _Copy(void* where) = 0;
    virtual SingleSimpleArgumentBoolFuncImpl* _Move(void* where) = 0;
    virtual bool _Do_call(void* array) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~SingleSimpleArgumentBoolFuncImpl() {}

    bool argument;           // the wrapped SingleSimpleArgument<bool>
    BSTThreadScrapSTLAllocator allocator;
};

void SingleSimpleArgumentBoolFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_14146a4b0

// @f4 0x14146a500
// std::_Func_impl<std::_Callable_obj<<lambda_00842126f1bbffa3508825ec58c727d1>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a510 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_00842126_op_call(void*);

void std_Func_impl_Do_call(Object* apArg1)
{
    lambda_00842126_op_call(&apArg1->m8);
}
}   // namespace f4m_14146a510

// @f4 0x14146a510
// std::_Func_impl<std::_Callable_obj<<lambda_0bc91e0ed7f0805edf36c7aa85993e84>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a520 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_0bc91e0e_op_call(void*);

void std_Func_impl_Do_call_2(Object* apArg1)
{
    lambda_0bc91e0e_op_call(&apArg1->m8);
}
}   // namespace f4m_14146a520

// @f4 0x14146a520
// std::_Func_impl<std::_Callable_obj<<lambda_184a234d8f4f5896e118ec502d1c0a8a>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a530 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_184a234d_op_call(void*);

void std_Func_impl_Do_call_3(Object* apArg1)
{
    lambda_184a234d_op_call(&apArg1->m8);
}
}   // namespace f4m_14146a530

// @f4 0x14146a530
// std::_Func_impl<std::_Callable_obj<<lambda_1a447c76d8c737033622fe11b6950011>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a540 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_1a447c76_op_call(void*);

void std_Func_impl_Do_call_4(Object* apArg1)
{
    lambda_1a447c76_op_call(&apArg1->m8);
}
}   // namespace f4m_14146a540

// @f4 0x14146a540
// std::_Func_impl<std::_Callable_obj<<lambda_1e19f6a5dec586b6dd5a59f75ceb0d67>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a550 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_1e19f6a5_op_call(void*);

void std_Func_impl_Do_call_5(Object* apArg1)
{
    lambda_1e19f6a5_op_call(&apArg1->m8);
}
}   // namespace f4m_14146a550

// @f4 0x14146a550
// std::_Func_impl<std::_Callable_obj<<lambda_20bd48cc4695620b1b9bf55287c67586>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a560 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_20bd48cc_op_call(void*);

void std_Func_impl_Do_call_6(Object* apArg1)
{
    lambda_20bd48cc_op_call(&apArg1->m8);
}
}   // namespace f4m_14146a560

// @f4 0x14146a560
// std::_Func_impl<std::_Callable_obj<<lambda_2111e863258cf77e7ca2cbf1665b88c4>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a570 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_2111e863_op_call(void*);

void std_Func_impl_Do_call_7(Object* apArg1)
{
    lambda_2111e863_op_call(&apArg1->m8);
}
}   // namespace f4m_14146a570

// @f4 0x14146a570
// std::_Func_impl<std::_Callable_obj<<lambda_2f5dbdab527b375862b772755a0f8758>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a580 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_2f5dbdab_op_call(void*);

void std_Func_impl_Do_call_8(Object* apArg1)
{
    lambda_2f5dbdab_op_call(&apArg1->m8);
}
}   // namespace f4m_14146a580

// @f4 0x14146a580
// std::_Func_impl<std::_Callable_obj<<lambda_88f19725b3d7fe760b64ee2fd2821de0>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a590 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_88f19725_op_call(void*);

void std_Func_impl_Do_call_9(Object* apArg1)
{
    lambda_88f19725_op_call(&apArg1->m8);
}
}   // namespace f4m_14146a590

// @f4 0x14146a590
// std::_Func_impl<std::_Callable_obj<<lambda_92df1e715e43ea341101b09934dbe1ee>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a5a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_92df1e71_op_call(void*);

void std_Func_impl_Do_call_10(Object* apArg1)
{
    lambda_92df1e71_op_call(&apArg1->m8);
}
}   // namespace f4m_14146a5a0

// @f4 0x14146a5a0
// std::_Func_impl<std::_Callable_obj<<lambda_a7f34831f1a4f8719fb3c49ce8627133>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a5b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_a7f34831_op_call(void*);

void std_Func_impl_Do_call_11(Object* apArg1)
{
    lambda_a7f34831_op_call(&apArg1->m8);
}
}   // namespace f4m_14146a5b0

// @f4 0x14146a5b0
// std::_Func_impl<std::_Callable_obj<<lambda_ba86ef1f92ecd3d9fd739fbaa19fede0>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a5c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_ba86ef1f_op_call(void*);

void std_Func_impl_Do_call_12(Object* apArg1)
{
    lambda_ba86ef1f_op_call(&apArg1->m8);
}
}   // namespace f4m_14146a5c0

// @f4 0x14146a5c0
// std::_Func_impl<std::_Callable_obj<<lambda_c442c15a60c255d7a2bd9f9d1c05158d>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a5d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_c442c15a_op_call(void*);

void std_Func_impl_Do_call_13(Object* apArg1)
{
    lambda_c442c15a_op_call(&apArg1->m8);
}
}   // namespace f4m_14146a5d0

// @f4 0x14146a5d0
// std::_Func_impl<std::_Callable_obj<<lambda_de53ae0526549b9b00c33bdb878e18ca>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a5e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_de53ae05_op_call(void*);

void std_Func_impl_Do_call_14(Object* apArg1)
{
    lambda_de53ae05_op_call(&apArg1->m8);
}
}   // namespace f4m_14146a5e0

// @f4 0x14146a5e0
// std::_Func_impl<std::_Callable_obj<<lambda_ebb4163806b7c3891829b7867c6fae15>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a5f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_ebb41638_op_call(void*);

void std_Func_impl_Do_call_15(Object* apArg1)
{
    lambda_ebb41638_op_call(&apArg1->m8);
}
}   // namespace f4m_14146a5f0

// @f4 0x14146a5f0
// std::_Func_impl<std::_Callable_obj<<lambda_ebeec7fcb09a1d6d16a3aa7dfd103a48>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a600 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_ebeec7fc_op_call(void*);

void std_Func_impl_Do_call_16(Object* apArg1)
{
    lambda_ebeec7fc_op_call(&apArg1->m8);
}
}   // namespace f4m_14146a600

// @f4 0x14146a600
// std::_Func_impl<std::_Callable_obj<<lambda_eccc8916bf1950f378565b7cb531f575>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a610 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_eccc8916_op_call(void*);

void std_Func_impl_Do_call_17(Object* apArg1)
{
    lambda_eccc8916_op_call(&apArg1->m8);
}
}   // namespace f4m_14146a610

// @f4 0x14146a610
// std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:239
namespace f4m_14146a620 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_SingleSimpleArgument_op_call(void*);

void std_Func_impl_Do_call_18(Object* apArg1)
{
    GameScript_SingleSimpleArgument_op_call(&apArg1->m8);
}
}   // namespace f4m_14146a620

// @f4 0x14146a620
// std::_Callable_base<<lambda_00842126f1bbffa3508825ec58c727d1>,0>::_Get   xrefwrap:326
namespace f4m_14146a630 {
// Returns the object it is given. src: reasoned name (identity accessor)
void* std_Callable_base_Get(void* self)
{
    return self;
}
}   // namespace f4m_14146a630

// @f4 0x14146a630
// std::_Callable_base<<lambda_00842126f1bbffa3508825ec58c727d1>,0>::_Get   xrefwrap:321
namespace f4m_14146a640 {
// Returns the object it is given. src: reasoned name (identity accessor)
void* std_Callable_base_Get_2(void* self)
{
    return self;
}
}   // namespace f4m_14146a640

// @f4 0x14146a640
// std::_Callable_base<<lambda_0bc91e0ed7f0805edf36c7aa85993e84>,0>::_Get   xrefwrap:326
namespace f4m_14146a650 {
// Returns the object it is given. src: reasoned name (identity accessor)
void* std_Callable_base_Get_3(void* self)
{
    return self;
}
}   // namespace f4m_14146a650

// @f4 0x14146a650
// std::_Callable_base<<lambda_0bc91e0ed7f0805edf36c7aa85993e84>,0>::_Get   xrefwrap:321
namespace f4m_14146a660 {
void* std_Callable_base_Get_4(void* value)
{
    return value;
}
}   // namespace f4m_14146a660

// @f4 0x14146a660
// std::_Callable_base<<lambda_184a234d8f4f5896e118ec502d1c0a8a>,0>::_Get   xrefwrap:326
namespace f4m_14146a670 {
void* std_Callable_base_Get_5(void* value)
{
    return value;
}
}   // namespace f4m_14146a670

// @f4 0x14146a670
// std::_Callable_base<<lambda_184a234d8f4f5896e118ec502d1c0a8a>,0>::_Get   xrefwrap:321
namespace f4m_14146a680 {
void* std_Callable_base_Get_6(void* value)
{
    return value;
}
}   // namespace f4m_14146a680

// @f4 0x14146a680
// std::_Callable_base<<lambda_1a447c76d8c737033622fe11b6950011>,0>::_Get   xrefwrap:326
namespace f4m_14146a690 {
void* std_Callable_base_Get_7(void* value)
{
    return value;
}
}   // namespace f4m_14146a690

// @f4 0x14146a690
// std::_Callable_base<<lambda_1a447c76d8c737033622fe11b6950011>,0>::_Get   xrefwrap:321
namespace f4m_14146a6a0 {
void* std_Callable_base_Get_8(void* value)
{
    return value;
}
}   // namespace f4m_14146a6a0

// @f4 0x14146a6a0
// std::_Callable_base<<lambda_1e19f6a5dec586b6dd5a59f75ceb0d67>,0>::_Get   xrefwrap:326
namespace f4m_14146a6b0 {
void* std_Callable_base_Get_9(void* value)
{
    return value;
}
}   // namespace f4m_14146a6b0

// @f4 0x14146a6b0
// std::_Callable_base<<lambda_1e19f6a5dec586b6dd5a59f75ceb0d67>,0>::_Get   xrefwrap:321
namespace f4m_14146a6c0 {
void* std_Callable_base_Get_10(void* value)
{
    return value;
}
}   // namespace f4m_14146a6c0

// @f4 0x14146a6c0
// std::_Callable_base<<lambda_20bd48cc4695620b1b9bf55287c67586>,0>::_Get   xrefwrap:326
namespace f4m_14146a6d0 {
void* std_Callable_base_Get_11(void* value)
{
    return value;
}
}   // namespace f4m_14146a6d0

// @f4 0x14146a6d0
// std::_Callable_base<<lambda_20bd48cc4695620b1b9bf55287c67586>,0>::_Get   xrefwrap:321
namespace f4m_14146a6e0 {
void* std_Callable_base_Get_12(void* value)
{
    return value;
}
}   // namespace f4m_14146a6e0

// @f4 0x14146a6e0
// std::_Callable_base<<lambda_2111e863258cf77e7ca2cbf1665b88c4>,0>::_Get   xrefwrap:326
namespace f4m_14146a6f0 {
void* std_Callable_base_Get_13(void* value)
{
    return value;
}
}   // namespace f4m_14146a6f0

// @f4 0x14146a6f0
// std::_Callable_base<<lambda_2111e863258cf77e7ca2cbf1665b88c4>,0>::_Get   xrefwrap:321
namespace f4m_14146a700 {
void* std_Callable_base_Get_14(void* value)
{
    return value;
}
}   // namespace f4m_14146a700

// @f4 0x14146a700
// std::_Callable_base<<lambda_2f5dbdab527b375862b772755a0f8758>,0>::_Get   xrefwrap:326
namespace f4m_14146a710 {
void* std_Callable_base_Get_15(void* value)
{
    return value;
}
}   // namespace f4m_14146a710

// @f4 0x14146a710
// std::_Callable_base<<lambda_2f5dbdab527b375862b772755a0f8758>,0>::_Get   xrefwrap:321
namespace f4m_14146a720 {
void* std_Callable_base_Get_16(void* value)
{
    return value;
}
}   // namespace f4m_14146a720

// @f4 0x14146a720
// std::_Callable_base<<lambda_88f19725b3d7fe760b64ee2fd2821de0>,0>::_Get   xrefwrap:326
namespace f4m_14146a730 {
void* std_Callable_base_Get_17(void* value)
{
    return value;
}
}   // namespace f4m_14146a730

// @f4 0x14146a730
// std::_Callable_base<<lambda_88f19725b3d7fe760b64ee2fd2821de0>,0>::_Get   xrefwrap:321
namespace f4m_14146a740 {
void* std_Callable_base_Get_18(void* value)
{
    return value;
}
}   // namespace f4m_14146a740

// @f4 0x14146a740
// std::_Callable_base<<lambda_92df1e715e43ea341101b09934dbe1ee>,0>::_Get   xrefwrap:326
namespace f4m_14146a750 {
void* std_Callable_base_Get_19(void* value)
{
    return value;
}
}   // namespace f4m_14146a750

// @f4 0x14146a750
// std::_Callable_base<<lambda_92df1e715e43ea341101b09934dbe1ee>,0>::_Get   xrefwrap:321
namespace f4m_14146a760 {
void* std_Callable_base_Get_20(void* value)
{
    return value;
}
}   // namespace f4m_14146a760

// @f4 0x14146a760
// std::_Callable_base<<lambda_a7f34831f1a4f8719fb3c49ce8627133>,0>::_Get   xrefwrap:326
namespace f4m_14146a770 {
void* std_Callable_base_Get_21(void* value)
{
    return value;
}
}   // namespace f4m_14146a770

// @f4 0x14146a770
// std::_Callable_base<<lambda_a7f34831f1a4f8719fb3c49ce8627133>,0>::_Get   xrefwrap:321
namespace f4m_14146a780 {
void* std_Callable_base_Get_22(void* value)
{
    return value;
}
}   // namespace f4m_14146a780

// @f4 0x14146a780
// std::_Callable_base<<lambda_ba86ef1f92ecd3d9fd739fbaa19fede0>,0>::_Get   xrefwrap:326
namespace f4m_14146a790 {
void* std_Callable_base_Get_23(void* value)
{
    return value;
}
}   // namespace f4m_14146a790

// @f4 0x14146a790
// std::_Callable_base<<lambda_ba86ef1f92ecd3d9fd739fbaa19fede0>,0>::_Get   xrefwrap:321
namespace f4m_14146a7a0 {
void* std_Callable_base_Get_24(void* value)
{
    return value;
}
}   // namespace f4m_14146a7a0

// @f4 0x14146a7a0
// std::_Callable_base<<lambda_c442c15a60c255d7a2bd9f9d1c05158d>,0>::_Get   xrefwrap:326
namespace f4m_14146a7b0 {
void* std_Callable_base_Get_25(void* value)
{
    return value;
}
}   // namespace f4m_14146a7b0

// @f4 0x14146a7b0
// std::_Callable_base<<lambda_c442c15a60c255d7a2bd9f9d1c05158d>,0>::_Get   xrefwrap:321
namespace f4m_14146a7c0 {
void* std_Callable_base_Get_26(void* value)
{
    return value;
}
}   // namespace f4m_14146a7c0

// @f4 0x14146a7c0
// std::_Callable_base<<lambda_de53ae0526549b9b00c33bdb878e18ca>,0>::_Get   xrefwrap:326
namespace f4m_14146a7d0 {
void* std_Callable_base_Get_27(void* value)
{
    return value;
}
}   // namespace f4m_14146a7d0

// @f4 0x14146a7d0
// std::_Callable_base<<lambda_de53ae0526549b9b00c33bdb878e18ca>,0>::_Get   xrefwrap:321
namespace f4m_14146a7e0 {
void* std_Callable_base_Get_28(void* value)
{
    return value;
}
}   // namespace f4m_14146a7e0

// @f4 0x14146a7e0
// std::_Callable_base<<lambda_ebb4163806b7c3891829b7867c6fae15>,0>::_Get   xrefwrap:326
namespace f4m_14146a7f0 {
void* std_Callable_base_Get_29(void* value)
{
    return value;
}
}   // namespace f4m_14146a7f0

// @f4 0x14146a7f0
// std::_Callable_base<<lambda_ebb4163806b7c3891829b7867c6fae15>,0>::_Get   xrefwrap:321
namespace f4m_14146a800 {
void* std_Callable_base_Get_30(void* value)
{
    return value;
}
}   // namespace f4m_14146a800

// @f4 0x14146a800
// std::_Callable_base<<lambda_ebeec7fcb09a1d6d16a3aa7dfd103a48>,0>::_Get   xrefwrap:326
namespace f4m_14146a810 {
void* std_Callable_base_Get_31(void* value)
{
    return value;
}
}   // namespace f4m_14146a810

// @f4 0x14146a810
// std::_Callable_base<<lambda_ebeec7fcb09a1d6d16a3aa7dfd103a48>,0>::_Get   xrefwrap:321
namespace f4m_14146a820 {
void* std_Callable_base_Get_32(void* value)
{
    return value;
}
}   // namespace f4m_14146a820

// @f4 0x14146a820
// std::_Callable_base<<lambda_eccc8916bf1950f378565b7cb531f575>,0>::_Get   xrefwrap:326
namespace f4m_14146a830 {
void* std_Callable_base_Get_33(void* value)
{
    return value;
}
}   // namespace f4m_14146a830

// @f4 0x14146a830
// std::_Callable_base<<lambda_eccc8916bf1950f378565b7cb531f575>,0>::_Get   xrefwrap:321
namespace f4m_14146a840 {
void* std_Callable_base_Get_34(void* value)
{
    return value;
}
}   // namespace f4m_14146a840

// @f4 0x14146a840
// std::_Callable_base<GameScript::SingleSimpleArgument<bool>,0>::_Get   xrefwrap:326
namespace f4m_14146a850 {
void* std_Callable_base_Get_35(void* value)
{
    return value;
}
}   // namespace f4m_14146a850

// @f4 0x14146a850
// std::_Callable_base<GameScript::SingleSimpleArgument<bool>,0>::_Get   xrefwrap:321
namespace f4m_14146a860 {
void* std_Callable_base_Get_36(void* value)
{
    return value;
}
}   // namespace f4m_14146a860

// @f4 0x14146a860
// std::_Func_impl<std::_Callable_obj<<lambda_00842126f1bbffa3508825ec58c727d1>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a870 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a870

// @f4 0x14146a870
// std::_Func_impl<std::_Callable_obj<<lambda_0bc91e0ed7f0805edf36c7aa85993e84>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a880 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a880

// @f4 0x14146a880
// std::_Func_impl<std::_Callable_obj<<lambda_184a234d8f4f5896e118ec502d1c0a8a>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a890 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a890

// @f4 0x14146a890
// std::_Func_impl<std::_Callable_obj<<lambda_1a447c76d8c737033622fe11b6950011>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a8a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a8a0

// @f4 0x14146a8a0
// std::_Func_impl<std::_Callable_obj<<lambda_1e19f6a5dec586b6dd5a59f75ceb0d67>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a8b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a8b0

// @f4 0x14146a8b0
// std::_Func_impl<std::_Callable_obj<<lambda_20bd48cc4695620b1b9bf55287c67586>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a8c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_6(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a8c0

// @f4 0x14146a8c0
// std::_Func_impl<std::_Callable_obj<<lambda_2111e863258cf77e7ca2cbf1665b88c4>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a8d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_7(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a8d0

// @f4 0x14146a8d0
// std::_Func_impl<std::_Callable_obj<<lambda_2f5dbdab527b375862b772755a0f8758>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a8e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_8(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a8e0

// @f4 0x14146a8e0
// std::_Func_impl<std::_Callable_obj<<lambda_88f19725b3d7fe760b64ee2fd2821de0>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a8f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_9(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a8f0

// @f4 0x14146a8f0
// std::_Func_impl<std::_Callable_obj<<lambda_92df1e715e43ea341101b09934dbe1ee>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a900 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_10(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a900

// @f4 0x14146a900
// std::_Func_impl<std::_Callable_obj<<lambda_a7f34831f1a4f8719fb3c49ce8627133>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a910 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_11(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a910

// @f4 0x14146a910
// std::_Func_impl<std::_Callable_obj<<lambda_ba86ef1f92ecd3d9fd739fbaa19fede0>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a920 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_12(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a920

// @f4 0x14146a920
// std::_Func_impl<std::_Callable_obj<<lambda_c442c15a60c255d7a2bd9f9d1c05158d>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a930 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_13(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a930

// @f4 0x14146a930
// std::_Func_impl<std::_Callable_obj<<lambda_de53ae0526549b9b00c33bdb878e18ca>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a940 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_14(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a940

// @f4 0x14146a940
// std::_Func_impl<std::_Callable_obj<<lambda_ebb4163806b7c3891829b7867c6fae15>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a950 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_15(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a950

// @f4 0x14146a950
// std::_Func_impl<std::_Callable_obj<<lambda_ebeec7fcb09a1d6d16a3aa7dfd103a48>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a960 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_16(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a960

// @f4 0x14146a960
// std::_Func_impl<std::_Callable_obj<<lambda_eccc8916bf1950f378565b7cb531f575>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a970 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_17(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a970

// @f4 0x14146a970
// std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:239
namespace f4m_14146a980 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_18(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14146a980

// @f4 0x14146a980
// std::_Func_impl<std::_Callable_obj<<lambda_00842126f1bbffa3508825ec58c727d1>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146a990 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db5278;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_00842126f1bbffa3508825ec58c727d1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_00842126_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db5278;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14146a990

// @f4 0x14146aa00
// std::_Func_impl<std::_Callable_obj<<lambda_0bc91e0ed7f0805edf36c7aa85993e84>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146aa10 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db50b8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_0bc91e0ed7f0805edf36c7aa85993e84>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_0bc91e0e_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db50b8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14146aa10

// @f4 0x14146aa80
// std::_Func_impl<std::_Callable_obj<<lambda_184a234d8f4f5896e118ec502d1c0a8a>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146aa90 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db52f8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_184a234d8f4f5896e118ec502d1c0a8a>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_184a234d_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db52f8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14146aa90

// @f4 0x14146ab00
// std::_Func_impl<std::_Callable_obj<<lambda_1a447c76d8c737033622fe11b6950011>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146ab10 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db4ff8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_1a447c76d8c737033622fe11b6950011>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_1a447c76_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db4ff8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14146ab10

// @f4 0x14146ab80
// std::_Func_impl<std::_Callable_obj<<lambda_1e19f6a5dec586b6dd5a59f75ceb0d67>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146ab90 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db5138;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_1e19f6a5dec586b6dd5a59f75ceb0d67>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_1e19f6a5_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db5138;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14146ab90

// @f4 0x14146ac00
// std::_Func_impl<std::_Callable_obj<<lambda_20bd48cc4695620b1b9bf55287c67586>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146ac10 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db4f78;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_20bd48cc4695620b1b9bf55287c67586>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_20bd48cc_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db4f78;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14146ac10

// @f4 0x14146ac80
// std::_Func_impl<std::_Callable_obj<<lambda_2111e863258cf77e7ca2cbf1665b88c4>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146ac90 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db50f8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_2111e863258cf77e7ca2cbf1665b88c4>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_2111e863_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db50f8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14146ac90

// @f4 0x14146ad00
// std::_Func_impl<std::_Callable_obj<<lambda_2f5dbdab527b375862b772755a0f8758>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146ad10 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db4f38;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_2f5dbdab527b375862b772755a0f8758>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_2f5dbdab_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db4f38;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14146ad10

// @f4 0x14146ad80
// std::_Func_impl<std::_Callable_obj<<lambda_88f19725b3d7fe760b64ee2fd2821de0>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146ad90 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db5338;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_88f19725b3d7fe760b64ee2fd2821de0>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_88f19725_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db5338;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14146ad90

// @f4 0x14146ae00
// std::_Func_impl<std::_Callable_obj<<lambda_92df1e715e43ea341101b09934dbe1ee>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146ae10 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db5238;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_92df1e715e43ea341101b09934dbe1ee>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_92df1e71_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db5238;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14146ae10

// @f4 0x14146ae80
// std::_Func_impl<std::_Callable_obj<<lambda_a7f34831f1a4f8719fb3c49ce8627133>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146ae90 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db5038;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_a7f34831f1a4f8719fb3c49ce8627133>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_a7f34831_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db5038;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14146ae90

// @f4 0x14146af00
// std::_Func_impl<std::_Callable_obj<<lambda_ba86ef1f92ecd3d9fd739fbaa19fede0>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146af10 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db4fb8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ba86ef1f92ecd3d9fd739fbaa19fede0>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ba86ef1f_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db4fb8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14146af10

// @f4 0x14146af80
// std::_Func_impl<std::_Callable_obj<<lambda_c442c15a60c255d7a2bd9f9d1c05158d>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141445dd0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db0fe8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_95c29fd74c394f17289570afade20edc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_95c29fd7_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db0fe8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141445dd0

// @f4 0x14146b000
// std::_Func_impl<std::_Callable_obj<<lambda_de53ae0526549b9b00c33bdb878e18ca>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141445e50 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db5378;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ad0c2d3e69eab858a59adca35b18951f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ad0c2d3e_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db5378;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141445e50

// @f4 0x14146b080
// std::_Func_impl<std::_Callable_obj<<lambda_ebb4163806b7c3891829b7867c6fae15>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141445ed0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db1028;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_c385c76f111362317b339a3f01aaffac>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_c385c76f_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db1028;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141445ed0

// @f4 0x14146b100
// std::_Func_impl<std::_Callable_obj<<lambda_ebeec7fcb09a1d6d16a3aa7dfd103a48>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141445f50 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db0ee8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_cb557151c02e694f8fbfcbca8873445d>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_cb557151_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db0ee8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141445f50

// @f4 0x14146b180
// std::_Func_impl<std::_Callable_obj<<lambda_eccc8916bf1950f378565b7cb531f575>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146b190 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db51f8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_eccc8916bf1950f378565b7cb531f575>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_eccc8916_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db51f8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_14146b190

// @f4 0x14146b280
// std::_Func_impl<std::_Callable_obj<<lambda_00842126f1bbffa3508825ec58c727d1>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146b290 {
// src: reasoned name

extern unsigned char DAT_143823aa0[];

void* std_Func_impl_Target_type()
{
    return DAT_143823aa0;
}
}   // namespace f4m_14146b290

// @f4 0x14146b290
// std::_Func_impl<std::_Callable_obj<<lambda_0bc91e0ed7f0805edf36c7aa85993e84>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146b2a0 {
// src: reasoned name

extern unsigned char DAT_1438238e0[];

void* std_Func_impl_Target_type_2()
{
    return DAT_1438238e0;
}
}   // namespace f4m_14146b2a0

// @f4 0x14146b2a0
// std::_Func_impl<std::_Callable_obj<<lambda_184a234d8f4f5896e118ec502d1c0a8a>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146b2b0 {
// src: reasoned name

extern unsigned char DAT_143823b20[];

void* std_Func_impl_Target_type_3()
{
    return DAT_143823b20;
}
}   // namespace f4m_14146b2b0

// @f4 0x14146b2b0
// std::_Func_impl<std::_Callable_obj<<lambda_1a447c76d8c737033622fe11b6950011>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146b2c0 {
// src: reasoned name

extern unsigned char DAT_143823820[];

void* std_Func_impl_Target_type_4()
{
    return DAT_143823820;
}
}   // namespace f4m_14146b2c0

// @f4 0x14146b2c0
// std::_Func_impl<std::_Callable_obj<<lambda_1e19f6a5dec586b6dd5a59f75ceb0d67>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146b2d0 {
// src: reasoned name

extern unsigned char DAT_143823960[];

void* std_Func_impl_Target_type_5()
{
    return DAT_143823960;
}
}   // namespace f4m_14146b2d0

// @f4 0x14146b2d0
// std::_Func_impl<std::_Callable_obj<<lambda_20bd48cc4695620b1b9bf55287c67586>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146b2e0 {
// src: reasoned name

extern unsigned char DAT_1438237a0[];

void* std_Func_impl_Target_type_6()
{
    return DAT_1438237a0;
}
}   // namespace f4m_14146b2e0

// @f4 0x14146b2e0
// std::_Func_impl<std::_Callable_obj<<lambda_2111e863258cf77e7ca2cbf1665b88c4>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146b2f0 {
// src: reasoned name

extern unsigned char DAT_143823920[];

void* std_Func_impl_Target_type_7()
{
    return DAT_143823920;
}
}   // namespace f4m_14146b2f0

// @f4 0x14146b2f0
// std::_Func_impl<std::_Callable_obj<<lambda_2f5dbdab527b375862b772755a0f8758>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146b300 {
// src: reasoned name

extern unsigned char DAT_143823760[];

void* std_Func_impl_Target_type_8()
{
    return DAT_143823760;
}
}   // namespace f4m_14146b300

// @f4 0x14146b300
// std::_Func_impl<std::_Callable_obj<<lambda_88f19725b3d7fe760b64ee2fd2821de0>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146b310 {
// src: reasoned name

extern unsigned char DAT_143823b60[];

void* std_Func_impl_Target_type_9()
{
    return DAT_143823b60;
}
}   // namespace f4m_14146b310

// @f4 0x14146b310
// std::_Func_impl<std::_Callable_obj<<lambda_92df1e715e43ea341101b09934dbe1ee>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146b320 {
// src: reasoned name

extern unsigned char DAT_143823a60[];

void* std_Func_impl_Target_type_10()
{
    return DAT_143823a60;
}
}   // namespace f4m_14146b320

// @f4 0x14146b320
// std::_Func_impl<std::_Callable_obj<<lambda_a7f34831f1a4f8719fb3c49ce8627133>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146b330 {
// src: reasoned name

extern unsigned char DAT_143823860[];

void* std_Func_impl_Target_type_11()
{
    return DAT_143823860;
}
}   // namespace f4m_14146b330

// @f4 0x14146b330
// std::_Func_impl<std::_Callable_obj<<lambda_ba86ef1f92ecd3d9fd739fbaa19fede0>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146b340 {
// src: reasoned name

extern unsigned char DAT_1438237e0[];

void* std_Func_impl_Target_type_12()
{
    return DAT_1438237e0;
}
}   // namespace f4m_14146b340

// @f4 0x14146b340
// std::_Func_impl<std::_Callable_obj<<lambda_c442c15a60c255d7a2bd9f9d1c05158d>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146b350 {
// src: reasoned name

extern unsigned char DAT_1438239a0[];

void* std_Func_impl_Target_type_13()
{
    return DAT_1438239a0;
}
}   // namespace f4m_14146b350

// @f4 0x14146b350
// std::_Func_impl<std::_Callable_obj<<lambda_de53ae0526549b9b00c33bdb878e18ca>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146b360 {
// src: reasoned name

extern unsigned char DAT_143823ba0[];

void* std_Func_impl_Target_type_14()
{
    return DAT_143823ba0;
}
}   // namespace f4m_14146b360

// @f4 0x14146b360
// std::_Func_impl<std::_Callable_obj<<lambda_ebb4163806b7c3891829b7867c6fae15>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146b370 {
// src: reasoned name

extern unsigned char DAT_143823ae0[];

void* std_Func_impl_Target_type_15()
{
    return DAT_143823ae0;
}
}   // namespace f4m_14146b370

// @f4 0x14146b370
// std::_Func_impl<std::_Callable_obj<<lambda_ebeec7fcb09a1d6d16a3aa7dfd103a48>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146b380 {
// src: reasoned name

extern unsigned char DAT_1438239e0[];

void* std_Func_impl_Target_type_16()
{
    return DAT_1438239e0;
}
}   // namespace f4m_14146b380

// @f4 0x14146b380
// std::_Func_impl<std::_Callable_obj<<lambda_eccc8916bf1950f378565b7cb531f575>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_14146b390 {
// src: reasoned name

extern unsigned char DAT_143823a20[];

void* std_Func_impl_Target_type_17()
{
    return DAT_143823a20;
}
}   // namespace f4m_14146b390

// @f4 0x14146b390
// std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,   functional:239
namespace f4m_14146b3a0 {
// src: reasoned name

extern unsigned char DAT_1438238a0[];

void* std_Func_impl_Target_type_18()
{
    return DAT_1438238a0;
}
}   // namespace f4m_14146b3a0

// @f4 0x14146b3a0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_00842126f1bbffa3508825ec58c727d1>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_14146b3b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14146b3b0

// @f4 0x14146b3f0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_0bc91e0ed7f0805edf36c7aa85993e84>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_14146b400 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_2(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14146b400

// @f4 0x14146b440
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_184a234d8f4f5896e118ec502d1c0a8a>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_14146b450 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_3(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14146b450

// @f4 0x14146b490
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_1a447c76d8c737033622fe11b6950011>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_14146b4a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_4(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14146b4a0

// @f4 0x14146b4e0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_1e19f6a5dec586b6dd5a59f75ceb0d67>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_14146b4f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_5(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14146b4f0

// @f4 0x14146b530
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_20bd48cc4695620b1b9bf55287c67586>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_14146b540 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_6(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14146b540

// @f4 0x14146b580
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_2111e863258cf77e7ca2cbf1665b88c4>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_14146b590 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_7(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14146b590

// @f4 0x14146b5d0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_2f5dbdab527b375862b772755a0f8758>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_14146b5e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_8(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14146b5e0

// @f4 0x14146b620
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_88f19725b3d7fe760b64ee2fd2821de0>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_14146b630 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_9(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14146b630

// @f4 0x14146b670
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_92df1e715e43ea341101b09934dbe1ee>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_14146b680 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_10(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14146b680

// @f4 0x14146b6c0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_a7f34831f1a4f8719fb3c49ce8627133>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_14146b6d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_11(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14146b6d0

// @f4 0x14146b710
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_ba86ef1f92ecd3d9fd739fbaa19fede0>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_14146b720 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_12(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14146b720

// @f4 0x14146b760
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_c442c15a60c255d7a2bd9f9d1c05158d>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_14146b770 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_13(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14146b770

// @f4 0x14146b7b0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_de53ae0526549b9b00c33bdb878e18ca>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_14146b7c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_14(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14146b7c0

// @f4 0x14146b800
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_ebb4163806b7c3891829b7867c6fae15>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_14146b810 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_15(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14146b810

// @f4 0x14146b850
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_ebeec7fcb09a1d6d16a3aa7dfd103a48>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_14146b860 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_16(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14146b860

// @f4 0x14146b8a0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_eccc8916bf1950f378565b7cb531f575>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_14146b8b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_17(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14146b8b0

// @f4 0x14146b8f0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std   bstscrapstlallocator.h:105
namespace f4m_14146b900 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_18(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_14146b900

// @f4 0x14146b940
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_00842126f1bbffa3508825ec58c727d1>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_14146b950 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_14146b950

// @f4 0x14146b990
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_0bc91e0ed7f0805edf36c7aa85993e84>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_14146b9a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_2(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_14146b9a0

// @f4 0x14146b9e0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_184a234d8f4f5896e118ec502d1c0a8a>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_14146b9f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_3(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_14146b9f0

// @f4 0x14146ba30
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_1a447c76d8c737033622fe11b6950011>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_14146ba40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_4(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_14146ba40

// @f4 0x14146ba80
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_1e19f6a5dec586b6dd5a59f75ceb0d67>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_14146ba90 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_5(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_14146ba90

// @f4 0x14146bad0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_20bd48cc4695620b1b9bf55287c67586>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_14146bae0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_6(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_14146bae0

// @f4 0x14146bb20
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_2111e863258cf77e7ca2cbf1665b88c4>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_14146bb30 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_7(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_14146bb30

// @f4 0x14146bb70
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_2f5dbdab527b375862b772755a0f8758>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_14146bb80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_8(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_14146bb80

// @f4 0x14146bbc0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_88f19725b3d7fe760b64ee2fd2821de0>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_14146bbd0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_9(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_14146bbd0

// @f4 0x14146bc10
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_92df1e715e43ea341101b09934dbe1ee>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_14146bc20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_10(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_14146bc20

// @f4 0x14146bc60
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_a7f34831f1a4f8719fb3c49ce8627133>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_14146bc70 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_11(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_14146bc70

// @f4 0x14146bcb0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_ba86ef1f92ecd3d9fd739fbaa19fede0>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_14146bcc0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_12(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_14146bcc0

// @f4 0x14146bd00
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_c442c15a60c255d7a2bd9f9d1c05158d>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_14146bd10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_13(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_14146bd10

// @f4 0x14146bd50
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_de53ae0526549b9b00c33bdb878e18ca>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_14146bd60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_14(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_14146bd60

// @f4 0x14146bda0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_ebb4163806b7c3891829b7867c6fae15>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_14146bdb0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_15(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_14146bdb0

// @f4 0x14146bdf0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_ebeec7fcb09a1d6d16a3aa7dfd103a48>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_14146be00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_16(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_14146be00

// @f4 0x14146be40
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_eccc8916bf1950f378565b7cb531f575>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_14146be50 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_17(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_14146be50

// @f4 0x14146be90
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std   bstscrapstlallocator.h:114
namespace f4m_14146bea0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_18(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_14146bea0

// @f4 0x142add8c0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142add8d0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142add8d0

// @f4 0x142add8e0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142add8f0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142add8f0

// @f4 0x142add900
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142add910 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142add910

// @f4 0x142add910
// `anonymous namespace'::`dynamic initializer for 'PickPocketFailedEventC''   bgsgamescriptbasiceventhandler.cpp:71
namespace f4m_142add920 {
class BSFixedString;
extern BSFixedString PickPocketFailedEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_PickPocketFailedEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnPickpocketFailed" event literal.
void InitializeOnPickpocketFailedFixedString()
{
    BSFixedString_ctor(&PickPocketFailedEventC_f, "OnPickpocketFailed");
    atexit_f(destroy_PickPocketFailedEventC);
}
}   // namespace f4m_142add920

// @f4 0x142add940
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142add950 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142add950

// @f4 0x142add960
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142add970 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142add970

// @f4 0x142add980
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142add990 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142add990

// @f4 0x142add9a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142add9b0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142add9b0

// @f4 0x142add9c0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142add9d0 {
struct Obj { uint8_t unknown0[8]; };
extern Obj sBaseObjectNameC_f;
extern void* BSScript_Constants_destroy_sBaseObjectNameC;
void BSFixedString_ctor(Obj* obj, const char* name);
void atexit_f(void* reg);
// Registers the ScriptObject singleton.
void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(&BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142add9d0

// @f4 0x142add9f0
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142adda00 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142adda00

// @f4 0x142adda20
// `anonymous namespace'::`dynamic initializer for 'sOnActivateEventC''   bgsgamescriptbasiceventhandler.cpp:35
namespace f4m_142adda30 {
class BSFixedString;
extern BSFixedString sOnActivateEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnActivateEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnActivate" event literal.
void InitializeOnActivateFixedString()
{
    BSFixedString_ctor(&sOnActivateEventC_f, "OnActivate");
    atexit_f(destroy_sOnActivateEventC);
}
}   // namespace f4m_142adda30

// @f4 0x142adda50
// `anonymous namespace'::`dynamic initializer for 'sOnAliasInitEventC''   bgsgamescriptbasiceventhandler.cpp:36
namespace f4m_142adda60 {
class BSFixedString;
extern BSFixedString sOnAliasInitEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnAliasInitEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnAliasInit" event literal.
void InitializeOnAliasInitFixedString()
{
    BSFixedString_ctor(&sOnAliasInitEventC_f, "OnAliasInit");
    atexit_f(destroy_sOnAliasInitEventC);
}
}   // namespace f4m_142adda60

// @f4 0x142adda80
// `anonymous namespace'::`dynamic initializer for 'sOnAliasResetEventC''   bgsgamescriptbasiceventhandler.cpp:37
namespace f4m_142adda90 {
class BSFixedString;
extern BSFixedString sOnAliasResetEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnAliasResetEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnAliasReset" event literal.
void InitializeOnAliasResetFixedString()
{
    BSFixedString_ctor(&sOnAliasResetEventC_f, "OnAliasReset");
    atexit_f(destroy_sOnAliasResetEventC);
}
}   // namespace f4m_142adda90

// @f4 0x142addab0
// `anonymous namespace'::`dynamic initializer for 'sOnCellAttachEventC''   bgsgamescriptbasiceventhandler.cpp:38
namespace f4m_142addac0 {
class BSFixedString;
extern BSFixedString sOnCellAttachEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnCellAttachEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnCellAttach" event literal.
void InitializeOnCellAttachFixedString()
{
    BSFixedString_ctor(&sOnCellAttachEventC_f, "OnCellAttach");
    atexit_f(destroy_sOnCellAttachEventC);
}
}   // namespace f4m_142addac0

// @f4 0x142addae0
// `anonymous namespace'::`dynamic initializer for 'sOnCellDetachEventC''   bgsgamescriptbasiceventhandler.cpp:39
namespace f4m_142addaf0 {
class BSFixedString;
extern BSFixedString sOnCellDetachEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnCellDetachEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnCellDetach" event literal.
void InitializeOnCellDetachFixedString()
{
    BSFixedString_ctor(&sOnCellDetachEventC_f, "OnCellDetach");
    atexit_f(destroy_sOnCellDetachEventC);
}
}   // namespace f4m_142addaf0

// @f4 0x142addb10
// `anonymous namespace'::`dynamic initializer for 'sOnCellLoadEventC''   bgsgamescriptbasiceventhandler.cpp:40
namespace f4m_142addb20 {
class BSFixedString;
extern BSFixedString sOnCellLoadEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnCellLoadEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnCellLoad" event literal.
void InitializeOnCellLoadFixedString()
{
    BSFixedString_ctor(&sOnCellLoadEventC_f, "OnCellLoad");
    atexit_f(destroy_sOnCellLoadEventC);
}
}   // namespace f4m_142addb20

// @f4 0x142addb40
// `anonymous namespace'::`dynamic initializer for 'sOnCloseEventC''   bgsgamescriptbasiceventhandler.cpp:41
namespace f4m_142addb50 {
class BSFixedString;
extern BSFixedString sOnCloseEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnCloseEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnClose" event literal.
void InitializeOnCloseFixedString()
{
    BSFixedString_ctor(&sOnCloseEventC_f, "OnClose");
    atexit_f(destroy_sOnCloseEventC);
}
}   // namespace f4m_142addb50

// @f4 0x142addb70
// `anonymous namespace'::`dynamic initializer for 'sOnCombatStateChangedEventC''   bgsgamescriptbasiceventhandler.cpp:42
namespace f4m_142addb80 {
class BSFixedString;
extern BSFixedString sOnCombatStateChangedEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnCombatStateChangedEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnCombatStateChanged" event literal.
void InitializeOnCombatStateChangedFixedString()
{
    BSFixedString_ctor(&sOnCombatStateChangedEventC_f, "OnCombatStateChanged");
    atexit_f(destroy_sOnCombatStateChangedEventC);
}
}   // namespace f4m_142addb80

// @f4 0x142addba0
// `anonymous namespace'::`dynamic initializer for 'sOnCommandModeCompleteCommandEventC''   bgsgamescriptbasiceventhandler.cpp:43
namespace f4m_142addbb0 {
class BSFixedString;
extern BSFixedString sOnCommandModeCompleteCommandEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnCommandModeCompleteCommandEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnCommandModeCompleteCommand" event literal.
void InitializeOnCommandModeCompleteCommandFixedString()
{
    BSFixedString_ctor(&sOnCommandModeCompleteCommandEventC_f, "OnCommandModeCompleteCommand");
    atexit_f(destroy_sOnCommandModeCompleteCommandEventC);
}
}   // namespace f4m_142addbb0

// @f4 0x142addbd0
// `anonymous namespace'::`dynamic initializer for 'sOnCommandModeEnterEventC''   bgsgamescriptbasiceventhandler.cpp:44
namespace f4m_142addbe0 {
class BSFixedString;
extern BSFixedString sOnCommandModeEnterEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnCommandModeEnterEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnCommandModeEnter" event literal.
void InitializeOnCommandModeEnterFixedString()
{
    BSFixedString_ctor(&sOnCommandModeEnterEventC_f, "OnCommandModeEnter");
    atexit_f(destroy_sOnCommandModeEnterEventC);
}
}   // namespace f4m_142addbe0

// @f4 0x142addc00
// `anonymous namespace'::`dynamic initializer for 'sOnCommandModeExitEventC''   bgsgamescriptbasiceventhandler.cpp:45
namespace f4m_142addc10 {
class BSFixedString;
extern BSFixedString sOnCommandModeExitEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnCommandModeExitEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnCommandModeExit" event literal.
void InitializeOnCommandModeExitFixedString()
{
    BSFixedString_ctor(&sOnCommandModeExitEventC_f, "OnCommandModeExit");
    atexit_f(destroy_sOnCommandModeExitEventC);
}
}   // namespace f4m_142addc10

// @f4 0x142addc30
// `anonymous namespace'::`dynamic initializer for 'sOnCommandModeGiveCommandEventC''   bgsgamescriptbasiceventhandler.cpp:46
namespace f4m_142addc40 {
class BSFixedString;
extern BSFixedString sOnCommandModeGiveCommandEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnCommandModeGiveCommandEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnCommandModeGiveCommand" event literal.
void InitializeOnCommandModeGiveCommandFixedString()
{
    BSFixedString_ctor(&sOnCommandModeGiveCommandEventC_f, "OnCommandModeGiveCommand");
    atexit_f(destroy_sOnCommandModeGiveCommandEventC);
}
}   // namespace f4m_142addc40

// @f4 0x142addc60
// `anonymous namespace'::`dynamic initializer for 'sOnCompanionDismissEventC''   bgsgamescriptbasiceventhandler.cpp:75
namespace f4m_142addc70 {
class BSFixedString;
extern BSFixedString sOnCompanionDismissEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnCompanionDismissEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnCompanionDismiss" event literal.
void InitializeOnCompanionDismissFixedString()
{
    BSFixedString_ctor(&sOnCompanionDismissEventC_f, "OnCompanionDismiss");
    atexit_f(destroy_sOnCompanionDismissEventC);
}
}   // namespace f4m_142addc70

// @f4 0x142addc90
// `anonymous namespace'::`dynamic initializer for 'sOnConsciousnessStateChangedC''   bgsgamescriptbasiceventhandler.cpp:47
namespace f4m_142addca0 {
class BSFixedString;
extern BSFixedString sOnConsciousnessStateChangedC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnConsciousnessStateChangedC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnConsciousnessStateChanged" event literal.
void InitializeOnConsciousnessStateChangedFixedString()
{
    BSFixedString_ctor(&sOnConsciousnessStateChangedC_f, "OnConsciousnessStateChanged");
    atexit_f(destroy_sOnConsciousnessStateChangedC);
}
}   // namespace f4m_142addca0

// @f4 0x142addcc0
// `anonymous namespace'::`dynamic initializer for 'sOnCrippleEventC''   bgsgamescriptbasiceventhandler.cpp:48
namespace f4m_142addcd0 {
class BSFixedString;
extern BSFixedString sOnCrippleEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnCrippleEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnCripple" event literal.
void InitializeOnCrippleFixedString()
{
    BSFixedString_ctor(&sOnCrippleEventC_f, "OnCripple");
    atexit_f(destroy_sOnCrippleEventC);
}
}   // namespace f4m_142addcd0

// @f4 0x142addcf0
// `anonymous namespace'::`dynamic initializer for 'sOnDeathEventC''   bgsgamescriptbasiceventhandler.cpp:49
namespace f4m_142addd00 {
class BSFixedString;
extern BSFixedString sOnDeathEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnDeathEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnDeath" event literal.
void InitializeOnDeathFixedString()
{
    BSFixedString_ctor(&sOnDeathEventC_f, "OnDeath");
    atexit_f(destroy_sOnDeathEventC);
}
}   // namespace f4m_142addd00

// @f4 0x142addd20
// `anonymous namespace'::`dynamic initializer for 'sOnDeferredKill''   bgsgamescriptbasiceventhandler.cpp:50
namespace f4m_142addd30 {
class BSFixedString;
extern BSFixedString sOnDeferredKill_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnDeferredKill();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnDeferredKill" event literal.
void InitializeOnDeferredKillFixedString()
{
    BSFixedString_ctor(&sOnDeferredKill_f, "OnDeferredKill");
    atexit_f(destroy_sOnDeferredKill);
}
}   // namespace f4m_142addd30

// @f4 0x142addd50
// `anonymous namespace'::`dynamic initializer for 'sOnDestructionStageChangedEventC''   bgsgamescriptbasiceventhandler.cpp:51
namespace f4m_142addd60 {
class BSFixedString;
extern BSFixedString sOnDestructionStageChangedEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnDestructionStageChangedEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnDestructionStageChanged" event literal.
void InitializeOnDestructionStageChangedFixedString()
{
    BSFixedString_ctor(&sOnDestructionStageChangedEventC_f, "OnDestructionStageChanged");
    atexit_f(destroy_sOnDestructionStageChangedEventC);
}
}   // namespace f4m_142addd60

// @f4 0x142addd80
// `anonymous namespace'::`dynamic initializer for 'sOnDifficultyChangedEventC''   bgsgamescriptbasiceventhandler.cpp:52
namespace f4m_142addd90 {
class BSFixedString;
extern BSFixedString sOnDifficultyChangedEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnDifficultyChangedEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnDifficultyChanged" event literal.
void InitializeOnDifficultyChangedFixedString()
{
    BSFixedString_ctor(&sOnDifficultyChangedEventC_f, "OnDifficultyChanged");
    atexit_f(destroy_sOnDifficultyChangedEventC);
}
}   // namespace f4m_142addd90

// @f4 0x142adddb0
// `anonymous namespace'::`dynamic initializer for 'sOnDyingEventC''   bgsgamescriptbasiceventhandler.cpp:53
namespace f4m_142adddc0 {
class BSFixedString;
extern BSFixedString sOnDyingEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnDyingEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnDying" event literal.
void InitializeOnDyingFixedString()
{
    BSFixedString_ctor(&sOnDyingEventC_f, "OnDying");
    atexit_f(destroy_sOnDyingEventC);
}
}   // namespace f4m_142adddc0

// @f4 0x142addde0
// `anonymous namespace'::`dynamic initializer for 'sOnEffectFinishEventNameC''   bgsgamescriptbasiceventhandler.cpp:55
namespace f4m_142adddf0 {
class BSFixedString;
extern BSFixedString sOnEffectFinishEventNameC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnEffectFinishEventNameC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnEffectFinish" event literal.
void InitializeOnEffectFinishFixedString()
{
    BSFixedString_ctor(&sOnEffectFinishEventNameC_f, "OnEffectFinish");
    atexit_f(destroy_sOnEffectFinishEventNameC);
}
}   // namespace f4m_142adddf0

// @f4 0x142adde10
// `anonymous namespace'::`dynamic initializer for 'sOnEffectStartEventNameC''   bgsgamescriptbasiceventhandler.cpp:54
namespace f4m_142adde20 {
class BSFixedString;
extern BSFixedString sOnEffectStartEventNameC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnEffectStartEventNameC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnEffectStart" event literal.
void InitializeOnEffectStartFixedString()
{
    BSFixedString_ctor(&sOnEffectStartEventNameC_f, "OnEffectStart");
    atexit_f(destroy_sOnEffectStartEventNameC);
}
}   // namespace f4m_142adde20

// @f4 0x142adde40
// `anonymous namespace'::`dynamic initializer for 'sOnEnterBleedoutEventC''   bgsgamescriptbasiceventhandler.cpp:56
namespace f4m_142adde50 {
class BSFixedString;
extern BSFixedString sOnEnterBleedoutEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnEnterBleedoutEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnEnterBleedout" event literal.
void InitializeOnEnterBleedoutFixedString()
{
    BSFixedString_ctor(&sOnEnterBleedoutEventC_f, "OnEnterBleedout");
    atexit_f(destroy_sOnEnterBleedoutEventC);
}
}   // namespace f4m_142adde50

// @f4 0x142adde70
// `anonymous namespace'::`dynamic initializer for 'sOnEnterSneakingEventC''   bgsgamescriptbasiceventhandler.cpp:57
namespace f4m_142adde80 {
class BSFixedString;
extern BSFixedString sOnEnterSneakingEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnEnterSneakingEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnEnterSneaking" event literal.
void InitializeOnEnterSneakingFixedString()
{
    BSFixedString_ctor(&sOnEnterSneakingEventC_f, "OnEnterSneaking");
    atexit_f(destroy_sOnEnterSneakingEventC);
}
}   // namespace f4m_142adde80

// @f4 0x142addea0
// `anonymous namespace'::`dynamic initializer for 'sOnEscortWaitStartEventC''   bgsgamescriptbasiceventhandler.cpp:58
namespace f4m_142addeb0 {
class BSFixedString;
extern BSFixedString sOnEscortWaitStartEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnEscortWaitStartEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnEscortWaitStart" event literal.
void InitializeOnEscortWaitStartFixedString()
{
    BSFixedString_ctor(&sOnEscortWaitStartEventC_f, "OnEscortWaitStart");
    atexit_f(destroy_sOnEscortWaitStartEventC);
}
}   // namespace f4m_142addeb0

// @f4 0x142added0
// `anonymous namespace'::`dynamic initializer for 'sOnEscortWaitStopEventC''   bgsgamescriptbasiceventhandler.cpp:59
namespace f4m_142addee0 {
class BSFixedString;
extern BSFixedString sOnEscortWaitStopEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnEscortWaitStopEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnEscortWaitStop" event literal.
void InitializeOnEscortWaitStopFixedString()
{
    BSFixedString_ctor(&sOnEscortWaitStopEventC_f, "OnEscortWaitStop");
    atexit_f(destroy_sOnEscortWaitStopEventC);
}
}   // namespace f4m_142addee0

// @f4 0x142addf00
// `anonymous namespace'::`dynamic initializer for 'sOnExitFurnitureEventC''   bgsgamescriptbasiceventhandler.cpp:60
namespace f4m_142addf10 {
class BSFixedString;
extern BSFixedString sOnExitFurnitureEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnExitFurnitureEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnExitFurniture" event literal.
void InitializeOnExitFurnitureFixedString()
{
    BSFixedString_ctor(&sOnExitFurnitureEventC_f, "OnExitFurniture");
    atexit_f(destroy_sOnExitFurnitureEventC);
}
}   // namespace f4m_142addf10

// @f4 0x142addf30
// `anonymous namespace'::`dynamic initializer for 'sOnGetUpEventC''   bgsgamescriptbasiceventhandler.cpp:61
namespace f4m_142addf40 {
class BSFixedString;
extern BSFixedString sOnGetUpEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnGetUpEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnGetUp" event literal.
void InitializeOnGetUpFixedString()
{
    BSFixedString_ctor(&sOnGetUpEventC_f, "OnGetUp");
    atexit_f(destroy_sOnGetUpEventC);
}
}   // namespace f4m_142addf40

// @f4 0x142addf60
// `anonymous namespace'::`dynamic initializer for 'sOnGrabEventC''   bgsgamescriptbasiceventhandler.cpp:62
namespace f4m_142addf70 {
class BSFixedString;
extern BSFixedString sOnGrabEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnGrabEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnGrab" event literal.
void InitializeOnGrabFixedString()
{
    BSFixedString_ctor(&sOnGrabEventC_f, "OnGrab");
    atexit_f(destroy_sOnGrabEventC);
}
}   // namespace f4m_142addf70

// @f4 0x142addf90
// `anonymous namespace'::`dynamic initializer for 'sOnKillEventC''   bgsgamescriptbasiceventhandler.cpp:63
namespace f4m_142addfa0 {
class BSFixedString;
extern BSFixedString sOnKillEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnKillEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnKill" event literal.
void InitializeOnKillFixedString()
{
    BSFixedString_ctor(&sOnKillEventC_f, "OnKill");
    atexit_f(destroy_sOnKillEventC);
}
}   // namespace f4m_142addfa0

// @f4 0x142addfc0
// `anonymous namespace'::`dynamic initializer for 'sOnLoadEventC''   bgsgamescriptbasiceventhandler.cpp:64
namespace f4m_142addfd0 {
class BSFixedString;
extern BSFixedString sOnLoadEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnLoadEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnLoad" event literal.
void InitializeOnLoadFixedString()
{
    BSFixedString_ctor(&sOnLoadEventC_f, "OnLoad");
    atexit_f(destroy_sOnLoadEventC);
}
}   // namespace f4m_142addfd0

// @f4 0x142addff0
// `anonymous namespace'::`dynamic initializer for 'sOnLocationChangeEventC''   bgsgamescriptbasiceventhandler.cpp:65
namespace f4m_142ade000 {
class BSFixedString;
extern BSFixedString sOnLocationChangeEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnLocationChangeEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnLocationChange" event literal.
void InitializeOnLocationChangeFixedString()
{
    BSFixedString_ctor(&sOnLocationChangeEventC_f, "OnLocationChange");
    atexit_f(destroy_sOnLocationChangeEventC);
}
}   // namespace f4m_142ade000

// @f4 0x142ade020
// `anonymous namespace'::`dynamic initializer for 'sOnLocationClearedEventC''   bgsgamescriptbasiceventhandler.cpp:66
namespace f4m_142ade030 {
class BSFixedString;
extern BSFixedString sOnLocationClearedEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnLocationClearedEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnLocationCleared" event literal.
void InitializeOnLocationClearedFixedString()
{
    BSFixedString_ctor(&sOnLocationClearedEventC_f, "OnLocationCleared");
    atexit_f(destroy_sOnLocationClearedEventC);
}
}   // namespace f4m_142ade030

// @f4 0x142ade050
// `anonymous namespace'::`dynamic initializer for 'sOnLocationLoadedEventC''   bgsgamescriptbasiceventhandler.cpp:67
namespace f4m_142ade060 {
class BSFixedString;
extern BSFixedString sOnLocationLoadedEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnLocationLoadedEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnLocationLoaded" event literal.
void InitializeOnLocationLoadedFixedString()
{
    BSFixedString_ctor(&sOnLocationLoadedEventC_f, "OnLocationLoaded");
    atexit_f(destroy_sOnLocationLoadedEventC);
}
}   // namespace f4m_142ade060

// @f4 0x142ade080
// `anonymous namespace'::`dynamic initializer for 'sOnLockStateChangedEventC''   bgsgamescriptbasiceventhandler.cpp:68
namespace f4m_142ade090 {
class BSFixedString;
extern BSFixedString sOnLockStateChangedEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnLockStateChangedEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnLockStateChanged" event literal.
void InitializeOnLockStateChangedFixedString()
{
    BSFixedString_ctor(&sOnLockStateChangedEventC_f, "OnLockStateChanged");
    atexit_f(destroy_sOnLockStateChangedEventC);
}
}   // namespace f4m_142ade090

// @f4 0x142ade0b0
// `anonymous namespace'::`dynamic initializer for 'sOnOpenEventC''   bgsgamescriptbasiceventhandler.cpp:69
namespace f4m_142ade0c0 {
class BSFixedString;
extern BSFixedString sOnOpenEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnOpenEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnOpen" event literal.
void InitializeOnOpenFixedString()
{
    BSFixedString_ctor(&sOnOpenEventC_f, "OnOpen");
    atexit_f(destroy_sOnOpenEventC);
}
}   // namespace f4m_142ade0c0

// @f4 0x142ade0e0
// `anonymous namespace'::`dynamic initializer for 'sOnPartialCrippleEventC''   bgsgamescriptbasiceventhandler.cpp:70
namespace f4m_142ade0f0 {
class BSFixedString;
extern BSFixedString sOnPartialCrippleEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnPartialCrippleEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnPartialCripple" event literal.
void InitializeOnPartialCrippleFixedString()
{
    BSFixedString_ctor(&sOnPartialCrippleEventC_f, "OnPartialCripple");
    atexit_f(destroy_sOnPartialCrippleEventC);
}
}   // namespace f4m_142ade0f0

// @f4 0x142ade110
// `anonymous namespace'::`dynamic initializer for 'sOnPipboyRadioDetectionEventC''   bgsgamescriptbasiceventhandler.cpp:72
namespace f4m_142ade120 {
class BSFixedString;
extern BSFixedString sOnPipboyRadioDetectionEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnPipboyRadioDetectionEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnPipboyRadioDetection" event literal.
void InitializeOnPipboyRadioDetectionFixedString()
{
    BSFixedString_ctor(&sOnPipboyRadioDetectionEventC_f, "OnPipboyRadioDetection");
    atexit_f(destroy_sOnPipboyRadioDetectionEventC);
}
}   // namespace f4m_142ade120

// @f4 0x142ade140
// `anonymous namespace'::`dynamic initializer for 'sOnPlayerCreateRobotEventC''   bgsgamescriptbasiceventhandler.cpp:73
namespace f4m_142ade150 {
class BSFixedString;
extern BSFixedString sOnPlayerCreateRobotEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnPlayerCreateRobotEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnPlayerCreateRobot" event literal.
void InitializeOnPlayerCreateRobotFixedString()
{
    BSFixedString_ctor(&sOnPlayerCreateRobotEventC_f, "OnPlayerCreateRobot");
    atexit_f(destroy_sOnPlayerCreateRobotEventC);
}
}   // namespace f4m_142ade150

// @f4 0x142ade170
// `anonymous namespace'::`dynamic initializer for 'sOnPlayerDialogueTargetEventC''   bgsgamescriptbasiceventhandler.cpp:74
namespace f4m_142ade180 {
class BSFixedString;
extern BSFixedString sOnPlayerDialogueTargetEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnPlayerDialogueTargetEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnPlayerDialogueTarget" event literal.
void InitializeOnPlayerDialogueTargetFixedString()
{
    BSFixedString_ctor(&sOnPlayerDialogueTargetEventC_f, "OnPlayerDialogueTarget");
    atexit_f(destroy_sOnPlayerDialogueTargetEventC);
}
}   // namespace f4m_142ade180

// @f4 0x142ade1a0
// `anonymous namespace'::`dynamic initializer for 'sOnPlayerEnterVertibirdEventC''   bgsgamescriptbasiceventhandler.cpp:76
namespace f4m_142ade1b0 {
extern void* sOnPlayerEnterVertibirdEventC_f;
extern void destroy_sOnPlayerEnterVertibirdEventC();
void BSFixedString_ctor(void** str, const char* text);
int atexit_f(void (*func)());

// src: STRING "OnPlayerEnterVertibird": static initializer for the cached event name string.
int InitOnPlayerEnterVertibirdString()
{
    BSFixedString_ctor(&sOnPlayerEnterVertibirdEventC_f, "OnPlayerEnterVertibird");
    return atexit_f(destroy_sOnPlayerEnterVertibirdEventC);
}
}   // namespace f4m_142ade1b0

// @f4 0x142ade1d0
// `anonymous namespace'::`dynamic initializer for 'sOnPlayerFallLongDistanceEventC''   bgsgamescriptbasiceventhandler.cpp:77
namespace f4m_142ade1e0 {
class BSFixedString;
extern BSFixedString sOnPlayerFallLongDistanceEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnPlayerFallLongDistanceEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnPlayerFallLongDistance" event literal.
void InitializeOnPlayerFallLongDistanceFixedString()
{
    BSFixedString_ctor(&sOnPlayerFallLongDistanceEventC_f, "OnPlayerFallLongDistance");
    atexit_f(destroy_sOnPlayerFallLongDistanceEventC);
}
}   // namespace f4m_142ade1e0

// @f4 0x142ade200
// `anonymous namespace'::`dynamic initializer for 'sOnPlayerFireWeaponEventC''   bgsgamescriptbasiceventhandler.cpp:78
namespace f4m_142ade210 {
class BSFixedString;
extern BSFixedString sOnPlayerFireWeaponEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnPlayerFireWeaponEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnPlayerFireWeapon" event literal.
void InitializeOnPlayerFireWeaponFixedString()
{
    BSFixedString_ctor(&sOnPlayerFireWeaponEventC_f, "OnPlayerFireWeapon");
    atexit_f(destroy_sOnPlayerFireWeaponEventC);
}
}   // namespace f4m_142ade210

// @f4 0x142ade230
// `anonymous namespace'::`dynamic initializer for 'sOnPlayerHealTeammateEventC''   bgsgamescriptbasiceventhandler.cpp:79
namespace f4m_142ade240 {
class BSFixedString;
extern BSFixedString sOnPlayerHealTeammateEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnPlayerHealTeammateEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnPlayerHealTeammate" event literal.
void InitializeOnPlayerHealTeammateFixedString()
{
    BSFixedString_ctor(&sOnPlayerHealTeammateEventC_f, "OnPlayerHealTeammate");
    atexit_f(destroy_sOnPlayerHealTeammateEventC);
}
}   // namespace f4m_142ade240

// @f4 0x142ade260
// `anonymous namespace'::`dynamic initializer for 'sOnPlayerLoadGameEventC''   bgsgamescriptbasiceventhandler.cpp:80
namespace f4m_142ade270 {
struct FixedString;
extern FixedString sOnPlayerLoadGameEventC_f;
void BSFixedString_ctor(FixedString* eventName, const char* text);
void destroy_sOnPlayerLoadGameEventC();
int atexit_f(void (*cleanup)());

int init_sOnPlayerLoadGameEventC()
{
    BSFixedString_ctor(&sOnPlayerLoadGameEventC_f, "OnPlayerLoadGame");
    return atexit_f(destroy_sOnPlayerLoadGameEventC);
}
}   // namespace f4m_142ade270

// @f4 0x142ade290
// `anonymous namespace'::`dynamic initializer for 'sOnPlayerModArmorWeaponEventC''   bgsgamescriptbasiceventhandler.cpp:81
namespace f4m_142ade2a0 {
class BSFixedString;
extern BSFixedString sOnPlayerModArmorWeaponEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnPlayerModArmorWeaponEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnPlayerModArmorWeapon" event literal.
void InitializeOnPlayerModArmorWeaponFixedString()
{
    BSFixedString_ctor(&sOnPlayerModArmorWeaponEventC_f, "OnPlayerModArmorWeapon");
    atexit_f(destroy_sOnPlayerModArmorWeaponEventC);
}
}   // namespace f4m_142ade2a0

// @f4 0x142ade2c0
// `anonymous namespace'::`dynamic initializer for 'sOnPlayerModRobotEventC''   bgsgamescriptbasiceventhandler.cpp:82
namespace f4m_142ade2d0 {
class BSFixedString;
extern BSFixedString sOnPlayerModRobotEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnPlayerModRobotEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnPlayerModRobot" event literal.
void InitializeOnPlayerModRobotFixedString()
{
    BSFixedString_ctor(&sOnPlayerModRobotEventC_f, "OnPlayerModRobot");
    atexit_f(destroy_sOnPlayerModRobotEventC);
}
}   // namespace f4m_142ade2d0

// @f4 0x142ade2f0
// `anonymous namespace'::`dynamic initializer for 'sOnPlayerSwimmingEventC''   bgsgamescriptbasiceventhandler.cpp:83
namespace f4m_142ade300 {
class BSFixedString;
extern BSFixedString sOnPlayerSwimmingEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnPlayerSwimmingEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnPlayerSwimming" event literal.
void InitializeOnPlayerSwimmingFixedString()
{
    BSFixedString_ctor(&sOnPlayerSwimmingEventC_f, "OnPlayerSwimming");
    atexit_f(destroy_sOnPlayerSwimmingEventC);
}
}   // namespace f4m_142ade300

// @f4 0x142ade320
// `anonymous namespace'::`dynamic initializer for 'sOnPlayerUseWorkBenchEventC''   bgsgamescriptbasiceventhandler.cpp:84
namespace f4m_142ade330 {
class BSFixedString;
extern BSFixedString sOnPlayerUseWorkBenchEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnPlayerUseWorkBenchEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnPlayerUseWorkBench" event literal.
void InitializeOnPlayerUseWorkBenchFixedString()
{
    BSFixedString_ctor(&sOnPlayerUseWorkBenchEventC_f, "OnPlayerUseWorkBench");
    atexit_f(destroy_sOnPlayerUseWorkBenchEventC);
}
}   // namespace f4m_142ade330

// @f4 0x142ade350
// `anonymous namespace'::`dynamic initializer for 'sOnPowerOffEventC''   bgsgamescriptbasiceventhandler.cpp:85
namespace f4m_142ade360 {
class BSFixedString;
extern BSFixedString sOnPowerOffEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnPowerOffEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnPowerOff" event literal.
void InitializeOnPowerOffFixedString()
{
    BSFixedString_ctor(&sOnPowerOffEventC_f, "OnPowerOff");
    atexit_f(destroy_sOnPowerOffEventC);
}
}   // namespace f4m_142ade360

// @f4 0x142ade380
// `anonymous namespace'::`dynamic initializer for 'sOnPowerOnEventC''   bgsgamescriptbasiceventhandler.cpp:86
namespace f4m_142ade390 {
class BSFixedString;
extern BSFixedString sOnPowerOnEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnPowerOnEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnPowerOn" event literal.
void InitializeOnPowerOnFixedString()
{
    BSFixedString_ctor(&sOnPowerOnEventC_f, "OnPowerOn");
    atexit_f(destroy_sOnPowerOnEventC);
}
}   // namespace f4m_142ade390

// @f4 0x142ade3b0
// `anonymous namespace'::`dynamic initializer for 'sOnQuestInitEventC''   bgsgamescriptbasiceventhandler.cpp:87
namespace f4m_142ade3c0 {
class BSFixedString;
extern BSFixedString sOnQuestInitEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnQuestInitEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnQuestInit" event literal.
void InitializeOnQuestInitFixedString()
{
    BSFixedString_ctor(&sOnQuestInitEventC_f, "OnQuestInit");
    atexit_f(destroy_sOnQuestInitEventC);
}
}   // namespace f4m_142ade3c0

// @f4 0x142ade3e0
// `anonymous namespace'::`dynamic initializer for 'sOnRaceSwitchCompleteEventC''   bgsgamescriptbasiceventhandler.cpp:88
namespace f4m_142ade3f0 {
class BSFixedString;
extern BSFixedString sOnRaceSwitchCompleteEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnRaceSwitchCompleteEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnRaceSwitchComplete" event literal.
void InitializeOnRaceSwitchCompleteFixedString()
{
    BSFixedString_ctor(&sOnRaceSwitchCompleteEventC_f, "OnRaceSwitchComplete");
    atexit_f(destroy_sOnRaceSwitchCompleteEventC);
}
}   // namespace f4m_142ade3f0

// @f4 0x142ade410
// `anonymous namespace'::`dynamic initializer for 'sOnReadEventC''   bgsgamescriptbasiceventhandler.cpp:89
namespace f4m_142ade420 {
class BSFixedString;
extern BSFixedString sOnReadEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnReadEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnRead" event literal.
void InitializeOnReadFixedString()
{
    BSFixedString_ctor(&sOnReadEventC_f, "OnRead");
    atexit_f(destroy_sOnReadEventC);
}
}   // namespace f4m_142ade420

// @f4 0x142ade440
// `anonymous namespace'::`dynamic initializer for 'sOnReleaseEventC''   bgsgamescriptbasiceventhandler.cpp:90
namespace f4m_142ade450 {
class BSFixedString;
extern BSFixedString sOnReleaseEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnReleaseEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnRelease" event literal.
void InitializeOnReleaseFixedString()
{
    BSFixedString_ctor(&sOnReleaseEventC_f, "OnRelease");
    atexit_f(destroy_sOnReleaseEventC);
}
}   // namespace f4m_142ade450

// @f4 0x142ade470
// `anonymous namespace'::`dynamic initializer for 'sOnResetEventC''   bgsgamescriptbasiceventhandler.cpp:91
namespace f4m_142ade480 {
class BSFixedString;
extern BSFixedString sOnResetEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnResetEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnReset" event literal.
void InitializeOnResetFixedString()
{
    BSFixedString_ctor(&sOnResetEventC_f, "OnReset");
    atexit_f(destroy_sOnResetEventC);
}
}   // namespace f4m_142ade480

// @f4 0x142ade4a0
// `anonymous namespace'::`dynamic initializer for 'sOnSellEventC''   bgsgamescriptbasiceventhandler.cpp:92
namespace f4m_142ade4b0 {
class BSFixedString;
extern BSFixedString sOnSellEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnSellEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnSell" event literal.
void InitializeOnSellFixedString()
{
    BSFixedString_ctor(&sOnSellEventC_f, "OnSell");
    atexit_f(destroy_sOnSellEventC);
}
}   // namespace f4m_142ade4b0

// @f4 0x142ade4d0
// `anonymous namespace'::`dynamic initializer for 'sOnSitEventC''   bgsgamescriptbasiceventhandler.cpp:93
namespace f4m_142ade4e0 {
class BSFixedString;
extern BSFixedString sOnSitEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnSitEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnSit" event literal.
void InitializeOnSitFixedString()
{
    BSFixedString_ctor(&sOnSitEventC_f, "OnSit");
    atexit_f(destroy_sOnSitEventC);
}
}   // namespace f4m_142ade4e0

// @f4 0x142ade500
// `anonymous namespace'::`dynamic initializer for 'sOnSpeechChallengeAvailableC''   bgsgamescriptbasiceventhandler.cpp:94
namespace f4m_142ade510 {
class BSFixedString;
extern BSFixedString sOnSpeechChallengeAvailableC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnSpeechChallengeAvailableC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnSpeechChallengeAvailable" event literal.
void InitializeOnSpeechChallengeAvailableFixedString()
{
    BSFixedString_ctor(&sOnSpeechChallengeAvailableC_f, "OnSpeechChallengeAvailable");
    atexit_f(destroy_sOnSpeechChallengeAvailableC);
}
}   // namespace f4m_142ade510

// @f4 0x142ade530
// `anonymous namespace'::`dynamic initializer for 'sOnSpellCastEventC''   bgsgamescriptbasiceventhandler.cpp:95
namespace f4m_142ade540 {
class BSFixedString;
extern BSFixedString sOnSpellCastEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnSpellCastEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnSpellCast" event literal.
void InitializeOnSpellCastFixedString()
{
    BSFixedString_ctor(&sOnSpellCastEventC_f, "OnSpellCast");
    atexit_f(destroy_sOnSpellCastEventC);
}
}   // namespace f4m_142ade540

// @f4 0x142ade560
// `anonymous namespace'::`dynamic initializer for 'sOnTranslationAlmostCompleteEventC''   bgsgamescriptbasiceventhandler.cpp:96
namespace f4m_142ade570 {
class BSFixedString;
extern BSFixedString sOnTranslationAlmostCompleteEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnTranslationAlmostCompleteEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnTranslationAlmostComplete" event literal.
void InitializeOnTranslationAlmostCompleteFixedString()
{
    BSFixedString_ctor(&sOnTranslationAlmostCompleteEventC_f, "OnTranslationAlmostComplete");
    atexit_f(destroy_sOnTranslationAlmostCompleteEventC);
}
}   // namespace f4m_142ade570

// @f4 0x142ade590
// `anonymous namespace'::`dynamic initializer for 'sOnTranslationCompleteEventC''   bgsgamescriptbasiceventhandler.cpp:97
namespace f4m_142ade5a0 {
class BSFixedString;
extern BSFixedString sOnTranslationCompleteEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnTranslationCompleteEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnTranslationComplete" event literal.
void InitializeOnTranslationCompleteFixedString()
{
    BSFixedString_ctor(&sOnTranslationCompleteEventC_f, "OnTranslationComplete");
    atexit_f(destroy_sOnTranslationCompleteEventC);
}
}   // namespace f4m_142ade5a0

// @f4 0x142ade5c0
// `anonymous namespace'::`dynamic initializer for 'sOnTranslationFailedEventC''   bgsgamescriptbasiceventhandler.cpp:98
namespace f4m_142ade5d0 {
class BSFixedString;
extern BSFixedString sOnTranslationFailedEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnTranslationFailedEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnTranslationFailed" event literal.
void InitializeOnTranslationFailedFixedString()
{
    BSFixedString_ctor(&sOnTranslationFailedEventC_f, "OnTranslationFailed");
    atexit_f(destroy_sOnTranslationFailedEventC);
}
}   // namespace f4m_142ade5d0

// @f4 0x142ade5f0
// `anonymous namespace'::`dynamic initializer for 'sOnTrapHitStartEventC''   bgsgamescriptbasiceventhandler.cpp:99
namespace f4m_142ade600 {
class BSFixedString;
extern BSFixedString sOnTrapHitStartEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnTrapHitStartEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnTrapHitStart" event literal.
void InitializeOnTrapHitStartFixedString()
{
    BSFixedString_ctor(&sOnTrapHitStartEventC_f, "OnTrapHitStart");
    atexit_f(destroy_sOnTrapHitStartEventC);
}
}   // namespace f4m_142ade600

// @f4 0x142ade620
// `anonymous namespace'::`dynamic initializer for 'sOnTrapHitStopEventC''   bgsgamescriptbasiceventhandler.cpp:100
namespace f4m_142ade630 {
class BSFixedString;
extern BSFixedString sOnTrapHitStopEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnTrapHitStopEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnTrapHitStop" event literal.
void InitializeOnTrapHitStopFixedString()
{
    BSFixedString_ctor(&sOnTrapHitStopEventC_f, "OnTrapHitStop");
    atexit_f(destroy_sOnTrapHitStopEventC);
}
}   // namespace f4m_142ade630

// @f4 0x142ade650
// `anonymous namespace'::`dynamic initializer for 'sOnTriggerEnterEventC''   bgsgamescriptbasiceventhandler.cpp:101
namespace f4m_142ade660 {
class BSFixedString;
extern BSFixedString sOnTriggerEnterEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnTriggerEnterEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnTriggerEnter" event literal.
void InitializeOnTriggerEnterFixedString()
{
    BSFixedString_ctor(&sOnTriggerEnterEventC_f, "OnTriggerEnter");
    atexit_f(destroy_sOnTriggerEnterEventC);
}
}   // namespace f4m_142ade660

// @f4 0x142ade680
// `anonymous namespace'::`dynamic initializer for 'sOnTriggerLeaveEventC''   bgsgamescriptbasiceventhandler.cpp:102
namespace f4m_142ade690 {
class BSFixedString;
extern BSFixedString sOnTriggerLeaveEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnTriggerLeaveEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnTriggerLeave" event literal.
void InitializeOnTriggerLeaveFixedString()
{
    BSFixedString_ctor(&sOnTriggerLeaveEventC_f, "OnTriggerLeave");
    atexit_f(destroy_sOnTriggerLeaveEventC);
}
}   // namespace f4m_142ade690

// @f4 0x142ade6b0
// `anonymous namespace'::`dynamic initializer for 'sOnUnloadEventC''   bgsgamescriptbasiceventhandler.cpp:103
namespace f4m_142ade6c0 {
class BSFixedString;
extern BSFixedString sOnUnloadEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnUnloadEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnUnload" event literal.
void InitializeOnUnloadFixedString()
{
    BSFixedString_ctor(&sOnUnloadEventC_f, "OnUnload");
    atexit_f(destroy_sOnUnloadEventC);
}
}   // namespace f4m_142ade6c0

// @f4 0x142ade6e0
// `anonymous namespace'::`dynamic initializer for 'sOnWorkshopModeEvent''   bgsgamescriptbasiceventhandler.cpp:110
namespace f4m_142ade6f0 {
class BSFixedString;
extern BSFixedString sOnWorkshopModeEvent_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnWorkshopModeEvent();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnWorkshopMode" event literal.
void InitializeOnWorkshopModeFixedString()
{
    BSFixedString_ctor(&sOnWorkshopModeEvent_f, "OnWorkshopMode");
    atexit_f(destroy_sOnWorkshopModeEvent);
}
}   // namespace f4m_142ade6f0

// @f4 0x142ade710
// `anonymous namespace'::`dynamic initializer for 'sOnWorkshopNPCTransferC''   bgsgamescriptbasiceventhandler.cpp:109
namespace f4m_142ade720 {
class BSFixedString;
extern BSFixedString sOnWorkshopNPCTransferC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnWorkshopNPCTransferC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnWorkshopNPCTransfer" event literal.
void InitializeOnWorkshopNPCTransferFixedString()
{
    BSFixedString_ctor(&sOnWorkshopNPCTransferC_f, "OnWorkshopNPCTransfer");
    atexit_f(destroy_sOnWorkshopNPCTransferC);
}
}   // namespace f4m_142ade720

// @f4 0x142ade740
// `anonymous namespace'::`dynamic initializer for 'sOnWorkshopObjectDestroyedEventC''   bgsgamescriptbasiceventhandler.cpp:104
namespace f4m_142ade750 {
class BSFixedString;
extern BSFixedString sOnWorkshopObjectDestroyedEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnWorkshopObjectDestroyedEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnWorkshopObjectDestroyed" event literal.
void InitializeOnWorkshopObjectDestroyedFixedString()
{
    BSFixedString_ctor(&sOnWorkshopObjectDestroyedEventC_f, "OnWorkshopObjectDestroyed");
    atexit_f(destroy_sOnWorkshopObjectDestroyedEventC);
}
}   // namespace f4m_142ade750

// @f4 0x142ade770
// `anonymous namespace'::`dynamic initializer for 'sOnWorkshopObjectGrabbedEventC''   bgsgamescriptbasiceventhandler.cpp:108
namespace f4m_142ade780 {
class BSFixedString;
extern BSFixedString sOnWorkshopObjectGrabbedEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnWorkshopObjectGrabbedEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnWorkshopObjectGrabbed" event literal.
void InitializeOnWorkshopObjectGrabbedFixedString()
{
    BSFixedString_ctor(&sOnWorkshopObjectGrabbedEventC_f, "OnWorkshopObjectGrabbed");
    atexit_f(destroy_sOnWorkshopObjectGrabbedEventC);
}
}   // namespace f4m_142ade780

// @f4 0x142ade7a0
// `anonymous namespace'::`dynamic initializer for 'sOnWorkshopObjectMovedEventC''   bgsgamescriptbasiceventhandler.cpp:105
namespace f4m_142ade7b0 {
class BSFixedString;
extern BSFixedString sOnWorkshopObjectMovedEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnWorkshopObjectMovedEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnWorkshopObjectMoved" event literal.
void InitializeOnWorkshopObjectMovedFixedString()
{
    BSFixedString_ctor(&sOnWorkshopObjectMovedEventC_f, "OnWorkshopObjectMoved");
    atexit_f(destroy_sOnWorkshopObjectMovedEventC);
}
}   // namespace f4m_142ade7b0

// @f4 0x142ade7d0
// `anonymous namespace'::`dynamic initializer for 'sOnWorkshopObjectPlacedEventC''   bgsgamescriptbasiceventhandler.cpp:106
namespace f4m_142ade7e0 {
class BSFixedString;
extern BSFixedString sOnWorkshopObjectPlacedEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnWorkshopObjectPlacedEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnWorkshopObjectPlaced" event literal.
void InitializeOnWorkshopObjectPlacedFixedString()
{
    BSFixedString_ctor(&sOnWorkshopObjectPlacedEventC_f, "OnWorkshopObjectPlaced");
    atexit_f(destroy_sOnWorkshopObjectPlacedEventC);
}
}   // namespace f4m_142ade7e0

// @f4 0x142ade800
// `anonymous namespace'::`dynamic initializer for 'sOnWorkshopObjectRepairedEventC''   bgsgamescriptbasiceventhandler.cpp:107
namespace f4m_142ade810 {
class BSFixedString;
extern BSFixedString sOnWorkshopObjectRepairedEventC_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_sOnWorkshopObjectRepairedEventC();
int atexit_f(void (*cleanup)());

// src: reasoned from the "OnWorkshopObjectRepaired" event literal.
void InitializeOnWorkshopObjectRepairedFixedString()
{
    BSFixedString_ctor(&sOnWorkshopObjectRepairedEventC_f, "OnWorkshopObjectRepaired");
    atexit_f(destroy_sOnWorkshopObjectRepairedEventC);
}
}   // namespace f4m_142ade810

// @f4 0x142ade830
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ade840 {
class BSFixedString;

extern BSFixedString sSelfVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sSelfVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ade840

// @f4 0x142ade860
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ade870 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ade870

// @f4 0x142ade890
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ade8a0 {
// A string handle held by a global: one pointer into the string pool.
struct PooledString
{
    const char* data;
};

extern PooledString sUngroupedPropertyGroupNameC_f;

PooledString* BSFixedString_ctor(PooledString* string, const char* text);
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();
int atexit_f(void (*function)());

// Sets the global string to the empty string and registers its release at exit.
void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor(&sUngroupedPropertyGroupNameC_f, "");
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142ade8a0

// @f4 0x142ade8c0
// ScriptShared::`dynamic initializer for 'sUserFlagConditional''   bgsgamescriptutils.h:49
namespace f4m_142ade8d0 {
class BSFixedString;

extern BSFixedString sUserFlagConditional_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void ScriptShared_destroy_sUserFlagConditional();
extern int atexit_f(void (*cleanup)());

void ScriptShared_init_sUserFlagConditional()
{
    BSFixedString_ctor(&sUserFlagConditional_f, "conditional");
    atexit_f(ScriptShared_destroy_sUserFlagConditional);
}
}   // namespace f4m_142ade8d0

// @f4 0x142ade8f0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ade900 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adf584;
extern float DAT_145adf588;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adf584 = fBS2HkScaleSC_f;
	DAT_145adf588 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ade900

// @f4 0x142ade920
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ade930 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adf574;
extern float DAT_145adf578;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adf574 = fHk2BSScaleSC;
	DAT_145adf578 = fHk2BSScaleSC;
}
}   // namespace f4m_142ade930

// @f4 0x142bfb420
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bfb430 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bfb430

// @f4 0x142bfb4d0
// `anonymous namespace'::`dynamic atexit destructor for 'PickPocketFailedEventC''
namespace f4m_142bfb4e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PickPocketFailedEventC_f;
void BSFixedString_dtor(void *object);

void destroy_PickPocketFailedEventC() { BSFixedString_dtor(&PickPocketFailedEventC_f); }
}   // namespace f4m_142bfb4e0

// @f4 0x142bfb4e0
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bfb4f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC_2() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bfb4f0

// @f4 0x142bfb4f0
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bfb500 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bfb500

// @f4 0x142bfb500
// `anonymous namespace'::`dynamic atexit destructor for 'sOnActivateEventC''
namespace f4m_142bfb510 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnActivateEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnActivateEventC() { BSFixedString_dtor(&sOnActivateEventC_f); }
}   // namespace f4m_142bfb510

// @f4 0x142bfb510
// `anonymous namespace'::`dynamic atexit destructor for 'sOnAliasInitEventC''
namespace f4m_142bfb520 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnAliasInitEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnAliasInitEventC() { BSFixedString_dtor(&sOnAliasInitEventC_f); }
}   // namespace f4m_142bfb520

// @f4 0x142bfb520
// `anonymous namespace'::`dynamic atexit destructor for 'sOnAliasResetEventC''
namespace f4m_142bfb530 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnAliasResetEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnAliasResetEventC() { BSFixedString_dtor(&sOnAliasResetEventC_f); }
}   // namespace f4m_142bfb530

// @f4 0x142bfb530
// `anonymous namespace'::`dynamic atexit destructor for 'sOnCellAttachEventC''
namespace f4m_142bfb540 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnCellAttachEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnCellAttachEventC() { BSFixedString_dtor(&sOnCellAttachEventC_f); }
}   // namespace f4m_142bfb540

// @f4 0x142bfb540
// `anonymous namespace'::`dynamic atexit destructor for 'sOnCellDetachEventC''
namespace f4m_142bfb550 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnCellDetachEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnCellDetachEventC() { BSFixedString_dtor(&sOnCellDetachEventC_f); }
}   // namespace f4m_142bfb550

// @f4 0x142bfb550
// `anonymous namespace'::`dynamic atexit destructor for 'sOnCellLoadEventC''
namespace f4m_142bfb560 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnCellLoadEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnCellLoadEventC() { BSFixedString_dtor(&sOnCellLoadEventC_f); }
}   // namespace f4m_142bfb560

// @f4 0x142bfb560
// `anonymous namespace'::`dynamic atexit destructor for 'sOnCloseEventC''
namespace f4m_142bfb570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnCloseEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnCloseEventC() { BSFixedString_dtor(&sOnCloseEventC_f); }
}   // namespace f4m_142bfb570

// @f4 0x142bfb570
// `anonymous namespace'::`dynamic atexit destructor for 'sOnCombatStateChangedEventC''
namespace f4m_142bfb580 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnCombatStateChangedEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnCombatStateChangedEventC() { BSFixedString_dtor(&sOnCombatStateChangedEventC_f); }
}   // namespace f4m_142bfb580

// @f4 0x142bfb580
// `anonymous namespace'::`dynamic atexit destructor for 'sOnCommandModeCompleteCommandEventC''
namespace f4m_142bfb590 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnCommandModeCompleteCommandEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnCommandModeCompleteCommandEventC() { BSFixedString_dtor(&sOnCommandModeCompleteCommandEventC_f); }
}   // namespace f4m_142bfb590

// @f4 0x142bfb590
// `anonymous namespace'::`dynamic atexit destructor for 'sOnCommandModeEnterEventC''
namespace f4m_142bfb5a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnCommandModeEnterEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnCommandModeEnterEventC() { BSFixedString_dtor(&sOnCommandModeEnterEventC_f); }
}   // namespace f4m_142bfb5a0

// @f4 0x142bfb5a0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnCommandModeExitEventC''
namespace f4m_142bfb5b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnCommandModeExitEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnCommandModeExitEventC() { BSFixedString_dtor(&sOnCommandModeExitEventC_f); }
}   // namespace f4m_142bfb5b0

// @f4 0x142bfb5b0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnCommandModeGiveCommandEventC''
namespace f4m_142bfb5c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnCommandModeGiveCommandEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnCommandModeGiveCommandEventC() { BSFixedString_dtor(&sOnCommandModeGiveCommandEventC_f); }
}   // namespace f4m_142bfb5c0

// @f4 0x142bfb5c0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnCompanionDismissEventC''
namespace f4m_142bfb5d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnCompanionDismissEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnCompanionDismissEventC() { BSFixedString_dtor(&sOnCompanionDismissEventC_f); }
}   // namespace f4m_142bfb5d0

// @f4 0x142bfb5d0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnConsciousnessStateChangedC''
namespace f4m_142bfb5e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnConsciousnessStateChangedC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnConsciousnessStateChangedC() { BSFixedString_dtor(&sOnConsciousnessStateChangedC_f); }
}   // namespace f4m_142bfb5e0

// @f4 0x142bfb5e0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnCrippleEventC''
namespace f4m_142bfb5f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnCrippleEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnCrippleEventC() { BSFixedString_dtor(&sOnCrippleEventC_f); }
}   // namespace f4m_142bfb5f0

// @f4 0x142bfb5f0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnDeathEventC''
namespace f4m_142bfb600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnDeathEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnDeathEventC() { BSFixedString_dtor(&sOnDeathEventC_f); }
}   // namespace f4m_142bfb600

// @f4 0x142bfb600
// `anonymous namespace'::`dynamic atexit destructor for 'sOnDeferredKill''
namespace f4m_142bfb610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnDeferredKill_f;
void BSFixedString_dtor(void *object);

void destroy_sOnDeferredKill() { BSFixedString_dtor(&sOnDeferredKill_f); }
}   // namespace f4m_142bfb610

// @f4 0x142bfb610
// `anonymous namespace'::`dynamic atexit destructor for 'sOnDestructionStageChangedEventC''
namespace f4m_142bfb620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnDestructionStageChangedEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnDestructionStageChangedEventC() { BSFixedString_dtor(&sOnDestructionStageChangedEventC_f); }
}   // namespace f4m_142bfb620

// @f4 0x142bfb620
// `anonymous namespace'::`dynamic atexit destructor for 'sOnDifficultyChangedEventC''
namespace f4m_142bfb630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnDifficultyChangedEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnDifficultyChangedEventC() { BSFixedString_dtor(&sOnDifficultyChangedEventC_f); }
}   // namespace f4m_142bfb630

// @f4 0x142bfb630
// `anonymous namespace'::`dynamic atexit destructor for 'sOnDyingEventC''
namespace f4m_142bfb640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnDyingEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnDyingEventC() { BSFixedString_dtor(&sOnDyingEventC_f); }
}   // namespace f4m_142bfb640

// @f4 0x142bfb640
// `anonymous namespace'::`dynamic atexit destructor for 'sOnEffectFinishEventNameC''
namespace f4m_142bfb650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnEffectFinishEventNameC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnEffectFinishEventNameC() { BSFixedString_dtor(&sOnEffectFinishEventNameC_f); }
}   // namespace f4m_142bfb650

// @f4 0x142bfb650
// `anonymous namespace'::`dynamic atexit destructor for 'sOnEffectStartEventNameC''
namespace f4m_142bfb660 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnEffectStartEventNameC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnEffectStartEventNameC() { BSFixedString_dtor(&sOnEffectStartEventNameC_f); }
}   // namespace f4m_142bfb660

// @f4 0x142bfb660
// `anonymous namespace'::`dynamic atexit destructor for 'sOnEnterBleedoutEventC''
namespace f4m_142bfb670 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnEnterBleedoutEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnEnterBleedoutEventC() { BSFixedString_dtor(&sOnEnterBleedoutEventC_f); }
}   // namespace f4m_142bfb670

// @f4 0x142bfb670
// `anonymous namespace'::`dynamic atexit destructor for 'sOnEnterSneakingEventC''
namespace f4m_142bfb680 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnEnterSneakingEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnEnterSneakingEventC() { BSFixedString_dtor(&sOnEnterSneakingEventC_f); }
}   // namespace f4m_142bfb680

// @f4 0x142bfb680
// `anonymous namespace'::`dynamic atexit destructor for 'sOnEscortWaitStartEventC''
namespace f4m_142bfb690 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnEscortWaitStartEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnEscortWaitStartEventC() { BSFixedString_dtor(&sOnEscortWaitStartEventC_f); }
}   // namespace f4m_142bfb690

// @f4 0x142bfb690
// `anonymous namespace'::`dynamic atexit destructor for 'sOnEscortWaitStopEventC''
namespace f4m_142bfb6a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnEscortWaitStopEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnEscortWaitStopEventC() { BSFixedString_dtor(&sOnEscortWaitStopEventC_f); }
}   // namespace f4m_142bfb6a0

// @f4 0x142bfb6a0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnExitFurnitureEventC''
namespace f4m_142bfb6b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnExitFurnitureEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnExitFurnitureEventC() { BSFixedString_dtor(&sOnExitFurnitureEventC_f); }
}   // namespace f4m_142bfb6b0

// @f4 0x142bfb6b0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnGetUpEventC''
namespace f4m_142bfb6c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnGetUpEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnGetUpEventC() { BSFixedString_dtor(&sOnGetUpEventC_f); }
}   // namespace f4m_142bfb6c0

// @f4 0x142bfb6c0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnGrabEventC''
namespace f4m_142bfb6d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnGrabEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnGrabEventC() { BSFixedString_dtor(&sOnGrabEventC_f); }
}   // namespace f4m_142bfb6d0

// @f4 0x142bfb6d0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnKillEventC''
namespace f4m_142bfb6e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnKillEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnKillEventC() { BSFixedString_dtor(&sOnKillEventC_f); }
}   // namespace f4m_142bfb6e0

// @f4 0x142bfb6e0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnLoadEventC''
namespace f4m_142bfb6f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnLoadEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnLoadEventC() { BSFixedString_dtor(&sOnLoadEventC_f); }
}   // namespace f4m_142bfb6f0

// @f4 0x142bfb6f0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnLocationChangeEventC''
namespace f4m_142bfb700 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnLocationChangeEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnLocationChangeEventC() { BSFixedString_dtor(&sOnLocationChangeEventC_f); }
}   // namespace f4m_142bfb700

// @f4 0x142bfb700
// `anonymous namespace'::`dynamic atexit destructor for 'sOnLocationClearedEventC''
namespace f4m_142bfb710 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnLocationClearedEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnLocationClearedEventC() { BSFixedString_dtor(&sOnLocationClearedEventC_f); }
}   // namespace f4m_142bfb710

// @f4 0x142bfb710
// `anonymous namespace'::`dynamic atexit destructor for 'sOnLocationLoadedEventC''
namespace f4m_142bfb720 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnLocationLoadedEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnLocationLoadedEventC() { BSFixedString_dtor(&sOnLocationLoadedEventC_f); }
}   // namespace f4m_142bfb720

// @f4 0x142bfb720
// `anonymous namespace'::`dynamic atexit destructor for 'sOnLockStateChangedEventC''
namespace f4m_142bfb730 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnLockStateChangedEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnLockStateChangedEventC() { BSFixedString_dtor(&sOnLockStateChangedEventC_f); }
}   // namespace f4m_142bfb730

// @f4 0x142bfb730
// `anonymous namespace'::`dynamic atexit destructor for 'sOnOpenEventC''
namespace f4m_142bfb740 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnOpenEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnOpenEventC() { BSFixedString_dtor(&sOnOpenEventC_f); }
}   // namespace f4m_142bfb740

// @f4 0x142bfb740
// `anonymous namespace'::`dynamic atexit destructor for 'sOnPartialCrippleEventC''
namespace f4m_142bfb750 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPartialCrippleEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnPartialCrippleEventC() { BSFixedString_dtor(&sOnPartialCrippleEventC_f); }
}   // namespace f4m_142bfb750

// @f4 0x142bfb750
// `anonymous namespace'::`dynamic atexit destructor for 'sOnPipboyRadioDetectionEventC''
namespace f4m_142bfb760 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPipboyRadioDetectionEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnPipboyRadioDetectionEventC() { BSFixedString_dtor(&sOnPipboyRadioDetectionEventC_f); }
}   // namespace f4m_142bfb760

// @f4 0x142bfb760
// `anonymous namespace'::`dynamic atexit destructor for 'sOnPlayerCreateRobotEventC''
namespace f4m_142bfb770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPlayerCreateRobotEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnPlayerCreateRobotEventC() { BSFixedString_dtor(&sOnPlayerCreateRobotEventC_f); }
}   // namespace f4m_142bfb770

// @f4 0x142bfb770
// `anonymous namespace'::`dynamic atexit destructor for 'sOnPlayerDialogueTargetEventC''
namespace f4m_142bfb780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPlayerDialogueTargetEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnPlayerDialogueTargetEventC() { BSFixedString_dtor(&sOnPlayerDialogueTargetEventC_f); }
}   // namespace f4m_142bfb780

// @f4 0x142bfb780
// `anonymous namespace'::`dynamic atexit destructor for 'sOnPlayerEnterVertibirdEventC''
namespace f4m_142bfb790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPlayerEnterVertibirdEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnPlayerEnterVertibirdEventC_2() { BSFixedString_dtor(&sOnPlayerEnterVertibirdEventC_f); }
}   // namespace f4m_142bfb790

// @f4 0x142bfb790
// `anonymous namespace'::`dynamic atexit destructor for 'sOnPlayerFallLongDistanceEventC''
namespace f4m_142bfb7a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPlayerFallLongDistanceEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnPlayerFallLongDistanceEventC() { BSFixedString_dtor(&sOnPlayerFallLongDistanceEventC_f); }
}   // namespace f4m_142bfb7a0

// @f4 0x142bfb7a0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnPlayerFireWeaponEventC''
namespace f4m_142bfb7b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPlayerFireWeaponEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnPlayerFireWeaponEventC() { BSFixedString_dtor(&sOnPlayerFireWeaponEventC_f); }
}   // namespace f4m_142bfb7b0

// @f4 0x142bfb7b0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnPlayerHealTeammateEventC''
namespace f4m_142bfb7c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPlayerHealTeammateEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnPlayerHealTeammateEventC() { BSFixedString_dtor(&sOnPlayerHealTeammateEventC_f); }
}   // namespace f4m_142bfb7c0

// @f4 0x142bfb7c0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnPlayerLoadGameEventC''
namespace f4m_142bfb7d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPlayerLoadGameEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnPlayerLoadGameEventC() { BSFixedString_dtor(&sOnPlayerLoadGameEventC_f); }
}   // namespace f4m_142bfb7d0

// @f4 0x142bfb7d0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnPlayerModArmorWeaponEventC''
namespace f4m_142bfb7e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPlayerModArmorWeaponEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnPlayerModArmorWeaponEventC() { BSFixedString_dtor(&sOnPlayerModArmorWeaponEventC_f); }
}   // namespace f4m_142bfb7e0

// @f4 0x142bfb7e0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnPlayerModRobotEventC''
namespace f4m_142bfb7f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPlayerModRobotEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnPlayerModRobotEventC() { BSFixedString_dtor(&sOnPlayerModRobotEventC_f); }
}   // namespace f4m_142bfb7f0

// @f4 0x142bfb7f0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnPlayerSwimmingEventC''
namespace f4m_142bfb800 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPlayerSwimmingEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnPlayerSwimmingEventC() { BSFixedString_dtor(&sOnPlayerSwimmingEventC_f); }
}   // namespace f4m_142bfb800

// @f4 0x142bfb800
// `anonymous namespace'::`dynamic atexit destructor for 'sOnPlayerUseWorkBenchEventC''
namespace f4m_142bfb810 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPlayerUseWorkBenchEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnPlayerUseWorkBenchEventC() { BSFixedString_dtor(&sOnPlayerUseWorkBenchEventC_f); }
}   // namespace f4m_142bfb810

// @f4 0x142bfb810
// `anonymous namespace'::`dynamic atexit destructor for 'sOnPowerOffEventC''
namespace f4m_142bfb820 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPowerOffEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnPowerOffEventC() { BSFixedString_dtor(&sOnPowerOffEventC_f); }
}   // namespace f4m_142bfb820

// @f4 0x142bfb820
// `anonymous namespace'::`dynamic atexit destructor for 'sOnPowerOnEventC''
namespace f4m_142bfb830 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnPowerOnEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnPowerOnEventC() { BSFixedString_dtor(&sOnPowerOnEventC_f); }
}   // namespace f4m_142bfb830

// @f4 0x142bfb830
// `anonymous namespace'::`dynamic atexit destructor for 'sOnQuestInitEventC''
namespace f4m_142bfb840 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnQuestInitEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnQuestInitEventC() { BSFixedString_dtor(&sOnQuestInitEventC_f); }
}   // namespace f4m_142bfb840

// @f4 0x142bfb840
// `anonymous namespace'::`dynamic atexit destructor for 'sOnRaceSwitchCompleteEventC''
namespace f4m_142bfb850 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnRaceSwitchCompleteEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnRaceSwitchCompleteEventC() { BSFixedString_dtor(&sOnRaceSwitchCompleteEventC_f); }
}   // namespace f4m_142bfb850

// @f4 0x142bfb850
// `anonymous namespace'::`dynamic atexit destructor for 'sOnReadEventC''
namespace f4m_142bfb860 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnReadEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnReadEventC() { BSFixedString_dtor(&sOnReadEventC_f); }
}   // namespace f4m_142bfb860

// @f4 0x142bfb860
// `anonymous namespace'::`dynamic atexit destructor for 'sOnReleaseEventC''
namespace f4m_142bfb870 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnReleaseEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnReleaseEventC() { BSFixedString_dtor(&sOnReleaseEventC_f); }
}   // namespace f4m_142bfb870

// @f4 0x142bfb870
// `anonymous namespace'::`dynamic atexit destructor for 'sOnResetEventC''
namespace f4m_142bfb880 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnResetEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnResetEventC() { BSFixedString_dtor(&sOnResetEventC_f); }
}   // namespace f4m_142bfb880

// @f4 0x142bfb880
// `anonymous namespace'::`dynamic atexit destructor for 'sOnSellEventC''
namespace f4m_142bfb890 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnSellEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnSellEventC() { BSFixedString_dtor(&sOnSellEventC_f); }
}   // namespace f4m_142bfb890

// @f4 0x142bfb890
// `anonymous namespace'::`dynamic atexit destructor for 'sOnSitEventC''
namespace f4m_142bfb8a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnSitEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnSitEventC() { BSFixedString_dtor(&sOnSitEventC_f); }
}   // namespace f4m_142bfb8a0

// @f4 0x142bfb8a0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnSpeechChallengeAvailableC''
namespace f4m_142bfb8b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnSpeechChallengeAvailableC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnSpeechChallengeAvailableC() { BSFixedString_dtor(&sOnSpeechChallengeAvailableC_f); }
}   // namespace f4m_142bfb8b0

// @f4 0x142bfb8b0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnSpellCastEventC''
namespace f4m_142bfb8c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnSpellCastEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnSpellCastEventC() { BSFixedString_dtor(&sOnSpellCastEventC_f); }
}   // namespace f4m_142bfb8c0

// @f4 0x142bfb8c0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnTranslationAlmostCompleteEventC''
namespace f4m_142bfb8d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnTranslationAlmostCompleteEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnTranslationAlmostCompleteEventC() { BSFixedString_dtor(&sOnTranslationAlmostCompleteEventC_f); }
}   // namespace f4m_142bfb8d0

// @f4 0x142bfb8d0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnTranslationCompleteEventC''
namespace f4m_142bfb8e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnTranslationCompleteEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnTranslationCompleteEventC() { BSFixedString_dtor(&sOnTranslationCompleteEventC_f); }
}   // namespace f4m_142bfb8e0

// @f4 0x142bfb8e0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnTranslationFailedEventC''
namespace f4m_142bfb8f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnTranslationFailedEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnTranslationFailedEventC() { BSFixedString_dtor(&sOnTranslationFailedEventC_f); }
}   // namespace f4m_142bfb8f0

// @f4 0x142bfb8f0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnTrapHitStartEventC''
namespace f4m_142bfb900 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnTrapHitStartEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnTrapHitStartEventC() { BSFixedString_dtor(&sOnTrapHitStartEventC_f); }
}   // namespace f4m_142bfb900

// @f4 0x142bfb900
// `anonymous namespace'::`dynamic atexit destructor for 'sOnTrapHitStopEventC''
namespace f4m_142bfb910 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnTrapHitStopEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnTrapHitStopEventC() { BSFixedString_dtor(&sOnTrapHitStopEventC_f); }
}   // namespace f4m_142bfb910

// @f4 0x142bfb910
// `anonymous namespace'::`dynamic atexit destructor for 'sOnTriggerEnterEventC''
namespace f4m_142bfb920 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnTriggerEnterEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnTriggerEnterEventC() { BSFixedString_dtor(&sOnTriggerEnterEventC_f); }
}   // namespace f4m_142bfb920

// @f4 0x142bfb920
// `anonymous namespace'::`dynamic atexit destructor for 'sOnTriggerLeaveEventC''
namespace f4m_142bfb930 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnTriggerLeaveEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnTriggerLeaveEventC() { BSFixedString_dtor(&sOnTriggerLeaveEventC_f); }
}   // namespace f4m_142bfb930

// @f4 0x142bfb930
// `anonymous namespace'::`dynamic atexit destructor for 'sOnUnloadEventC''
namespace f4m_142bfb940 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnUnloadEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnUnloadEventC() { BSFixedString_dtor(&sOnUnloadEventC_f); }
}   // namespace f4m_142bfb940

// @f4 0x142bfb940
// `anonymous namespace'::`dynamic atexit destructor for 'sOnWorkshopModeEvent''
namespace f4m_142bfb950 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnWorkshopModeEvent_f;
void BSFixedString_dtor(void *object);

void destroy_sOnWorkshopModeEvent() { BSFixedString_dtor(&sOnWorkshopModeEvent_f); }
}   // namespace f4m_142bfb950

// @f4 0x142bfb950
// `anonymous namespace'::`dynamic atexit destructor for 'sOnWorkshopNPCTransferC''
namespace f4m_142bfb960 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnWorkshopNPCTransferC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnWorkshopNPCTransferC() { BSFixedString_dtor(&sOnWorkshopNPCTransferC_f); }
}   // namespace f4m_142bfb960

// @f4 0x142bfb960
// `anonymous namespace'::`dynamic atexit destructor for 'sOnWorkshopObjectDestroyedEventC''
namespace f4m_142bfb970 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnWorkshopObjectDestroyedEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnWorkshopObjectDestroyedEventC() { BSFixedString_dtor(&sOnWorkshopObjectDestroyedEventC_f); }
}   // namespace f4m_142bfb970

// @f4 0x142bfb970
// `anonymous namespace'::`dynamic atexit destructor for 'sOnWorkshopObjectGrabbedEventC''
namespace f4m_142bfb980 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnWorkshopObjectGrabbedEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnWorkshopObjectGrabbedEventC() { BSFixedString_dtor(&sOnWorkshopObjectGrabbedEventC_f); }
}   // namespace f4m_142bfb980

// @f4 0x142bfb980
// `anonymous namespace'::`dynamic atexit destructor for 'sOnWorkshopObjectMovedEventC''
namespace f4m_142bfb990 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnWorkshopObjectMovedEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnWorkshopObjectMovedEventC() { BSFixedString_dtor(&sOnWorkshopObjectMovedEventC_f); }
}   // namespace f4m_142bfb990

// @f4 0x142bfb990
// `anonymous namespace'::`dynamic atexit destructor for 'sOnWorkshopObjectPlacedEventC''
namespace f4m_142bfb9a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnWorkshopObjectPlacedEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnWorkshopObjectPlacedEventC() { BSFixedString_dtor(&sOnWorkshopObjectPlacedEventC_f); }
}   // namespace f4m_142bfb9a0

// @f4 0x142bfb9a0
// `anonymous namespace'::`dynamic atexit destructor for 'sOnWorkshopObjectRepairedEventC''
namespace f4m_142bfb9b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnWorkshopObjectRepairedEventC_f;
void BSFixedString_dtor(void *object);

void destroy_sOnWorkshopObjectRepairedEventC() { BSFixedString_dtor(&sOnWorkshopObjectRepairedEventC_f); }
}   // namespace f4m_142bfb9b0

// @f4 0x142bfb9b0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bfb9c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bfb9c0

// @f4 0x142bfb9c0
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bfb9d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bfb9d0

// @f4 0x142bfb9d0
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bfb9e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bfb9e0

// @f4 0x142bfb9e0
// ScriptShared::`dynamic atexit destructor for 'sUserFlagConditional''
namespace f4m_142bfb9f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_f;
void BSFixedString_dtor(void *object);

void ScriptShared_destroy_sUserFlagConditional() { BSFixedString_dtor(&sUserFlagConditional_f); }
}   // namespace f4m_142bfb9f0
