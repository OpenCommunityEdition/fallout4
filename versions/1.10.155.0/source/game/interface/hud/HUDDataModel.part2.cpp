#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x140a50d20
// GameUIModel::GameUIModel   huddatamodel.cpp:49
namespace f4m_140a50d30 {
// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
// A source of one event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    // src: PC_PDB_2019 (bound name)
    void RegisterSink(BSTEventSink<Event>* sink);
};
// The game's global event sources.  src: PC_PDB_2019 (class name); layout src: reasoned (the list of sources at +10)
class BSTGlobalEvent {
public:
    // One global event source.  src: PC_PDB_2019 (class name); layout src: reasoned (the source at +10)
    template <class Event>
    class EventSource {
    public:
        // src: PC_PDB_2019 (bound name)
        EventSource(void* sourceList);
        uint8_t pad00[0x10];
        BSTEventSource<Event> source;   // +10
    };

    uint8_t pad00[0x10];
    uint8_t eventSources[8];   // +10
};
// The global event singleton.  src: PC_PDB_2019 (BSTGlobalEvent* pinstanceS)
extern BSTGlobalEvent* DAT_1458cec18;

struct ColorUpdateEvent;
struct RevertPlayerCharacterEvent;
struct DoBeforeNewOrLoadCompletedEvent;
class SaveLoadMessageTypeEvent;
struct QueueSurvivalBumpDownMessage;

// The source of the ColorUpdateEvent events, made in place on first use, and its storage.  src: reasoned
extern BSTGlobalEvent::EventSource<ColorUpdateEvent>* DAT_145a64308;
extern uint64_t DAT_145a644e0[];
__forceinline BSTGlobalEvent::EventSource<ColorUpdateEvent>* GetEventSource(ColorUpdateEvent*)
{
    if (!DAT_145a64308) {
        DAT_145a64308 = new (DAT_145a644e0) BSTGlobalEvent::EventSource<ColorUpdateEvent>(DAT_1458cec18->eventSources);
    }
    return DAT_145a64308;
}
// The source of the RevertPlayerCharacterEvent events, made in place on first use, and its storage.  src: reasoned
extern BSTGlobalEvent::EventSource<RevertPlayerCharacterEvent>* DAT_145a64300;
extern uint64_t DAT_145a64470[];
__forceinline BSTGlobalEvent::EventSource<RevertPlayerCharacterEvent>* GetEventSource(RevertPlayerCharacterEvent*)
{
    if (!DAT_145a64300) {
        DAT_145a64300 = new (DAT_145a64470) BSTGlobalEvent::EventSource<RevertPlayerCharacterEvent>(DAT_1458cec18->eventSources);
    }
    return DAT_145a64300;
}
// The source of the DoBeforeNewOrLoadCompletedEvent events, made in place on first use, and its storage.  src: reasoned
extern BSTGlobalEvent::EventSource<DoBeforeNewOrLoadCompletedEvent>* DAT_145a642f8;
extern uint64_t DAT_145a64400[];
__forceinline BSTGlobalEvent::EventSource<DoBeforeNewOrLoadCompletedEvent>* GetEventSource(DoBeforeNewOrLoadCompletedEvent*)
{
    if (!DAT_145a642f8) {
        DAT_145a642f8 = new (DAT_145a64400) BSTGlobalEvent::EventSource<DoBeforeNewOrLoadCompletedEvent>(DAT_1458cec18->eventSources);
    }
    return DAT_145a642f8;
}
// The source of the SaveLoadMessageTypeEvent events, made in place on first use, and its storage.  src: reasoned
extern BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>* DAT_145a642f0;
extern uint64_t DAT_145a64390[];
__forceinline BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>* GetEventSource(SaveLoadMessageTypeEvent*)
{
    if (!DAT_145a642f0) {
        DAT_145a642f0 = new (DAT_145a64390) BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>(DAT_1458cec18->eventSources);
    }
    return DAT_145a642f0;
}
// The source of the QueueSurvivalBumpDownMessage events, made in place on first use, and its storage.  src: reasoned
extern BSTGlobalEvent::EventSource<QueueSurvivalBumpDownMessage>* DAT_145a64310;
extern uint64_t DAT_145a64550[];
__forceinline BSTGlobalEvent::EventSource<QueueSurvivalBumpDownMessage>* GetEventSource(QueueSurvivalBumpDownMessage*)
{
    if (!DAT_145a64310) {
        DAT_145a64310 = new (DAT_145a64550) BSTGlobalEvent::EventSource<QueueSurvivalBumpDownMessage>(DAT_1458cec18->eventSources);
    }
    return DAT_145a64310;
}

