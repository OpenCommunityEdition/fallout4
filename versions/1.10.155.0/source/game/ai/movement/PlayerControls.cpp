#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include <stddef.h>
#include <float.h>
#include "MemoryManager.h"
#include <new>
#include "Setting.h"
#include <cstdint>
#include "BSScrapArray.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140f421d0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f421e0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140f421e0

// @f4 0x140f42220
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f42230 {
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
}   // namespace f4m_140f42230

// @f4 0x140f42280
// <lambda_55013b957c622eb0e59817024a0284ba>::operator()   aiprocess.h:1380
namespace f4m_140f42290 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_55013b95_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140f42290

// @f4 0x140f422b0
// <lambda_7a8198e09c8b8c2114bc82fbc8a129c3>::operator()   aiprocess.h:1395
namespace f4m_140f422c0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_7a8198e0_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140f422c0

// @f4 0x140f422d0
// SpellAttack::RegisterSink   playercontrols.cpp:201
namespace f4m_140f422e0 {
struct Object;
struct Owner;
Owner* SpellAttack_QEventSource(Object* object);
void BSTEventSource_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void SpellAttack_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink(SpellAttack_QEventSource(object), object);
}
}   // namespace f4m_140f422e0

// @f4 0x140f42300
// SpellAttack::UnregisterSink   playercontrols.cpp:206
namespace f4m_140f42310 {
struct Object;
struct Owner;
Owner* SpellAttack_QEventSource(Object* object);
void BSTEventSource_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void SpellAttack_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink(SpellAttack_QEventSource(object), object);
}
}   // namespace f4m_140f42310

// @f4 0x140f425d0
// PlayerControls::~PlayerControls   playercontrols.cpp:254
namespace f4m_140f425e0 {
class MenuOpenCloseEvent;
class MenuModeChangeEvent;
struct TESFurnitureEvent;
class UserEventEnabledEvent;
class QuickContainerStateEvent;

class BSInputEventReceiver {
public:
    virtual void Receive();
private:
    int receiverIndex;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() throw() {}
    virtual void ProcessEvent();
};

void IMovementInterface_dtor(void*) throw();

class __declspec(novtable) IMovementPlayerControls {
public:
    virtual void SetMovement();
    ~IMovementPlayerControls() throw() {
        IMovementInterface_dtor(this);
    }
};

class PlayerControls;
extern PlayerControls* DAT_1459da218;

class PlayerControlsRegistration {
protected:
    ~PlayerControlsRegistration() throw() {
        DAT_1459da218 = 0;
    }
};

struct BSReadWriteLock {
    uint32_t state;
    uint32_t owner;
};

struct MenuEventSources {
    unsigned char prefix[0x18];
    unsigned char openClose[0x58];
    unsigned char changeMode[8];
};

struct QuickContainerEventSource {
    unsigned char prefix[0x10];
    unsigned char events[8];
};

extern BSReadWriteLock nsPlayerControls_HeldStateHandlerArrayLock, nsPlayerControls_HandlerArrayLock;
extern MenuEventSources* DAT_1458d0898;
extern void* DAT_1458d0780;
extern QuickContainerEventSource* DAT_145a65868;

void BSReadWriteLock_LockForWrite(BSReadWriteLock*);
void BSReadWriteLock_UnlockWrite(BSReadWriteLock*);
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();

struct PlayerControlArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Clear() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }
    ~PlayerControlArray() throw() {
        Clear();
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

void BSTEventSource_UnregisterSink_2(void*, BSTEventSink<QuickContainerStateEvent>*);
void BSTEventSource_UnregisterSink_3(void*, BSTEventSink<MenuModeChangeEvent>*);
void BSTEventSource_UnregisterSink_4(void*, BSTEventSink<MenuOpenCloseEvent>*);
void TESObjectREFR_Events_UnregisterForFurniture(BSTEventSink<TESFurnitureEvent>*);
void BSInputEnableManager_UnregisterForUserEventEnabled(void*, BSTEventSink<UserEventEnabledEvent>*);
void PlayerControls_UnregisterHandlers(PlayerControls*);

class PlayerControls : public BSInputEventReceiver,
                       public BSTEventSink<MenuOpenCloseEvent>,
                       public BSTEventSink<MenuModeChangeEvent>,
                       private PlayerControlsRegistration,
                       public BSTEventSink<TESFurnitureEvent>,
                       public BSTEventSink<UserEventEnabledEvent>,
                       public IMovementPlayerControls,
                       public BSTEventSink<QuickContainerStateEvent> {
public:
    virtual ~PlayerControls() throw();
    virtual void Receive();
    virtual void ProcessEvent();
    virtual void SetMovement();

private:
    unsigned char inputState[0x50];
    PlayerControlArray handlers;
    PlayerControlArray pending;
    unsigned char controlData[0x100];
    PlayerControlArray menuHandlers;
};

PlayerControls::~PlayerControls() throw()
{
    PlayerControls_UnregisterHandlers(this);

    BSReadWriteLock_LockForWrite(&nsPlayerControls_HeldStateHandlerArrayLock);
    pending.Clear();
    BSReadWriteLock_UnlockWrite(&nsPlayerControls_HeldStateHandlerArrayLock);

    BSReadWriteLock_LockForWrite(&nsPlayerControls_HandlerArrayLock);
    handlers.Clear();
    BSReadWriteLock_UnlockWrite(&nsPlayerControls_HandlerArrayLock);

    QuickContainerEventSource* quickContainer = DAT_145a65868;
    if (quickContainer)
        BSTEventSource_UnregisterSink_2(&quickContainer->events, this);

    BSTEventSource_UnregisterSink_3(&DAT_1458d0898->changeMode, this);
    BSTEventSource_UnregisterSink_4(&DAT_1458d0898->openClose, this);
    TESObjectREFR_Events_UnregisterForFurniture(this);
    BSInputEnableManager_UnregisterForUserEventEnabled(DAT_1458d0780, this);
}
}   // namespace f4m_140f425e0

// @f4 0x140f42810
// PlayerControls::ProcessEvent   playercontrols.cpp:2730
namespace f4m_140f42820 {
struct BSFixedString140f42820
{
    const char* data;
};

struct MenuName140f42820
{
    const char* name;
    uint8_t opening;
};

struct ButtonEvent140f42820
{
    void** vtable;
    int32_t field08;
    int32_t field0c;
    int32_t field10;
    uint64_t field18;
    int32_t field20;
    int32_t field24;
    BSFixedString140f42820 name;
    int32_t field30;
    uint8_t field34;
    uint64_t field38;
};

struct EventDispatcher140f42820
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void dispatch(ButtonEvent140f42820* event);
};

struct PlayerControls140f42820
{
    uint8_t field00[0x78];
    uint8_t field78;
    uint8_t field79[0x18f];
    MenuName140f42820* field208;
    EventDispatcher140f42820* field210;

    int ProcessEvent(const MenuName140f42820& arEvent, void* source);
};

extern void* pPlayer;
extern void* DAT_1459da218;
extern uint32_t DAT_1458d4178;
extern BSFixedString140f42820 DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern char QEmptyString_2_destroy_empty[];
extern void* DAT_142d1e218[];
extern void* DAT_142d1e238[];

extern "C" BSFixedString140f42820* InterfaceStrings_QDialogueMenu();
extern "C" bool Actor_GetWantSprinting(void* actor);
extern "C" void PlayerControls_DoAction(void* controls, int32_t action, int32_t priority);
extern "C" void atexit_f(void* cleanup);
extern "C" void* UserEvents_QForceRelease();
extern "C" BSFixedString140f42820* InterfaceStrings_QSitWaitMenu();
extern "C" void BSFixedString_ctor(BSFixedString140f42820* string, const char* text);
extern "C" void BSFixedString_ctor_2(BSFixedString140f42820* string, const BSFixedString140f42820* other);
extern "C" void BSFixedString_op_assign(BSFixedString140f42820* string, const void* value);
extern "C" void BSFixedString_dtor(BSFixedString140f42820* string);

// src: PC_PDB_2019 0x140f42820
int PlayerControls140f42820::ProcessEvent(const MenuName140f42820& arEvent, void*)
{
    BSFixedString140f42820* dialogueMenu = InterfaceStrings_QDialogueMenu();
    if (arEvent.name == dialogueMenu->data && arEvent.opening != 0)
    {
        if (Actor_GetWantSprinting(pPlayer))
            PlayerControls_DoAction(DAT_1459da218, 0x37, 2);

        field78 = 0;

        ButtonEvent140f42820 releaseEvent;
        releaseEvent.vtable = DAT_142d1e218;

        uint32_t state = DAT_1458d4178;

        releaseEvent.field08 = -1;
        releaseEvent.field0c = 0;
        releaseEvent.field10 = 7;
        releaseEvent.field18 = 0;
        releaseEvent.field20 = -1;
        releaseEvent.field24 = 0;

        if (!(state & 1))
        {
            DAT_1458d4178 = state | 1;
            BSFixedString_ctor(&DAT_1458d4170, DAT_142c4bb83);
            atexit_f(QEmptyString_2_destroy_empty);
        }

        BSFixedString_ctor_2(&releaseEvent.name, &DAT_1458d4170);

        releaseEvent.vtable = DAT_142d1e238;
        releaseEvent.field30 = -1;
        releaseEvent.field34 = 0;
        releaseEvent.field38 = 0;
        releaseEvent.field10 = 0;

        void* releaseName = UserEvents_QForceRelease();
        BSFixedString_op_assign(&releaseEvent.name, releaseName);
        field210->dispatch(&releaseEvent);
        BSFixedString_dtor(&releaseEvent.name);
    }

    BSFixedString140f42820* sitWaitMenu = InterfaceStrings_QSitWaitMenu();
    if (arEvent.name == sitWaitMenu->data)
        field208->opening = (arEvent.opening == 0);
    return 0;
}
}   // namespace f4m_140f42820

// @f4 0x140f42970
// PlayerControls::ProcessEvent   playercontrols.cpp:364
namespace f4m_140f42980 {
uint64_t PlayerControls_SetupHeldStatesForForceRelease(uint64_t);

uint32_t PlayerControls_ProcessEvent(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x8);
    if (!(value1 == 0)) {
        PlayerControls_SetupHeldStatesForForceRelease((arg1 + 0xffffffffffffffe8ULL));
        return 0;
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0x74) = 1;
    return 0;
}
}   // namespace f4m_140f42980

// @f4 0x140f429a0
// PlayerControls::ProcessEvent   playercontrols.cpp:2795
namespace f4m_140f429b0 {
extern uint64_t pPlayer;

uint32_t PlayerControls_ProcessEvent_2(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = pPlayer;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value2 != value1)) {
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
        if (!(value3 != 0)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x68) = static_cast<uint8_t>(0);
            return 0;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_140f429b0

// @f4 0x140f429d0
// PlayerControls::ProcessEvent   playercontrols.cpp:2807
namespace f4m_140f429e0 {
extern "C" void PlayerControls_DoAction(void* self, int a, int b);

extern "C" int PlayerControls_ProcessEvent_3(void* self, uint8_t* flags)
{
    if ((flags[4] & 1) != 0 && (flags[0] & 1) == 0) {
        PlayerControls_DoAction(reinterpret_cast<uint8_t*>(self) - 0x28, 0x37, 2);
        *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(self) + 0x60) = 0;
    }
    return 0;
}
}   // namespace f4m_140f429e0

// @f4 0x140f42a10
// PlayerControls::ProcessEvent   playercontrols.cpp:2764
namespace f4m_140f42a20 {
// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: reasoned layout from this function: a player input handler (the flag at +0x18 the event sets)
struct ControlsInputHandlerView {
    uint8_t unk00[0x18];
    bool enabled;  // 18
};

// src: reasoned layout from this function: the event (its byte at +0xB8)
struct PlayerControlsEventView {
    uint8_t unk00[0xb8];
    bool enable;  // B8
};

extern BSReadWriteLock nsPlayerControls_HeldStateHandlerArrayLock;  // guards the player's input handlers

// src: RTTI (.?AVPlayerControls@@); fields from this function
struct PlayerControlsView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    ControlsInputHandlerView** handlers;  // 58 (BSTArray data)
    uint32_t handlerCapacity;             // 60
    uint32_t unk64;
    uint32_t handlerCount;                // 68
};

// src: modding community (BSTEventSink::ProcessEvent, slot 1) and RTTI (PlayerControls). Under the handlers' read
// lock, sets every input handler's flag at +0x18 from the event; continues the event (0).
int ProcessEvent(PlayerControlsView* controls, const PlayerControlsEventView& event, void* source)
{
    bool enable = event.enable;
    BSAutoReadLock locker(&nsPlayerControls_HeldStateHandlerArrayLock);
    ControlsInputHandlerView** it = controls->handlerCount == 0 ? 0 : controls->handlers;
    ControlsInputHandlerView** end = controls->handlerCount == 0 ? 0 : controls->handlers + controls->handlerCount;
    for (; it != end; ++it) {
        (*it)->enabled = enable;
    }
    return 0;
}
}   // namespace f4m_140f42a20

// @f4 0x140f42b70
// PlayerControls::QIsRunning   playercontrols.cpp:715
namespace f4m_140f42b80 {
// Tests the global object's state.  src: reasoned name
extern "C" bool BSInputDeviceManager_IsGamepadConnected(void* object);

// The global object the test runs against.  src: reasoned name
extern "C" void* DAT_145a5f668;

// The holder consulted when the global test fails.  src: reasoned name
struct TestHolder {
    char pad89[0x89];
    uint8_t flag;  // +0x89
};

// True when the global object reports the state or the holder's flag is set.
bool PlayerControls_QIsRunning(TestHolder* self)
{
    return BSInputDeviceManager_IsGamepadConnected(DAT_145a5f668) || self->flag != 0;
}
}   // namespace f4m_140f42b80

// @f4 0x140f42bb0
// PlayerControls::ClearLerpGraph   playercontrols.cpp:723
namespace f4m_140f42bc0 {
// src: PC_PDB_2019 0x140f42bc0

class PlayerControls {
public:
    enum LERP_GRAPH {
        LERP_GRAPH_0 = 0,
        LERP_GRAPH_1 = 1,
        LERP_GRAPH_2 = 2
    };

#pragma pack(push, 4)
    struct Point {
        union {
            struct {
                float x;
                float y;
            };
            uint64_t raw;
        };
    };

    struct LerpGraph {
        Point m_points[10];
    };
#pragma pack(pop)

    uint32_t m_unk0[48];
    uint32_t m_graphCounts[3];
    LerpGraph m_graphs[3];

    void ClearLerpGraph(LERP_GRAPH aGraph);
};

void PlayerControls::ClearLerpGraph(LERP_GRAPH aGraph) {
    if ((uint32_t)aGraph > 2) {
        aGraph = LERP_GRAPH_0;
    }

    m_graphCounts[aGraph] = 1;
    Point* pts = m_graphs[aGraph].m_points;
    for (int i = 1; i < 10; ++i) {
        pts[i].raw = 0x7f7fffff7f7fffffULL;
    }
    pts[0].raw = 0;
    pts[m_graphCounts[aGraph]].x = 1.0f;
    pts[m_graphCounts[aGraph]].y = 1.0f;
}
}   // namespace f4m_140f42bc0

// @f4 0x140f42c40
// PlayerControls::AddLerpGraphPoint   playercontrols.cpp:808
namespace f4m_140f42c50 {
struct CurvePoint140f42c50 {
    float x;
    float y;
};

struct CurveTable140f42c50 {
    char unk00[0xc0];
    unsigned int pointCount[3];
    CurvePoint140f42c50 points[3][10];

    bool AddPoint(int curve, float x, float y);
};

// src: reasoned name (appends a point and keeps a (1,1) end sentinel)
bool CurveTable140f42c50::AddPoint(int curve, float x, float y)
{
    if ((unsigned int)curve > 2)
        curve = 0;
    CurvePoint140f42c50* row = points[curve];
    if (pointCount[curve] + 1 < 10) {
        row[pointCount[curve]].x = x;
        row[pointCount[curve]].y = y;
        ++pointCount[curve];
        row[pointCount[curve]].x = 1.0f;
        row[pointCount[curve]].y = 1.0f;
        return true;
    }
    return false;
}
}   // namespace f4m_140f42c50

// @f4 0x140f42cc0
// PlayerControls::GetLerpGraphValue   playercontrols.cpp:842
namespace f4m_140f42cd0 {
struct CurveSample {
    float input, output;
};

struct SampleTable {
    char controlState[0xc0];
    unsigned segmentCount[3];
    CurveSample samples[3][10];
};

float PlayerControls_GetLerpGraphValue(const SampleTable& table, int channel, float input)
{
    if (static_cast<unsigned>(channel) > 2)
        channel = 0;
    const CurveSample* samples = table.samples[channel];
    unsigned count = table.segmentCount[channel];
    float value = 0.0f;
    bool found = false;
    for (unsigned i = 0; i < count && !found; ++i) {
        float low = samples[i].input;
        if (input >= low && !(input > samples[i + 1].input)) {
            float startValue = samples[i].output;
            float fraction = (input - low) / (samples[i + 1].input - low);
            value = fraction * (samples[i + 1].output - startValue) + startValue;
            found = true;
        }
    }
    return value;
}
}   // namespace f4m_140f42cd0

// @f4 0x140f42ee0
// PlayerControls::CanPerformAction   playercontrols.cpp:2404
namespace f4m_140f42ef0 {
// Private types until the shared headers define them.
class TESObjectREFR;
class BGSAction;
enum DEFAULT_OBJECT { DEFAULT_OBJECT_NONE = 0 };

class BSFixedString {
public:
    const char* data;
    BSFixedString() throw();
    ~BSFixedString() throw();
};

class BGSDefaultObjectManager {
public:
    char header[0x20];
    BGSAction* objects[1];
};

template <class T>
struct BSTSingletonImplicit {
    static T& QInstance() throw();
};

class ActionInput {
public:
    enum ACTIONPRIORITY { PRIORITY_NONE = 0 };
    struct Data {
        float value;
    };
protected:
    ActionInput(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target, Data data) throw();
public:
    virtual ~ActionInput() throw();
    char body[0x20];
};

struct ActionStrings {
    BSFixedString eventName;
    BSFixedString targetName;
    int stateA;
    long long extraA;
    long long extraB;
    int stateB;
    int reserved;
    int enabled;
    ActionStrings() : stateA(0), extraA(0), extraB(0), stateB(0), enabled(1) {}
};

struct BGSActionData : ActionInput, ActionStrings {
    BGSActionData(ActionInput::ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target, ActionInput::Data data)
        : ActionInput(priority, source, action, target, data) {}
    virtual ~BGSActionData() {}
};

struct TESActionData : BGSActionData {
    TESActionData(ActionInput::ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target, ActionInput::Data data)
        : BGSActionData(priority, source, action, target, data) {}
    virtual bool DoIt() throw();
};

extern TESObjectREFR* pPlayer;
namespace AnimationSystemUtils {
bool WillEventChangeState(const TESObjectREFR& ref, const BSFixedString& evt) throw();
}

struct PlayerControls {
    bool CanPerformAction(DEFAULT_OBJECT aeAction) const;
};

// src: PC_PDB_2019 0x140f42ef0
bool PlayerControls::CanPerformAction(DEFAULT_OBJECT aeAction) const {
    BGSDefaultObjectManager& manager = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
    BGSAction* action = manager.objects[aeAction];
    ActionInput::Data data = {0.0f};
    TESActionData actionData(static_cast<ActionInput::ACTIONPRIORITY>(2), pPlayer, action, 0, data);
    bool result = false;
    if (actionData.DoIt())
        result = AnimationSystemUtils::WillEventChangeState(*pPlayer, actionData.eventName);
    return result;
}
}   // namespace f4m_140f42ef0

// @f4 0x140f43590
// PlayerControls::SetupHeldStatesForForceRelease   playercontrols.cpp:382
namespace f4m_140f435a0 {
// The lock that guards the pending list.  src: reasoned name
extern "C" BSSpinLock nsPlayerControls_HeldStateHandlerArrayLock;

// Takes the spin lock.  src: traced callee
extern "C" void BSReadWriteLock_LockForRead(BSSpinLock* pLock);
// Releases the spin lock.  src: traced callee
extern "C" void BSReadWriteLock_UnlockRead(BSSpinLock* pLock);

// One queued entry: the pending flag at +0x20 and the touched flag at +0x21.
// src: reasoned name
struct PendingEntry {
    uint8_t m_pad00[0x20];
    uint8_t m_uc20;  // +0x20
    uint8_t m_uc21;  // +0x21
};

// The owner of the list.  src: reasoned name
struct PendingOwner {
    uint8_t m_pad000[0x8d];
    uint8_t m_uc8d;             // +0x08d
    uint8_t m_pad8e[0x1a];      // +0x08e
    PendingEntry** m_ppA8;      // +0x0a8
    uint8_t m_padB0[0x08];      // +0x0b0
    uint32_t m_uiB8;            // +0x0b8
    uint8_t m_padBC[0x194];     // +0x0bc
    uint8_t m_uc250;            // +0x250
};

// Marks every queued entry that is pending as touched.
// src: reasoned name
void PlayerControls_SetupHeldStatesForForceRelease(PendingOwner* self)
{
    if (self->m_uc250 == 0)
    {
        BSSpinLock* pLock = &nsPlayerControls_HeldStateHandlerArrayLock;
        BSReadWriteLock_LockForRead(pLock);

        PendingEntry** pEnd = NULL;
        PendingEntry** pBegin = NULL;
        if (self->m_uiB8 != 0)
            pBegin = self->m_ppA8;
        if (self->m_uiB8 != 0)
            pEnd = self->m_ppA8 + self->m_uiB8;

        for (PendingEntry** p = pBegin; p != pEnd; ++p)
        {
            PendingEntry* pEntry = *p;
            if (pEntry->m_uc20 != 0)
                pEntry->m_uc21 = 1;
        }

        BSReadWriteLock_UnlockRead(pLock);
        return;
    }

    self->m_uc8d = 1;
}
}   // namespace f4m_140f435a0

// @f4 0x140f43790
// PlayerControls::ClearTogglePOV   playercontrols.cpp:2786
namespace f4m_140f437a0 {
struct FUN_140f437a0_Data
{
    uint8_t  unk00[0x30];
    uint8_t  value;  // 0x30
    uint8_t  value2; // 0x31
};

// Reasoned: clears the flag at 0x8a and the data's value (0x238 -> 0x30).
struct FUN_140f437a0_Object
{
    void PlayerControls_ClearTogglePOV();

    uint8_t             unk000[0x8a];
    bool                flag; // 0x8a
    uint8_t             unk08B[0x1ad];
    FUN_140f437a0_Data* data; // 0x238
};

void FUN_140f437a0_Object::PlayerControls_ClearTogglePOV()
{
    FUN_140f437a0_Data* d = data;
    flag = false;
    if (d)
    {
        d->value = 0;
        d->value2 = 0;
    }
}
}   // namespace f4m_140f437a0