// The singleton base that keeps its instance in a static.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSingletonSDM {
public:
    BSTSingletonSDM() { DAT_145a62f40 = static_cast<T*>(this); }
    // src: reasoned
    bool bUnk00;
    // The instance.  src: reasoned
    static T* DAT_145a62f40;
};

// The save and load message source, BSTValueEventSource<SaveLoadMessageStringEvent> (src: PC_PDB_2019), under the
// name the symbols bind its constructor to.
class EventSource_140a56c90 {
public:
    EventSource_140a56c90();
    uint64_t pad00[5];
};
// The fader menu state sink, BSTValueEventSink<FaderMenuDisplayState> (src: PC_PDB_2019), under the name the symbols
// bind its constructor to.
class BSTValueEventSink_FaderMenuDisplayState {
public:
    BSTValueEventSink_FaderMenuDisplayState();
    uint64_t pad00[5];
};
// A value that may be absent.  src: PC_PDB_2019 (class name); layout src: reasoned
template <class T>
struct BSTOptional {
    BSTOptional() : bHasValue(false) {}
    T value;
    bool bHasValue;
};
// The kinds of save and load message.  src: PC_PDB_2019 (enum name)
enum SaveLoadMessageType {
};

// The game's UI data: colors and the save and load state.  src: PC_PDB_2019 (class name, bases, field names and
// types)
class GameUIModel : public BSTSingletonSDM<GameUIModel>, public BSTEventSink<ColorUpdateEvent>,
    public BSTEventSink<RevertPlayerCharacterEvent>, public BSTEventSink<DoBeforeNewOrLoadCompletedEvent>,
    public BSTEventSink<SaveLoadMessageTypeEvent>, public BSTEventSink<QueueSurvivalBumpDownMessage> {
public:
    // A timer counted down by the UI.  src: PC_PDB_2019 (class name); layout src: reasoned
    class UICountdownTimer {
    public:
        UICountdownTimer() : pCallback(0), pUserData(0), bRunning(false) {}
        void* pCallback;
        void* pUserData;
        bool bRunning;
    };

    // src: PC_PDB_2019 (bound name)
    GameUIModel();
private:
    // src: PC_PDB_2019 (bound name)
    void SetGameColors() const;
public:
    EventSource_140a56c90 SaveLoadMessage;                        // +30
    BSTValueEventSink_FaderMenuDisplayState FaderDisplayState;    // +58
    BSTOptional<SaveLoadMessageType> eSaveLoadMessageType;        // +80
    UICountdownTimer SaveLoadMessageDisplayTimer;                 // +88
    int SurvivalBumpDownMessageDelayCount;                        // +A0
};

// Starts the model and registers it for its five global events, then sets the colors.  src: PC_PDB_2019 0x140a50d30
GameUIModel::GameUIModel() : SurvivalBumpDownMessageDelayCount(0)
{
    GetEventSource(static_cast<SaveLoadMessageTypeEvent*>(0))->source.RegisterSink(static_cast<BSTEventSink<SaveLoadMessageTypeEvent>*>(this));
    GetEventSource(static_cast<DoBeforeNewOrLoadCompletedEvent*>(0))->source.RegisterSink(static_cast<BSTEventSink<DoBeforeNewOrLoadCompletedEvent>*>(this));
    GetEventSource(static_cast<RevertPlayerCharacterEvent*>(0))->source.RegisterSink(static_cast<BSTEventSink<RevertPlayerCharacterEvent>*>(this));
    GetEventSource(static_cast<ColorUpdateEvent*>(0))->source.RegisterSink(static_cast<BSTEventSink<ColorUpdateEvent>*>(this));
    GetEventSource(static_cast<QueueSurvivalBumpDownMessage*>(0))->source.RegisterSink(static_cast<BSTEventSink<QueueSurvivalBumpDownMessage>*>(this));
    SetGameColors();
}
}   // namespace f4m_140a50d30