// @f4 0x140f437c0
// PlayerControls::SetCameraAutoRotation   playercontrols.cpp:568
namespace f4m_140f437d0 {
struct Object;

struct Object
{
	char pad00[0x254];
	float f254;
	float f258;
};



void PlayerControls_SetCameraAutoRotation(Object* apThis, float afArg1, float afArg2)
{
	apThis->f254 = afArg1;
	apThis->f258 = afArg2;
}
}   // namespace f4m_140f437d0

// @f4 0x140f43be0
// PlayerControls::ResetRightAttackHeldSeconds   playercontrols.cpp:2820
namespace f4m_140f43bf0 {
// The part's setting at +0x60.  src: reasoned name
struct Part {
    char unknown000[0x60];
    uint32_t setting;
};

// An object with an optional part at +0x220.  src: reasoned name
struct Owner {
    char unknown000[0x220];
    Part* part;

    void PlayerControls_ResetRightAttackHeldSeconds();
};

// Sets the part's setting to 3212836864, if there is a part.
void Owner::PlayerControls_ResetRightAttackHeldSeconds()
{
    if (part)
        part->setting = 3212836864;
}
}   // namespace f4m_140f43bf0

// @f4 0x140f43c00
// PlayerControls::GetRightAttackHeldSeconds   playercontrols.cpp:2827
namespace f4m_140f43c10 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x60.  src: reasoned name
struct Part {
    char unknown000[0x60];
    float value;
};

// An object with an optional part at +0x220.  src: reasoned name
struct Owner {
    char unknown000[0x220];
    Part* part;

    float PlayerControls_GetRightAttackHeldSeconds() const;
};

// The part's value, or the default when there is no part.
float Owner::PlayerControls_GetRightAttackHeldSeconds() const
{
    return part ? part->value : -1.0f;
}
}   // namespace f4m_140f43c10

// @f4 0x140f43c30
// PlayerControls::GetRightAttackLastHeldSeconds   playercontrols.cpp:2833
namespace f4m_140f43c40 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x64.  src: reasoned name
struct Part {
    char unknown000[0x64];
    float value;
};

// An object with an optional part at +0x220.  src: reasoned name
struct Owner {
    char unknown000[0x220];
    Part* part;

    float PlayerControls_GetRightAttackLastHeldSeconds() const;
};

// The part's value, or the default when there is no part.
float Owner::PlayerControls_GetRightAttackLastHeldSeconds() const
{
    return part ? part->value : -1.0f;
}
}   // namespace f4m_140f43c40

// @f4 0x140f43c60
// PlayerControls::GetRightAttackHeld   playercontrols.cpp:2839
namespace f4m_140f43c70 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt220Offset73(const uint8_t* const* fields) {
    const uint8_t* values = fields[68];
    if (values && values[115]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140f43c70

// @f4 0x140f43c80
// PlayerControls::GetLeftAttackHeld   playercontrols.cpp:2845
namespace f4m_140f43c90 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt220Offset72(const uint8_t* const* fields) {
    const uint8_t* values = fields[68];
    if (values && values[114]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140f43c90

// @f4 0x140f43ca0
// PlayerControls::RegisterActor   playercontrols.cpp:2656
namespace f4m_140f43cb0 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> HeapAllocatorFunctor;

// The engine's heap-backed array of handles.  src: reasoned name
class IdArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;    // 0x10

    inline void Append(uint32_t const& id)
    {
        HeapAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(uint32_t));
        if (index != UINT32_MAX)
        {
            uint32_t* slot = static_cast<uint32_t*>(data) + index;
            if (slot)
                *slot = id;
        }
    }
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);

// Holds the handles of one collection.  src: reasoned name
class EntryCollection {
public:
    uint8_t unk0000[0x1C0];   // 0x000, fields this function does not touch
    IdArray ids;              // 0x1C0
    BSSpinLock lock;          // 0x1D8
};

// Holds the spin lock for the length of one operation.  src: reasoned name
class LockScope {
public:
    BSSpinLock* lock;

    inline void Enter(BSSpinLock& target)
    {
        lock = &target;
        BSSpinLock_Lock(lock, 0);
    }

    inline void Leave()
    {
        if (lock)
        {
            long* count = (long*)&lock->lockCount;
            long depth = *count;
            long remaining = depth - 1;
            if (remaining == 0)
            {
                lock->owningThread = static_cast<uint32_t>(remaining);
                _mm_mfence();
                _InterlockedCompareExchange(count, remaining, depth);
            }
            else
            {
                _InterlockedDecrement(count);
            }
        }
    }
};

void PlayerControls_RegisterActor(EntryCollection* collection, uint32_t const& id)
{
    LockScope scope;
    scope.Enter(collection->lock);
    collection->ids.Append(id);
    scope.Leave();
}
}   // namespace f4m_140f43cb0

// @f4 0x140f43e50
// PlayerControls::SaveGame   playercontrols.cpp:2676
namespace f4m_140f43e60 {
// src: PC_PDB_2019 0x140f43e60 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, bases, layouts, the save helpers' layering)

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for bool 0x140006c00, SaveSimpleData<bool> 0x140002410)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (the virtual destructor, member; the size, 0x28)
class HeldStateHandler
{
public:
    virtual ~HeldStateHandler();

    uint8_t unknown008[0x18];
    bool bHeldStateActive;
    uint8_t unknown021[0x7];
};

// src: PDB 1.10.155 (base)
struct SprintHandler : public HeldStateHandler
{
};

// src: PDB 1.10.155 (base)
struct AttackBlockHandler : public HeldStateHandler
{
};

// src: PDB 1.10.155 (base)
struct RunHandler : public HeldStateHandler
{
};

// src: PDB 1.10.155 (members, SaveGame; the size, 0x260)
class PlayerControls
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0x1F0];
    SprintHandler* pSprintHandler;
    uint8_t unknown1f8[0x28];
    AttackBlockHandler* pAttackHandler;
    RunHandler* pRunHandler;
    uint8_t unknown230[0x30];
};

// Saves whether the sprint, attack and run inputs are held. The metadata argument is unused by these writes and the
// game's code shows no value for it: written 0.
void PlayerControls::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    bool bflag = pSprintHandler->bHeldStateActive;
    apSaveGameBuffer->SaveData(&bflag, sizeof(bflag), 0);
    bflag = pAttackHandler->bHeldStateActive;
    apSaveGameBuffer->SaveData(&bflag, sizeof(bflag), 0);
    bflag = pRunHandler->bHeldStateActive;
    apSaveGameBuffer->SaveData(&bflag, sizeof(bflag), 0);
}
}   // namespace f4m_140f43e60

// @f4 0x140f43f20
// PlayerControls::LoadGame   playercontrols.cpp:2691
namespace f4m_140f43f30 {
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
class DispatchInterface140f43f30_35 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface140f43f30_5d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface140f43f30_85 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t PlayerControls_SetupHeldStatesForForceRelease(uint64_t);

uint64_t PlayerControls_LoadGame(uint64_t arg1, uint64_t arg2)
{
    uint8_t outputValue1;
    BGSLoadGameBuffer_LoadDataEndian(arg2, reinterpret_cast<uintptr_t>(&outputValue1), 1, 1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1f0);
    const uint8_t value3 = outputValue1;
    reinterpret_cast<DispatchInterface140f43f30_35*>(value2)->Invoke(static_cast<uint32_t>(value3));
    BGSLoadGameBuffer_LoadDataEndian(arg2, reinterpret_cast<uintptr_t>(&outputValue1), 1, 1);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x220);
    const uint8_t value8 = outputValue1;
    reinterpret_cast<DispatchInterface140f43f30_5d*>(value7)->Invoke(static_cast<uint32_t>(value8));
    BGSLoadGameBuffer_LoadDataEndian(arg2, reinterpret_cast<uintptr_t>(&outputValue1), 1, 1);
    const uint64_t value12 = *reinterpret_cast<const uint64_t*>(arg1 + 0x228);
    const uint8_t value13 = outputValue1;
    reinterpret_cast<DispatchInterface140f43f30_85*>(value12)->Invoke(static_cast<uint32_t>(value13));
    const uint64_t callResult7 = PlayerControls_SetupHeldStatesForForceRelease(arg1);
    return callResult7;
}
}   // namespace f4m_140f43f30

// @f4 0x140f43fd0
// PlayerControls::FinishLoadGame   playercontrols.cpp:2710
namespace f4m_140f43fe0 {
// PlayerControls_FinishLoadGame: sets a bool flag at far offset 0x8c.
// src: reasoned â€” immediate byte store to an unknown owner (Q4).
void PlayerControls_FinishLoadGame(void* self) { *(bool*)((char*)self + 0x8c) = true; }
}   // namespace f4m_140f43fe0

// @f4 0x140f43fe0
// PlayerControls::Revert   playercontrols.cpp:2719
namespace f4m_140f43ff0 {
struct Object;
class Type1_1f0;
class Type2_220;
class Type3_228;

struct Object
{
	char pad00[0x1f0];
	Type1_1f0* p1f0;
	char pad1f8[0x28];
	Type2_220* p220;
	Type3_228* p228;
};

class Type1_1f0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11(unsigned int);
};

class Type2_220
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11(unsigned int);
};

class Type3_228
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11(unsigned int);
};



void PlayerControls_Revert(Object* apThis)
{
	apThis->p1f0->V11(0);
	apThis->p220->V11(0);
	apThis->p228->V11(0);
}
}   // namespace f4m_140f43ff0

// @f4 0x140f44030
// PlayerControls::InitLerpGraph   playercontrols.cpp:748
namespace f4m_140f44040 {
extern int FormatTextBuffer(char*, size_t, const char*, ...);
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char*, const char*);
extern char pcsettingNameA[512];
extern const char* DAT_14379a530[3];
struct Setting {
    virtual ~Setting();
    union { int i; float f; const char* text; } value;
    const char* name;
};
struct SettingNode {
    Setting* item;
    SettingNode* next;
    Setting* find(const char* key) {
        Setting* setting = 0;
        for (SettingNode* node = this; node && (node->next || node->item); node = node->next) {
            setting = node->item;
            if (_stricmp(setting->name, key) == 0)
                break;
            setting = 0;
        }
        return setting;
    }
};
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, unsigned*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, size_t, bool);
extern char DAT_142c4a768;
struct INISettingCollection {
    const void* methods;
    char path[260];
    void* handle;
    SettingNode settings;
    INISettingCollection() : handle(0) {
        path[0] = 0;
        settings.item = 0;
        settings.next = 0;
        methods = &DAT_142c4a768;
    }
    static void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void*);
    static INISettingCollection* GetSingleton();
};
extern INISettingCollection* SettingT_pCollection;
extern void SettingT_InitCollection();
inline INISettingCollection* INISettingCollection::GetSingleton() {
    if (!SettingT_pCollection) SettingT_pCollection = new INISettingCollection;
    return SettingT_pCollection;
}
struct ControlGraph {
    float coordinates[20];
    float& x(unsigned i) { return coordinates[static_cast<size_t>(i) * 2]; }
    float& y(unsigned i) { return coordinates[static_cast<size_t>(i) * 2 + 1]; }
};
struct PlayerControls {
    char inputReceiverAndEventSinks[0x44];
    char controlsData[0x4c];
    struct HandlerList {
        void** entries;
        unsigned capacity, allocatorState, size;
    } handlers, heldStateHandlers;
    unsigned topGraphPoint[3];
    ControlGraph graphPoints[3];
    void ResetControlGraph(int graph) {
        if (static_cast<unsigned>(graph) > 2) graph = 0;
        ControlGraph& values = graphPoints[graph];
        topGraphPoint[graph] = 1;
        for (unsigned i = 0; i < 20; ++i)
            values.coordinates[i] = FLT_MAX;
        values.x(0) = values.y(0) = 0.0f;
        values.x(topGraphPoint[graph]) = 1.0f;
        values.y(topGraphPoint[graph]) = 1.0f;
    }
    void LoadControlGraph(int which);
};

// src: reasoned from PlayerControls graph layout and control setting names
void PlayerControls::LoadControlGraph(int which) {
    if (static_cast<unsigned>(which) > 2) which = 0;
    ResetControlGraph(which);
    ControlGraph& points = graphPoints[which];
    FormatTextBuffer(pcsettingNameA, 512, "iNum%sGraphSettings:Controls", DAT_14379a530[which]);
    SettingT_InitCollection();
    Setting* count = SettingT_pCollection->settings.find(pcsettingNameA);
    if (count) topGraphPoint[which] = count->value.i + 1;
    points.x(0) = points.y(0) = 0.0f;
    points.x(topGraphPoint[which]) = 1.0f;
    points.y(topGraphPoint[which]) = 1.0f;
    for (unsigned i = 1; i < topGraphPoint[which]; ++i) {
        FormatTextBuffer(pcsettingNameA, 512, "f%sGraphX%u:Controls", DAT_14379a530[which], i);
        Setting* x = INISettingCollection::GetSingleton()->settings.find(pcsettingNameA);
        if (x) points.x(i) = x->value.f;
        FormatTextBuffer(pcsettingNameA, 512, "f%sGraphY%u:Controls", DAT_14379a530[which], i);
        Setting* y = INISettingCollection::GetSingleton()->settings.find(pcsettingNameA);
        if (y) points.y(i) = y->value.f;
    }
}
}   // namespace f4m_140f44040

// @f4 0x140f445a0
// PlayerControls::ShouldProcessPlayerInput   playercontrols.cpp:339
namespace f4m_140f445b0 {
struct UIMessageQueue {
    uint8_t unk00[0x1e0];
    uint32_t pending;
};
extern UIMessageQueue* DAT_1458d0898;
struct MenuName;
MenuName* InterfaceStrings_QScopeMenu();
bool UI_GetMenuOpen(UIMessageQueue* queue, MenuName* name);

struct PlayerCharacter {
    uint8_t unk00[0x130];
    uint32_t flags130;
    uint32_t flags134;

    bool IsInWorkshop() const { return (flags134 >> 21) & 1; }
};
extern PlayerCharacter* pPlayer;
bool PlayerCharacter_GetAIControlledFromPosition(PlayerCharacter* player);
bool PlayerCharacter_GetAIControlledToPosition(PlayerCharacter* player);

struct ControlMap;
extern ControlMap* DAT_1458ceb28;
bool PlayerCamera_QCameraEquals(ControlMap* map, uint32_t context);
bool Actor_GetKillQueued();
bool BuildABot_QEnabled();

struct TaskQueue {
    bool IsBusy() const { return count != 0; }

    uint8_t unk00[0x30];
    uint32_t count;
};
struct TaskManager {
    uint8_t unk00[0x18];
    TaskQueue* queue;
};
extern TaskManager* pMoviePlayer;

struct GameState {
    uint8_t unk00[0x1a8];
    uint32_t loading;
    uint8_t unk1ac[0x1a];
    bool fading;
    bool saving;
};
extern GameState* DAT_1459d9dd0;

struct PauseMenuCheck {
    bool PlayerControls_ShouldProcessPlayerInput();

    uint8_t unk00[0x251];
    bool checkMenu;
};

// True when the menu may open now.
bool PauseMenuCheck::PlayerControls_ShouldProcessPlayerInput() {
    UIMessageQueue* queue = DAT_1458d0898;
    if (queue->pending > 0) {
        return false;
    }
    if (checkMenu && !UI_GetMenuOpen(queue, InterfaceStrings_QScopeMenu())) {
        return false;
    }
    if (PlayerCharacter_GetAIControlledFromPosition(pPlayer)) {
        return false;
    }
    if (PlayerCharacter_GetAIControlledToPosition(pPlayer)) {
        return false;
    }
    if (pPlayer->IsInWorkshop() && !PlayerCamera_QCameraEquals(DAT_1458ceb28, 3)) {
        return false;
    }
    if (pPlayer->flags130 & 0x1e0000) {
        return false;
    }
    if (Actor_GetKillQueued()) {
        return false;
    }
    TaskQueue* tasks = pMoviePlayer->queue;
    bool busy = tasks ? tasks->IsBusy() : false;
    if (busy) {
        return false;
    }
    if (BuildABot_QEnabled()) {
        return false;
    }
    GameState* state = DAT_1459d9dd0;
    if (state->fading || state->saving || state->loading) {
        return false;
    }
    return true;
}
}   // namespace f4m_140f445b0

// @f4 0x140f45340
// PlayerControls::UnregisterHandlers   playercontrols.cpp:2572
namespace f4m_140f45350 {
struct PlayerInputHandler {
    virtual ~PlayerInputHandler();
};

struct PlayerControls {
    uint8_t unknown00[0x1e0];
    PlayerInputHandler* movementHandler;
    PlayerInputHandler* lookHandler;
    PlayerInputHandler* sprintHandler;
    PlayerInputHandler* readyWeaponHandler;
    PlayerInputHandler* autoMoveHandler;
    PlayerInputHandler* toggleRunHandler;
    PlayerInputHandler* activateHandler;
    PlayerInputHandler* jumpHandler;
    PlayerInputHandler* attackHandler;
    PlayerInputHandler* runHandler;
    PlayerInputHandler* sneakHandler;
    PlayerInputHandler* togglePOVHandler;
    PlayerInputHandler* meleeThrowHandler;
    PlayerInputHandler* grabRotationHandler;

    void ClearInputHandlers();
};

void PlayerControls_UnregisterHandler(PlayerControls* controls, PlayerInputHandler* handler);

static inline void DeleteHandler(PlayerInputHandler*& handler) {
    delete handler;
    handler = 0;
}

// src: CommonLibF4 PlayerControls handler fields and the two passes that unregister and delete them.
void PlayerControls::ClearInputHandlers() {
    PlayerControls_UnregisterHandler(this, movementHandler);
    PlayerControls_UnregisterHandler(this, lookHandler);
    PlayerControls_UnregisterHandler(this, readyWeaponHandler);
    PlayerControls_UnregisterHandler(this, autoMoveHandler);
    PlayerControls_UnregisterHandler(this, toggleRunHandler);
    PlayerControls_UnregisterHandler(this, activateHandler);
    PlayerControls_UnregisterHandler(this, jumpHandler);
    PlayerControls_UnregisterHandler(this, sprintHandler);
    PlayerControls_UnregisterHandler(this, grabRotationHandler);
    PlayerControls_UnregisterHandler(this, attackHandler);
    PlayerControls_UnregisterHandler(this, runHandler);
    PlayerControls_UnregisterHandler(this, sneakHandler);
    PlayerControls_UnregisterHandler(this, togglePOVHandler);
    PlayerControls_UnregisterHandler(this, meleeThrowHandler);

    DeleteHandler(movementHandler);
    DeleteHandler(lookHandler);
    DeleteHandler(sprintHandler);
    DeleteHandler(readyWeaponHandler);
    DeleteHandler(autoMoveHandler);
    DeleteHandler(toggleRunHandler);
    DeleteHandler(grabRotationHandler);
    DeleteHandler(activateHandler);
    DeleteHandler(jumpHandler);
    DeleteHandler(attackHandler);
    DeleteHandler(runHandler);
    DeleteHandler(sneakHandler);
    DeleteHandler(togglePOVHandler);
    DeleteHandler(meleeThrowHandler);
}
}   // namespace f4m_140f45350

// @f4 0x140f455d0
// PlayerControls::RegisterHandler   playercontrols.cpp:2609
namespace f4m_140f455e0 {
extern unsigned char DAT_142c4a948[];
extern unsigned char nsPlayerControls_HandlerArrayLock[];
extern unsigned char nsPlayerControls_HeldStateHandlerArrayLock[];

void BSReadWriteLock_UnlockWrite(void*);
void BSReadWriteLock_LockForWrite(void*);
unsigned int BSTArrayBase_AddUninitialized(void*, void*, unsigned int, int);

struct PlayerInputHandler {
    uint64_t unk0;
    uint8_t flags;
};

struct HeldStateHandler {
    uint64_t unk0;
};

class PtrArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void** items() const { return (void**)data; }
};

class PlayerControls {
public:
    uint8_t pad0[0x90];
    PtrArray HandlersA;
    PtrArray HeldStateHandlersA;
    void PlayerControls_RegisterHandler(PlayerInputHandler* apHandler, bool abIsHeldStateHandler);
};

void PlayerControls::PlayerControls_RegisterHandler(PlayerInputHandler* apHandler, bool abIsHeldStateHandler)
{
    uint32_t foundA = 0xffffffff;
    uint32_t indexA;
    PtrArray* handlers = (PtrArray*)((uint8_t*)this + 0x90);
    indexA = 0;
    uint32_t countA = handlers->size;
    for (uint32_t i = 0; i < countA; i++) {
        if (0xffffffff != foundA)
            break;
        if (handlers->items()[i] == apHandler)
            foundA = indexA;
        indexA++;
    }
    if (foundA != 0xffffffff)
        goto skipA;

    apHandler->flags = 1;
    BSReadWriteLock_LockForWrite(nsPlayerControls_HandlerArrayLock);
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)handlers);
        auto t1 = handlers->capacity;
        uint32_t index = handlers->AddUninitialized(functor, t1, 8);
        ((void**)&functor)[0] = DAT_142c4a948;
        if (index != 0xffffffff) {
            void** slot = handlers->items() + index;
            if (slot)
                *slot = apHandler;
        }
    }
    BSReadWriteLock_UnlockWrite(nsPlayerControls_HandlerArrayLock);

skipA:

    if (abIsHeldStateHandler) {
        BSReadWriteLock_LockForWrite(nsPlayerControls_HeldStateHandlerArrayLock);
        PtrArray* __restrict held = (PtrArray*)((uint8_t*)this + 0xa8);
        unsigned int countB = held->size;
        uint32_t foundB = 0xffffffff;
        uint32_t indexB = 0;
        for (uint32_t i = 0; i < countB; i++) {
            if (0xffffffff != foundB)
                break;
            if (held->items()[i] == apHandler)
                foundB = indexB;
            indexB++;
        }
        if (0xffffffff != foundB)
            goto skipB;
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)held);
            uint32_t index = held->AddUninitialized(functor, held->capacity, 8);
            ((void**)&functor)[0] = DAT_142c4a948;
            void** slot = held->items() + index;
            if (slot)
                *slot = apHandler;
        }
    skipB:
        BSReadWriteLock_UnlockWrite(nsPlayerControls_HeldStateHandlerArrayLock);
    }
}
}   // namespace f4m_140f455e0