// @f4 0x140a51a50
// HUDDataModel::~HUDDataModel   huddatamodel.cpp:272
namespace f4m_140a51a60 {
// BSTArrayBase::~BSTArrayBase and BSTArrayHeapAllocator::~BSTArrayHeapAllocator, called by placeholder as BSTArray.h asks.
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
	~BSTArray()
	{
		if (this->data)
		{
			this->Deallocate();
			this->size = 0;
		}
		BSTArrayBase_dtor(this);
		BSTArrayHeapAllocator_dtor(this);
	}
};

class HUDMarkerData;
struct BSTObjectArenaHeapAlloc;

template <class T, class Alloc, unsigned int N> class BSTObjectArena
{
public:
	~BSTObjectArena();

	char pad00[0x38];
};

struct HUDCompassMarker;

struct CalculateCompassMarkersFunctor
{
	BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48> MarkerArena;
	BSTArray<HUDCompassMarker*, BSTArrayHeapAllocator> MarkersA;
};

class __declspec(novtable) BSInputEventReceiver
{
public:
	virtual ~BSInputEventReceiver() {}

	char pad08[0x8];
};

extern void* DAT_145a60a30; // HUDDataModel's singleton pointer

template <class T, class Op> struct BSTSingletonSDM
{
	~BSTSingletonSDM() { DAT_145a60a30 = 0; }
};

struct BSTSingletonSDMOpStaticBuffer;

class HUDRolloverModel
{
public:
	virtual ~HUDRolloverModel();
	char pad08[0x5c0 - 0x18 - 0x8];
};

class HUDTargetHealthModel
{
public:
	~HUDTargetHealthModel();
	char pad00[0x698 - 0x5c0];
};

class HUDRadiationModel
{
public:
	virtual ~HUDRadiationModel();
	char pad08[0x910 - 0x698 - 0x8];
};

class HUDExplosivesDataModel
{
public:
	virtual ~HUDExplosivesDataModel();
	char pad08[0x968 - 0x910 - 0x8];
};

class HUDDirectionalHitIndicatorDataModel
{
public:
	virtual ~HUDDirectionalHitIndicatorDataModel();
	char pad08[0x9e0 - 0x968 - 0x8];
};

// HUDAmmoCountModel (its destructor is bound under this name)
class EventSource_140a596d0
{
public:
	~EventSource_140a596d0();
	char pad00[0xa08 - 0x9e0];
};

class HUDMessagesModel
{
public:
	virtual ~HUDMessagesModel();
	char pad08[0xb68 - 0xa08 - 0x8];
};

class HUDPerkVaultBoyModel
{
public:
	virtual ~HUDPerkVaultBoyModel();
	char pad08[0xc40 - 0xb68 - 0x8];
};

class HUDNotificationsModel
{
public:
	virtual ~HUDNotificationsModel();
	char pad08[0xec0 - 0xc40 - 0x8];
};

class HUDActiveEffectsModel
{
public:
	virtual ~HUDActiveEffectsModel();
	char pad08[0x1320 - 0xec0 - 0x8];
};

// BSTValueEventSource<ConditionBoyEvent> (its destructor is bound under this name)
class EventSource_140a595e0
{
public:
	~EventSource_140a595e0();
	char pad00[0x1340 - 0x1320];
};

class HUDDataModel : public BSInputEventReceiver, public BSTSingletonSDM<HUDDataModel, BSTSingletonSDMOpStaticBuffer>
{
public:
	virtual ~HUDDataModel();

	char pad10[0x18 - 0x10];
	HUDRolloverModel RolloverModel;
	HUDTargetHealthModel TargetHealthModel;
	HUDRadiationModel RadiationModel;
	HUDExplosivesDataModel ExplosivesDataModel;
	HUDDirectionalHitIndicatorDataModel DirectionalHitIndicatorDataModel;
	EventSource_140a596d0 AmmoCountModel;
	HUDMessagesModel MessagesModel;
	HUDPerkVaultBoyModel PerkVaultBoyModel;
	HUDNotificationsModel NotificationsModel;
	HUDActiveEffectsModel ActiveEffectsModel;
	EventSource_140a595e0 ConditionBoy;
	CalculateCompassMarkersFunctor CompassMarkerFunctor;
};

// src: PC_PDB_2019 0x140a51a60 (Game/Interface/HUD/HUDDataModel.cpp)
HUDDataModel::~HUDDataModel()
{
}
}   // namespace f4m_140a51a60