// @f4 0x140f45d00
// SpellAttack::`anonymous namespace'::QEventSource   playercontrols.cpp:194
namespace f4m_140f45d10 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int DAT_145ad43a8;
extern EventSource evtSource_f;
void QEventSource_2_destroy_evtSource();
int atexit_f(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* SpellAttack_QEventSource()
{
	if (!(DAT_145ad43a8 & 1))
	{
		DAT_145ad43a8 |= 1;
		evtSource_f.kLock.owningThread = 0;
		evtSource_f.kLock.lockCount = 0;
		(void)evtSource_f.kLock;
		InitArray(&evtSource_f.kSinks);
		InitArray(&evtSource_f.kPendingRegister);
		InitArray(&evtSource_f.kPendingUnregister);
		evtSource_f.ucNotifying = 0;
		atexit_f(QEventSource_2_destroy_evtSource);
	}
	return &evtSource_f;
}
}   // namespace f4m_140f45d10

// @f4 0x140f45da0
// SpellAttack::NotifyOfSpellAttack   playercontrols.cpp:211
namespace f4m_140f45db0 {
void* SpellAttack_QEventSource();
void BSTEventSource_Notify(void* apThis, void** apValue);

void SpellAttack_NotifyOfSpellAttack(void* apValue)
{
	void* pValue = apValue;
	BSTEventSource_Notify(SpellAttack_QEventSource(), &pValue);
}
}   // namespace f4m_140f45db0

// @f4 0x140f461a0
// <lambda_165fdcca00383b30d544801a28d244a4>::operator()   playercontrols.cpp:1162
namespace f4m_140f461b0 {
extern "C" void* pPlayer;
extern "C" bool Actor_IsAttacking(void* self, uint32_t value);

struct FUN_140f461b0_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

extern "C" int lambda_165fdcca_op_call(void* self, FUN_140f461b0_Struct* param)
{
    void* ptr = reinterpret_cast<void*>(param->unk00);
    if (ptr != nullptr) {
        uint8_t v = *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(ptr) + 0x2CF);
        if (static_cast<uint8_t>(v - 0xA) <= 1) {
            if (Actor_IsAttacking(pPlayer, param->unk18)) {
                return 0;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140f461b0

// @f4 0x140f461f0
// <lambda_165fdcca00383b30d544801a28d244a4>::<helper_func_cdecl>   playercontrols.cpp:1162
namespace f4m_140f46200 {
extern "C" void* pPlayer;
extern "C" bool Actor_IsAttacking(void* self, uint32_t value);

struct Cls_140f46200 {
    void* ptr;
    uint8_t unk08[0x10];
    uint32_t unk18;
};

extern "C" int lambda_165fdcca(Cls_140f46200* self)
{
    void* p = self->ptr;
    if (p != nullptr) {
        uint8_t v = *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(p) + 0x2cf);
        if (v == 0xa || v == 0xb) {
            if (Actor_IsAttacking(pPlayer, self->unk18)) {
                return 0;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140f46200

// @f4 0x140f46470
// <lambda_18a6df627bbd032cd2ff388597d06c77>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f46480 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_18a6df62_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f46480

// @f4 0x140f464f0
// <lambda_977758679d4bd5cd7cfc690382068e5d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f46500 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_97775867_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f46500

// @f4 0x140f46570
// <lambda_aa92a9eba4887ad4ade5516a7832ff77>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f46580 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_aa92a9eb_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f46580

// @f4 0x140f465f0
// <lambda_1880f90ef3608d6f3c9722a26ce3ec21>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f46600 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_1880f90e_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f46600

// @f4 0x140f46670
// <lambda_402ffcb5df97cfcd9bc0896a56cb979d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f46680 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_402ffcb5_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f46680

// @f4 0x140f46700
// <lambda_ec10ff87c2b6b83fe4c752ee3c0aa429>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f46710 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_ec10ff87_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f46710

// @f4 0x140f46720
// <lambda_ec10ff87c2b6b83fe4c752ee3c0aa429>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f46730 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_ec10ff87(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f46730

// @f4 0x140f46750
// <lambda_397c4bca4ad6b0c71448a26114470848>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f46760 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f46760 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f46760 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f46760* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140f46760* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_397c4bca_op_call(void* context, Entry140f46760** item)
{
    EntryManager140f46760* manager = DAT_1458cd0a0;
    Entry140f46760* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f46760

// @f4 0x140f467a0
// <lambda_397c4bca4ad6b0c71448a26114470848>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f467b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_397c4bca(ManagedObject* const& object)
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
}   // namespace f4m_140f467b0

// @f4 0x140f46820
// <lambda_9e891d3c2f83b8ff045196ee71a31246>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f46830 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9e891d3c_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f46830

// @f4 0x140f46870
// <lambda_9e891d3c2f83b8ff045196ee71a31246>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f46880 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9e891d3c(ManagedObject* const& object)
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
}   // namespace f4m_140f46880

// @f4 0x140f468f0
// <lambda_03ef0bf6f270bfc92387f861db3e0040>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f46900 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_03ef0bf6_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140f46900

// @f4 0x140f46910
// <lambda_03ef0bf6f270bfc92387f861db3e0040>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f46920 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force_2(void* owner, void* entry);

bool lambda_03ef0bf6(void* entry)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, entry);
    return true;
}
}   // namespace f4m_140f46920

// @f4 0x140f46940
// <lambda_30167f07e8ed593b836d4f503dc29c4f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f46950 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_30167f07_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140f46950

// @f4 0x140f46960
// <lambda_30167f07e8ed593b836d4f503dc29c4f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f46970 {
extern void* DAT_1458cf070;
void BSResource_EntryDB_Force_3(void* owner, void* entry);

bool lambda_30167f07(void* entry)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, entry);
    return true;
}
}   // namespace f4m_140f46970

// @f4 0x140f469b0
// <lambda_bc01fd13a23e84a48ccd2370a24314cd>::operator()   aiprocess.h:1441
namespace f4m_140f469c0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_bc01fd13_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140f469c0

// @f4 0x140f469f0
// <lambda_47f804386400cda8f7c0a7d7dcd8ec72>::operator()   aiprocess.h:1453
namespace f4m_140f46a00 {
struct EquippedWeapon;

// BSTArray<EquippedWeapon,BSScrapArrayAllocator>::Add
extern "C" void BSTArray_Add_2(void* aArray, const EquippedWeapon* aItem);

// An equipped item holds its weapon object at offset 0.
struct EquippedItem {
    void* pObject;
};

// <lambda_47f804386400cda8f7c0a7d7dcd8ec72>::operator()  // src: PDB 1.10.155
__int64 lambda_47f80438_op_call(EquippedItem* arEquippedItem, const EquippedWeapon* a2)
{
    BSTArray_Add_2(*(void**)arEquippedItem->pObject, a2);
    return 1;
}
}   // namespace f4m_140f46a00

// @f4 0x140f46a20
// <lambda_e75f3b231a2440cb42b1ad1732580a28>::operator()   aiprocess.h:1453
namespace f4m_140f46a30 {
extern "C" unsigned __int64 pPlayer;

struct BGSEquipIndex {
    unsigned int uiIndex;
};

extern "C" bool Actor_IsAttacking(void* apActor, BGSEquipIndex aEquipIndex);  // Actor::IsAttacking  // src: PDB 1.10.155

// src: PDB 1.10.155 (TESObjectWEAP::Data::eType sits at offset 0x2cf)
struct TESObjectWEAP {
    unsigned char pad[0x2cf];
    char type;
};

struct BGSObjectInstance {
    void* pObject;
    void* spInstanceData;
};

struct EquippedItem {
    BGSObjectInstance Item;
    const void* pEquipSlot;
    BGSEquipIndex EquipIndex;
    void* spData;
};

// <lambda_e75f3b231a2440cb42b1ad1732580a28>::operator()  // src: PDB 1.10.155
int lambda_e75f3b23_op_call(const void* pLambda, const EquippedItem* arEquippedItem)
{
    TESObjectWEAP* pWeapon = (TESObjectWEAP*)arEquippedItem->Item.pObject;
    return pWeapon == nullptr
        || (unsigned char)(pWeapon->type - 10) > 1
        || !Actor_IsAttacking((void*)pPlayer, arEquippedItem->EquipIndex);
}
}   // namespace f4m_140f46a30

// @f4 0x140f46ab0
// <lambda_bb56411cb501d01762f075d027a86483>::operator()   aiprocess.h:1441
namespace f4m_140f46ac0 {
struct Form_140f46ac0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f46ac0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140f46ac0** form);

struct Functor_140f46ac0
{
    const uint8_t* formType;
    Collector_140f46ac0** collector;

    uint32_t operator()(Form_140f46ac0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_bb56411c_op_call(Functor_140f46ac0* self, Form_140f46ac0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f46ac0

// @f4 0x140f46b10
// <lambda_1e2adfbdc35211d92e538170133749f1>::operator()   aiprocess.h:1441
namespace f4m_140f46b20 {
// Visitor: stops (0) at the first entry whose form has the wanted form type, whose state (+0x2cf) is 10 or 11 and
// whose ID (+0x18 of the entry) the manager in pPlayer accepts (Actor_IsAttacking); otherwise continues (1).
// Real names unknown.

struct Form140f46b20
{
    char unk000[0x1a];
    uint8_t formType;   // 01a
    char unk01b[0x2cf - 0x1b];
    uint8_t state;      // 2cf
};

struct Entry140f46b20
{
    Form140f46b20* form;   // 00
    char unk08[0x18 - 0x08];
    uint32_t id;           // 18
};

struct Manager140f46b20;
extern Manager140f46b20* pPlayer;
bool Actor_IsAttacking(Manager140f46b20* manager, uint32_t id);

struct Visitor140f46b20
{
    uint32_t operator()(const Entry140f46b20& entry) const;

    const uint8_t* formType;   // 00
};

uint32_t Visitor140f46b20::operator()(const Entry140f46b20& entry) const
{
    Form140f46b20* form = entry.form->formType == *formType ? entry.form : 0;
    if (form && (form->state == 10 || form->state == 11) && Actor_IsAttacking(pPlayer, entry.id))
        return 0;
    return 1;
}
}   // namespace f4m_140f46b20

// @f4 0x140f46c30
// `anonymous namespace'::DeleteAndClear<ActivateHandler>   playercontrols.cpp:2564
namespace f4m_140f46c40 {
struct VirtualObject
{
    virtual void unknown000(int value);
};

struct ObjectHolder
{
    VirtualObject* object;
};

void DeleteAndClear_f(ObjectHolder* holder)
{
    VirtualObject* object = holder->object;
    if (object != NULL)
        object->unknown000(1);
    holder->object = NULL;
}
}   // namespace f4m_140f46c40

// @f4 0x140f46c60
// `anonymous namespace'::DeleteAndClear<AttackBlockHandler>   playercontrols.cpp:2564
namespace f4m_140f46c70 {
// DeleteAndClear_2: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_140f46c70 {
public:
    virtual ~Inner_140f46c70();
};

struct Object_140f46c70 {
    Inner_140f46c70* object;  // 00

    void DeleteAndClear_2();
};

void Object_140f46c70::DeleteAndClear_2()
{
    delete object;
    object = 0;
}
}   // namespace f4m_140f46c70

// @f4 0x140f46c90
// `anonymous namespace'::DeleteAndClear<AutoMoveHandler>   playercontrols.cpp:2564
namespace f4m_140f46ca0 {
// Object owned through a base pointer; deleted through its virtual destructor.
class OwnedObject
{
public:
    virtual ~OwnedObject();
};

// Sole owner of an object.
struct OwnedObjectPtr
{
    OwnedObject* object;

    void DeleteAndClear_3();
};

// Deletes the owned object, if any, and clears the pointer.
void OwnedObjectPtr::DeleteAndClear_3()
{
    if (object)
        delete object;
    object = 0;
}
}   // namespace f4m_140f46ca0

// @f4 0x140f46cc0
// `anonymous namespace'::DeleteAndClear<GrabRotationHandler>   playercontrols.cpp:2564
namespace f4m_140f46cd0 {
// DeleteAndClear_4: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_140f46cd0 {
public:
    virtual ~Inner_140f46cd0();
};

struct Object_140f46cd0 {
    Inner_140f46cd0* object;  // 00

    void DeleteAndClear_4();
};

void Object_140f46cd0::DeleteAndClear_4()
{
    delete object;
    object = 0;
}
}   // namespace f4m_140f46cd0

// @f4 0x140f46cf0
// `anonymous namespace'::DeleteAndClear<JumpHandler>   playercontrols.cpp:2564
namespace f4m_140f46d00 {
// DeleteAndClear_5: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_140f46d00 {
public:
    virtual ~Inner_140f46d00();
};

struct Object_140f46d00 {
    Inner_140f46d00* object;  // 00

    void DeleteAndClear_5();
};

void Object_140f46d00::DeleteAndClear_5()
{
    delete object;
    object = 0;
}
}   // namespace f4m_140f46d00

// @f4 0x140f46d20
// `anonymous namespace'::DeleteAndClear<LookHandler>   playercontrols.cpp:2564
namespace f4m_140f46d30 {
// DeleteAndClear_6: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_140f46d30 {
public:
    virtual ~Inner_140f46d30();
};

struct Object_140f46d30 {
    Inner_140f46d30* object;  // 00

    void DeleteAndClear_6();
};

void Object_140f46d30::DeleteAndClear_6()
{
    delete object;
    object = 0;
}
}   // namespace f4m_140f46d30

// @f4 0x140f46d50
// `anonymous namespace'::DeleteAndClear<MeleeThrowHandler>   playercontrols.cpp:2564
namespace f4m_140f46d60 {
// An object owned through a single pointer and destroyed through its virtual destructor.
class OwnedObject140f46d60
{
public:
    virtual ~OwnedObject140f46d60();
};

// Deletes the owned object, if any, and clears the owning pointer.
void DeleteAndClear_7(OwnedObject140f46d60** owner)
{
    if (*owner)
        delete *owner;
    *owner = 0;
}
}   // namespace f4m_140f46d60

// @f4 0x140f46d80
// `anonymous namespace'::DeleteAndClear<MovementHandler>   playercontrols.cpp:2564
namespace f4m_140f46d90 {
// DeleteAndClear_8: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_140f46d90 {
public:
    virtual ~Inner_140f46d90();
};

struct Object_140f46d90 {
    Inner_140f46d90* object;  // 00

    void DeleteAndClear_8();
};

void Object_140f46d90::DeleteAndClear_8()
{
    delete object;
    object = 0;
}
}   // namespace f4m_140f46d90

// @f4 0x140f46db0
// `anonymous namespace'::DeleteAndClear<ReadyWeaponHandler>   playercontrols.cpp:2564
namespace f4m_140f46dc0 {
// DeleteAndClear_9: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_140f46dc0 {
public:
    virtual ~Inner_140f46dc0();
};

struct Object_140f46dc0 {
    Inner_140f46dc0* object;  // 00

    void DeleteAndClear_9();
};

void Object_140f46dc0::DeleteAndClear_9()
{
    delete object;
    object = 0;
}
}   // namespace f4m_140f46dc0

// @f4 0x140f46de0
// `anonymous namespace'::DeleteAndClear<RunHandler>   playercontrols.cpp:2564
namespace f4m_140f46df0 {
// DeleteAndClear_10: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_140f46df0 {
public:
    virtual ~Inner_140f46df0();
};

struct Object_140f46df0 {
    Inner_140f46df0* object;  // 00

    void DeleteAndClear_10();
};

void Object_140f46df0::DeleteAndClear_10()
{
    delete object;
    object = 0;
}
}   // namespace f4m_140f46df0

// @f4 0x140f46e10
// `anonymous namespace'::DeleteAndClear<SneakHandler>   playercontrols.cpp:2564
namespace f4m_140f46e20 {
// DeleteAndClear_11: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_140f46e20 {
public:
    virtual ~Inner_140f46e20();
};

struct Object_140f46e20 {
    Inner_140f46e20* object;  // 00

    void DeleteAndClear_11();
};

void Object_140f46e20::DeleteAndClear_11()
{
    delete object;
    object = 0;
}
}   // namespace f4m_140f46e20

// @f4 0x140f46e40
// `anonymous namespace'::DeleteAndClear<SprintHandler>   playercontrols.cpp:2564
namespace f4m_140f46e50 {
// DeleteAndClear_12: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_140f46e50 {
public:
    virtual ~Inner_140f46e50();
};

struct Object_140f46e50 {
    Inner_140f46e50* object;  // 00

    void DeleteAndClear_12();
};

void Object_140f46e50::DeleteAndClear_12()
{
    delete object;
    object = 0;
}
}   // namespace f4m_140f46e50

// @f4 0x140f46e70
// `anonymous namespace'::DeleteAndClear<TogglePOVHandler>   playercontrols.cpp:2564
namespace f4m_140f46e80 {
// DeleteAndClear_13: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_140f46e80 {
public:
    virtual ~Inner_140f46e80();
};

struct Object_140f46e80 {
    Inner_140f46e80* object;  // 00

    void DeleteAndClear_13();
};

void Object_140f46e80::DeleteAndClear_13()
{
    delete object;
    object = 0;
}
}   // namespace f4m_140f46e80

// @f4 0x140f46ea0
// `anonymous namespace'::DeleteAndClear<ToggleRunHandler>   playercontrols.cpp:2564
namespace f4m_140f46eb0 {
// DeleteAndClear_14: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_140f46eb0 {
public:
    virtual ~Inner_140f46eb0();
};

struct Object_140f46eb0 {
    Inner_140f46eb0* object;  // 00

    void DeleteAndClear_14();
};

void Object_140f46eb0::DeleteAndClear_14()
{
    delete object;
    object = 0;
}
}   // namespace f4m_140f46eb0

// @f4 0x140f46ed0
// Find<BSTEventSink<SpellAttack::Event> *,ArrayEqualFunctor<BSTEventSink<SpellAttack::Event> *,BSTEventSink<SpellAttack::Event> *>,BSTArrayHeapAllocator,BSTEventSink<SpellAttack::Event> *>   bstarrayalg.h:197
namespace f4m_140f46ee0 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_f(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140f46ee0

// @f4 0x140f46f20
// Find<BSTEventSink<SpellAttack::Event> *,BSTArrayHeapAllocator,BSTEventSink<SpellAttack::Event> *>   bstarrayalg.h:220
namespace f4m_140f46f30 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140f46f30

// @f4 0x140f46f70
// Find<HeldStateHandler *,ArrayEqualFunctor<HeldStateHandler *,PlayerInputHandler *>,BSTArrayHeapAllocator,PlayerInputHandler *>   bstarrayalg.h:197
namespace f4m_140f46f80 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140f46f80

// @f4 0x140f46fc0
// Find<HeldStateHandler *,BSTArrayHeapAllocator,PlayerInputHandler *>   bstarrayalg.h:220
namespace f4m_140f46fd0 {
// A qword array with its element count.  The element data pointer is at offset 0
// and the count at offset 0x10; the layout follows from the search's accesses.
struct QwordArray {
    uint64_t* data;    // +0x00
    uint64_t unk08;    // +0x08
    uint32_t count;    // +0x10
};

// Returns the index of the first element equal to *value, or -1 if absent.
int Find_4(QwordArray* array, uint64_t* value) {
    int found = -1;
    uint32_t i = 0;
    while (i < array->count && found == -1) {
        if (array->data[i] == *value) {
            found = static_cast<int>(i);
        }
        ++i;
    }
    return found;
}
}   // namespace f4m_140f46fd0

// @f4 0x140f47010
// Find<PlayerInputHandler *,ArrayEqualFunctor<PlayerInputHandler *,PlayerInputHandler *>,BSTArrayHeapAllocator,PlayerInputHandler *>   bstarrayalg.h:197
namespace f4m_140f47020 {
struct PointerSearchArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: reasoned name; searches pointer entries from a supplied starting index.
unsigned int FindPointerEntryFromIndex(PointerSearchArray* array, void* const* value,
                                       unsigned int start)
{
    unsigned int result = 0xffffffffu;
    for (unsigned int index = start;
         index < array->base.size && result == 0xffffffffu; ++index) {
        if (static_cast<void**>(array->allocator.data)[index] == *value)
            result = index;
    }
    return result;
}
}   // namespace f4m_140f47020

// @f4 0x140f47060
// Find<PlayerInputHandler *,BSTArrayHeapAllocator,PlayerInputHandler *>   bstarrayalg.h:220
namespace f4m_140f47070 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_5(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140f47070

// @f4 0x140f470b0
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_1e2adfbdc35211d92e538170133749f1> >   bstarray.h:712
namespace f4m_140f470c0 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
} // namespace BSContainer

struct Actor;
extern Actor* pPlayer;
extern bool Actor_IsAttacking(const Actor* actor, uint32_t equipIndex);

struct EquippedObject {
    uint8_t pad0[0x1a];
    uint8_t formType;
    uint8_t pad1B[0x2b4];
    uint8_t weaponType;
};

struct EquippedItem {
    EquippedObject* object;
    uint8_t pad8[0x10];
    uint32_t equipIndex;
    uint8_t pad1C[0xc];
};

struct CheckAttackingFunctor {
    const uint8_t* targetType;

    BSContainer::ForEachResult operator()(const EquippedItem& item) const {
        if (item.object->formType == *targetType) {
            EquippedObject* obj = item.object;
            if (obj && (obj->weaponType == 10 || obj->weaponType == 11)) {
                if (Actor_IsAttacking(pPlayer, item.equipIndex)) {
                    return BSContainer::kStop;
                }
            }
        }
        return BSContainer::kContinue;
    }
};

struct EquippedItemArray {
    EquippedItem* data;
    uint32_t capacity;
    uint32_t padC;
    uint32_t size;

    struct const_iterator {
        const EquippedItem* ptr;
        const_iterator(const EquippedItem* p) : ptr(p) {}
        bool operator!=(const const_iterator& o) const { return ptr != o.ptr; }
        const_iterator& operator++() { ++ptr; return *this; }
        const EquippedItem& operator*() const { return *ptr; }
    };

    const_iterator begin() const {
        return const_iterator(size == 0 ? nullptr : data);
    }

    const_iterator end() const {
        return const_iterator(size == 0 ? nullptr : data + size);
    }

    // src: PC_PDB_2019 0x140f470c0
    BSContainer::ForEachResult BSTArray_ForEach(const CheckAttackingFunctor& functor) const;
};

BSContainer::ForEachResult EquippedItemArray::BSTArray_ForEach(
    const CheckAttackingFunctor& functor) const {
    BSContainer::ForEachResult result = BSContainer::kContinue;
    const_iterator it = begin();
    const_iterator last = end();
    for (; it != last; ++it) {
        if (functor(*it) == BSContainer::kStop) {
            result = BSContainer::kStop;
            break;
        }
    }
    return result;
}
}   // namespace f4m_140f470c0

// @f4 0x140f47160
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_ba930967e85d09c9d9c0b359350177dd> >   bstarray.h:712
namespace f4m_140f47170 {
// BSTArray_ForEach_2: hands each item of an array whose object has the filter's type to lambda_77ee99e2_op_call with the filter's
// target, stopping with that result when it is anything but 1 (continue); 1 otherwise. The array, its items and the
// filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

struct TypedObject
{
    uint8_t unknown000[0x1a];
    uint8_t type;
};

struct Item
{
    TypedObject* object;
    uint8_t unknown008[0x20];
};

class Target;

uint32_t lambda_77ee99e2_op_call(Target* target, Item* item);

struct TypeFilter
{
    uint32_t operator()(Item& item) const
    {
        return item.object->type == *type ? lambda_77ee99e2_op_call(*target, &item) : 1;
    }

    const uint8_t* type;
    Target** target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(allocator.data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(allocator.data) + base.size; }

    uint32_t BSTArray_ForEach_2(TypeFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::BSTArray_ForEach_2(TypeFilter& filter)
{
    uint32_t result = 1;
    for (Item& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140f47170

// @f4 0x140f47200
// AIProcess::ForEachEquippedItem<<lambda_d7ee34472cad7c01ad409d7c0036c2c1> >   aiprocess.h:1438
namespace f4m_140f47210 {
// addr: 0x140d23300
// src: public symbol name, PC_PDB_2019 0x140d23300
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

namespace BSContainer {
enum ForEachResult_140d23300 : __int32 {
	Stop = 0x0,
	Continue = 0x1,
	SkipChildren = 0x2,
};
}

struct AIProcess_140d23300;

struct TESForm_140d23300 {
	__int64 pad0;
	__int64 pad8;
	__int64 pad10;
	unsigned __int16 pad18;
	unsigned char ucFormType;
};

struct EquippedItem_140d23300 {
	TESForm_140d23300* pObject;
	__int64 pad8;
	__int64 pad10;
	__int64 pad18;
	__int64 pad20;
};

struct EquippedItemArray_140d23300 {
	EquippedItem_140d23300* pData;
	unsigned int uiCapacity;
	unsigned int pad0c;
	unsigned int uiSize;
};

struct Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300 {
};

struct Lambda_46c95da931c95f837b881d834a372dc9_140d23300 {
	const Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300* arFunctor;
};

BSSpinLock* __fastcall AIProcess_GetEquippedItemArrayLock(AIProcess_140d23300* thisPtr);
EquippedItemArray_140d23300* __fastcall AIProcess_GetEquippedItemArray(AIProcess_140d23300* thisPtr);

BSContainer::ForEachResult_140d23300 __fastcall lambda_77ee99e2_op_call(
	const Lambda_1214fe9eccfa2beaaceb14232bf98925_140d23300* arFunctor,
	EquippedItem_140d23300* arItem);

BSContainer::ForEachResult_140d23300 __fastcall AIProcess_ForEachEquippedItem(
	AIProcess_140d23300* thisPtr,
	unsigned char aeFormType,
	const Lambda_46c95da931c95f837b881d834a372dc9_140d23300& arFunctor)
{
	BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(thisPtr);
	if (pLock) {
		pLock->Lock();
	}
	EquippedItemArray_140d23300* pItems = AIProcess_GetEquippedItemArray(thisPtr);
	BSContainer::ForEachResult_140d23300 result;
	if (!pItems) {
		result = BSContainer::Continue;
	} else {
		result = BSContainer::Continue;
		EquippedItem_140d23300* pIter = nullptr;
		if (pItems->uiSize) {
			pIter = pItems->pData;
		}
		EquippedItem_140d23300* pEnd = pItems->uiSize == 0 ? nullptr : pItems->pData + pItems->uiSize;
		for (; pIter != pEnd; ++pIter) {
			if (pIter->pObject->ucFormType == aeFormType) {
				result = lambda_77ee99e2_op_call(arFunctor.arFunctor, pIter);
			} else {
				result = BSContainer::Continue;
			}
			if (result != BSContainer::Continue) {
				break;
			}
		}
	}
	if (pLock) {
		pLock->Unlock();
	}
	return result;
}
}   // namespace f4m_140f47210

// @f4 0x140f472f0
// AIProcess::ForEachEquippedItem<<lambda_e75f3b231a2440cb42b1ad1732580a28> >   aiprocess.h:1438
namespace f4m_140f47300 {
struct FlagValue;
struct PointerPair {
    FlagValue* first;
    void* second;
};

struct FlagValue {
    uint8_t value;
    FlagValue(bool flag) : value(flag ? 1 : 0) {}
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_ForEach(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_2(void* object, FlagValue flag, void* input)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &flag, input };
        result = BSTArray_ForEach(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140f47300

// @f4 0x140f473a0
// AIProcess::ForEachEquippedWeapon<<lambda_165fdcca00383b30d544801a28d244a4> >   aiprocess.h:1452
namespace f4m_140f473b0 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140f473b0 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_ForEach(void*, void**);

int AIProcess_ForEachEquippedWeapon(Rel140f473b0* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140f473b0* obj = (Rel140f473b0*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_ForEach(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace f4m_140f473b0

// @f4 0x140f47440
// AIProcess::ForEachEquippedWeapon<<lambda_77ee99e2725c8ab53956bd2e332ebc3d> >   aiprocess.h:1452
namespace f4m_140f47450 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_2(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem(process, 0x2b, &slot);
}
}   // namespace f4m_140f47450

// @f4 0x140f47460
// IsInArray<BSTEventSink<SpellAttack::Event> *,ArrayEqualFunctor<BSTEventSink<SpellAttack::Event> *,BSTEventSink<SpellAttack::Event> *>,BSTArrayHeapAllocator,BSTEventSink<SpellAttack::Event> *>   bstarrayalg.h:305
namespace f4m_140f47470 {
struct BSTEventSinkSpellAttack_Event;  // BSTEventSink<SpellAttack::Event>

// BSTArray<BSTEventSink<SpellAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpellAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<SpellAttack::Event>*, BSTEventSink<SpellAttack::Event>*>: tells whether two items are the same.
struct BSTEventSinkSpellAttack_EventEqualFunctor {
    bool operator()(const BSTEventSinkSpellAttack_Event* a, const BSTEventSinkSpellAttack_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkSpellAttack_EventPtrArray& array, BSTEventSinkSpellAttack_Event*& key, BSTEventSinkSpellAttack_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkSpellAttack_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140f47470

// @f4 0x140f474c0
// IsInArray<BSTEventSink<SpellAttack::Event> *,BSTArrayHeapAllocator,BSTEventSink<SpellAttack::Event> *>   bstarrayalg.h:310
namespace f4m_140f474d0 {
struct BSTEventSinkSpellAttack_Event;  // BSTEventSink<SpellAttack::Event>

// BSTArray<BSTEventSink<SpellAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpellAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkSpellAttack_EventPtrArray& array, BSTEventSinkSpellAttack_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkSpellAttack_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140f474d0

// @f4 0x140f47520
// BSTGlobalEvent::Notify<MeleeAttackJustReleasedEvent>   bstglobalevent.h:86
namespace f4m_140f47530 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a601b8;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a601d0;
Owner* BSTGlobalEvent_EventSource_ctor(Pool* pool, Part* part);
void BSTEventSource_Notify_2(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify(Item* item)
{
    if (!DAT_145a601b8)
        DAT_145a601b8 = BSTGlobalEvent_EventSource_ctor(&DAT_145a601d0, &DAT_1458cec18->part);
    BSTEventSource_Notify_2(&DAT_145a601b8->part, item);
}
}   // namespace f4m_140f47530

// @f4 0x140f47580
// BSTArray<BSTEventSink<SpellAttack::Event> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<SpellAttack::Event> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140f47590 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140f47590

// @f4 0x140f475a0
// BSTArray<HeldStateHandler *,BSTArrayHeapAllocator>::BSTArray<HeldStateHandler *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140f475b0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140f475b0

// @f4 0x140f475c0
// BSTArray<PlayerInputHandler *,BSTArrayHeapAllocator>::BSTArray<PlayerInputHandler *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140f475d0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140f475d0

// @f4 0x140f47660
// BSTEventSource<SpellAttack::Event>::BSTEventSource<SpellAttack::Event>   bstevent.h:126
namespace f4m_140f47670 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140F47670 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140F47670();
};

// Starts unlocked with empty lists.
LockedLists140F47670::LockedLists140F47670() : flag(false)
{
}
}   // namespace f4m_140f47670

// @f4 0x140f47780
// AttackBlockHandler::AttackBlockHandler   playercontrols.cpp:1049
namespace f4m_140f47790 {
class BSFixedString_FUN_141b41ca0
{
public:
    BSFixedString_FUN_141b41ca0(void* arg) throw();
    const char* data;
};

class AttackBlockHandler
{
public:
    AttackBlockHandler(void* owner);
    virtual ~AttackBlockHandler();

    bool enabled;                       // 0x08
    void* owner;                        // 0x10
    bool flag18;                        // 0x18
    char pad19[7];
    bool b20;
    bool b21;                    // 0x20
    char pad22[6];
    void* ptr28;                        // 0x28
    BSFixedString_FUN_141b41ca0 name;   // 0x30
    void* ptr38;
    void* ptr40;
    void* ptr48;
    uint32_t i50;
    uint32_t pad54;
    void* ptr58;
    uint32_t i60;
    float f64;
    void* ptr68;
    void* ptr70;
    bool b78;
};

AttackBlockHandler::AttackBlockHandler(void* o)
    : enabled(true), owner(o), flag18(false), b20(false), b21(false), ptr28(0), name(o),
      ptr38(0), ptr40(0), ptr48(0), i50(0), ptr58(0), i60(0), f64(-1.0f), ptr68(0), ptr70(0), b78(false)
{
}
}   // namespace f4m_140f47790

// @f4 0x140f47920
// PlayerControlsData::PlayerControlsData   playercontrols.h:102
namespace f4m_140f47930 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    float m28; // +0x28
    float m2c; // +0x2c
    float m30; // +0x30
    float m34; // +0x34
    float m38; // +0x38
    float m3c; // +0x3c
    __int64 m40; // +0x40
    uint8_t m48;
    uint8_t m48_hi; // +0x48
};

extern float NiPoint3_INFINITY_POINT3;
extern float DAT_1438487e4;
extern float DAT_1438487e8;
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern void* NiPoint2_ZERO;

Object* PlayerControlsData_ctor(Object* apArg1)
{
    apArg1->m0 = NiPoint2_ZERO;
    apArg1->m8 = NiPoint2_ZERO;
    apArg1->m10 = NiPoint2_ZERO;
    apArg1->m18 = NiPoint2_ZERO;
    apArg1->m20 = NiPoint2_ZERO;
    apArg1->m28 = NiPoint3_ZERO;
    apArg1->m2c = DAT_145c08da4;
    apArg1->m30 = DAT_145c08da8;
    apArg1->m34 = NiPoint3_ZERO;
    apArg1->m38 = DAT_145c08da4;
    (&apArg1->m3c)[0] = DAT_145c08da8;
    apArg1->m40 = 0x3f800000;
    apArg1->m48 = 0x0; apArg1->m48_hi = 0x0;
    apArg1->m28 = NiPoint3_INFINITY_POINT3;
    apArg1->m2c = DAT_1438487e4;
    apArg1->m30 = DAT_1438487e8;
    return apArg1;
}
}   // namespace f4m_140f47930

// @f4 0x140f479e0
// PlayerInputHandler::PlayerInputHandler   playercontrols.h:111
namespace f4m_140f479f0 {
struct Object;

struct Object
{
	void** pVtable;
	unsigned char u8;
	char pad09[0x7];
	unsigned __int64 u10;
	unsigned char u18;
};

extern void* DAT_142d49128[];

Object* PlayerInputHandler_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u8 = 1;
	apThis->u10 = auiArg1;
	apThis->pVtable = DAT_142d49128;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_140f479f0

// @f4 0x140f47a00
// ReadyWeaponHandler::ReadyWeaponHandler   playercontrols.cpp:1807
namespace f4m_140f47a10 {
struct Object;

struct Object
{
	void** pVtable;
	unsigned char u8;
	char pad09[0x7];
	unsigned __int64 u10;
	unsigned char u18;
	char pad19[0x7];
	unsigned char u20;
};

extern void* DAT_142d49b48[];

Object* ReadyWeaponHandler_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u8 = 1;
	apThis->u10 = auiArg1;
	apThis->pVtable = DAT_142d49b48;
	apThis->u18 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace f4m_140f47a10

// @f4 0x140f47a20
// RunHandler::RunHandler   playercontrols.cpp:2156
namespace f4m_140f47a30 {
struct PlayerControlsData;

class PlayerInputHandler
{
public:
    PlayerInputHandler(PlayerControlsData* d) : enabled(true), data(d) {}
    virtual ~PlayerInputHandler();

    bool                enabled; // 0x08
    PlayerControlsData* data;    // 0x10
};

// Reasoned: run handler constructor.
class RunHandler : public PlayerInputHandler
{
public:
    RunHandler(PlayerControlsData* d);
    virtual ~RunHandler();

    bool     active; // 0x18
    uint8_t  unk19[7];
    uint8_t  countLow;  // 0x20
    uint8_t  countHigh; // 0x21
    uint8_t  unk22[6];
    bool     extra;     // 0x28
};

RunHandler::RunHandler(PlayerControlsData* d) : PlayerInputHandler(d), active(false), countLow(0), countHigh(0), extra(false)
{
}
}   // namespace f4m_140f47a30

// @f4 0x140f47a50
// SneakHandler::SneakHandler   playercontrols.cpp:2210
namespace f4m_140f47a60 {
struct Object;

struct Object
{
	void** pVtable;
	unsigned char u8;
	char pad09[0x7];
	unsigned __int64 u10;
	unsigned char u18;
};

extern void* DAT_142d49dc8[];

Object* SneakHandler_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u8 = 1;
	apThis->u10 = auiArg1;
	apThis->pVtable = DAT_142d49dc8;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_140f47a60

// @f4 0x140f47a70
// SprintHandler::SprintHandler   playercontrols.cpp:998
namespace f4m_140f47a80 {
struct PlayerControlsData;

class PlayerInputHandler
{
public:
    PlayerInputHandler(PlayerControlsData* d) : enabled(true), data(d) {}
    virtual ~PlayerInputHandler();

    bool                enabled; // 0x08
    PlayerControlsData* data;    // 0x10
};

// Reasoned: sprint handler constructor.
class SprintHandler : public PlayerInputHandler
{
public:
    SprintHandler(PlayerControlsData* d);
    virtual ~SprintHandler();

    bool     active; // 0x18
    uint8_t  unk19[7];
    uint8_t  countLow;  // 0x20
    uint8_t  countHigh; // 0x21
};

SprintHandler::SprintHandler(PlayerControlsData* d) : PlayerInputHandler(d), active(false), countLow(0), countHigh(0)
{
}
}   // namespace f4m_140f47a80

// @f4 0x140f47a90
// TogglePOVHandler::TogglePOVHandler   playercontrols.cpp:2232
namespace f4m_140f47aa0 {
struct PlayerControlsData;

// src: RTTI (class names and keys)
class BSInputEventUser
{
public:
    BSInputEventUser() : inputEventHandlingEnabled(true) {}
    virtual ~BSInputEventUser();

    bool inputEventHandlingEnabled;     // 0x08
};

struct PlayerInputHandler : public BSInputEventUser
{
    PlayerInputHandler(PlayerControlsData& data) : data(data), inhibited(false) {}

    PlayerControlsData& data;           // 0x10
    bool inhibited;                     // 0x18
};

// A pointer that starts out null.
struct Pointer_140f47aa0
{
    Pointer_140f47aa0() : pointer(0) {}
    void* pointer;
};

// src: RTTI
struct TogglePOVHandler : public PlayerInputHandler
{
    TogglePOVHandler(PlayerControlsData& data);

    bool a20; bool b21;                   // 0x20
    Pointer_140f47aa0 value28;                   // 0x28
    bool a30; bool b31;                   // 0x30
};

TogglePOVHandler::TogglePOVHandler(PlayerControlsData& data) : PlayerInputHandler(data), a20(false), b21(false), a30(false), b31(false)
{
}
}   // namespace f4m_140f47aa0

// @f4 0x140f47ac0
// ToggleRunHandler::ToggleRunHandler   playercontrols.cpp:2138
namespace f4m_140f47ad0 {
struct Object;

struct Object
{
	void** pVtable;
	unsigned char u8;
	char pad09[0x7];
	unsigned __int64 u10;
	unsigned char u18;
};

extern void* DAT_142d49c98[];

Object* ToggleRunHandler_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u8 = 1;
	apThis->u10 = auiArg1;
	apThis->pVtable = DAT_142d49c98;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_140f47ad0

// @f4 0x140f47ae0
// BSTArray<BSTEventSink<SpellAttack::Event> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<SpellAttack::Event> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140f47af0 {
struct BSTEventSinkSpellAttack_Event;  // BSTEventSink<SpellAttack::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<SpellAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpellAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkSpellAttack_EventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140f47af0

// @f4 0x140f47b20
// BSTArray<HeldStateHandler *,BSTArrayHeapAllocator>::~BSTArray<HeldStateHandler *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140f47b30 {
struct HeldStateHandler;  // HeldStateHandler
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<HeldStateHandler*, BSTArrayHeapAllocator>
struct HeldStateHandlerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void HeldStateHandlerPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140f47b30

// @f4 0x140f47b60
// BSTArray<PlayerInputHandler *,BSTArrayHeapAllocator>::~BSTArray<PlayerInputHandler *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140f47b70 {
struct PlayerInputHandler;  // PlayerInputHandler
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<PlayerInputHandler*, BSTArrayHeapAllocator>
struct PlayerInputHandlerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void PlayerInputHandlerPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140f47b70

// @f4 0x140f47c20
// BSTEventSource<SpellAttack::Event>::~BSTEventSource<SpellAttack::Event>
namespace f4m_140f47c30 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140f47c30

// @f4 0x140f47cf0
// ActivateHandler::~ActivateHandler
namespace f4m_140f47d00 {
extern "C" int BSInputEnableLayer_DecRef(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_142c5fba8;
extern "C" int DAT_1438cce00;
extern "C" int DAT_1438cc980;

struct FUN_140f47d00_Struct
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

extern "C" void ActivateHandler_dtor(FUN_140f47d00_Struct* self)
{
    void* ptr = self->unk28;
    if (ptr != nullptr) {
        if (BSInputEnableLayer_DecRef(ptr) == 0) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
        }
    }
    self->vtable = &DAT_142c5fba8;
}
}   // namespace f4m_140f47d00

// @f4 0x140f47d70
// AttackBlockHandler::~AttackBlockHandler
namespace f4m_140f47d80 {
void BSFixedString_dtor(char*);
extern char DAT_142c5fba8[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void AttackBlockHandler_dtor(char* arg0)
{
    BSFixedString_dtor((arg0 + 0x30));
    *reinterpret_cast<char**>(arg0) = DAT_142c5fba8;
}
}   // namespace f4m_140f47d80

// @f4 0x140f47e70
// TogglePOVHandler::~TogglePOVHandler
namespace f4m_140f47e80 {
extern "C" int BSInputEnableLayer_DecRef(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_142c5fba8;
extern "C" int DAT_1438cce00;
extern "C" int DAT_1438cc980;

struct FUN_140f47d00_Struct
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

extern "C" void TogglePOVHandler_dtor(FUN_140f47d00_Struct* self)
{
    void* ptr = self->unk28;
    if (ptr != nullptr) {
        if (BSInputEnableLayer_DecRef(ptr) == 0) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
        }
    }
    self->vtable = &DAT_142c5fba8;
}
}   // namespace f4m_140f47e80

// @f4 0x140f48070
// ActivateHandler::`scalar deleting destructor'
namespace f4m_140f48080 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct ActivateHandler;

void ActivateHandler_dtor(ActivateHandler* object);  // ActivateHandler's destructor

// src: RTTI (slot 0 of ActivateHandler's vtable, .?AUActivateHandler@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActivateHandler* object, unsigned int flags)
{
    ActivateHandler_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f48080

// @f4 0x140f480d0
// AttackBlockHandler::`scalar deleting destructor'
namespace f4m_140f480e0 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct BSFixedString_140f480e0
{
    void BSFixedString_dtor(); // destructor

    const char* data;
};

// src: RTTI
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser() {}

    uint8_t unk08[0x28];
};

struct Handler_140f480e0 : BSInputEventUser
{
    Handler_140f480e0* AttackBlockHandler_scalar_deleting_destructor(uint32_t flags);

    BSFixedString_140f480e0 name; // 0x30
};

// Deleting destructor: releases the name, runs the base destructor and frees the object when bit 0 is set.
Handler_140f480e0* Handler_140f480e0::AttackBlockHandler_scalar_deleting_destructor(uint32_t flags)
{
    name.BSFixedString_dtor();
    this->BSInputEventUser::~BSInputEventUser();
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_140f480e0

// @f4 0x140f48140
// AutoMoveHandler::`scalar deleting destructor'
namespace f4m_140f48150 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AUAutoMoveHandler@@)
struct AutoMoveHandler : public PlayerInputHandler {
public:
    virtual ~AutoMoveHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of AutoMoveHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* AutoMoveHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->AutoMoveHandler::~AutoMoveHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140f48150

// @f4 0x140f48190
// GrabRotationHandler::`scalar deleting destructor'
namespace f4m_140f481a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AVHeldStateHandler@@)
class HeldStateHandler : public PlayerInputHandler {
public:
    virtual ~HeldStateHandler() {}
};

// src: RTTI (.?AUGrabRotationHandler@@)
struct GrabRotationHandler : public HeldStateHandler {
public:
    virtual ~GrabRotationHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of GrabRotationHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* GrabRotationHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->GrabRotationHandler::~GrabRotationHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140f481a0

// @f4 0x140f481e0
// HeldStateHandler::`scalar deleting destructor'
namespace f4m_140f481f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSInputEventUser, vtable slot 0 is its scalar deleting destructor)
class BSInputEventUser
{
public:
	virtual ~BSInputEventUser() {}

	void* HeldStateHandler_scalar_deleting_destructor(unsigned int flags);
};

void* BSInputEventUser::HeldStateHandler_scalar_deleting_destructor(unsigned int flags)
{
	this->BSInputEventUser::~BSInputEventUser();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140f481f0

// @f4 0x140f48230
// IMovementPlayerControls::`scalar deleting destructor'
namespace f4m_140f48240 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct IMovementPlayerControls;

void IMovementInterface_dtor(IMovementPlayerControls* object);  // IMovementPlayerControls's destructor

// src: RTTI (slot 0 of IMovementPlayerControls's vtable, .?AUIMovementPlayerControls@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IMovementPlayerControls* object, unsigned int flags)
{
    IMovementInterface_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f48240

// @f4 0x140f48290
// JumpHandler::`scalar deleting destructor'
namespace f4m_140f482a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AUJumpHandler@@)
struct JumpHandler : public PlayerInputHandler {
public:
    virtual ~JumpHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of JumpHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* JumpHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->JumpHandler::~JumpHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140f482a0

// @f4 0x140f482e0
// LookHandler::`scalar deleting destructor'
namespace f4m_140f482f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AULookHandler@@)
struct LookHandler : public PlayerInputHandler {
public:
    virtual ~LookHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of LookHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* LookHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->LookHandler::~LookHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140f482f0

// @f4 0x140f48330
// MeleeThrowHandler::`scalar deleting destructor'
namespace f4m_140f48340 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AVHeldStateHandler@@)
class HeldStateHandler : public PlayerInputHandler {
public:
    virtual ~HeldStateHandler() {}
};

// src: RTTI (.?AUMeleeThrowHandler@@)
struct MeleeThrowHandler : public HeldStateHandler {
public:
    virtual ~MeleeThrowHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of MeleeThrowHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* MeleeThrowHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->MeleeThrowHandler::~MeleeThrowHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140f48340

// @f4 0x140f48380
// MovementHandler::`scalar deleting destructor'
namespace f4m_140f48390 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AUMovementHandler@@)
struct MovementHandler : public PlayerInputHandler {
public:
    virtual ~MovementHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of MovementHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* MovementHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->MovementHandler::~MovementHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140f48390

// @f4 0x140f483d0
// PlayerControls::`scalar deleting destructor'
namespace f4m_140f483e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PlayerControls_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PlayerControls_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    PlayerControls_dtor(apArg1, apArg2);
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
}   // namespace f4m_140f483e0

// @f4 0x140f48430
// PlayerInputHandler::`scalar deleting destructor'
namespace f4m_140f48440 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of PlayerInputHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* PlayerInputHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->PlayerInputHandler::~PlayerInputHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140f48440

// @f4 0x140f48480
// ReadyWeaponHandler::`scalar deleting destructor'
namespace f4m_140f48490 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AUReadyWeaponHandler@@)
struct ReadyWeaponHandler : public PlayerInputHandler {
public:
    virtual ~ReadyWeaponHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of ReadyWeaponHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ReadyWeaponHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->ReadyWeaponHandler::~ReadyWeaponHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140f48490

// @f4 0x140f484d0
// RunHandler::`scalar deleting destructor'
namespace f4m_140f484e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AVHeldStateHandler@@)
class HeldStateHandler : public PlayerInputHandler {
public:
    virtual ~HeldStateHandler() {}
};

// src: RTTI (.?AURunHandler@@)
struct RunHandler : public HeldStateHandler {
public:
    virtual ~RunHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of RunHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* RunHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->RunHandler::~RunHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140f484e0

// @f4 0x140f48520
// SneakHandler::`scalar deleting destructor'
namespace f4m_140f48530 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AUSneakHandler@@)
struct SneakHandler : public PlayerInputHandler {
public:
    virtual ~SneakHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of SneakHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* SneakHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->SneakHandler::~SneakHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140f48530

// @f4 0x140f48570
// SprintHandler::`scalar deleting destructor'
namespace f4m_140f48580 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AVHeldStateHandler@@)
class HeldStateHandler : public PlayerInputHandler {
public:
    virtual ~HeldStateHandler() {}
};

// src: RTTI (.?AUSprintHandler@@)
struct SprintHandler : public HeldStateHandler {
public:
    virtual ~SprintHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of SprintHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* SprintHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->SprintHandler::~SprintHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140f48580

// @f4 0x140f485c0
// TogglePOVHandler::`scalar deleting destructor'
namespace f4m_140f485d0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct TogglePOVHandler;

void TogglePOVHandler_dtor(TogglePOVHandler* object);  // TogglePOVHandler's destructor

// src: RTTI (slot 0 of TogglePOVHandler's vtable, .?AUTogglePOVHandler@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TogglePOVHandler* object, unsigned int flags)
{
    TogglePOVHandler_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f485d0

// @f4 0x140f48620
// ToggleRunHandler::`scalar deleting destructor'
namespace f4m_140f48630 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AUToggleRunHandler@@)
struct ToggleRunHandler : public PlayerInputHandler {
public:
    virtual ~ToggleRunHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of ToggleRunHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ToggleRunHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->ToggleRunHandler::~ToggleRunHandler();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140f48630

// @f4 0x140f48670
// BSTArray<BSTEventSink<SpellAttack::Event> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140f48680 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_3(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_Add_3(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_140f48680

// @f4 0x140f486d0
// BSTArray<HeldStateHandler *,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_140f486e0 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_Add_4(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_140f486e0

// @f4 0x140f48730
// BSTArray<PlayerInputHandler *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140f48740 {
struct PlayerInputHandler;  // PlayerInputHandler

// BSTArray<PlayerInputHandler*, BSTArrayHeapAllocator>
struct PlayerInputHandlerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(PlayerInputHandler* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t PlayerInputHandlerPtrArray::Add(PlayerInputHandler* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(PlayerInputHandler*));
    if (index != (uint32_t)-1) {
        new (&static_cast<PlayerInputHandler**>(data)[index]) PlayerInputHandler*(item);
    }
    return index;
}
}   // namespace f4m_140f48740

// @f4 0x140f48790
// BSTArray<BSTEventSink<SpellAttack::Event> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140f487a0 {
struct BSTEventSinkSpellAttack_Event;  // BSTEventSink<SpellAttack::Event>

// BSTArray<BSTEventSink<SpellAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpellAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkSpellAttack_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkSpellAttack_Event*));
}
}   // namespace f4m_140f487a0

// @f4 0x140f487d0
// BSTArray<HeldStateHandler *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140f487e0 {
struct HeldStateHandler;  // HeldStateHandler

// BSTArray<HeldStateHandler*, BSTArrayHeapAllocator>
struct HeldStateHandlerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HeldStateHandlerPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(HeldStateHandler*));
}
}   // namespace f4m_140f487e0

// @f4 0x140f48810
// BSTArray<PlayerInputHandler *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140f48820 {
struct PlayerInputHandler;  // PlayerInputHandler

// BSTArray<PlayerInputHandler*, BSTArrayHeapAllocator>
struct PlayerInputHandlerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t PlayerInputHandlerPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(PlayerInputHandler*));
}
}   // namespace f4m_140f48820

// @f4 0x140f48860
// AttackBlockHandler::CastSpell   playercontrols.cpp:1405
namespace f4m_140f48870 {
struct HeldStateHandler
{
    uint8_t pad00[0x28];
};

struct BSFixedString_f48870
{
    uint8_t pad00[8];
};

enum POWER_ATTACK_STATE : uint32_t
{
    POWER_ATTACK_NONE = 0
};

struct SettingT_INISettingCollection;

struct ActorMagicCaster;

struct AttackBlockHandler
{
    HeldStateHandler base00;
    uint64_t uiDualAttackStartTime;
    BSFixedString_f48870 strDebounceEvent;
    POWER_ATTACK_STATE eCheckForPowerAttack;
    uint32_t uiNumPowerAttacks;
    SettingT_INISettingCollection* pInitialDelay;
    SettingT_INISettingCollection* pSubsequentDelay;
    float fAttackTimer;
    uint64_t uiRightAttackTimestamp;
    float fRightAttackHeldSeconds;
    float fRightAttackLastHeldSeconds;
    float fRightAttackLatchEngage;
    float fRightAttackLatchRelease;
    bool bDebounce;
    bool bCastAttemptMade;
    bool bLeftAttackButtonHeld;
    bool bRightAttackButtonHeld;
    bool bRightAttackQueued;
    bool bRightAttackPrevFrame;
    bool bSetAttackTimer;
    bool bCheckPostMeleeActions;
    bool bCheckPostThrowActions;
    uint8_t pad79[7];

    void CastSpell(ActorMagicCaster* apCaster, bool abDual);
};

struct MagicCaster
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual int GetCastingIndex();
};

struct ActorMagicCaster : MagicCaster
{
    uint8_t pad48[0x208];
};

struct TESObjectREFR;
struct MagicItem;
struct Actor;
struct PlayerCharacter;
struct BSTEventSource_SpellAttackEvent;

struct SpellAttackEvent
{
    MagicItem* item;
};

struct PlayerCharacterData
{
    uint8_t pad00[0x3e8];
    MagicItem** entries;
};

extern PlayerCharacterData* pPlayer;

extern "C" bool Actor_DualCastSpell(Actor* actor, TESObjectREFR* target);
extern "C" bool MagicCaster_CastSpell(MagicCaster* caster, MagicItem* item, TESObjectREFR* target, bool dual);
extern "C" bool MagicItem_IsSelfTargetedOnly(MagicItem* item);
extern "C" void PlayerCharacter_AddPlayerAction(PlayerCharacter* player, int action, TESObjectREFR* target);
extern "C" BSTEventSource_SpellAttackEvent* SpellAttack_QEventSource();
extern "C" void BSTEventSource_Notify(BSTEventSource_SpellAttackEvent* source, const SpellAttackEvent& event);

// src: PC_PDB_2019 0x140f48870
void AttackBlockHandler::CastSpell(ActorMagicCaster* apCaster, bool abDual)
{
    PlayerCharacterData* playerData = pPlayer;
    MagicItem* item = *((MagicItem**)((uint8_t*)playerData + 0x3e8 + (int64_t)apCaster->GetCastingIndex() * 8));
    bool dual = abDual;
    ActorMagicCaster* caster = apCaster;
    if (dual)
        Actor_DualCastSpell((Actor*)pPlayer, nullptr);
    else
        MagicCaster_CastSpell(caster, item, nullptr, false);
    bCastAttemptMade = true;
    bool selfTargeted = MagicItem_IsSelfTargetedOnly(item);
    if (selfTargeted)
        PlayerCharacter_AddPlayerAction((PlayerCharacter*)pPlayer, 12, nullptr);
    else
        PlayerCharacter_AddPlayerAction((PlayerCharacter*)pPlayer, 2, nullptr);
    SpellAttackEvent event;
    event.item = item;
    BSTEventSource_Notify(SpellAttack_QEventSource(), event);
}
}   // namespace f4m_140f48870

// @f4 0x140f48b90
// BSTArray<BSTEventSink<SpellAttack::Event> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140f48ba0 {
struct BSTEventSinkSpellAttack_Event;  // BSTEventSink<SpellAttack::Event>

// BSTArray<BSTEventSink<SpellAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpellAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkSpellAttack_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140f48ba0

// @f4 0x140f48bc0
// BSTArray<HeldStateHandler *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140f48bd0 {
struct HeldStateHandler;  // HeldStateHandler

// BSTArray<HeldStateHandler*, BSTArrayHeapAllocator>
struct HeldStateHandlerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void HeldStateHandlerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140f48bd0

// @f4 0x140f48bf0
// BSTArray<PlayerInputHandler *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140f48c00 {
struct PlayerInputHandler;  // PlayerInputHandler

// BSTArray<PlayerInputHandler*, BSTArrayHeapAllocator>
struct PlayerInputHandlerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void PlayerInputHandlerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140f48c00

// @f4 0x140f48c60
// BSTArray<BSTEventSink<SpellAttack::Event> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140f48c70 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140f48c70

// @f4 0x140f48c70
// BSTArray<HeldStateHandler *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140f48c80 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_140f48c80

// @f4 0x140f48c80
// BSTArray<PlayerInputHandler *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140f48c90 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_140f48c90

// @f4 0x140f48c90
// ActivateHandler::DisableInput   playercontrols.cpp:2093
namespace f4m_140f48ca0 {
extern "C" void* DAT_1458d0780;
extern "C" void BSInputEnableManager_AllocateNewLayer(void* a, void* b, const char* name);
extern "C" void BSInputEnableManager_EnableUserEvent(void* a, uint32_t id, uint32_t flags, uint32_t zero, int mode);

extern "C" void ActivateHandler_DisableInput(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void** slot = reinterpret_cast<void**>(p + 0x28);
    if (*slot == nullptr) {
        BSInputEnableManager_AllocateNewLayer(DAT_1458d0780, slot, "Activation Handler Disable");
        void* obj = *slot;
        if (obj != nullptr) {
            uint32_t id = *reinterpret_cast<uint32_t*>(obj);
            BSInputEnableManager_EnableUserEvent(DAT_1458d0780, id, 0x100, 0, 2);
        }
    }
}
}   // namespace f4m_140f48ca0

// @f4 0x140f49040
// ActivateHandler::HandleEvent   playercontrols.cpp:1910
namespace f4m_140f49050 {
// Reference-counted base whose count shares its low 10 bits with handle bookkeeping.
struct BSHandleRefObject140f49050 {
    virtual ~BSHandleRefObject140f49050();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR140f49050;

struct TESObjectREFR140f49050Vtbl {
    void* unk000[0x188 / 8];
    bool (*Check188)(TESObjectREFR140f49050* self);
};

// A world reference: form data first, handle-counted base at +0x20.
struct TESObjectREFR140f49050 {
    TESObjectREFR140f49050Vtbl* vtbl;
    uint8_t unk08[0x18];
    BSHandleRefObject140f49050 handleRef;
};

struct Menu140f49050 {
    uint8_t unk00[0x34];
    bool forced;
};

struct Settings140f49050 {
    uint8_t unk000[0xcf2];
    uint8_t flagsCF2;
};

extern void* DAT_1458d0780;
extern void* DAT_1458e2b30;
extern Settings140f49050* pPlayer;
extern void* DAT_143731810;

bool BSInputEnableManager_OtherEventEnabled(void* manager, int mode);
uint32_t* ViewCasterBase_QActivatePickRef(void* source, uint32_t* handle);
void BSPointerHandleManagerInterface_GetSmartPointer(uint32_t* handle, TESObjectREFR140f49050** ref);
bool TESObjectREFR_IsFurniture(TESObjectREFR140f49050* ref);
void ActivateHandler_HandleNormalActivate(Menu140f49050* menu, void* arg);
void ActivateHandler_HandleLoopingActivate(Menu140f49050* menu, void* arg);
void SendHUDMessage_ShowHUDMessage(void* sound, void* arg1, bool arg2, bool arg3);

// Runs one of two handlers depending on the looked-up reference's state; when the check fails,
// plays a notification instead if the setting asks for it.
void ActivateHandler_HandleEvent(Menu140f49050* menu, void* arg)
{
    if (BSInputEnableManager_OtherEventEnabled(DAT_1458d0780, 2)) {
        uint32_t handle;
        uint32_t* playerHandle = ViewCasterBase_QActivatePickRef(DAT_1458e2b30, &handle);
        TESObjectREFR140f49050* found = 0;
        BSPointerHandleManagerInterface_GetSmartPointer(playerHandle, &found);
        TESObjectREFR140f49050* ref = found;
        bool useAlternate = ref && ref->vtbl->Check188(ref) && !TESObjectREFR_IsFurniture(ref);
        if (!menu->forced && !useAlternate)
            ActivateHandler_HandleNormalActivate(menu, arg);
        else
            ActivateHandler_HandleLoopingActivate(menu, arg);
        if (ref)
            ref->handleRef.DecRefHandle();
    } else if (pPlayer->flagsCF2 & 4) {
        SendHUDMessage_ShowHUDMessage(DAT_143731810, 0, true, true);
    }
}
}   // namespace f4m_140f49050

// @f4 0x140f49760
// LookHandler::HandleEvent   playercontrols.cpp:962
namespace f4m_140f49770 {
// LookHandler::HandleEvent(const MouseMoveEvent*): mouse look. When the mouse moves more than 0.05 on either axis
// while the camera-side check allows it (DAT_1458ceb30, MenuTopicManager_StopRotation) and the player is in the state PlayerCharacter_QUpdatingDialogueRotation
// tests, PlayerCharacter_StopRotation runs on the player. Unless the player is in that state, the mouse's x and y movement (y turned
// upside down) become the look input in the player controls' data. The event is marked handled.
// src: modding community (CommonLibF4: BSInputEventUser's mouse-move HandleEvent is vtable slot 6; the event's
// handled field)

// The mouse moved.  src: modding community (InputEvent / MouseMoveEvent layout)
struct MouseMoveEvent_140f49770 {
    uint64_t unk00;    // 00
    uint64_t unk08;    // 08
    uint64_t unk10;    // 10
    uint64_t unk18;    // 18
    uint32_t unk20;    // 20
    uint32_t handled;  // 24: 1 = handled
    uint64_t unk28;    // 28
    uint32_t idCode;   // 30
    uint32_t unk34;    // 34
    int32_t  x;        // 38: movement in mouse units
    int32_t  y;        // 3C
};

// The player controls' shared input state.  src: modding community (PlayerControlsData)
struct PlayerControlsData_140f49770 {
    uint64_t unk00;  // 00
    float    lookX;  // 08
    float    lookY;  // 0C
};

struct Player_140f49770 {
    bool PlayerCharacter_QUpdatingDialogueRotation();  // (reasoned) a state in which the stick does not look around
    void PlayerCharacter_StopRotation();
};

struct CameraSide_140f49770 {
    bool MenuTopicManager_StopRotation();

    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint32_t unk48;  // 48
    bool     active; // 4C
};

extern Player_140f49770*     pPlayer;  // the player
extern CameraSide_140f49770* DAT_1458ceb30;

// Handles the look controls.  src: RTTI
class LookHandler {
public:
    virtual void HandleEvent(MouseMoveEvent_140f49770* a_event);

    uint64_t                     unk08;  // 08
    PlayerControlsData_140f49770* data;   // 10
};

void LookHandler::HandleEvent(MouseMoveEvent_140f49770* a_event)
{
    if (DAT_1458ceb30->active && (static_cast<float>(a_event->x) > 0.05f || static_cast<float>(a_event->y) > 0.05f) && pPlayer->PlayerCharacter_QUpdatingDialogueRotation() &&
        DAT_1458ceb30->MenuTopicManager_StopRotation()) {
        pPlayer->PlayerCharacter_StopRotation();
    }
    if (!pPlayer->PlayerCharacter_QUpdatingDialogueRotation()) {
        data->lookX = static_cast<float>(a_event->x);
        data->lookY = -static_cast<float>(a_event->y);
    }
    a_event->handled = 1;
}
}   // namespace f4m_140f49770

// @f4 0x140f49d50
// MovementHandler::HandleEvent   playercontrols.cpp:921
namespace f4m_140f49d60 {
struct TargetContainer
{
    uint8_t unk00[0x10];
    struct InnerData
    {
        uint32_t field00;
        uint32_t field04;
    } *inner;
};

struct SourceData
{
    uint8_t unk00[0x24];
    uint32_t field24;
    uint32_t field28;
    uint32_t field2c;
    uint32_t field30;
    uint32_t field34;
    uint32_t field38;
    uint32_t field3c;
};

extern "C" void MovementHandler_HandleEvent(TargetContainer* dest, SourceData* src)
{
    dest->inner->field00 = src->field38;
    dest->inner->field04 = src->field3c;
    src->field24 = 1;
}
}   // namespace f4m_140f49d60

// @f4 0x140f4afd0
// AttackBlockHandler::HandlePowerAttacks   playercontrols.cpp:1373
namespace f4m_140f4afe0 {
enum DEFAULT_OBJECT
{
};

namespace ActionInput
{
    enum ACTIONPRIORITY
    {
        ACTIONPRIORITY_2 = 2,
    };
}

// src: PC_PDB_2019 (PlayerControls)
class PlayerControls
{
public:
    bool DoAction(DEFAULT_OBJECT aeAction, ActionInput::ACTIONPRIORITY aePriority);
};

extern PlayerControls* DAT_1459da218;   // PlayerControls::pinstance

// The power attack action for each attack kind (values from the default object list).
static const DEFAULT_OBJECT ACTION_POWER_ATTACK = static_cast<DEFAULT_OBJECT>(0x18a);
static const DEFAULT_OBJECT ACTION_POWER_ATTACK_1 = static_cast<DEFAULT_OBJECT>(0x3a);
static const DEFAULT_OBJECT ACTION_POWER_ATTACK_2 = static_cast<DEFAULT_OBJECT>(0x3b);
static const DEFAULT_OBJECT ACTION_POWER_ATTACK_3 = static_cast<DEFAULT_OBJECT>(0x3c);

// src: PC_PDB_2019 (AttackBlockHandler, 128 bytes)
class AttackBlockHandler
{
protected:
    void HandlePowerAttacks(float afHeldSecs);

public:
    // Which power attack to check for (value names assumed).
    enum POWER_ATTACK_STATE
    {
        POWER_ATTACK_STATE_1 = 1,
        POWER_ATTACK_STATE_2 = 2,
        POWER_ATTACK_STATE_3 = 3,
    };

    char cData00[0x38];                                 // HeldStateHandler base, uiDualAttackStartTime, strDebounceEvent
    POWER_ATTACK_STATE eCheckForPowerAttack;            // 0x38
    unsigned int uiNumPowerAttacks;                     // 0x3c
    SettingT<INISettingCollection>* pInitialDelay;      // 0x40
    SettingT<INISettingCollection>* pSubsequentDelay;   // 0x48
};

// Starts another power attack each time the attack button has been held past the next delay.
// src: PC_PDB_2019 0x140f4afe0
void AttackBlockHandler::HandlePowerAttacks(float afHeldSecs)
{
    float fTime = afHeldSecs;
    if (uiNumPowerAttacks != 0)
        fTime -= pInitialDelay->uValue.f;
    if (uiNumPowerAttacks > 1)
        fTime -= static_cast<float>(uiNumPowerAttacks - 1) * pSubsequentDelay->uValue.f;
    if ((uiNumPowerAttacks == 0 && fTime > pInitialDelay->uValue.f) || (uiNumPowerAttacks != 0 && fTime > pSubsequentDelay->uValue.f))
    {
        DEFAULT_OBJECT eAction = ACTION_POWER_ATTACK;
        switch (eCheckForPowerAttack)
        {
        case POWER_ATTACK_STATE_1:
            eAction = ACTION_POWER_ATTACK_1;
            break;
        case POWER_ATTACK_STATE_2:
            eAction = ACTION_POWER_ATTACK_2;
            break;
        case POWER_ATTACK_STATE_3:
            eAction = ACTION_POWER_ATTACK_3;
            break;
        }
        DAT_1459da218->DoAction(eAction, ActionInput::ACTIONPRIORITY_2);
        ++uiNumPowerAttacks;
    }
}
}   // namespace f4m_140f4afe0

// @f4 0x140f4b380
// AttackBlockHandler::IsPlayerThrowingWeapon   playercontrols.cpp:1157
namespace f4m_140f4b390 {
// src: PC_PDB_2019 0x140f4b390

extern unsigned __int64 pPlayer;

struct AIProcess;
struct EquippedItems;

extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);
extern "C" BSSpinLock* AIProcess_GetEquippedItemArrayLock(AIProcess* process);
extern "C" EquippedItems* AIProcess_GetEquippedItemArray(AIProcess* process);

struct WeaponTest { bool found; };
struct EquippedItemVisitor {
    const unsigned char* aeFormType;
    WeaponTest** test;
};
extern "C" int BSTArray_ForEach(EquippedItems* items, const EquippedItemVisitor* visitor);

struct PlayerObject {
    char pad[0x300];
    AIProcess* pCurrentProcess;
};

typedef volatile long InterlockedLong;

struct BSAutoLock140f4b390 {
    BSAutoLock140f4b390(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }
    ~BSAutoLock140f4b390()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t previous = count - 1;
            if (previous == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange(reinterpret_cast<InterlockedLong*>(&lock->lockCount), previous, count);
            } else {
                _InterlockedDecrement(reinterpret_cast<InterlockedLong*>(&lock->lockCount));
            }
        }
    }
    BSSpinLock* lock;
};

class AttackBlockHandler {
public:
    bool IsPlayerThrowingWeapon();
};

bool AttackBlockHandler::IsPlayerThrowingWeapon() {
    PlayerObject* player = reinterpret_cast<PlayerObject*>(pPlayer);
    AIProcess* process = player->pCurrentProcess;
    bool result;

    if (process) {
        unsigned char formType = 0x2b;
        WeaponTest test = {};
        WeaponTest* capture = &test;
        int found;

        {
            BSAutoLock140f4b390 guard(AIProcess_GetEquippedItemArrayLock(process));
            EquippedItems* items = AIProcess_GetEquippedItemArray(process);
            if (items) {
                EquippedItemVisitor visitor;
                visitor.aeFormType = &formType;
                visitor.test = &capture;
                found = BSTArray_ForEach(items, &visitor);
            } else {
                found = 1;
            }
        }

        result = found == 0;
    } else {
        result = false;
    }
    return result;
}
}   // namespace f4m_140f4b390

// @f4 0x140f4b450
// BSTArray<BSTEventSink<SpellAttack::Event> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140f4b460 {
struct BSTEventSinkSpellAttack_Event;  // BSTEventSink<SpellAttack::Event>

// BSTArray<BSTEventSink<SpellAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpellAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkSpellAttack_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkSpellAttack_Event*));
}
}   // namespace f4m_140f4b460

// @f4 0x140f4b480
// BSTArray<HeldStateHandler *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140f4b490 {
struct HeldStateHandler;  // HeldStateHandler

// BSTArray<HeldStateHandler*, BSTArrayHeapAllocator>
struct HeldStateHandlerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void HeldStateHandlerPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(HeldStateHandler*));
}
}   // namespace f4m_140f4b490