// @f4 0x140a51c30
// HUDDataModel::UpdateCompassModel   huddatamodel.cpp:309
namespace f4m_140a51c40 {
// src: PC_PDB_2019 0x140a51c40 (function name and the locals)
// src: PDB 1.10.155 (class, struct, enumeration, enumerator, member, method, parameter and layout of the stand-in types;
// untouched ranges are gaps named by their offset)

class TeleportPath;
class TESObjectREFR;

// src: PDB 1.10.155 (the class, its base and the copy constructor it declares)
template <class T, class THandle>
class BSPointerHandle : public THandle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : THandle(arOther) {}
};

// src: PDB 1.10.155 (enumeration, the enumerators)
enum MarkerIconTypes
{
    MIT_MARKER_INVALID = 0,
    MIT_MARKER_QUEST = 1,
    MIT_MARKER_QUEST_DOOR = 2,
    MIT_MARKER_PLAYERSET = 3,
    MIT_MARKER_ENEMY = 4,
    MIT_MARKER_LOCATIONS = 5,
    MIT_MARKER_ENEMY_TARGETED = 6,
    MIT_MARKER_POWER_ARMOR = 7,
    MIT_MARKER_DOGMEAT = 8,
    MIT_MARKER_TEAMMATE = 9,
    MIT_MARKER_RECON = 10
};

// src: PDB 1.10.155 (class, enumeration, the enumerators, member)
class MapMarker
{
public:
    enum MARKER_SCOPE
    {
        MS_WORLD = 0,
        MS_LOCAL = 1
    };

    static BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTrackingRef(
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget, const TeleportPath* apPathToRef,
        MARKER_SCOPE aeScope, bool abValidatePath);
};

// src: PDB 1.10.155 (class, members; the size, 0x58)
class CalculateCompassMarkersFunctor
{
public:
    void CalculateCompassAngle(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahCompassRef,
                               MarkerIconTypes auiMarkerFrame, bool abShowFloatingQuestMarker, bool abHostile);
    void UpdateLocationMarkers();
    void UpdateEnemyMarkers();
    void ClearParamList();

    uint8_t unknown000[0x38];
    uint8_t unknown038[0x18];
    unsigned int uiLocationUpdateIndex;  // 0x50
    uint8_t unknown054[4];
};

namespace InterfaceStrings
{
    // src: PC_PDB_2019 0x14204ca50
    const BSFixedString& QWorkshopMenu();
}

class UI;

// pinstanceS (src: PDB 1.10.155), QInstancePtr's function-local static of the UI singleton base: the UI instance pointer, read through its placeholder.
extern UI* DAT_1458d0898;

// src: PDB 1.10.155 (class, member; the singleton accessor of its base)
class UI
{
public:
    static UI* QInstance() { return DAT_1458d0898; }

    bool GetMenuOpen(const BSFixedString& arMenuName);
};

// the INI setting bShowPowerArmorCompassMarker (src: PDB 1.10.155, named in the shared map)
extern SettingT<INISettingCollection> bShowPowerArmorCompassMarker;

// src: PDB 1.10.155 (class, member)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    bool GetInterior() const;
};

// src: PDB 1.10.155 (class, base, members, the member template, the method)
class PlayerCharacter : public TESObjectREFR
{
public:
    void RefreshQuestTargets();

    template <class TFunctor>
    void ForEachQuestTarget(TFunctor& arFunctor);