// @f4 0x140f4b4b0
// BSTArray<PlayerInputHandler *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140f4b4c0 {
struct PlayerInputHandler;  // PlayerInputHandler

// BSTArray<PlayerInputHandler*, BSTArrayHeapAllocator>
struct PlayerInputHandlerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void PlayerInputHandlerPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(PlayerInputHandler*));
}
}   // namespace f4m_140f4b4c0

// @f4 0x140f4b4e0
// BSTEventSource<SpellAttack::Event>::Notify   bstevent.h:207
namespace f4m_140f4b4f0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140f4b4f0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140f4b4f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140f4b4f0;
class Unknown140f4b4f0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140f4b4f0 {
public:
    virtual ~UnknownSink140f4b4f0();
    virtual int ProcessEvent(const UnknownEvent140f4b4f0* event, Unknown140f4b4f0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140f4b4f0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140f4b4f0*> sinks;
    BSTArray<UnknownSink140f4b4f0*> pendingRegisters;
    BSTArray<UnknownSink140f4b4f0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140f4b4f0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140f4b4f0::BSTEventSource_Notify(const UnknownEvent140f4b4f0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140f4b4f0

// @f4 0x140f4b7e0
// BSTEventSource<MeleeAttackJustReleasedEvent>::Notify   bstevent.h:207
namespace f4m_140f4b7f0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140f4b7f0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140f4b7f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140f4b7f0;
class Unknown140f4b7f0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140f4b7f0 {
public:
    virtual ~UnknownSink140f4b7f0();
    virtual int ProcessEvent(const UnknownEvent140f4b7f0* event, Unknown140f4b7f0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140f4b7f0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140f4b7f0*> sinks;
    BSTArray<UnknownSink140f4b7f0*> pendingRegisters;
    BSTArray<UnknownSink140f4b7f0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent140f4b7f0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140f4b7f0::BSTEventSource_Notify_2(const UnknownEvent140f4b7f0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140f4b7f0

// @f4 0x140f4bce0
// PlayerInputHandler::PerFrameUpdate   playercontrols.h:114
namespace f4m_140f4bcf0 {
class PlayerInputHandler;

// src: RTTI (slot 9 of PlayerInputHandler's vtable, shared with 13 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void PlayerInputHandler_PerFrameUpdate(PlayerInputHandler* object)
{
}
}   // namespace f4m_140f4bcf0

// @f4 0x140f4bdc0
// UserEvents::QAutoMove   usereventdefines.h:104
namespace f4m_140f4bdd0 {
extern int DAT_145ad42b8;
extern unsigned char DAT_145ad42b0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QAutoMove_2_destroy_AutoMoveStr();

void* UserEvents_QAutoMove()
{
    if ((DAT_145ad42b8 & 1) == 0)
    {
        DAT_145ad42b8 = DAT_145ad42b8 | 1;
        BSFixedString_ctor(DAT_145ad42b0, "AutoMove");
        atexit_f(QAutoMove_2_destroy_AutoMoveStr);
    }
    return DAT_145ad42b0;
}
}   // namespace f4m_140f4bdd0

// @f4 0x140f4be30
// UserEvents::QDualAttack   usereventdefines.h:121
namespace f4m_140f4be40 {
struct FixedString140f4be40 {
    const char* data;
};

// The function-local static BSFixedString "DualAttack" and its guard bits.
extern FixedString140f4be40 DAT_145ad42c0;
extern uint32_t DAT_145ad42c8;
// BSFixedString constructor from a C string.
void BSFixedString_ctor(FixedString140f4be40* string, const char* text);
// At-exit destructor of the static string.
void QDualAttack_2_destroy_DualAttackStr();
int atexit_f(void (*function)());

// src: string "DualAttack" - the shared "DualAttack" fixed string, created on first use.
const FixedString140f4be40& UserEvents_QDualAttack()
{
    if ((DAT_145ad42c8 & 1) == 0)
    {
        DAT_145ad42c8 |= 1;
        BSFixedString_ctor(&DAT_145ad42c0, "DualAttack");
        atexit_f(QDualAttack_2_destroy_DualAttackStr);
    }
    return DAT_145ad42c0;
}
}   // namespace f4m_140f4be40

// @f4 0x140f4be90
// UserEvents::QForceRelease   usereventdefines.h:123
namespace f4m_140f4bea0 {
extern int DAT_145ad42d8;
extern unsigned char DAT_145ad42d0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QForceRelease_2_destroy_ForceReleaseStr();

void* UserEvents_QForceRelease()
{
    if ((DAT_145ad42d8 & 1) == 0)
    {
        DAT_145ad42d8 = DAT_145ad42d8 | 1;
        BSFixedString_ctor(DAT_145ad42d0, "ForceRelease");
        atexit_f(QForceRelease_2_destroy_ForceReleaseStr);
    }
    return DAT_145ad42d0;
}
}   // namespace f4m_140f4bea0

// @f4 0x140f4bf20
// UserEvents::QMelee   usereventdefines.h:135
namespace f4m_140f4bf30 {
extern int DAT_145ad42e8;
extern unsigned char DAT_145ad42e0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QMelee_2_destroy_MeleeStr();

void* UserEvents_QMelee()
{
    if ((DAT_145ad42e8 & 1) == 0)
    {
        DAT_145ad42e8 = DAT_145ad42e8 | 1;
        BSFixedString_ctor(DAT_145ad42e0, "Melee");
        atexit_f(QMelee_2_destroy_MeleeStr);
    }
    return DAT_145ad42e0;
}
}   // namespace f4m_140f4bf30

// @f4 0x140f4bf80
// UserEvents::QPrimaryAttack   usereventdefines.h:158
namespace f4m_140f4bf90 {
extern int DAT_145ad42f8;
extern unsigned char DAT_145ad42f0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QPrimaryAttack_2_destroy_PrimaryAttackStr();

void* UserEvents_QPrimaryAttack()
{
    if ((DAT_145ad42f8 & 1) == 0)
    {
        DAT_145ad42f8 = DAT_145ad42f8 | 1;
        BSFixedString_ctor(DAT_145ad42f0, "PrimaryAttack");
        atexit_f(QPrimaryAttack_2_destroy_PrimaryAttackStr);
    }
    return DAT_145ad42f0;
}
}   // namespace f4m_140f4bf90

// @f4 0x140f4c030
// UserEvents::QRun   usereventdefines.h:197
namespace f4m_140f4c040 {
extern int DAT_145ad4308;
extern unsigned char DAT_145ad4300[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QRun_2_destroy_RunStr();

void* UserEvents_QRun()
{
    if ((DAT_145ad4308 & 1) == 0)
    {
        DAT_145ad4308 = DAT_145ad4308 | 1;
        BSFixedString_ctor(DAT_145ad4300, "Run");
        atexit_f(QRun_2_destroy_RunStr);
    }
    return DAT_145ad4300;
}
}   // namespace f4m_140f4c040

// @f4 0x140f4c090
// UserEvents::QSecondaryAttack   usereventdefines.h:200
namespace f4m_140f4c0a0 {
extern int DAT_145ad4318;
extern unsigned char DAT_145ad4310[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QSecondaryAttack_2_destroy_SecondaryAttackStr();

void* UserEvents_QSecondaryAttack()
{
    if ((DAT_145ad4318 & 1) == 0)
    {
        DAT_145ad4318 = DAT_145ad4318 | 1;
        BSFixedString_ctor(DAT_145ad4310, "SecondaryAttack");
        atexit_f(QSecondaryAttack_2_destroy_SecondaryAttackStr);
    }
    return DAT_145ad4310;
}
}   // namespace f4m_140f4c0a0

// @f4 0x140f4c0f0
// UserEvents::QSneak   usereventdefines.h:202
namespace f4m_140f4c100 {
extern int DAT_145ad4328;
extern unsigned char DAT_145ad4320[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QSneak_2_destroy_SneakStr();

void* UserEvents_QSneak()
{
    if ((DAT_145ad4328 & 1) == 0)
    {
        DAT_145ad4328 = DAT_145ad4328 | 1;
        BSFixedString_ctor(DAT_145ad4320, "Sneak");
        atexit_f(QSneak_2_destroy_SneakStr);
    }
    return DAT_145ad4320;
}
}   // namespace f4m_140f4c100

// @f4 0x140f4c150
// UserEvents::QSprint   usereventdefines.h:204
namespace f4m_140f4c160 {
extern int DAT_145ad4338;
extern unsigned char DAT_145ad4330[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QSprint_2_destroy_SprintStr();

void* UserEvents_QSprint()
{
    if ((DAT_145ad4338 & 1) == 0)
    {
        DAT_145ad4338 = DAT_145ad4338 | 1;
        BSFixedString_ctor(DAT_145ad4330, "Sprint");
        atexit_f(QSprint_2_destroy_SprintStr);
    }
    return DAT_145ad4330;
}
}   // namespace f4m_140f4c160

// @f4 0x140f4c1b0
// UserEvents::QToggleAlwaysRun   usereventdefines.h:209
namespace f4m_140f4c1c0 {
extern int DAT_145ad4348;
extern unsigned char DAT_145ad4340[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QToggleAlwaysRun_2_destroy_ToggleAlwaysRunStr();

void* UserEvents_QToggleAlwaysRun()
{
    if ((DAT_145ad4348 & 1) == 0)
    {
        DAT_145ad4348 = DAT_145ad4348 | 1;
        BSFixedString_ctor(DAT_145ad4340, "ToggleAlwaysRun");
        atexit_f(QToggleAlwaysRun_2_destroy_ToggleAlwaysRunStr);
    }
    return DAT_145ad4340;
}
}   // namespace f4m_140f4c1c0

// @f4 0x140f4c220
// ActivateHandler::ReenableInput   playercontrols.cpp:2104
namespace f4m_140f4c230 {
extern "C" int BSInputEnableLayer_DecRef(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140f4c230 {
    uint8_t unk00[0x28];
    void* ptr28;
};

extern "C" void ActivateHandler_ReenableInput(Cls_140f4c230* self)
{
    void* p = self->ptr28;
    if (p == nullptr) {
        return;
    }
    self->ptr28 = nullptr;
    if (BSInputEnableLayer_DecRef(p) != 0) {
        return;
    }
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, p, false);
}
}   // namespace f4m_140f4c230

// @f4 0x140f4c280
// BSTEventSource<SpellAttack::Event>::RegisterSink   bstevent.h:131
namespace f4m_140f4c290 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace f4m_140f4c290

// @f4 0x140f4c430
// BSTArray<BSTEventSink<SpellAttack::Event> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140f4c440 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140f4c440

// @f4 0x140f4c490
// BSTArray<HeldStateHandler *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140f4c4a0 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140f4c4a0

// @f4 0x140f4c4f0
// BSTArray<PlayerInputHandler *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140f4c500 {
void BSTArray_RemoveFast_3(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140f4c500

// @f4 0x140f4c580
// AttackBlockHandler::SetHeldStateActive   playercontrols.cpp:1079
namespace f4m_140f4c590 {
// Reasoned: sets the flag at 0x20; turning it off clears the value at 0x72.
struct FUN_140f4c590_Object
{
    void AttackBlockHandler_SetHeldStateActive(bool on);

    uint8_t  unk00[0x20];
    bool     enabled; // 0x20
    uint8_t  unk21[0x51];
    uint8_t  value;   // 0x72
    uint8_t  value2;  // 0x73
};

void FUN_140f4c590_Object::AttackBlockHandler_SetHeldStateActive(bool on)
{
    enabled = on;
    if (!on)
    {
        value = 0;
        value2 = 0;
    }
}
}   // namespace f4m_140f4c590

// @f4 0x140f4c590
// HeldStateHandler::SetHeldStateActive   playercontrols.h:137
namespace f4m_140f4c5a0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    unsigned char unk20;
};
void HeldStateHandler_SetHeldStateActive(UnknownRecord* record, unsigned char value)
{
    record->unk20 = value;
}
}   // namespace f4m_140f4c5a0

// @f4 0x140f4c5a0
// PlayerInputHandler::SetInQuickContainer   playercontrols.h:116
namespace f4m_140f4c5b0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    unsigned char unk18;
};
void PlayerInputHandler_SetInQuickContainer(UnknownRecord* record, unsigned char value)
{
    record->unk18 = value;
}
}   // namespace f4m_140f4c5b0

// @f4 0x140f4c5b0
// BSInputEventUser::SetInputEventHandlingEnabled   bsinputevent.h:399
namespace f4m_140f4c5c0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    unsigned char unk08;
};
void BSInputEventUser_SetInputEventHandlingEnabled(UnknownRecord* record, unsigned char value)
{
    record->unk08 = value;
}
}   // namespace f4m_140f4c5c0

// @f4 0x140f4c5c0
// PlayerCharacter::SetLoopingActivateRef   playercharacter.h:875
namespace f4m_140f4c5d0 {
// src: reasoned - copy int from arg2 into 0xa5c
void PlayerCharacter_SetLoopingActivateRef(void* self, void* other)
{
    *(int*)((char*)self + 0xa5c) = *(int*)other;
}
}   // namespace f4m_140f4c5d0

// @f4 0x140f4c5d0
// HeldStateHandler::SetTriggerForceRelease   playercontrols.h:140
namespace f4m_140f4c5e0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    unsigned char unk20;
    unsigned char unk21;
};
void HeldStateHandler_SetTriggerForceRelease(UnknownRecord* record, unsigned char value)
{
    record->unk21 = value;
}
}   // namespace f4m_140f4c5e0

// @f4 0x140f4c5e0
// ActivateHandler::ShouldHandleEvent   playercontrols.cpp:1901
namespace f4m_140f4c5f0 {
// ActivateHandler::ShouldHandleEvent: whether an input event is the "Activate" user event or, while the handler's flag
// at +0x18 is set, the user event UserEvents_QQCTakeItem names.
// src: modding community (CommonLibF4: BSInputEventUser::ShouldHandleEvent is vtable slot 1; InputEvent::QUserEvent is
// slot 2); the string in the executable
//
// The game keeps the event name in a function-local static (`static const BSFixedString name("Activate");`). It is written
// out here as the compiler builds it (a guard bit, the constructor, its release queued with atexit), because the
// checker can only bind the release routine by its address.

// A pooled, reference-counted string; equal strings share one pointer.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* a_string);

    bool operator==(const BSFixedString& a_other) const { return data == a_other.data; }

    const char* data;  // 00
};

// An input event: a button, a stick, a mouse move.  src: RTTI; slot order from CommonLibF4
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool                 HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;  // 10: the user event name ("Activate", "Jump", ...)
};

extern uint32_t      DAT_145a65838;  // guard bits of the static below
extern BSFixedString DAT_145a65830;  // the static "Activate"
int  atexit_f(void (*a_func)());  // atexit
void QActivate_2_destroy_ActivateStr();                  // releases the static at exit

const BSFixedString& UserEvents_QQCTakeItem();  // another user event name (a static, like the one below)

// Handles the activate control.  src: RTTI
class ActivateHandler {
public:
    virtual bool ShouldHandleEvent(const InputEvent* a_event);

    uint64_t unk08;     // 08
    uint64_t unk10;     // 10
    bool     altEvent;  // 18 (reasoned)
};

bool ActivateHandler::ShouldHandleEvent(const InputEvent* a_event)
{
    if (!(DAT_145a65838 & 1)) {
        DAT_145a65838 |= 1;
        DAT_145a65830.BSFixedString::BSFixedString("Activate");
        atexit_f(QActivate_2_destroy_ActivateStr);
    }
    return a_event->QUserEvent() == DAT_145a65830 || (altEvent && a_event->QUserEvent() == UserEvents_QQCTakeItem());
}
}   // namespace f4m_140f4c5f0

// @f4 0x140f4c670
// AttackBlockHandler::ShouldHandleEvent   playercontrols.cpp:1061
namespace f4m_140f4c680 {
// AttackBlockHandler::ShouldHandleEvent: while the fighting controls are enabled (BSInputEnableManager_UserEventEnabled with 0x40 on
// DAT_1458d0780), whether an input event is the "SecondaryAttack" user event or the one UserEvents_QPrimaryAttack names.
// src: modding community (CommonLibF4: BSInputEventUser::ShouldHandleEvent is vtable slot 1; InputEvent::QUserEvent is
// slot 2); the string in the executable
//
// The game keeps the event name in a function-local static (`static const BSFixedString name("SecondaryAttack");`). It is written
// out here as the compiler builds it (a guard bit, the constructor, its release queued with atexit), because the
// checker can only bind the release routine by its address.

// A pooled, reference-counted string; equal strings share one pointer.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* a_string);

    bool operator==(const BSFixedString& a_other) const { return data == a_other.data; }

    const char* data;  // 00
};

// An input event: a button, a stick, a mouse move.  src: RTTI; slot order from CommonLibF4
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool                 HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;  // 10: the user event name ("SecondaryAttack", "Jump", ...)
};

extern uint32_t      DAT_145ad4318;  // guard bits of the static below
extern BSFixedString DAT_145ad4310;  // the static "SecondaryAttack"
int  atexit_f(void (*a_func)());  // atexit
void QSecondaryAttack_2_destroy_SecondaryAttackStr();                  // releases the static at exit

struct InputEnableManager_140f4c680 {
    bool BSInputEnableManager_UserEventEnabled(uint32_t a_controls);  // whether these controls are enabled (reasoned)
};

extern InputEnableManager_140f4c680* DAT_1458d0780;
const BSFixedString& UserEvents_QPrimaryAttack();  // another user event name (a static, like the one below)

// Handles the attack and block controls.  src: RTTI
class AttackBlockHandler {
public:
    virtual bool ShouldHandleEvent(const InputEvent* a_event);
};

bool AttackBlockHandler::ShouldHandleEvent(const InputEvent* a_event)
{
    if (DAT_1458d0780->BSInputEnableManager_UserEventEnabled(0x40)) {
        if (!(DAT_145ad4318 & 1)) {
            DAT_145ad4318 |= 1;
            DAT_145ad4310.BSFixedString::BSFixedString("SecondaryAttack");
            atexit_f(QSecondaryAttack_2_destroy_SecondaryAttackStr);
        }
        if (a_event->QUserEvent() == DAT_145ad4310 || a_event->QUserEvent() == UserEvents_QPrimaryAttack()) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140f4c680

// @f4 0x140f4c710
// AutoMoveHandler::ShouldHandleEvent   playercontrols.cpp:2123
namespace f4m_140f4c720 {
extern "C" void BSFixedString_ctor(void* self, const char* str);
extern "C" void atexit_f(void* self);

extern "C" uint32_t DAT_145ad42b8;
extern "C" uint64_t DAT_145ad42b0;
extern "C" uint8_t QAutoMove_2_destroy_AutoMoveStr_2;
extern "C" const char DAT_142d49090[];

struct FUN_140f4c720_Obj {
    virtual void unk00();
    virtual void unk08();
    virtual uint64_t* unk10();
};

extern "C" bool AutoMoveHandler_ShouldHandleEvent(void* param_rcx, FUN_140f4c720_Obj* self)
{
    if ((DAT_145ad42b8 & 1) == 0) {
        DAT_145ad42b8 |= 1;
        BSFixedString_ctor(&DAT_145ad42b0, DAT_142d49090);
        atexit_f(&QAutoMove_2_destroy_AutoMoveStr_2);
    }
    uint64_t* result = self->unk10();
    return *result == DAT_145ad42b0;
}
}   // namespace f4m_140f4c720

// @f4 0x140f4c770
// GrabRotationHandler::ShouldHandleEvent   playercontrols.cpp:1778
namespace f4m_140f4c780 {
// GrabRotationHandler::ShouldHandleEvent: while the player is holding something (the handle at +0xCE8 of the player,
// pPlayer, is set), whether an input event is "SecondaryAttack" or one of the two events UserEvents_QPrimaryAttack and
// UserEvents_QSprint name.
// src: modding community (CommonLibF4: BSInputEventUser::ShouldHandleEvent is vtable slot 1; InputEvent::QUserEvent is
// slot 2); the string in the executable
//
// The game keeps the event name in a function-local static (`static const BSFixedString name("SecondaryAttack");`). It is written
// out here as the compiler builds it (a guard bit, the constructor, its release queued with atexit), because the
// checker can only bind the release routine by its address.

// A pooled, reference-counted string; equal strings share one pointer.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* a_string);

    bool operator==(const BSFixedString& a_other) const { return data == a_other.data; }

    const char* data;  // 00
};

// An input event: a button, a stick, a mouse move.  src: RTTI; slot order from CommonLibF4
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool                 HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;  // 10: the user event name ("SecondaryAttack", "Jump", ...)
};

extern uint32_t      DAT_145ad4318;  // guard bits of the static below
extern BSFixedString DAT_145ad4310;  // the static "SecondaryAttack"
int  atexit_f(void (*a_func)());  // atexit
void QSecondaryAttack_2_destroy_SecondaryAttackStr();                  // releases the static at exit

// The player; only the handle of the object being grabbed is used here.  src: RTTI (PlayerCharacter)
struct PlayerCharacter_140f4c780 {
    uint64_t unk000;  // 000
    uint64_t unk008;  // 008
    uint64_t unk010;  // 010
    uint64_t unk018;  // 018
    uint64_t unk020;  // 020
    uint64_t unk028;  // 028
    uint64_t unk030;  // 030
    uint64_t unk038;  // 038
    uint64_t unk040;  // 040
    uint64_t unk048;  // 048
    uint64_t unk050;  // 050
    uint64_t unk058;  // 058
    uint64_t unk060;  // 060
    uint64_t unk068;  // 068
    uint64_t unk070;  // 070
    uint64_t unk078;  // 078
    uint64_t unk080;  // 080
    uint64_t unk088;  // 088
    uint64_t unk090;  // 090
    uint64_t unk098;  // 098
    uint64_t unk0A0;  // 0A0
    uint64_t unk0A8;  // 0A8
    uint64_t unk0B0;  // 0B0
    uint64_t unk0B8;  // 0B8
    uint64_t unk0C0;  // 0C0
    uint64_t unk0C8;  // 0C8
    uint64_t unk0D0;  // 0D0
    uint64_t unk0D8;  // 0D8
    uint64_t unk0E0;  // 0E0
    uint64_t unk0E8;  // 0E8
    uint64_t unk0F0;  // 0F0
    uint64_t unk0F8;  // 0F8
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
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t unk768;  // 768
    uint64_t unk770;  // 770
    uint64_t unk778;  // 778
    uint64_t unk780;  // 780
    uint64_t unk788;  // 788
    uint64_t unk790;  // 790
    uint64_t unk798;  // 798
    uint64_t unk7A0;  // 7A0
    uint64_t unk7A8;  // 7A8
    uint64_t unk7B0;  // 7B0
    uint64_t unk7B8;  // 7B8
    uint64_t unk7C0;  // 7C0
    uint64_t unk7C8;  // 7C8
    uint64_t unk7D0;  // 7D0
    uint64_t unk7D8;  // 7D8
    uint64_t unk7E0;  // 7E0
    uint64_t unk7E8;  // 7E8
    uint64_t unk7F0;  // 7F0
    uint64_t unk7F8;  // 7F8
    uint64_t unk800;  // 800
    uint64_t unk808;  // 808
    uint64_t unk810;  // 810
    uint64_t unk818;  // 818
    uint64_t unk820;  // 820
    uint64_t unk828;  // 828
    uint64_t unk830;  // 830
    uint64_t unk838;  // 838
    uint64_t unk840;  // 840
    uint64_t unk848;  // 848
    uint64_t unk850;  // 850
    uint64_t unk858;  // 858
    uint64_t unk860;  // 860
    uint64_t unk868;  // 868
    uint64_t unk870;  // 870
    uint64_t unk878;  // 878
    uint64_t unk880;  // 880
    uint64_t unk888;  // 888
    uint64_t unk890;  // 890
    uint64_t unk898;  // 898
    uint64_t unk8A0;  // 8A0
    uint64_t unk8A8;  // 8A8
    uint64_t unk8B0;  // 8B0
    uint64_t unk8B8;  // 8B8
    uint64_t unk8C0;  // 8C0
    uint64_t unk8C8;  // 8C8
    uint64_t unk8D0;  // 8D0
    uint64_t unk8D8;  // 8D8
    uint64_t unk8E0;  // 8E0
    uint64_t unk8E8;  // 8E8
    uint64_t unk8F0;  // 8F0
    uint64_t unk8F8;  // 8F8
    uint64_t unk900;  // 900
    uint64_t unk908;  // 908
    uint64_t unk910;  // 910
    uint64_t unk918;  // 918
    uint64_t unk920;  // 920
    uint64_t unk928;  // 928
    uint64_t unk930;  // 930
    uint64_t unk938;  // 938
    uint64_t unk940;  // 940
    uint64_t unk948;  // 948
    uint64_t unk950;  // 950
    uint64_t unk958;  // 958
    uint64_t unk960;  // 960
    uint64_t unk968;  // 968
    uint64_t unk970;  // 970
    uint64_t unk978;  // 978
    uint64_t unk980;  // 980
    uint64_t unk988;  // 988
    uint64_t unk990;  // 990
    uint64_t unk998;  // 998
    uint64_t unk9A0;  // 9A0
    uint64_t unk9A8;  // 9A8
    uint64_t unk9B0;  // 9B0
    uint64_t unk9B8;  // 9B8
    uint64_t unk9C0;  // 9C0
    uint64_t unk9C8;  // 9C8
    uint64_t unk9D0;  // 9D0
    uint64_t unk9D8;  // 9D8
    uint64_t unk9E0;  // 9E0
    uint64_t unk9E8;  // 9E8
    uint64_t unk9F0;  // 9F0
    uint64_t unk9F8;  // 9F8
    uint64_t unkA00;  // A00
    uint64_t unkA08;  // A08
    uint64_t unkA10;  // A10
    uint64_t unkA18;  // A18
    uint64_t unkA20;  // A20
    uint64_t unkA28;  // A28
    uint64_t unkA30;  // A30
    uint64_t unkA38;  // A38
    uint64_t unkA40;  // A40
    uint64_t unkA48;  // A48
    uint64_t unkA50;  // A50
    uint64_t unkA58;  // A58
    uint64_t unkA60;  // A60
    uint64_t unkA68;  // A68
    uint64_t unkA70;  // A70
    uint64_t unkA78;  // A78
    uint64_t unkA80;  // A80
    uint64_t unkA88;  // A88
    uint64_t unkA90;  // A90
    uint64_t unkA98;  // A98
    uint64_t unkAA0;  // AA0
    uint64_t unkAA8;  // AA8
    uint64_t unkAB0;  // AB0
    uint64_t unkAB8;  // AB8
    uint64_t unkAC0;  // AC0
    uint64_t unkAC8;  // AC8
    uint64_t unkAD0;  // AD0
    uint64_t unkAD8;  // AD8
    uint64_t unkAE0;  // AE0
    uint64_t unkAE8;  // AE8
    uint64_t unkAF0;  // AF0
    uint64_t unkAF8;  // AF8
    uint64_t unkB00;  // B00
    uint64_t unkB08;  // B08
    uint64_t unkB10;  // B10
    uint64_t unkB18;  // B18
    uint64_t unkB20;  // B20
    uint64_t unkB28;  // B28
    uint64_t unkB30;  // B30
    uint64_t unkB38;  // B38
    uint64_t unkB40;  // B40
    uint64_t unkB48;  // B48
    uint64_t unkB50;  // B50
    uint64_t unkB58;  // B58
    uint64_t unkB60;  // B60
    uint64_t unkB68;  // B68
    uint64_t unkB70;  // B70
    uint64_t unkB78;  // B78
    uint64_t unkB80;  // B80
    uint64_t unkB88;  // B88
    uint64_t unkB90;  // B90
    uint64_t unkB98;  // B98
    uint64_t unkBA0;  // BA0
    uint64_t unkBA8;  // BA8
    uint64_t unkBB0;  // BB0
    uint64_t unkBB8;  // BB8
    uint64_t unkBC0;  // BC0
    uint64_t unkBC8;  // BC8
    uint64_t unkBD0;  // BD0
    uint64_t unkBD8;  // BD8
    uint64_t unkBE0;  // BE0
    uint64_t unkBE8;  // BE8
    uint64_t unkBF0;  // BF0
    uint64_t unkBF8;  // BF8
    uint64_t unkC00;  // C00
    uint64_t unkC08;  // C08
    uint64_t unkC10;  // C10
    uint64_t unkC18;  // C18
    uint64_t unkC20;  // C20
    uint64_t unkC28;  // C28
    uint64_t unkC30;  // C30
    uint64_t unkC38;  // C38
    uint64_t unkC40;  // C40
    uint64_t unkC48;  // C48
    uint64_t unkC50;  // C50
    uint64_t unkC58;  // C58
    uint64_t unkC60;  // C60
    uint64_t unkC68;  // C68
    uint64_t unkC70;  // C70
    uint64_t unkC78;  // C78
    uint64_t unkC80;  // C80
    uint64_t unkC88;  // C88
    uint64_t unkC90;  // C90
    uint64_t unkC98;  // C98
    uint64_t unkCA0;  // CA0
    uint64_t unkCA8;  // CA8
    uint64_t unkCB0;  // CB0
    uint64_t unkCB8;  // CB8
    uint64_t unkCC0;  // CC0
    uint64_t unkCC8;  // CC8
    uint64_t unkCD0;  // CD0
    uint64_t unkCD8;  // CD8
    uint64_t unkCE0;  // CE0
    uint32_t grabbedHandle;  // CE8 (reasoned)
};

extern PlayerCharacter_140f4c780* pPlayer;  // the player
const BSFixedString& UserEvents_QPrimaryAttack();  // the "PrimaryAttack" user event name
const BSFixedString& UserEvents_QSprint();  // another user event name

// Handles turning a grabbed object.  src: RTTI
class GrabRotationHandler {
public:
    virtual bool ShouldHandleEvent(const InputEvent* a_event);
};

bool GrabRotationHandler::ShouldHandleEvent(const InputEvent* a_event)
{
    if (pPlayer->grabbedHandle) {
        if (!(DAT_145ad4318 & 1)) {
            DAT_145ad4318 |= 1;
            DAT_145ad4310.BSFixedString::BSFixedString("SecondaryAttack");
            atexit_f(QSecondaryAttack_2_destroy_SecondaryAttackStr);
        }
        if (a_event->QUserEvent() == DAT_145ad4310 || a_event->QUserEvent() == UserEvents_QPrimaryAttack() ||
            a_event->QUserEvent() == UserEvents_QSprint()) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140f4c780

// @f4 0x140f4c830
// JumpHandler::ShouldHandleEvent   playercontrols.cpp:2182
namespace f4m_140f4c840 {
// JumpHandler::ShouldHandleEvent: whether an input event is the "Jump" user event.
// src: modding community (CommonLibF4: BSInputEventUser::ShouldHandleEvent is vtable slot 1; InputEvent::QUserEvent is
// slot 2); the string in the executable
//
// The game keeps the event name in a function-local static (`static const BSFixedString look("Jump");`). It is written
// out here as the compiler builds it (a guard bit, the constructor, its release queued with atexit), because the
// checker can only bind the release routine by its address.

// A pooled, reference-counted string; equal strings share one pointer.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* a_string);

    bool operator==(const BSFixedString& a_other) const { return data == a_other.data; }

    const char* data;  // 00
};

// An input event: a button, a stick, a mouse move.  src: RTTI; slot order from CommonLibF4
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool                 HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;  // 10: the user event name ("Jump", "Jump", ...)
};

extern uint32_t      DAT_145a65848;  // guard bits of the static below
extern BSFixedString DAT_145a65840;  // the static "Jump"
int  atexit_f(void (*a_func)());  // atexit
void QJump_2_destroy_JumpStr();                  // releases the static at exit

// Handles one kind of player input.  src: RTTI
class JumpHandler {
public:
    virtual bool ShouldHandleEvent(const InputEvent* a_event);
};

bool JumpHandler::ShouldHandleEvent(const InputEvent* a_event)
{
    if (!(DAT_145a65848 & 1)) {
        DAT_145a65848 |= 1;
        DAT_145a65840.BSFixedString::BSFixedString("Jump");
        atexit_f(QJump_2_destroy_JumpStr);
    }
    return a_event->QUserEvent() == DAT_145a65840;
}
}   // namespace f4m_140f4c840

// @f4 0x140f4c890
// LookHandler::ShouldHandleEvent   playercontrols.cpp:935
namespace f4m_140f4c8a0 {
// LookHandler::ShouldHandleEvent: whether an input event is the "Look" user event.
// src: modding community (CommonLibF4: BSInputEventUser::ShouldHandleEvent is vtable slot 1; InputEvent::QUserEvent is
// slot 2); the string in the executable
//
// The game keeps the event name in a function-local static (`static const BSFixedString name("Look");`). It is written
// out here as the compiler builds it (a guard bit, the constructor, its release queued with atexit), because the
// checker can only bind the release routine by its address.

// A pooled, reference-counted string; equal strings share one pointer.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* a_string);

    bool operator==(const BSFixedString& a_other) const { return data == a_other.data; }

    const char* data;  // 00
};

// An input event: a button, a stick, a mouse move.  src: RTTI; slot order from CommonLibF4
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool                 HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;  // 10: the user event name ("Look", "Jump", ...)
};

extern uint32_t      DAT_145a591e8;  // guard bits of the static below
extern BSFixedString DAT_145a591e0;  // the static "Look"
int  atexit_f(void (*a_func)());  // atexit
void QLook_2_destroy_LookStr();                  // releases the static at exit

// Handles one kind of player input.  src: RTTI
class LookHandler {
public:
    virtual bool ShouldHandleEvent(const InputEvent* a_event);
};

bool LookHandler::ShouldHandleEvent(const InputEvent* a_event)
{
    if (!(DAT_145a591e8 & 1)) {
        DAT_145a591e8 |= 1;
        DAT_145a591e0.BSFixedString::BSFixedString("Look");
        atexit_f(QLook_2_destroy_LookStr);
    }
    return a_event->QUserEvent() == DAT_145a591e0;
}
}   // namespace f4m_140f4c8a0

// @f4 0x140f4c8f0
// MeleeThrowHandler::ShouldHandleEvent   playercontrols.cpp:2318
namespace f4m_140f4c900 {
// MeleeThrowHandler::ShouldHandleEvent: whether an input event is the "Melee" user event.
// src: modding community (CommonLibF4: BSInputEventUser::ShouldHandleEvent is vtable slot 1; InputEvent::QUserEvent is
// slot 2); the string in the executable
//
// The game keeps the event name in a function-local static (`static const BSFixedString look("Melee");`). It is written
// out here as the compiler builds it (a guard bit, the constructor, its release queued with atexit), because the
// checker can only bind the release routine by its address.

// A pooled, reference-counted string; equal strings share one pointer.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* a_string);

    bool operator==(const BSFixedString& a_other) const { return data == a_other.data; }

    const char* data;  // 00
};

// An input event: a button, a stick, a mouse move.  src: RTTI; slot order from CommonLibF4
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool                 HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;  // 10: the user event name ("Melee", "Jump", ...)
};

extern uint32_t      DAT_145ad42e8;  // guard bits of the static below
extern BSFixedString DAT_145ad42e0;  // the static "Melee"
int  atexit_f(void (*a_func)());  // atexit
void QMelee_2_destroy_MeleeStr();                  // releases the static at exit