    uint8_t unknown008[0xbbc];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPlayerMapMarker;  // bc4
    TeleportPath* pPlayerMarkerPath;                                                   // bc8
    uint8_t unknownbd0[0x1c0];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLastUsedPowerArmor;  // d90
    uint8_t unknownd94[4];
    TeleportPath* pLastUsedPowerArmorMarkerPath;  // d98

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QPlayerMapMarker()
    {
        return hPlayerMapMarker;
    }
    TeleportPath* QPlayerMarkerPath() { return pPlayerMarkerPath; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QLastUsedPowerArmor()
    {
        return hLastUsedPowerArmor;
    }
    TeleportPath* QLastUsedPowerArmorMarkerPath() { return pLastUsedPowerArmorMarkerPath; }
};

// src: PDB 1.10.155 (class template, member, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer();
    NiPointer(T* apObject);
    ~NiPointer();

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// pPlayer (src: PDB 1.10.155): the player, a .data global the shared map does not name, read through its placeholder
extern NiPointer<PlayerCharacter> pPlayer_f;

// src: PDB 1.10.155 (class, members; the size, 0x13a0)
class HUDDataModel
{
private:
    void UpdateCompassModel();

public:
    uint8_t unknown000[0x1340];
    CalculateCompassMarkersFunctor CompassMarkerFunctor;  // 1340
    BSSpinLock CompassMarkerArrayLock;                    // 1398
};

// src: PC_PDB_2019 0x140a51c40
void HUDDataModel::UpdateCompassModel()
{
    BSAutoLock<BSSpinLock> lock(CompassMarkerArrayLock);
    CompassMarkerFunctor.ClearParamList();
    pPlayer_f->RefreshQuestTargets();
    pPlayer_f->ForEachQuestTarget(CompassMarkerFunctor);
    if (!UI::QInstance()->GetMenuOpen(InterfaceStrings::QWorkshopMenu()))
    {
        if (!pPlayer_f->GetInterior()) CompassMarkerFunctor.UpdateLocationMarkers();
        CompassMarkerFunctor.UpdateEnemyMarkers();
    }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hplayerSetMarker = MapMarker::GetTrackingRef(
        pPlayer_f->QPlayerMapMarker(), pPlayer_f->QPlayerMarkerPath(), MapMarker::MS_LOCAL, false);
    CompassMarkerFunctor.CalculateCompassAngle(hplayerSetMarker, MIT_MARKER_PLAYERSET, false, false);

    if (bShowPowerArmorCompassMarker.uValue.b)
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hpowerArmorMarker = MapMarker::GetTrackingRef(
            pPlayer_f->QLastUsedPowerArmor(), pPlayer_f->QLastUsedPowerArmorMarkerPath(), MapMarker::MS_LOCAL, false);
        CompassMarkerFunctor.CalculateCompassAngle(hpowerArmorMarker, MIT_MARKER_POWER_ARMOR, false, false);
    }
}
}   // namespace f4m_140a51c40

// @f4 0x140a57210
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAutoAimActorEvent> >::EventSource<BSTValueRequestEvent<PlayerAutoAimActorEvent> >   bstglobalevent.h:112
namespace f4m_140a57220 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class PlayerAutoAimActorEvent;
template <class T> class BSTValueRequestEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAutoAimActorEvent> >* DAT_145a64318;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<PlayerAutoAimActorEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<PlayerAutoAimActorEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a64318 = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAutoAimActorEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAutoAimActorEvent> >::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140a57220

// @f4 0x140a576e0
// BSTGlobalEvent::EventSource<PlayerAutoAimActorEvent>::EventSource<PlayerAutoAimActorEvent>   bstglobalevent.h:112
namespace f4m_140a576f0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class PlayerAutoAimActorEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<PlayerAutoAimActorEvent>* DAT_145a64330;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<PlayerAutoAimActorEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<PlayerAutoAimActorEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a64330 = static_cast<BSTGlobalEvent::EventSource<PlayerAutoAimActorEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<PlayerAutoAimActorEvent>::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_140a576f0

// @f4 0x140a59ba0
// CalculateCompassMarkersFunctor::~CalculateCompassMarkersFunctor
namespace f4m_140a59bb0 {
// src: PC_PDB_2019 0x140a59bb0
// CalculateCompassMarkersFunctor::~CalculateCompassMarkersFunctor() (Game/Interface/HUD/HUDDataModel.cpp): frees the
// compass location indices, then the marker arena.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    BSTArrayHeapAllocator_dtor(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (BSTObjectArenaHeapAlloc)
struct BSTObjectArenaHeapAlloc
{
};

// src: PC_PDB_2019 (BSTObjectArena<T, Alloc, N>; its destructor is out of line)
template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    ~BSTObjectArena();

    void* pHead;          // 00
    void** ppTail;        // 08
    void* pCurr;          // 10
    void* pAvail;         // 18
    char* pCurrAddPos;    // 20
    char* pCurrHeadPos;   // 28
    unsigned int Size;    // 30
};

class HUDMarkerData;

// src: PC_PDB_2019 (CalculateCompassMarkersFunctor)
class CalculateCompassMarkersFunctor
{
public:
    ~CalculateCompassMarkersFunctor();

    BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48> HUDMarkerDataA;   // 00
    BSTArray<unsigned int, BSTArrayHeapAllocator> CompassLocationIndices;       // 38
    unsigned int uiLocationUpdateIndex;                                          // 50
};