// Handles one kind of player input.  src: RTTI
class MeleeThrowHandler {
public:
    virtual bool ShouldHandleEvent(const InputEvent* a_event);
};

bool MeleeThrowHandler::ShouldHandleEvent(const InputEvent* a_event)
{
    if (!(DAT_145ad42e8 & 1)) {
        DAT_145ad42e8 |= 1;
        DAT_145ad42e0.BSFixedString::BSFixedString("Melee");
        atexit_f(QMelee_2_destroy_MeleeStr);
    }
    return a_event->QUserEvent() == DAT_145ad42e0;
}
}   // namespace f4m_140f4c900

// @f4 0x140f4c950
// MovementHandler::ShouldHandleEvent   playercontrols.cpp:887
namespace f4m_140f4c960 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual Object2* vf2();
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
{
    void* m0; // +0x0
};

extern int DAT_145a591c8;
extern int DAT_145a591d8;
extern void* DAT_145a591c0;
extern void* DAT_145a591d0;
Object5* UserEvents_QMove(void*);
Object3* UserEvents_QStrafeLeft(void*);
Object4* UserEvents_QStrafeRight(void*);
void* BSFixedString_ctor(void*, const char*);
void* atexit_f(void (*)());
void QBack_2_destroy_BackStr();
void QForward_2_destroy_ForwardStr();

bool MovementHandler_ShouldHandleEvent(void* apArg1, Object* apArg2)
{
    if ((DAT_145a591d8 & 1) == 0)
    {
        DAT_145a591d8 = DAT_145a591d8 | 1;
        BSFixedString_ctor(&DAT_145a591d0, "Forward");
        atexit_f(QForward_2_destroy_ForwardStr);
    }
    Object2* result3 = (Object2*)apArg2->vf2();
    if ((void*)result3->m0 != (void*)DAT_145a591d0)
    {
        if ((DAT_145a591c8 & 1) == 0)
        {
            DAT_145a591c8 = DAT_145a591c8 | 1;
            BSFixedString_ctor(&DAT_145a591c0, "Back");
            atexit_f(QBack_2_destroy_BackStr);
        }
        Object2* result6 = (Object2*)apArg2->vf2();
        if ((void*)result6->m0 != (void*)DAT_145a591c0)
        {
            Object3* result7 = (Object3*)UserEvents_QStrafeLeft(DAT_145a591c0);
            Object2* result8 = (Object2*)apArg2->vf2();
            Object5* value14 = (Object5*)result7;
            if ((void*)result8->m0 != (void*)result7->m0)
            {
                Object4* result9 = (Object4*)UserEvents_QStrafeRight(result7->m0);
                Object2* result10 = (Object2*)apArg2->vf2();
                Object5* value13 = (Object5*)result9;
                if ((void*)result10->m0 != (void*)result9->m0)
                {
                    Object5* result11 = (Object5*)UserEvents_QMove(result9->m0);
                    Object2* result12 = (Object2*)apArg2->vf2();
                    if ((void*)result12->m0 != (void*)result11->m0)
                    {
                        return false;
                    }
                    value13 = result11;
                }
                value14 = value13;
            }
        }
    }
    return true;
}
}   // namespace f4m_140f4c960

// @f4 0x140f4ca60
// ReadyWeaponHandler::ShouldHandleEvent   playercontrols.cpp:1810
namespace f4m_140f4ca70 {
// ReadyWeaponHandler::ShouldHandleEvent: whether an input event is the "ReadyWeapon" user event.
// src: modding community (CommonLibF4: BSInputEventUser::ShouldHandleEvent is vtable slot 1; InputEvent::QUserEvent is
// slot 2); the string in the executable
//
// The game keeps the event name in a function-local static (`static const BSFixedString look("ReadyWeapon");`). It is written
// out here as the compiler builds it (a guard bit, the constructor, its release queued with atexit), because the
// checker can only bind the release routine by its address.

// A pooled, reference-counted string; equal strings share one pointer.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* a_string);

    bool operator==(const BSFixedString& a_other) const { return data == a_other.data; }

    const char* data;  // 00
};

// An input event: a button, a stick, a mouse move.  src: RTTI; slot order from CommonLibF4
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool                 HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;  // 10: the user event name ("ReadyWeapon", "Jump", ...)
};

extern uint32_t      DAT_145a65858;  // guard bits of the static below
extern BSFixedString DAT_145a65850;  // the static "ReadyWeapon"
int  atexit_f(void (*a_func)());  // atexit
void QReadyWeapon_2_destroy_ReadyWeaponStr();                  // releases the static at exit

// Handles one kind of player input.  src: RTTI
class ReadyWeaponHandler {
public:
    virtual bool ShouldHandleEvent(const InputEvent* a_event);
};

bool ReadyWeaponHandler::ShouldHandleEvent(const InputEvent* a_event)
{
    if (!(DAT_145a65858 & 1)) {
        DAT_145a65858 |= 1;
        DAT_145a65850.BSFixedString::BSFixedString("ReadyWeapon");
        atexit_f(QReadyWeapon_2_destroy_ReadyWeaponStr);
    }
    return a_event->QUserEvent() == DAT_145a65850;
}
}   // namespace f4m_140f4ca70

// @f4 0x140f4cac0
// RunHandler::ShouldHandleEvent   playercontrols.cpp:2159
namespace f4m_140f4cad0 {
// RunHandler::ShouldHandleEvent: whether an input event is the "Run" user event.
// src: modding community (CommonLibF4: BSInputEventUser::ShouldHandleEvent is vtable slot 1; InputEvent::QUserEvent is
// slot 2); the string in the executable
//
// The game keeps the event name in a function-local static (`static const BSFixedString name("Run");`). It is written
// out here as the compiler builds it (a guard bit, the constructor, its release queued with atexit), because the
// checker can only bind the release routine by its address.

// A pooled, reference-counted string; equal strings share one pointer.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* a_string);

    bool operator==(const BSFixedString& a_other) const { return data == a_other.data; }

    const char* data;  // 00
};

// An input event: a button, a stick, a mouse move.  src: RTTI; slot order from CommonLibF4
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool                 HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;  // 10: the user event name ("Run", "Jump", ...)
};

extern uint32_t      DAT_145ad4308;  // guard bits of the static below
extern BSFixedString DAT_145ad4300;  // the static "Run"
int  atexit_f(void (*a_func)());  // atexit
void QRun_2_destroy_RunStr();                  // releases the static at exit

// Handles one kind of player input.  src: RTTI
class RunHandler {
public:
    virtual bool ShouldHandleEvent(const InputEvent* a_event);
};

bool RunHandler::ShouldHandleEvent(const InputEvent* a_event)
{
    if (!(DAT_145ad4308 & 1)) {
        DAT_145ad4308 |= 1;
        DAT_145ad4300.BSFixedString::BSFixedString("Run");
        atexit_f(QRun_2_destroy_RunStr);
    }
    return a_event->QUserEvent() == DAT_145ad4300;
}
}   // namespace f4m_140f4cad0