CalculateCompassMarkersFunctor::~CalculateCompassMarkersFunctor()
{
}
}   // namespace f4m_140a59bb0

// @f4 0x140a59c30
// HUDTargetHealthModel::~HUDTargetHealthModel
namespace f4m_140a59c40 {
struct BSFixedString
{
    const char* data;
    ~BSFixedString();
};

class HUDEnemyHealthDisplayEvent
{
public:
    BSFixedString name;
    char pad[16];
};

template <class T>
struct BSTOptional
{
    char storage[sizeof(T)];
    bool hasValue;
    T* GetPtr() { return reinterpret_cast<T*>(storage); }
    ~BSTOptional()
    {
        if (hasValue)
        {
            GetPtr()->~T();
            hasValue = false;
        }
    }
};
class VATSCommandTargetEvent;
class PlayerAutoAimActorEvent;
class PlayerActivatePickRefEvent;
class VATSForcedEnemyHealthPercentEvent;

template <class T> class BSTValueRequestEvent;

template <class T>
struct BSTEventSink
{
    virtual ~BSTEventSink() {}
    virtual void ProcessEvent(const T& a_event) {}
};

typedef BSTOptional<unsigned int> BSTOptionalHandle;

struct GlobalSource { char pad[0x10]; char source[1]; };

void BSTValueEventSource_ClearValue(void* source);
void BSTEventSource_UnregisterSink(void* source, void* sink);
void BSTEventSource_UnregisterSink_3(void* source, void* sink);
void BSTEventSource_UnregisterSink_4(void* source, void* sink);
void BSTEventSource_UnregisterSink_5(void* source, void* sink);
void BSTEventSource_UnregisterSink_6(void* source, void* sink);

extern GlobalSource* DAT_145a60fe8;
extern GlobalSource* DAT_145a64320;
extern GlobalSource* DAT_145a64330;
extern GlobalSource* DAT_145a64338;
extern GlobalSource* DAT_145a64348;

template <class T> struct BSTValueEventSink : BSTEventSink<T>
{
    BSTOptional<unsigned int> optionalValue;
    char pad[0x10];
    ~BSTValueEventSink();
};

template <> inline BSTValueEventSink<VATSCommandTargetEvent>::~BSTValueEventSink()
{
    if (DAT_145a64320) BSTEventSource_UnregisterSink_5(DAT_145a64320->source, this);
}
template <> inline BSTValueEventSink<PlayerAutoAimActorEvent>::~BSTValueEventSink()
{
    if (DAT_145a64330) BSTEventSource_UnregisterSink_4(DAT_145a64330->source, this);
}
template <> inline BSTValueEventSink<PlayerActivatePickRefEvent>::~BSTValueEventSink()
{
    if (DAT_145a64338) BSTEventSource_UnregisterSink_3(DAT_145a64338->source, this);
}
template <> inline BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::~BSTValueEventSink()
{
    if (DAT_145a64348) BSTEventSource_UnregisterSink_6(DAT_145a64348->source, this);
}

template <class T>
struct BSTValueEventSource : BSTEventSink<BSTValueRequestEvent<T> >
{
    BSTOptional<T> optionalValue;
    char pad[0x08];
    ~BSTValueEventSource()
    {
        if (DAT_145a60fe8) BSTEventSource_UnregisterSink(DAT_145a60fe8->source, this);
        BSTValueEventSource_ClearValue(this);
    }
};

struct HUDTargetHealthModel
{
    BSTValueEventSink<VATSCommandTargetEvent> VatsTargetEvent;
    BSTValueEventSink<PlayerAutoAimActorEvent> PlayerAutoAimActor;
    BSTValueEventSink<PlayerActivatePickRefEvent> PlayerActivatePickRef;
    BSTValueEventSink<VATSForcedEnemyHealthPercentEvent> ForcedEnemyHealthPercent;
    char HealthDisplayTimer[24];
    BSTOptionalHandle hCurrentHealthTarget;
    int eCurrentTargetType;
    int padTarget;
    BSTValueEventSource<HUDEnemyHealthDisplayEvent> CurrentEnemyHealthData;
    ~HUDTargetHealthModel();
};

// src: PC_PDB_2019 0x140a59c40
HUDTargetHealthModel::~HUDTargetHealthModel()
{
}
}   // namespace f4m_140a59c40