// @f4 0x140f4cb20
// SneakHandler::ShouldHandleEvent   playercontrols.cpp:2213
namespace f4m_140f4cb30 {
extern const char DAT_142cb5548[];        // "Sneak"
extern unsigned __int64 DAT_145ad4320;    // the SneakStr handle
extern unsigned DAT_145ad4328;            // its one-time-initialization guard
extern unsigned __int64 DAT_1458ceb28;    // PlayerCamera singleton storage

void BSFixedString_ctor(__int64, __int64);     // BSFixedString::BSFixedString(const char*)  // src: PDB 1.10.155
void atexit_f(__int64);              // register an atexit callback
void QSneak_2_destroy_SneakStr();                     // dynamic atexit destructor for SneakStr  // src: PDB 1.10.155
bool PlayerCamera_QCameraEquals(unsigned __int64, int);// PlayerCamera::QCameraEquals  // src: PDB 1.10.155

// An eight-byte string handle holding one const char*. // src: CommonLibF4
struct BSFixedString
{
	const char* pData;
};

// The first three virtual slots of the input-event interface. // src: PDB 1.10.155
struct InputEvent
{
	virtual void slot00() = 0;
	virtual void slot01() = 0;
	virtual BSFixedString* QUserEvent() = 0;  // +0x10
};

// SneakHandler::ShouldHandleEvent  // src: PDB 1.10.155
bool SneakHandler_ShouldHandleEvent(void* self, InputEvent* apEvent)
{
	if ((DAT_145ad4328 & 1) == 0)
	{
		DAT_145ad4328 |= 1;
		BSFixedString_ctor((__int64)&DAT_145ad4320, (__int64)DAT_142cb5548);
		atexit_f((__int64)&QSneak_2_destroy_SneakStr);
	}
	return apEvent->QUserEvent()->pData == (const char*)DAT_145ad4320
		&& !PlayerCamera_QCameraEquals(DAT_1458ceb28, 12);
}
}   // namespace f4m_140f4cb30

// @f4 0x140f4cc50
// TogglePOVHandler::ShouldHandleEvent   playercontrols.cpp:2235
namespace f4m_140f4cc60 {
struct BSStringPool;

struct BSFixedString
{
  BSStringPool *pData;
};

struct InputEvent
{
  void *__vftable;
};

struct TogglePOVHandler
{
  bool ShouldHandleEvent(InputEvent *apEvent);  // src: PDB 1.10.155
};

extern const char DAT_142d07bd0[];
extern unsigned __int64 DAT_145a59220;
extern unsigned int DAT_145a59228;

extern void BSFixedString_ctor(void *aString, const void *aSource);
extern void atexit_f(void (*aFunc)());
extern void QTogglePOV_2_destroy_TogglePOVStr();

bool TogglePOVHandler::ShouldHandleEvent(InputEvent *apEvent)
{
  unsigned guard = DAT_145a59228;
  if ((guard & 1) == 0)
  {
    DAT_145a59228 = guard | 1;
    BSFixedString_ctor((void *)&DAT_145a59220, (const void *)DAT_142d07bd0);
    atexit_f(QTogglePOV_2_destroy_TogglePOVStr);
  }
  void **vtable = *(void ***)apEvent;
  const BSFixedString *pUserEvent = ((const BSFixedString *(*)(InputEvent *))(vtable[2]))(apEvent);
  return pUserEvent->pData == *(BSStringPool **)&DAT_145a59220;
}
}   // namespace f4m_140f4cc60

// @f4 0x140f4ccb0
// ToggleRunHandler::ShouldHandleEvent   playercontrols.cpp:2141
namespace f4m_140f4ccc0 {
// ToggleRunHandler::ShouldHandleEvent: whether an input event is the "ToggleAlwaysRun" user event.
// src: modding community (CommonLibF4: BSInputEventUser::ShouldHandleEvent is vtable slot 1; InputEvent::QUserEvent is
// slot 2); the string in the executable
//
// The game keeps the event name in a function-local static (`static const BSFixedString look("ToggleAlwaysRun");`). It is written
// out here as the compiler builds it (a guard bit, the constructor, its release queued with atexit), because the
// checker can only bind the release routine by its address.

// A pooled, reference-counted string; equal strings share one pointer.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* a_string);

    bool operator==(const BSFixedString& a_other) const { return data == a_other.data; }

    const char* data;  // 00
};

// An input event: a button, a stick, a mouse move.  src: RTTI; slot order from CommonLibF4
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool                 HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;  // 10: the user event name ("ToggleAlwaysRun", "Jump", ...)
};

extern uint32_t      DAT_145ad4348;  // guard bits of the static below
extern BSFixedString DAT_145ad4340;  // the static "ToggleAlwaysRun"
int  atexit_f(void (*a_func)());  // atexit
void QToggleAlwaysRun_2_destroy_ToggleAlwaysRunStr();                  // releases the static at exit

// Handles one kind of player input.  src: RTTI
class ToggleRunHandler {
public:
    virtual bool ShouldHandleEvent(const InputEvent* a_event);
};

bool ToggleRunHandler::ShouldHandleEvent(const InputEvent* a_event)
{
    if (!(DAT_145ad4348 & 1)) {
        DAT_145ad4348 |= 1;
        DAT_145ad4340.BSFixedString::BSFixedString("ToggleAlwaysRun");
        atexit_f(QToggleAlwaysRun_2_destroy_ToggleAlwaysRunStr);
    }
    return a_event->QUserEvent() == DAT_145ad4340;
}
}   // namespace f4m_140f4ccc0

// @f4 0x140f4cd10
// BSTEventSource<SpellAttack::Event>::UnregisterSink   bstevent.h:166
namespace f4m_140f4cd20 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_140f4cd20

// @f4 0x140f4d080
// AttackBlockHandler::UpdateHeldStateActive   playercontrols.cpp:1072
namespace f4m_140f4d090 {
struct TargetStruct_140f4d090
{
    uint8_t unk00[0x20];
    uint8_t unk20;
    uint8_t unk21[0x51];
};

extern "C" void AttackBlockHandler_UpdateHeldStateActive(TargetStruct_140f4d090* self)
{
    if (self->unk21[0x51] == 0 && self->unk21[0x52] == 0)
    {
        self->unk20 = 0;
    }
    else
    {
        self->unk20 = 1;
    }
}
}   // namespace f4m_140f4d090

// @f4 0x140f4d0a0
// MovementUtils::WrapEulerAngleVector   movementutils.h:156
namespace f4m_140f4d0b0 {
float fmodf(float, float);

extern float DAT_142c49ddc;
extern float DAT_142c49dd8;
extern float DAT_142c54430;

struct ObservedLayout1 {
    float field0;
    float field4;
    float field8;
};

float MovementUtils_WrapEulerAngleVector(ObservedLayout1* typed1)
{
    const float value61 = typed1->field0;
    const float value151 = DAT_142c49ddc;
    const float value371 = DAT_142c49dd8;
    const float value451 = DAT_142c54430;
    if (!(!(value61 > value371))) {
        const float callResult671 = fmodf((value61 - value151), value451);
        typed1->field0 = (callResult671 - value371);
    } else {
        if (!(value61 >= value151)) {
            const float callResult911 = fmodf((value61 - value151), value451);
            typed1->field0 = (callResult911 + value371);
        }
    }
    const float value1041 = typed1->field4;
    if (!(!(value1041 > value371))) {
        const float callResult1221 = fmodf((value1041 - value151), value451);
        typed1->field4 = (callResult1221 - value371);
    } else {
        if (!(value1041 >= value151)) {
            const float callResult1461 = fmodf((value1041 - value151), value451);
            typed1->field4 = (callResult1461 + value371);
        }
    }
    const float value1601 = typed1->field8;
    if (!(!(value1601 > value371))) {
        const float callResult1781 = fmodf((value1601 - value151), value451);
        typed1->field8 = (callResult1781 - value371);
        return (callResult1781 - value371);
    } else {
        if (!(value1601 >= value151)) {
            const float callResult2021 = fmodf((value1601 - value151), value451);
            typed1->field8 = (callResult2021 + value371);
            return (callResult2021 + value371);
        } else {
            return value1601;
        }
    }
}
}   // namespace f4m_140f4d0b0

// @f4 0x142ab0170
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab0180 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142ab0180

// @f4 0x142ab01a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab01b0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab01b0

// @f4 0x142ab01b0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142ab01c0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ab01c0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142ab01c0

// @f4 0x142ab0200
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab0210 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab0210

// @f4 0x142ab0210
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab0220 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab0220

// @f4 0x142ab0220
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142ab0230 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab0230

// @f4 0x142ab0230
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ab0240 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ab0240

// @f4 0x142ab0240
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab0250 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142ab0250

// @f4 0x142ab0250
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ab0260 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_6();

void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142ab0260

// @f4 0x142ab0260
// BSAttachTechniques::`dynamic initializer for 'AttachTechniqueM''   bsattachtechniques.h:86
namespace f4m_142ab0270 {
void atexit_f(void (*)());
void BSAttachTechniques_destroy_AttachTechniqueM();

void BSAttachTechniques_init_AttachTechniqueM()
{
    atexit_f(BSAttachTechniques_destroy_AttachTechniqueM);
}
}   // namespace f4m_142ab0270

// @f4 0x142ab0270
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab0280 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab0280

// @f4 0x142ab0290
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142ab02a0 {
extern float DEG_1_f;
extern float DEG_180_f;

// Derives one global setting from another at startup.
void init_DEG_180()
{
    DEG_180_f = DEG_1_f * 180.0f;
}
}   // namespace f4m_142ab02a0

// @f4 0x142ab02b0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab02c0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab02c0

// @f4 0x142ab02d0
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142ab02e0 {
extern float DEG_1_f;
extern float DEG_90_f;

// Derives one global setting from another at startup.
void init_DEG_90()
{
    DEG_90_f = DEG_1_f * 90.0f;
}
}   // namespace f4m_142ab02e0

// @f4 0x142ab02f0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab0300 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab0300

// @f4 0x142ab0370
// nsPlayerControls::`dynamic initializer for 'HandlerArrayLock''   playercontrols.cpp:184
namespace f4m_142ab0380 {
extern unsigned char nsPlayerControls_HandlerArrayLock[];
void BSReadWriteLock_ctor(void*);

void nsPlayerControls_init_HandlerArrayLock()
{
    BSReadWriteLock_ctor(nsPlayerControls_HandlerArrayLock);
}
}   // namespace f4m_142ab0380

// @f4 0x142ab0380
// nsPlayerControls::`dynamic initializer for 'HeldStateHandlerArrayLock''   playercontrols.cpp:185
namespace f4m_142ab0390 {
extern unsigned char nsPlayerControls_HeldStateHandlerArrayLock[];
void BSReadWriteLock_ctor(void*);

void nsPlayerControls_init_HeldStateHandlerArrayLock()
{
    BSReadWriteLock_ctor(nsPlayerControls_HeldStateHandlerArrayLock);
}
}   // namespace f4m_142ab0390

// @f4 0x142ab0400
// `dynamic initializer for 'bAlwaysRunByDefault_G''   playercontrols.cpp:93
namespace f4m_142ab0410 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_pCollection_2;   // the INIPrefSettingCollection singleton
extern Setting bAlwaysRunByDefault_G_f;   // INIPrefSetting "bAlwaysRunByDefault:Controls"
void SettingT_InitCollection_2();   // creates the INIPrefSettingCollection singleton on first use
void destroy_bAlwaysRunByDefault_G();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "bAlwaysRunByDefault:Controls": registers it with the INIPrefSettingCollection.
// src: STRING "bAlwaysRunByDefault:Controls" (the key of the setting at bAlwaysRunByDefault_G_f)
void InitINIPrefSetting_bAlwaysRunByDefault_Controls()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Add(&bAlwaysRunByDefault_G_f);
    etMemContextS = uiSaved;
    atexit_f(destroy_bAlwaysRunByDefault_G);
}
}   // namespace f4m_142ab0410

// @f4 0x142ab0660
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab0670 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab0670

// @f4 0x142ab07d0
// `dynamic initializer for 'fGamepadHeadingSensitivity_G''   playercontrols.cpp:97
namespace f4m_142ab07e0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1(void*);
};

extern Object* SettingT_pCollection_2;
extern __declspec(thread) int etMemContextS;
extern float DAT_14379a6a8;
extern float DAT_14379a6c0;
extern unsigned char fGamepadHeadingSensitivity_G_f[];
void SettingT_InitCollection_2(float);
void atexit_f(void (*)());
void destroy_fGamepadHeadingSensitivity_G();

void init_fGamepadHeadingSensitivity_G()
{
    DAT_14379a6c0 = DAT_14379a6a8;
    int value = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2(DAT_14379a6a8);
    SettingT_pCollection_2->vf1(fGamepadHeadingSensitivity_G_f);
    etMemContextS = value;
    atexit_f(destroy_fGamepadHeadingSensitivity_G);
}
}   // namespace f4m_142ab07e0

// @f4 0x142ab0e70
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab0e80 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab0e80

// @f4 0x142ab0e90
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ab0ea0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ab0ea0

// @f4 0x142ab12a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab12b0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab12b0

// @f4 0x142ab12c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab12d0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab12d0

// @f4 0x142ab1650
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab1660 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad42a4;
extern float DAT_145ad42a8;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145ad42a4 = fBS2HkScaleSC_f;
    DAT_145ad42a8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab1660

// @f4 0x142ab1680
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab1690 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad4294;
extern float DAT_145ad4298;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145ad4294 = fHk2BSScaleSC;
    DAT_145ad4298 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab1690

// @f4 0x142be57e0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be57f0 {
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
void DestroyNiPtrArray_142be57f0() {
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
}   // namespace f4m_142be57f0

// @f4 0x142be5840
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be5850 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be5850

// @f4 0x142be5850
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be5860 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be5860

// @f4 0x142be5860
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142be5870 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be5870

// @f4 0x142be5870
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142be5880 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142be5880

// @f4 0x142be5880
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be5890 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142be5890

// @f4 0x142be5890
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142be58a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142be58a0

// @f4 0x142be58a0
// BSAttachTechniques::`dynamic atexit destructor for 'AttachTechniqueM''
namespace f4m_142be58b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14379a588;
void BSTScatterTableBase_dtor(void *object);

void BSAttachTechniques_destroy_AttachTechniqueM() { BSTScatterTableBase_dtor(&DAT_14379a588); }
}   // namespace f4m_142be58b0

// @f4 0x142be58b0
// `UserEvents::QAutoMove'::`2'::`dynamic atexit destructor for 'AutoMoveStr''
namespace f4m_142be58c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad42b0;
void BSFixedString_dtor(void *object);

void QAutoMove_2_destroy_AutoMoveStr() { BSFixedString_dtor(&DAT_145ad42b0); }
}   // namespace f4m_142be58c0

// @f4 0x142be58c0
// `UserEvents::QDualAttack'::`2'::`dynamic atexit destructor for 'DualAttackStr''
namespace f4m_142be58d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad42c0;
void BSFixedString_dtor(void *object);

void QDualAttack_2_destroy_DualAttackStr_2() { BSFixedString_dtor(&DAT_145ad42c0); }
}   // namespace f4m_142be58d0

// @f4 0x142be5910
// `UserEvents::QForceRelease'::`2'::`dynamic atexit destructor for 'ForceReleaseStr''
namespace f4m_142be5920 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad42d0;
void BSFixedString_dtor(void *object);

void QForceRelease_2_destroy_ForceReleaseStr() { BSFixedString_dtor(&DAT_145ad42d0); }
}   // namespace f4m_142be5920

// @f4 0x142be5960
// `UserEvents::QMelee'::`2'::`dynamic atexit destructor for 'MeleeStr''
namespace f4m_142be5970 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad42e0;
void BSFixedString_dtor(void *object);

void QMelee_2_destroy_MeleeStr() { BSFixedString_dtor(&DAT_145ad42e0); }
}   // namespace f4m_142be5970

// @f4 0x142be5970
// `UserEvents::QPrimaryAttack'::`2'::`dynamic atexit destructor for 'PrimaryAttackStr''
namespace f4m_142be5980 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad42f0;
void BSFixedString_dtor(void *object);

void QPrimaryAttack_2_destroy_PrimaryAttackStr() { BSFixedString_dtor(&DAT_145ad42f0); }
}   // namespace f4m_142be5980

// @f4 0x142be5980
// `UserEvents::QRun'::`2'::`dynamic atexit destructor for 'RunStr''
namespace f4m_142be5990 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad4300;
void BSFixedString_dtor(void *object);

void QRun_2_destroy_RunStr() { BSFixedString_dtor(&DAT_145ad4300); }
}   // namespace f4m_142be5990

// @f4 0x142be5990
// `UserEvents::QSecondaryAttack'::`2'::`dynamic atexit destructor for 'SecondaryAttackStr''
namespace f4m_142be59a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad4310;
void BSFixedString_dtor(void *object);

void QSecondaryAttack_2_destroy_SecondaryAttackStr() { BSFixedString_dtor(&DAT_145ad4310); }
}   // namespace f4m_142be59a0

// @f4 0x142be59a0
// `UserEvents::QSneak'::`2'::`dynamic atexit destructor for 'SneakStr''
namespace f4m_142be59b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad4320;
void BSFixedString_dtor(void *object);

void QSneak_2_destroy_SneakStr() { BSFixedString_dtor(&DAT_145ad4320); }
}   // namespace f4m_142be59b0

// @f4 0x142be59b0
// `UserEvents::QSprint'::`2'::`dynamic atexit destructor for 'SprintStr''
namespace f4m_142be59c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad4330;
void BSFixedString_dtor(void *object);

void QSprint_2_destroy_SprintStr() { BSFixedString_dtor(&DAT_145ad4330); }
}   // namespace f4m_142be59c0

// @f4 0x142be59c0
// `UserEvents::QToggleAlwaysRun'::`2'::`dynamic atexit destructor for 'ToggleAlwaysRunStr''
namespace f4m_142be59d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad4340;
void BSFixedString_dtor(void *object);

void QToggleAlwaysRun_2_destroy_ToggleAlwaysRunStr() { BSFixedString_dtor(&DAT_145ad4340); }
}   // namespace f4m_142be59d0

// @f4 0x142be59d0
// `dynamic atexit destructor for 'bAlwaysRunByDefault_G''
namespace f4m_142be59e0 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INIPrefSettingCollection
{
public:
	virtual ~INIPrefSettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INIPrefSettingCollection* SettingT_pCollection_2;
extern void* bAlwaysRunByDefault_G_f;
extern unsigned char DAT_142c556f0[];
void SettingT_InitCollection_2();
void Setting_dtor(void* apSetting);

// src: STRING "bAlwaysRunByDefault:Controls" (the key of the setting at bAlwaysRunByDefault_G_f)
void DestroyINIPrefSetting_bAlwaysRunByDefault_Controls()
{
	bAlwaysRunByDefault_G_f = DAT_142c556f0;
	SettingT_InitCollection_2();
	SettingT_pCollection_2->Remove(reinterpret_cast<Setting*>(&bAlwaysRunByDefault_G_f));
	Setting_dtor(&bAlwaysRunByDefault_G_f);
}
}   // namespace f4m_142be59e0

// @f4 0x142be5ad0
// `SpellAttack::`anonymous namespace'::QEventSource'::`2'::`dynamic atexit destructor for 'evtSource''
namespace f4m_142be5ae0 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145ad4388;
extern ElementArray DAT_145ad4370;
extern ElementArray DAT_145ad4358;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void QEventSource_2_destroy_evtSource() {
    DestroyArray(&DAT_145ad4388);
    DestroyArray(&DAT_145ad4370);
    DestroyArray(&DAT_145ad4358);
}
}   // namespace f4m_142be5ae0

// @f4 0x142be5cc0
// `dynamic atexit destructor for 'fGamepadHeadingSensitivityDefault''
namespace f4m_142be5cd0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* fGamepadHeadingSensitivityDefault_f;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fGamepadHeadingSensitivityDefault:Controls" (the key of the setting at fGamepadHeadingSensitivityDefault_f)
void DestroyINISetting_fGamepadHeadingSensitivityDefault_Controls()
{
	fGamepadHeadingSensitivityDefault_f = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&fGamepadHeadingSensitivityDefault_f));
	Setting_dtor(&fGamepadHeadingSensitivityDefault_f);
}
}   // namespace f4m_142be5cd0

// @f4 0x142be5d00
// `dynamic atexit destructor for 'fGamepadHeadingSensitivity_G''
namespace f4m_142be5d10 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INIPrefSettingCollection
{
public:
	virtual ~INIPrefSettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INIPrefSettingCollection* SettingT_pCollection_2;
extern void* fGamepadHeadingSensitivity_G_f;
extern unsigned char DAT_142c556f0[];
void SettingT_InitCollection_2();
void Setting_dtor(void* apSetting);

// src: STRING "fGamepadHeadingSensitivity:Controls" (the key of the setting at fGamepadHeadingSensitivity_G_f)
void DestroyINIPrefSetting_fGamepadHeadingSensitivity_Controls()
{
	fGamepadHeadingSensitivity_G_f = DAT_142c556f0;
	SettingT_InitCollection_2();
	SettingT_pCollection_2->Remove(reinterpret_cast<Setting*>(&fGamepadHeadingSensitivity_G_f));
	Setting_dtor(&fGamepadHeadingSensitivity_G_f);
}
}   // namespace f4m_142be5d10

// @f4 0x142be6140
// `dynamic atexit destructor for 'fMouseHeadingSensitivity_G''
namespace f4m_142be6150 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INIPrefSettingCollection
{
public:
	virtual ~INIPrefSettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INIPrefSettingCollection* SettingT_pCollection_2;
extern void* fMouseHeadingSensitivity_G_f;
extern unsigned char DAT_142c556f0[];
void SettingT_InitCollection_2();
void Setting_dtor(void* apSetting);

// src: STRING "fMouseHeadingSensitivity:Controls" (the key of the setting at fMouseHeadingSensitivity_G_f)
void DestroyINIPrefSetting_fMouseHeadingSensitivity_Controls()
{
	fMouseHeadingSensitivity_G_f = DAT_142c556f0;
	SettingT_InitCollection_2();
	SettingT_pCollection_2->Remove(reinterpret_cast<Setting*>(&fMouseHeadingSensitivity_G_f));
	Setting_dtor(&fMouseHeadingSensitivity_G_f);
}
}   // namespace f4m_142be6150

// @f4 0x142be64c0
// `AttackBlockHandler::CheckForDualAttackInput'::`2'::`dynamic atexit destructor for 'strFirstButtonEvent''
namespace f4m_142be64d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad45c8;
void BSFixedString_dtor(void *object);

void CheckForDualAttackInput_2_destroy_strFirstButtonEvent() { BSFixedString_dtor(&DAT_145ad45c8); }
}   // namespace f4m_142be64d0

// @f4 0x142be64d0
// `PlayerControls::HandleMovementInput'::`30'::`dynamic atexit destructor for 'strReverseDirAnim''
namespace f4m_142be64e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strReverseDirAnim_f;
void BSFixedString_dtor(void *object);

void HandleMovementInput_30_destroy_strReverseDirAnim() { BSFixedString_dtor(&strReverseDirAnim_f); }
}   // namespace f4m_142be64e0
