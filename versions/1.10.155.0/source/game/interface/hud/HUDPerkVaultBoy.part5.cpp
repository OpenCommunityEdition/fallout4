#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <atomic>
#include "BSFixedString.h"

// @f4 0x140a764c0
// HUDPerkVaultBoy::HUDPerkVaultBoy   hudperkvaultboy.cpp:30
namespace f4m_140a764d0 {
struct MenuContext;
struct MovieView;
struct MenuDefinition;
struct MovieCallback;

struct MovieCallbackList
{
    MovieCallback** entries;
    uint32_t capacity;
    uint32_t count;
    uint32_t nextIndex;
};

extern const void* DAT_142d17c58[];
extern const void* DAT_142d17ca8[];

class ShowingPerkVaultBoyState
{
public:
    bool showing;
    bool hasValue;

    ShowingPerkVaultBoyState() : showing(false), hasValue(true) {}
};

template <class State>
struct BSTValueEventSource
{
    virtual ~BSTValueEventSource();
    State state;
    uint32_t ownerThread;
    uint32_t lockCount;

    typedef const volatile uint64_t LockSnapshot;
    typedef volatile uint32_t LockWord;

    BSTValueEventSource() : state()
    {
        static_cast<LockWord&>(ownerThread) = 0;
        static_cast<LockWord&>(lockCount) = 0;
        *reinterpret_cast<LockSnapshot*>(&ownerThread);
    }
};

typedef BSTValueEventSource<ShowingPerkVaultBoyState> ShowingPerkVaultBoyEvent;

struct PerkDisplayEventList
{
    void* entries;
    size_t capacity;
};

struct PerkDisplayEventSource
{
    void* dispatch;
    void* sourceState;
    PerkDisplayEventList listeners;
};

struct UIEventRegistry
{
    void* dispatch;
    void* registryState;
    void* events;
};

struct PerkDisplayAnimation
{
    void* dispatch;
    void* eventTarget;
    void* eventSource;
    void* requestSource;
    bool hasDisplayEvent;
    void* displayState;
    uint32_t ownerThread;
    uint32_t lockCount;
};

struct ShaderEffectState
{
    void* shaderTarget;
    void* foregroundColor;
    void* backgroundColor;
    void* highlightColor;
    void* shadowColor;
    void* effectContext;
    float opacity;
    uint32_t flags;
    void* filters;
    uint32_t filterCapacity;
    uint32_t filterCount;
    uint32_t nextFilter;
    void* shadedBackground;
};

struct HUDComponentState
{
    void* component;
    void* componentRoot;
    bool initialized;
    void* definition;
    void* stage;
    void* componentName;
    void* componentContext;
    float opacity;
    uint32_t flags;
    bool visible;
    bool updating;
    bool hidden;
};

struct HUDPerkVaultBoy
{
    const void* const* dispatch;
    void* menuName;
    MovieView* movie;
    void* menuParent;
    void* menuRoot;
    MovieCallbackList callbacks;
    void* callbackOwner;
    void* callbackContext;
    const void* const* eventSinkDispatch;
    ShaderEffectState shaderEffect;
    HUDComponentState component;
    ShowingPerkVaultBoyEvent showingEvent;
    PerkDisplayAnimation animation;
    bool animationPlaying;

    void HUDPerkVaultBoy_onLastFrame();
};

struct AnimationCallback
{
    void (HUDPerkVaultBoy::*method)();
    int32_t baseAdjustment;
};

struct InternedName
{
    const char* text;
};

extern UIEventRegistry* DAT_1458cec18;
extern PerkDisplayEventSource* DAT_145a65190;
extern PerkDisplayEventSource DAT_145a651b0;

MenuDefinition* nsHUDModes_QPerkVaultBoyModesA();
void HUDComponentBase_ctor(HUDPerkVaultBoy* menu, MenuContext* context, MovieView* movie, MenuDefinition* definition);
PerkDisplayEventSource* BSTGlobalEvent_EventSource_ctor(PerkDisplayEventSource* source, void** events);
void BSTEventSource_RegisterSink(PerkDisplayEventList* listeners, ShowingPerkVaultBoyEvent* showingEvent);
void BSTValueEventSource_BroadcastEvent(ShowingPerkVaultBoyEvent* showingEvent);
void BSTValueEventSink_ctor(PerkDisplayAnimation* animation);
InternedName* BSFixedStringCS_ctor(InternedName* name, const char* text);
void BSFixedStringCS_dtor(InternedName* name);
void UsesBSGFXFunctionHandler_AddFunction(MovieCallbackList* callbacks, HUDPerkVaultBoy* menu, AnimationCallback callback, InternedName* name);
void HUDComponentBase_DisableWidgetDisplay(HUDPerkVaultBoy* menu);

inline PerkDisplayEventSource* GetPerkDisplayEventSource()
{
    if (!DAT_145a65190)
    {
        DAT_145a65190 = BSTGlobalEvent_EventSource_ctor(&DAT_145a651b0, &DAT_1458cec18->events);
    }
    return DAT_145a65190;
}

HUDPerkVaultBoy* HUDPerkVaultBoy_ctor(HUDPerkVaultBoy* menu, MenuContext* context, MovieView* movie)
{
    HUDComponentBase_ctor(menu, context, movie, nsHUDModes_QPerkVaultBoyModesA());
    menu->dispatch = DAT_142d17c58;
    menu->eventSinkDispatch = DAT_142d17ca8;
    ShowingPerkVaultBoyEvent* showingEvent = &menu->showingEvent;
    showingEvent->BSTValueEventSource<ShowingPerkVaultBoyState>::BSTValueEventSource();
    BSTEventSource_RegisterSink(&GetPerkDisplayEventSource()->listeners, showingEvent);
    BSTValueEventSource_BroadcastEvent(showingEvent);
    BSTValueEventSink_ctor(&menu->animation);
    AnimationCallback callback = { &HUDPerkVaultBoy::HUDPerkVaultBoy_onLastFrame, 0 };
    menu->animationPlaying = false;
    InternedName name;
    UsesBSGFXFunctionHandler_AddFunction(&menu->callbacks, menu, callback, BSFixedStringCS_ctor(&name, "onLastFrame"));
    BSFixedStringCS_dtor(&name);
    HUDComponentBase_DisableWidgetDisplay(menu);
    return menu;
}
}   // namespace f4m_140a764d0

// @f4 0x140a76a10
// <lambda_bf0998803ff09ec4dd6abc6ed4a64ca5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a76a20 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_bf099880_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a76a20

// @f4 0x140a76a90
// <lambda_6f57ac2b9e970cc12610f53bb642fb2e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a76aa0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_6f57ac2b_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a76aa0

// @f4 0x140a76b20
// <lambda_70e9ece39e990dd794d46f4344491e6b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a76b30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_70e9ece3_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a76b30

// @f4 0x140a76b70
// <lambda_70e9ece39e990dd794d46f4344491e6b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a76b80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_70e9ece3(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a76b80

// @f4 0x140a76bf0
// <lambda_bb76c8ec3d847ffd0e9916803c80f3e6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a76c00 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_bb76c8ec_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a76c00

// @f4 0x140a76c10
// <lambda_bb76c8ec3d847ffd0e9916803c80f3e6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a76c20 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_bb76c8ec(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a76c20

// @f4 0x140a76c40
// BSTArray<std::unique_ptr<BSGFxFunctionBase,std::default_delete<BSGFxFunctionBase> >,BSTArrayHeapAllocator>::Add<BSTFunction<HUDPerkVaultBoy> *>   bstarray.inl:629
namespace f4m_140a76c50 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140a76c50

// @f4 0x140a76ed0
// Find<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> > *,BSTEventSink<BSTValueRequestEvent<HUD   bstarrayalg.h:197
namespace f4m_140a76ee0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a76ee0

// @f4 0x140a76f20
// Find<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> > *>   bstarrayalg.h:220
namespace f4m_140a76f30 {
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
}   // namespace f4m_140a76f30

// @f4 0x140a76f70
// Find<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState> > *,BSTEventSink<BSTValueRequestEvent<ShowingPerkVaul   bstarrayalg.h:197
namespace f4m_140a76f80 {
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
}   // namespace f4m_140a76f80

// @f4 0x140a76fc0
// Find<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState> > *>   bstarrayalg.h:220
namespace f4m_140a76fd0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a76fd0

// @f4 0x140a77010
// Find<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *,ArrayEqualFunctor<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *,BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *>,BSTArrayHeapAllocator,BSTEventSink<   bstarrayalg.h:197
namespace f4m_140a77020 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_5(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a77020

// @f4 0x140a77060
// Find<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *,BSTArrayHeapAllocator,BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *>   bstarrayalg.h:220
namespace f4m_140a77070 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_6(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a77070

// @f4 0x140a770b0
// Find<BSTEventSink<ShowingPerkVaultBoyState> *,ArrayEqualFunctor<BSTEventSink<ShowingPerkVaultBoyState> *,BSTEventSink<ShowingPerkVaultBoyState> *>,BSTArrayHeapAllocator,BSTEventSink<ShowingPerkVaultBo   bstarrayalg.h:197
namespace f4m_140a770c0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_7(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a770c0

// @f4 0x140a77100
// Find<BSTEventSink<ShowingPerkVaultBoyState> *,BSTArrayHeapAllocator,BSTEventSink<ShowingPerkVaultBoyState> *>   bstarrayalg.h:220
namespace f4m_140a77110 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_8(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a77110

// @f4 0x140a77150
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a77160 {
extern unsigned char DAT_145a65290[];
extern void* DAT_145a651a0;
void* BSTGlobalEvent_EventSource_ctor_2(void*, void*);

void BSTSingletonSDM_InitSDM(void* apArg1)
{
    if (DAT_145a651a0 == 0)
    {
        DAT_145a651a0 = BSTGlobalEvent_EventSource_ctor_2(DAT_145a65290, apArg1);
    }
}
}   // namespace f4m_140a77160

// @f4 0x140a77180
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a77190 {
extern unsigned char DAT_145a651b0[];
extern void* DAT_145a65190;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_2(void* apArg1)
{
    if (DAT_145a65190 == 0)
    {
        DAT_145a65190 = BSTGlobalEvent_EventSource_ctor(DAT_145a651b0, apArg1);
    }
}
}   // namespace f4m_140a77190

// @f4 0x140a771b0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a771c0 {
extern unsigned char DAT_145a65220[];
extern void* DAT_145a65198;
void* BSTGlobalEvent_EventSource_ctor_3(void*, void*);

void BSTSingletonSDM_InitSDM_3(void* apArg1)
{
    if (DAT_145a65198 == 0)
    {
        DAT_145a65198 = BSTGlobalEvent_EventSource_ctor_3(DAT_145a65220, apArg1);
    }
}
}   // namespace f4m_140a771c0

// @f4 0x140a771e0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a771f0 {
extern unsigned char DAT_145a65300[];
extern void* DAT_145a651a8;
void* BSTGlobalEvent_EventSource_ctor_4(void*, void*);

void BSTSingletonSDM_InitSDM_4(void* apArg1)
{
    if (DAT_145a651a8 == 0)
    {
        DAT_145a651a8 = BSTGlobalEvent_EventSource_ctor_4(DAT_145a65300, apArg1);
    }
}
}   // namespace f4m_140a771f0

// @f4 0x140a77210
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPe   bstsingleton.h:111
namespace f4m_140a77220 {
extern unsigned char DAT_145a65290[];
extern void* DAT_145a651a0;
void* BSTGlobalEvent_EventSource_ctor_2(void*, void*);

void BSTSingletonSDMBase_InitSDM(void* apArg1)
{
    if (DAT_145a651a0 == 0)
    {
        DAT_145a651a0 = BSTGlobalEvent_EventSource_ctor_2(DAT_145a65290, apArg1);
    }
}
}   // namespace f4m_140a77220

// @f4 0x140a77240
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerk   bstsingleton.h:111
namespace f4m_140a77250 {
extern unsigned char DAT_145a651b0[];
extern void* DAT_145a65190;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_2(void* apArg1)
{
    if (DAT_145a65190 == 0)
    {
        DAT_145a65190 = BSTGlobalEvent_EventSource_ctor(DAT_145a651b0, apArg1);
    }
}
}   // namespace f4m_140a77250

// @f4 0x140a77270
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent> > > >::InitSDM<BS   bstsingleton.h:111
namespace f4m_140a77280 {
extern unsigned char DAT_145a65220[];
extern void* DAT_145a65198;
void* BSTGlobalEvent_EventSource_ctor_3(void*, void*);

void BSTSingletonSDMBase_InitSDM_3(void* apArg1)
{
    if (DAT_145a65198 == 0)
    {
        DAT_145a65198 = BSTGlobalEvent_EventSource_ctor_3(DAT_145a65220, apArg1);
    }
}
}   // namespace f4m_140a77280

// @f4 0x140a772a0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState> > > >::InitSDM<BSTGlobalEvent   bstsingleton.h:111
namespace f4m_140a772b0 {
extern unsigned char DAT_145a65300[];
extern void* DAT_145a651a8;
void* BSTGlobalEvent_EventSource_ctor_4(void*, void*);

void BSTSingletonSDMBase_InitSDM_4(void* apArg1)
{
    if (DAT_145a651a8 == 0)
    {
        DAT_145a651a8 = BSTGlobalEvent_EventSource_ctor_4(DAT_145a65300, apArg1);
    }
}
}   // namespace f4m_140a772b0

// @f4 0x140a772d0
// BSGFxObject::InvokeT<char const *>   bsgfxobject.h:163
namespace f4m_140a772e0 {
uint64_t BSGFxObject_Invoke(uint64_t, uint64_t, uint32_t, uint64_t, uint32_t);
uint64_t Value_ObjectInterface_ObjectRelease(uint64_t, uint64_t, uint64_t);

void BSGFxObject_InvokeT(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint32_t value2;
        uint64_t value3;
    };
    LocalHelperState1 localState1;
    localState1.value3 = arg3;
    localState1.value1 = 0;
    localState1.value2 = 6;
    BSGFxObject_Invoke(arg1, arg2, 0, reinterpret_cast<uintptr_t>(&localState1), 1);
    const uint32_t value5 = localState1.value2;
    if ((static_cast<uint8_t>((value5 >> 6)) & 1) == 0) {
        return;
    }
    const uint64_t value6 = localState1.value3;
    const uint64_t value7 = localState1.value1;
    Value_ObjectInterface_ObjectRelease(value7, reinterpret_cast<uintptr_t>(&localState1), value6);
    return;
}
}   // namespace f4m_140a772e0

// @f4 0x140a77330
// IsInArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> > *,BSTEventSink<BSTValueRequestEven   bstarrayalg.h:305
namespace f4m_140a77340 {
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>*, BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent* a, const BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray& array, BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent*& key, BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a77340

// @f4 0x140a77390
// IsInArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> > *>   bstarrayalg.h:310
namespace f4m_140a773a0 {
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray& array, BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a773a0

// @f4 0x140a773f0
// IsInArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState> > *,BSTEventSink<BSTValueRequestEvent<ShowingPer   bstarrayalg.h:305
namespace f4m_140a77400 {
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState;  // BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>*, BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStateEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState* a, const BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray& array, BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState*& key, BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a77400

// @f4 0x140a77450
// IsInArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState> > *>   bstarrayalg.h:310
namespace f4m_140a77460 {
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState;  // BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray& array, BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a77460

// @f4 0x140a774b0
// IsInArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *,ArrayEqualFunctor<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *,BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *>,BSTArrayHeapAllocator,BSTEvent   bstarrayalg.h:305
namespace f4m_140a774c0 {
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>

// BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>*, BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>*>: tells whether two items are the same.
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEventEqualFunctor {
    bool operator()(const BSTEventSinkHUDPerkVaultBoySwfDisplayEvent* a, const BSTEventSinkHUDPerkVaultBoySwfDisplayEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkHUDPerkVaultBoySwfDisplayEventPtrArray& array, BSTEventSinkHUDPerkVaultBoySwfDisplayEvent*& key, BSTEventSinkHUDPerkVaultBoySwfDisplayEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkHUDPerkVaultBoySwfDisplayEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a774c0

// @f4 0x140a77510
// IsInArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *,BSTArrayHeapAllocator,BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *>   bstarrayalg.h:310
namespace f4m_140a77520 {
// Private type for IsInArray_f (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_f(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace f4m_140a77520

// @f4 0x140a77570
// IsInArray<BSTEventSink<ShowingPerkVaultBoyState> *,ArrayEqualFunctor<BSTEventSink<ShowingPerkVaultBoyState> *,BSTEventSink<ShowingPerkVaultBoyState> *>,BSTArrayHeapAllocator,BSTEventSink<ShowingPerkVa   bstarrayalg.h:305
namespace f4m_140a77580 {
struct BSTEventSinkShowingPerkVaultBoyState;  // BSTEventSink<ShowingPerkVaultBoyState>

// BSTArray<BSTEventSink<ShowingPerkVaultBoyState>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ShowingPerkVaultBoyState>*, BSTEventSink<ShowingPerkVaultBoyState>*>: tells whether two items are the same.
struct BSTEventSinkShowingPerkVaultBoyStateEqualFunctor {
    bool operator()(const BSTEventSinkShowingPerkVaultBoyState* a, const BSTEventSinkShowingPerkVaultBoyState* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkShowingPerkVaultBoyStatePtrArray& array, BSTEventSinkShowingPerkVaultBoyState*& key, BSTEventSinkShowingPerkVaultBoyStateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkShowingPerkVaultBoyState**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a77580

// @f4 0x140a775d0
// IsInArray<BSTEventSink<ShowingPerkVaultBoyState> *,BSTArrayHeapAllocator,BSTEventSink<ShowingPerkVaultBoyState> *>   bstarrayalg.h:310
namespace f4m_140a775e0 {
struct BSTEventSinkShowingPerkVaultBoyState;  // BSTEventSink<ShowingPerkVaultBoyState>

// BSTArray<BSTEventSink<ShowingPerkVaultBoyState>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkShowingPerkVaultBoyStatePtrArray& array, BSTEventSinkShowingPerkVaultBoyState*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkShowingPerkVaultBoyState**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a775e0

// @f4 0x140a77630
// BSTGlobalEvent::Notify<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >   bstglobalevent.h:86
namespace f4m_140a77640 {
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

extern Owner* DAT_145a651a0;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a65290;
Owner* BSTGlobalEvent_EventSource_ctor_2(Pool* pool, Part* part);
void BSTEventSource_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify(Item* item)
{
    if (!DAT_145a651a0)
        DAT_145a651a0 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a65290, &DAT_1458cec18->part);
    BSTEventSource_Notify(&DAT_145a651a0->part, item);
}
}   // namespace f4m_140a77640

// @f4 0x140a77680
// BSTGlobalEvent::Notify<ShowingPerkVaultBoyState>   bstglobalevent.h:86
namespace f4m_140a77690 {
struct Manager140a77690 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a77690 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a77690* DAT_145a651a8;
extern Source140a77690* DAT_1458cec18;
extern char DAT_145a65300[];
Manager140a77690* BSTGlobalEvent_EventSource_ctor_4(void* storage, void* source);
void BSTEventSource_Notify_2(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_2(void* item)
{
    Manager140a77690* manager = DAT_145a651a8;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_4(DAT_145a65300, DAT_1458cec18->data);
        DAT_145a651a8 = manager;
    }
    BSTEventSource_Notify_2(manager->items, item);
}
}   // namespace f4m_140a77690

// @f4 0x140a777b0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> > *,BSTArrayHeapAlloca   bstarray.inl:43
namespace f4m_140a777c0 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* array);
struct HeapArrayStorage
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// src: reasoned name; constructs the heap allocator and array count.
HeapArrayStorage* InitializeHeapArrayStorage(HeapArrayStorage* array)
{
    BSTArrayHeapAllocator_ctor(&array->allocator);
    BSTArrayBase_ctor(&array->base);
    return array;
}
}   // namespace f4m_140a777c0

// @f4 0x140a777d0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a777e0 {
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
}   // namespace f4m_140a777e0

// @f4 0x140a777f0
// BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a77800 {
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
}   // namespace f4m_140a77800

// @f4 0x140a77810
// BSTArray<BSTEventSink<ShowingPerkVaultBoyState> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<ShowingPerkVaultBoyState> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a77820 {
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
}   // namespace f4m_140a77820

// @f4 0x140a77890
// BSTEventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >::BSTEventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >   bstevent.h:126
namespace f4m_140a778a0 {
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
struct LockedLists140A778A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A778A0();
};

// Starts unlocked with empty lists.
LockedLists140A778A0::LockedLists140A778A0() : flag(false)
{
}
}   // namespace f4m_140a778a0

// @f4 0x140a77900
// BSTEventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState> >::BSTEventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState> >   bstevent.h:126
namespace f4m_140a77910 {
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
struct LockedLists140A77910 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A77910();
};

// Starts unlocked with empty lists.
LockedLists140A77910::LockedLists140A77910() : flag(false)
{
}
}   // namespace f4m_140a77910

// @f4 0x140a77970
// BSTEventSource<HUDPerkVaultBoySwfDisplayEvent>::BSTEventSource<HUDPerkVaultBoySwfDisplayEvent>   bstevent.h:126
namespace f4m_140a77980 {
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
struct LockedLists140A77980 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A77980();
};

// Starts unlocked with empty lists.
LockedLists140A77980::LockedLists140A77980() : flag(false)
{
}
}   // namespace f4m_140a77980

// @f4 0x140a779e0
// BSTEventSource<ShowingPerkVaultBoyState>::BSTEventSource<ShowingPerkVaultBoyState>   bstevent.h:126
namespace f4m_140a779f0 {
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
struct LockedLists140A779F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A779F0();
};

// Starts unlocked with empty lists.
LockedLists140A779F0::LockedLists140A779F0() : flag(false)
{
}
}   // namespace f4m_140a779f0

// @f4 0x140a77a50
// BSTFunction<HUDPerkVaultBoy>::BSTFunction<HUDPerkVaultBoy>   bsgfxfunctionhandler.h:88
namespace f4m_140a77a60 {
extern uint8_t DAT_142d17cc0[];
void BSGFxFunctionBase_ctor(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t *
BSTFunction_ctor(uint64_t *argument1,int64_t argument2,uint64_t *argument3,uint64_t argument4,
             uint64_t argument5)

{
  int64_t value1;
  
  value1 = argument2;
  if (argument2 != 0) {
    value1 = argument2 + 0x28;
  }
  BSGFxFunctionBase_ctor((uint64_t)(argument1),(uint64_t)(value1),(uint64_t)(argument4),(uint64_t)(argument5));
  *argument1 = (uint64_t)DAT_142d17cc0;
  argument1[4] = *argument3;
  argument1[5] = argument3[1];
  argument1[6] = argument2;
  return argument1;
}
}   // namespace f4m_140a77a60

// @f4 0x140a77ac0
// BSTOptional<HUDPerkVaultBoyData>::BSTOptional<HUDPerkVaultBoyData>   bstoptional.h:142
namespace f4m_140a77ad0 {
extern "C" void BSFixedString_ctor(void* self);

struct Cls_140a77ad0 {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13[5];
    uint8_t flag18;
};

extern "C" Cls_140a77ad0* BSTOptional_ctor(Cls_140a77ad0* self, Cls_140a77ad0* src)
{
    self->flag18 = 0;
    if (src->flag18 != 0) {
        BSFixedString_ctor(self);
        self->unk08 = src->unk08;
        self->unk10 = src->unk10;
        self->unk11 = src->unk11;
        self->unk12 = src->unk12;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        self->flag18 = 1;
    }
    return self;
}
}   // namespace f4m_140a77ad0

// @f4 0x140a77ce0
// BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>   bstvalueevent.h:192
namespace f4m_140a77cf0 {
// vtable of BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent> (src: RTTI)
extern const void* const DAT_142d17c40[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140a77cf0 {
    const void* const* vtable;
    SinkVtableSlot140a77cf0() : vtable(DAT_142d17c40) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140a77cf0 {
    bool value;
    SinkFlag140a77cf0() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140a77cf0 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140a77cf0() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent {
public: // members
    BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent();

    SinkVtableSlot140a77cf0 vtable;
    uint8_t value[24];
    SinkFlag140a77cf0 hasValue;
    uint8_t pad21[7];
    SinkFlag140a77cf0 pending;
    uint8_t pad29[7];
    SinkLock140a77cf0 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a65198;
extern char* DAT_145a651a0;
extern uint8_t DAT_145a65220[];
extern uint8_t DAT_145a65290[];
extern char* DAT_1458cec18;
char* BSTGlobalEvent_EventSource_ctor_3(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_2(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_RegisterSink_2(void* source, BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent* sink);
void BSTEventSource_Notify(void* source, BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent> (registers with the value event source)
BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent::BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent()
{
    char* source = DAT_145a65198;
    if (!source) {
        source = BSTGlobalEvent_EventSource_ctor_3(DAT_145a65220, DAT_1458cec18 + 0x10);
        DAT_145a65198 = source;
    }
    BSTEventSource_RegisterSink_2(source + 0x10, this);
    BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent* self = this;
    char* requests = DAT_145a651a0;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_2(DAT_145a65290, DAT_1458cec18 + 0x10);
        DAT_145a651a0 = requests;
    }
    BSTEventSource_Notify(requests + 0x10, &self);
}
}   // namespace f4m_140a77cf0

// @f4 0x140a78150
// HUDPerkVaultBoyData::HUDPerkVaultBoyData
namespace f4m_140a78160 {
// src: reasoned name. A string followed by plain fields.
struct NamedRecord8_3B {
    void* name;      // 00  string
    void* value;     // 08
    uint8_t flag0;   // 10
    uint8_t flag1;   // 11
    uint8_t flag2;   // 12
};

void BSFixedString_ctor(void* string, const void* other);  // copies the string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the string with
// 0x141b41d70 and the plain fields one by one; returns the copy.
NamedRecord8_3B* HUDPerkVaultBoyData_ctor(NamedRecord8_3B* record, const NamedRecord8_3B* other)
{
    BSFixedString_ctor(&record->name, &other->name);
    record->value = other->value;
    record->flag0 = other->flag0;
    record->flag1 = other->flag1;
    record->flag2 = other->flag2;
    return record;
}
}   // namespace f4m_140a78160

// @f4 0x140a781b0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> > *,BSTArrayHeapAlloc   bstarray.inl:155
namespace f4m_140a781c0 {
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a781c0

// @f4 0x140a781f0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a78200 {
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState;  // BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a78200

// @f4 0x140a78230
// BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a78240 {
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDPerkVaultBoySwfDisplayEventPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a78240

// @f4 0x140a78270
// BSTArray<BSTEventSink<ShowingPerkVaultBoyState> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<ShowingPerkVaultBoyState> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a78280 {
struct BSTEventSinkShowingPerkVaultBoyState;  // BSTEventSink<ShowingPerkVaultBoyState>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ShowingPerkVaultBoyState>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkShowingPerkVaultBoyStatePtrArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a78280

// @f4 0x140a78310
// BSTEventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >::~BSTEventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >
namespace f4m_140a78320 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a78320

// @f4 0x140a783b0
// BSTEventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState> >::~BSTEventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState> >
namespace f4m_140a783c0 {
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
void BSTEventSource_dtor_2(Object* object) {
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
}   // namespace f4m_140a783c0

// @f4 0x140a78450
// BSTEventSource<HUDPerkVaultBoySwfDisplayEvent>::~BSTEventSource<HUDPerkVaultBoySwfDisplayEvent>
namespace f4m_140a78460 {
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
void BSTEventSource_dtor_3(Object* object) {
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
}   // namespace f4m_140a78460

// @f4 0x140a784f0
// BSTEventSource<ShowingPerkVaultBoyState>::~BSTEventSource<ShowingPerkVaultBoyState>
namespace f4m_140a78500 {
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
void BSTEventSource_dtor_4(Object* object) {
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
}   // namespace f4m_140a78500

// @f4 0x140a785a0
// BSTOptional<HUDPerkVaultBoyData>::~BSTOptional<HUDPerkVaultBoyData>   bstoptional.h:178
namespace f4m_140a785b0 {
class NiAVObject {
public:
    uint8_t pad0[0x18];
    uint8_t unk18;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTOptional_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk18 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk18 = 0;
    }
}
}   // namespace f4m_140a785b0

// @f4 0x140a78680
// BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::~BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>   bstvalueevent.h:201
namespace f4m_140a78690 {
template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (HUDPerkVaultBoySwfDisplayEvent): the event, seen only as its 0x18 bytes.
class HUDPerkVaultBoySwfDisplayEvent {
public:
    char unk[0x18];
};

extern BSTValueEventSourceSingleton<HUDPerkVaultBoySwfDisplayEvent>* DAT_145a65198;  // the event's value source

void BSTEventSource_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source
void BSFixedString_dtor(HUDPerkVaultBoySwfDisplayEvent* value) throw();  // destroys the value

// src: reasoned name. Destroys a sink's kept value, when there is one, as it goes out of scope.
struct KeptValueRelease_HUDPerkVaultBoySwfDisplayEvent {
    ~KeptValueRelease_HUDPerkVaultBoySwfDisplayEvent()
    {
        if (*present) {
            BSFixedString_dtor(value);
            *present = false;
        }
    }

    HUDPerkVaultBoySwfDisplayEvent* value;
    bool* present;
};

// Takes the sink off the value source; the kept value is destroyed last.
template <>
inline BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::~BSTValueEventSink()
{
    KeptValueRelease_HUDPerkVaultBoySwfDisplayEvent release = { &value, &hasValue };
    if (DAT_145a65198) {
        BSTEventSource_UnregisterSink(DAT_145a65198->eventSource, this);
    }
}

// src: RTTI (BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>'s destructor, written out as a free function).
void BSTValueEventSink_dtor(BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>* sink)
{
    sink->BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::~BSTValueEventSink();
}
}   // namespace f4m_140a78690

// @f4 0x140a786e0
// BSTValueEventSource<ShowingPerkVaultBoyState>::~BSTValueEventSource<ShowingPerkVaultBoyState>   bstvalueevent.h:343
namespace f4m_140a786f0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (ShowingPerkVaultBoyState): the event; its value is one byte.
class ShowingPerkVaultBoyState {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<ShowingPerkVaultBoyState>>* DAT_145a65190;  // where requests come from

void BSTEventSource_UnregisterSink_2(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void BSTValueEventSource_BroadcastEvent(BSTValueEventSource<ShowingPerkVaultBoyState>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<ShowingPerkVaultBoyState>::~BSTValueEventSource()
{
    if (DAT_145a65190) {
        BSTEventSource_UnregisterSink_2(DAT_145a65190->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        BSTValueEventSource_BroadcastEvent(this);
    }
}

// src: RTTI (BSTValueEventSource<ShowingPerkVaultBoyState>'s destructor, written out as a free function).
void BSTValueEventSource_dtor(BSTValueEventSource<ShowingPerkVaultBoyState>* source)
{
    source->BSTValueEventSource<ShowingPerkVaultBoyState>::~BSTValueEventSource();
}
}   // namespace f4m_140a786f0

// @f4 0x140a78770
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >::~EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >
namespace f4m_140a78780 {
struct RegisteredObject140a78780 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a651a0;

void BSTGlobalEvent_EventSource_dtor(RegisteredObject140a78780* self)
{
    BSTEventSource_dtor(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a651a0 = nullptr;
}
}   // namespace f4m_140a78780

// @f4 0x140a787a0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState> >::~EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState> >
namespace f4m_140a787b0 {
struct RegisteredObject140a787b0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_2(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a65190;

void BSTGlobalEvent_EventSource_dtor_2(RegisteredObject140a787b0* self)
{
    BSTEventSource_dtor_2(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a65190 = nullptr;
}
}   // namespace f4m_140a787b0

// @f4 0x140a787d0
// BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>::~EventSource<HUDPerkVaultBoySwfDisplayEvent>
namespace f4m_140a787e0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a65198;

struct EventSource140a787e0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_3();
};
// BSTEventSource destructor.
void BSTEventSource_dtor_3(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a787e0::BSTGlobalEvent_EventSource_dtor_3()
{
    BSTEventSource_dtor_3(source);
    vftable = DAT_142c4b900;
    DAT_145a65198 = NULL;
}
}   // namespace f4m_140a787e0

// @f4 0x140a78800
// BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>::~EventSource<ShowingPerkVaultBoyState>
namespace f4m_140a78810 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a651a8;

struct EventSource140a78810 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_4();
};
// BSTEventSource destructor.
void BSTEventSource_dtor_4(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a78810::BSTGlobalEvent_EventSource_dtor_4()
{
    BSTEventSource_dtor_4(source);
    vftable = DAT_142c4b900;
    DAT_145a651a8 = NULL;
}
}   // namespace f4m_140a78810

// @f4 0x140a78830
// BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::BSTEventValueData::~BSTEventValueData
namespace f4m_140a78840 {
class NiAVObject {
public:
    uint8_t pad0[0x18];
    uint8_t unk18;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTValueEventSink_BSTEventValueData_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk18 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk18 = 0;
    }
}
}   // namespace f4m_140a78840

// @f4 0x140a78870
// BSTOptional<HUDPerkVaultBoyData>::operator=   bstoptional.h:200
namespace f4m_140a78880 {
// src: reasoned name. An optional value (0x18 bytes) with its flag at +0x18.
struct AssignedOptional18 {
    char value[0x18];  // 00
    bool present;        // 18
};

void BSTOptional_SetValue(AssignedOptional18* optional, const AssignedOptional18* other);  // takes the other's value
void BSFixedString_dtor(AssignedOptional18* optional);  // destroys the value

// src: reasoned name (one instance of an optional assignment template, written out). Takes the other's value when it
// has one; otherwise destroys ours and marks the optional empty. Returns it.
AssignedOptional18* BSTOptional_op_assign(AssignedOptional18* optional, const AssignedOptional18* other)
{
    if (other != optional) {
        if (other->present) {
            BSTOptional_SetValue(optional, other);
        } else if (optional->present) {
            BSFixedString_dtor(optional);
            optional->present = false;
        }
    }
    return optional;
}
}   // namespace f4m_140a78880

// @f4 0x140a788b0
// HUDPerkVaultBoyData::operator=
namespace f4m_140a788c0 {
// src: reasoned name. A string followed by plain fields.
struct NamedRecord8_3B {
    void* name;      // 00  string
    void* value;     // 08
    uint8_t flag0;   // 10
    uint8_t flag1;   // 11
    uint8_t flag2;   // 12
};

void BSFixedString_op_assign(void* string, const void* other);  // copies the string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the string with
// 0x141b41ed0 and the plain fields one by one; returns the copy.
NamedRecord8_3B* HUDPerkVaultBoyData_op_assign(NamedRecord8_3B* record, const NamedRecord8_3B* other)
{
    BSFixedString_op_assign(&record->name, &other->name);
    record->value = other->value;
    record->flag0 = other->flag0;
    record->flag1 = other->flag1;
    record->flag2 = other->flag2;
    return record;
}
}   // namespace f4m_140a788c0

// @f4 0x140a789e0
// BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState> >::`scalar deleting destructor'
namespace f4m_140a789f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d17bf8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTEventSink_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142d17bf8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a789f0

// @f4 0x140a78a30
// BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>::`scalar deleting destructor'
namespace f4m_140a78a40 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class HUDPerkVaultBoySwfDisplayEvent;

// src: RTTI (BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>::BSTEventSink_scalar_deleting_destructor_2(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a78a40

// @f4 0x140a78a80
// BSTFunction<HUDPerkVaultBoy>::`scalar deleting destructor'
namespace f4m_140a78a90 {
extern const void* const DAT_142d17cc0[];
void BSGFxFunctionBase_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTFunctionOfHUDPerkVaultBoy; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTFunctionOfHUDPerkVaultBoy(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d17cc0;
    BSGFxFunctionBase_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a78a90

// @f4 0x140a78b80
// BSTValueEventSource<ShowingPerkVaultBoyState>::`scalar deleting destructor'
namespace f4m_140a78b90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTValueEventSource_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTValueEventSource_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a78b90

// @f4 0x140a78be0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >::`scalar deleting destructor'
namespace f4m_140a78bf0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a651a0;

struct EventSource140a78bf0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a78bf0* BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a78bf0* EventSource140a78bf0::BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags)
{
    BSTEventSource_dtor(source);
    vftable = DAT_142c4b900;
    DAT_145a651a0 = NULL;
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
}   // namespace f4m_140a78bf0

// @f4 0x140a78c50
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState> >::`scalar deleting destructor'
namespace f4m_140a78c60 {
extern void* DAT_145a65190;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_2(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventShowingPerkVaultBoyState; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventShowingPerkVaultBoyState(void* object, uint32_t flags) {
    BSTEventSource_dtor_2(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65190 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a78c60

// @f4 0x140a78cc0
// BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>::`scalar deleting destructor'
namespace f4m_140a78cd0 {
extern void* DAT_145a65198;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_3(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfHUDPerkVaultBoySwfDisplayEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfHUDPerkVaultBoySwfDisplayEvent(void* object, uint32_t flags) {
    BSTEventSource_dtor_3(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65198 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a78cd0

// @f4 0x140a78d30
// BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>::`scalar deleting destructor'
namespace f4m_140a78d40 {
extern void* DAT_145a651a8;
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern char DAT_142c4b900;

void BSTEventSource_dtor_4(void* registration);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

struct KillSDMEventSink {
    void* vtable;
    uint64_t field_08;
    uint64_t registration;
};

// Deleting destructor: tears down the registration, clears the global
// instance pointer and frees the object when bit 0 of flags is set.
void* BSTGlobalEvent_EventSource_scalar_deleting_destructor_2(KillSDMEventSink* object, uint32_t flags)
{
    BSTEventSource_dtor_4(&object->registration);
    object->vtable = &DAT_142c4b900;
    DAT_145a651a8 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140a78d40

// @f4 0x140a78da0
// HUDPerkVaultBoy::`scalar deleting destructor'
namespace f4m_140a78db0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDPerkVaultBoy_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDPerkVaultBoy_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDPerkVaultBoy_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a78db0

// @f4 0x140a78e00
// HUDPerkVaultBoyData::`scalar deleting destructor'
namespace f4m_140a78e10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* HUDPerkVaultBoyData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a78e10

// @f4 0x140a78e60
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a78e70 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_2(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a78e70

// @f4 0x140a78ec0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a78ed0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a78ed0

// @f4 0x140a78f20
// BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a78f30 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_4(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a78f30

// @f4 0x140a78f80
// BSTArray<BSTEventSink<ShowingPerkVaultBoyState> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a78f90 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_5(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a78f90

// @f4 0x140a78fe0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a78ff0 {
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent*));
}
}   // namespace f4m_140a78ff0

// @f4 0x140a79020
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a79030 {
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState;  // BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState*));
}
}   // namespace f4m_140a79030

// @f4 0x140a79060
// BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a79070 {
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>

// BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDPerkVaultBoySwfDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDPerkVaultBoySwfDisplayEvent*));
}
}   // namespace f4m_140a79070

// @f4 0x140a790a0
// BSTArray<BSTEventSink<ShowingPerkVaultBoyState> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a790b0 {
struct BSTEventSinkShowingPerkVaultBoyState;  // BSTEventSink<ShowingPerkVaultBoyState>

// BSTArray<BSTEventSink<ShowingPerkVaultBoyState>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkShowingPerkVaultBoyStatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkShowingPerkVaultBoyState*));
}
}   // namespace f4m_140a790b0

// @f4 0x140a790e0
// BSTValueEventSource<ShowingPerkVaultBoyState>::BroadcastEvent   bstvalueevent.h:412
namespace f4m_140a790f0 {
struct Request {
    uint8_t value;
    uint8_t hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* DAT_145a651a8;
extern char DAT_145a65300;
extern char* DAT_1458cec18;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
Manager* BSTGlobalEvent_EventSource_ctor_4(void* table, char* name);
void BSTEventSource_Notify_2(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        uint32_t count = lock->lockCount;
        if (count - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void BSTValueEventSource_BroadcastEvent(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!DAT_145a651a8)
            DAT_145a651a8 = BSTGlobalEvent_EventSource_ctor_4(&DAT_145a65300, DAT_1458cec18 + 0x10);
        BSTEventSource_Notify_2(&DAT_145a651a8->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!DAT_145a651a8)
            DAT_145a651a8 = BSTGlobalEvent_EventSource_ctor_4(&DAT_145a65300, DAT_1458cec18 + 0x10);
        BSTEventSource_Notify_2(&DAT_145a651a8->registry, &request);
    }
    Release(lock);
}
}   // namespace f4m_140a790f0

// @f4 0x140a791b0
// BSTFunction<HUDPerkVaultBoy>::CallFlashFunction   bsgfxfunctionhandler.h:98
namespace f4m_140a791c0 {
struct VirtualTable_140a791c0
{
    void* unk00;   
    void* unk08;   
    void* unk10;   
    void* unk18;   
    void* unk20;   
    int32_t unk28;   
    void* unk30;   
};

void BSTFunction_CallFlashFunction(void* self)
{
    VirtualTable_140a791c0* vtable = static_cast<VirtualTable_140a791c0*>(self);
    void (*func)(void*) = static_cast<void (*)(void*)>(vtable->unk20);
    func(static_cast<char*>(vtable->unk30) + vtable->unk28);
}
}   // namespace f4m_140a791c0

// @f4 0x140a791c0
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a791d0 {
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a791d0

// @f4 0x140a791f0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a79200 {
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState;  // BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a79200

// @f4 0x140a79220
// BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a79230 {
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>

// BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDPerkVaultBoySwfDisplayEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a79230

// @f4 0x140a79250
// BSTArray<BSTEventSink<ShowingPerkVaultBoyState> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a79260 {
struct BSTEventSinkShowingPerkVaultBoyState;  // BSTEventSink<ShowingPerkVaultBoyState>

// BSTArray<BSTEventSink<ShowingPerkVaultBoyState>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkShowingPerkVaultBoyStatePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a79260

// @f4 0x140a79280
// BSTOptional<HUDPerkVaultBoyData>::ClearValue   bstoptional.h:187
namespace f4m_140a79290 {
class NiAVObject {
public:
    uint8_t pad0[0x18];
    uint8_t unk18;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTOptional_ClearValue(NiAVObject* apArg1)
{
    if (apArg1->unk18 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk18 = 0;
    }
}
}   // namespace f4m_140a79290

// @f4 0x140a792a0
// BSTValueEventSource<ShowingPerkVaultBoyState>::ClearValue   bstvalueevent.h:392
namespace f4m_140a792b0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x1-byte held value, its flag at
// +0x9 and the lock at +0xc.
struct ValueSourceFieldsF9LC {
    void* vtable;            // 00
    char value[0x1];        // 08
    bool present;            // 9
    char pada[0x2];     // a
    BSSpinLock lock;         // c
};

void BSTValueEventSource_BroadcastEvent(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_ClearValue(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_BroadcastEvent(source);
}
}   // namespace f4m_140a792b0

// @f4 0x140a79570
// BSTOptional<HUDPerkVaultBoyData>::DestructValue   bstoptional.h:368
namespace f4m_140a79580 {
// An object with a byte flag at +0x18.  src: reasoned name
struct Object {
    char unknown000[0x18];
    uint8_t flag;

    void BSTOptional_DestructValue();
};

void BSFixedString_dtor(Object* object);

// Runs the shared step, then sets the flag to 0.
void Object::BSTOptional_DestructValue()
{
    BSFixedString_dtor(this);
    flag = 0;
}
}   // namespace f4m_140a79580

// @f4 0x140a795b0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a795c0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent* g_145a651a0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventSingleton::KillSDM()
{
    if (g_145a651a0) {
        g_145a651a0->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent();
        g_145a651a0 = nullptr;
    }
}
}   // namespace f4m_140a795c0

// @f4 0x140a795e0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a795f0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyState {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyState();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyState* g_145a65190;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyStateSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyStateSingleton::KillSDM()
{
    if (g_145a65190) {
        g_145a65190->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyState();
        g_145a65190 = nullptr;
    }
}
}   // namespace f4m_140a795f0

// @f4 0x140a79610
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a79620 {
// BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEvent();
};

extern BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEvent* g_145a65198;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEventSingleton::KillSDM()
{
    if (g_145a65198) {
        g_145a65198->~BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEvent();
        g_145a65198 = nullptr;
    }
}
}   // namespace f4m_140a79620

// @f4 0x140a79640
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a79650 {
// BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingPerkVaultBoyState {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingPerkVaultBoyState();
};

extern BSTGlobalEvent_EventSourceShowingPerkVaultBoyState* g_145a651a8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceShowingPerkVaultBoyStateSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingPerkVaultBoyStateSingleton::KillSDM()
{
    if (g_145a651a8) {
        g_145a651a8->~BSTGlobalEvent_EventSourceShowingPerkVaultBoyState();
        g_145a651a8 = nullptr;
    }
}
}   // namespace f4m_140a79650

// @f4 0x140a79670
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPe   bstsingleton.h:128
namespace f4m_140a79680 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent* g_145a651a0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventSDMBase::KillSDM()
{
    if (g_145a651a0) {
        g_145a651a0->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent();
        g_145a651a0 = nullptr;
    }
}
}   // namespace f4m_140a79680

// @f4 0x140a796a0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerk   bstsingleton.h:128
namespace f4m_140a796b0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyState {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyState();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyState* g_145a65190;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyStateSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyStateSDMBase::KillSDM()
{
    if (g_145a65190) {
        g_145a65190->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingPerkVaultBoyState();
        g_145a65190 = nullptr;
    }
}
}   // namespace f4m_140a796b0

// @f4 0x140a796d0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a796e0 {
// BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEvent();
};

extern BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEvent* g_145a65198;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>>>>
struct BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEventSDMBase::KillSDM()
{
    if (g_145a65198) {
        g_145a65198->~BSTGlobalEvent_EventSourceHUDPerkVaultBoySwfDisplayEvent();
        g_145a65198 = nullptr;
    }
}
}   // namespace f4m_140a796e0

// @f4 0x140a79700
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a79710 {
// BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingPerkVaultBoyState {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingPerkVaultBoyState();
};

extern BSTGlobalEvent_EventSourceShowingPerkVaultBoyState* g_145a651a8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>>>>
struct BSTGlobalEvent_EventSourceShowingPerkVaultBoyStateSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingPerkVaultBoyStateSDMBase::KillSDM()
{
    if (g_145a651a8) {
        g_145a651a8->~BSTGlobalEvent_EventSourceShowingPerkVaultBoyState();
        g_145a651a8 = nullptr;
    }
}
}   // namespace f4m_140a79710

// @f4 0x140a79730
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a79740 {
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent*));
}
}   // namespace f4m_140a79740

// @f4 0x140a79760
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a79770 {
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState;  // BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState*));
}
}   // namespace f4m_140a79770

// @f4 0x140a79790
// BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a797a0 {
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>

// BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDPerkVaultBoySwfDisplayEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkHUDPerkVaultBoySwfDisplayEvent*));
}
}   // namespace f4m_140a797a0

// @f4 0x140a797c0
// BSTArray<BSTEventSink<ShowingPerkVaultBoyState> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a797d0 {
struct BSTEventSinkShowingPerkVaultBoyState;  // BSTEventSink<ShowingPerkVaultBoyState>

// BSTArray<BSTEventSink<ShowingPerkVaultBoyState>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkShowingPerkVaultBoyStatePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkShowingPerkVaultBoyState*));
}
}   // namespace f4m_140a797d0

// @f4 0x140a797f0
// BSTEventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >::Notify   bstevent.h:207
namespace f4m_140a79800 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a79800Functor {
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
        Unknown140a79800Functor functor;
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

class UnknownEvent140a79800;
class Unknown140a79800;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a79800 {
public:
    virtual ~UnknownSink140a79800();
    virtual int ProcessEvent(const UnknownEvent140a79800* event, Unknown140a79800* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a79800 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a79800*> sinks;
    BSTArray<UnknownSink140a79800*> pendingRegisters;
    BSTArray<UnknownSink140a79800*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140a79800* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a79800::BSTEventSource_Notify(const UnknownEvent140a79800* event)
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
}   // namespace f4m_140a79800

// @f4 0x140a79af0
// BSTEventSource<ShowingPerkVaultBoyState>::Notify   bstevent.h:207
namespace f4m_140a79b00 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a79b00Functor {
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
        Unknown140a79b00Functor functor;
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

class UnknownEvent140a79b00;
class Unknown140a79b00;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a79b00 {
public:
    virtual ~UnknownSink140a79b00();
    virtual int ProcessEvent(const UnknownEvent140a79b00* event, Unknown140a79b00* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a79b00 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a79b00*> sinks;
    BSTArray<UnknownSink140a79b00*> pendingRegisters;
    BSTArray<UnknownSink140a79b00*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent140a79b00* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a79b00::BSTEventSource_Notify_2(const UnknownEvent140a79b00* event)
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
}   // namespace f4m_140a79b00

// @f4 0x140a79e10
// BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140a79e20 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional event value whose first member is a BSFixedString, flag at +0x18.
struct OptionalStringValue18 {
    char value[0x18];  // 00
    bool present;      // 18
    char pad19[7];     // 19
};

// src: reasoned name. A value-event sink holding such a value, seen as its fields.
struct StringValueSinkFields {
    void* vtable;                 // 00
    OptionalStringValue18 value;  // 08
    bool changed;                 // 28
    char pad29[7];                // 29
    BSSpinLock lock;              // 30
};

void BSTOptional_SetValue(OptionalStringValue18* value, const OptionalStringValue18* other) throw();  // assigns a held value
void BSFixedString_dtor(void* string) throw();  // BSFixedString's destructor (releases the handle)

// src: reasoned name (one instance of the BSTValueEventSink<Event> template; which event is not recorded where it
// can be read). Under the lock, takes the value sent (or forgets the held one when the event has none) and marks
// it changed.
void BSTValueEventSink_OnEventReceived(StringValueSinkFields* sink, const OptionalStringValue18* event)
{
    BSAutoSpinLock locker(&sink->lock);
    OptionalStringValue18* held = &sink->value;
    if (event != held) {
        if (event->present) {
            BSTOptional_SetValue(held, event);
        } else if (held->present) {
            BSFixedString_dtor(held->value);
            held->present = false;
        }
    }
    sink->changed = true;
}
}   // namespace f4m_140a79e20

// @f4 0x140a79ea0
// BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140a79eb0 {
void BSTValueEventSink_OnEventReceived();

int BSTValueEventSink_ProcessEvent()
{
    BSTValueEventSink_OnEventReceived();
    return 0;
}
}   // namespace f4m_140a79eb0

// @f4 0x140a79eb0
// BSTValueEventSource<ShowingPerkVaultBoyState>::ProcessEvent   bstvalueevent.h:437
namespace f4m_140a79ec0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (ShowingPerkVaultBoyState): the event; its value is one byte.
class ShowingPerkVaultBoyState {
public:
    uint8_t value;
};

// src: RTTI (BSTValueEvent<Event>): a value event, carrying the value or saying there is none.
template <class Event>
class BSTValueEvent {
public:
    BSTValueEvent() : present(false) {}
    explicit BSTValueEvent(const Event& value) : value(value), present(true) {}

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. The sink that asked for the value, seen through its first two virtual slots (it is a
// BSTEventSink<BSTValueEvent<Event>>); the game keeps no unwind state across the call.
template <class Event>
class ValueEventReceiver {
public:
    virtual ~ValueEventReceiver();
    virtual uint32_t ProcessEvent(const BSTValueEvent<Event>& event, void* source) throw();

    // Hands the value to the sink that asked (no unwind state is kept across the call).
    static uint32_t Send(ValueEventReceiver* requester, const BSTValueEvent<Event>& event, void* source) throw()
    {
        return requester->ProcessEvent(event, source);
    }
};

// src: RTTI (slot 1 of BSTValueEventSource<ShowingPerkVaultBoyState>'s vtable, its ProcessEvent for value requests, written out as a
// free function). Under the lock, sends the current value (or "none") straight to the sink that asked; returns
// 0 (continue).
uint32_t BSTValueEventSource_ProcessEvent(BSTValueEventSource<ShowingPerkVaultBoyState>* source, const BSTValueRequestEvent<ShowingPerkVaultBoyState>* request)
{
    BSAutoSpinLock locker(&source->lock);
    ValueEventReceiver<ShowingPerkVaultBoyState>* requester = static_cast<ValueEventReceiver<ShowingPerkVaultBoyState>*>(request->requester);
    if (source->value.present) {
        ValueEventReceiver<ShowingPerkVaultBoyState>::Send(requester, BSTValueEvent<ShowingPerkVaultBoyState>(source->value.value), 0);
    } else {
        ValueEventReceiver<ShowingPerkVaultBoyState>::Send(requester, BSTValueEvent<ShowingPerkVaultBoyState>(), 0);
    }
    return 0;
}
}   // namespace f4m_140a79ec0

// @f4 0x140a79f50
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a79f60 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class HUDPerkVaultBoySwfDisplayEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_3(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent > >* g_145a651a0;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_3(this);
    if (g_145a651a0) {
        g_145a651a0->~EventSource();
        g_145a651a0 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a79f60

// @f4 0x140a79f90
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a79fa0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class ShowingPerkVaultBoyState;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_3(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState > >* g_145a65190;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_3(this);
    if (g_145a65190) {
        g_145a65190->~EventSource();
        g_145a65190 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a79fa0

// @f4 0x140a79fd0
// BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a79fe0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class HUDPerkVaultBoySwfDisplayEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_3(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent >* g_145a65198;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<HUDPerkVaultBoySwfDisplayEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_3(this);
    if (g_145a65198) {
        g_145a65198->~EventSource();
        g_145a65198 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a79fe0

// @f4 0x140a7a010
// BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a7a020 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class ShowingPerkVaultBoyState;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_3(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState >* g_145a651a8;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ShowingPerkVaultBoyState >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_3(this);
    if (g_145a651a8) {
        g_145a651a8->~EventSource();
        g_145a651a8 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a7a020

// @f4 0x140a7a230
// BSTEventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState> >::RegisterSink   bstevent.h:131
namespace f4m_140a7a240 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a7a240

// @f4 0x140a7a3e0
// BSTEventSource<HUDPerkVaultBoySwfDisplayEvent>::RegisterSink   bstevent.h:131
namespace f4m_140a7a3f0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_2(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a7a3f0

// @f4 0x140a7a590
// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a7a5a0 {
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
}   // namespace f4m_140a7a5a0

// @f4 0x140a7a5f0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a7a600 {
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
}   // namespace f4m_140a7a600

// @f4 0x140a7a650
// BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a7a660 {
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
}   // namespace f4m_140a7a660

// @f4 0x140a7a6b0
// BSTArray<BSTEventSink<ShowingPerkVaultBoyState> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a7a6c0 {
void BSTArray_RemoveFast_4(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140a7a6c0

// @f4 0x140a7a710
// BSTOptional<HUDPerkVaultBoyData>::SetValue   bstoptional.h:242
namespace f4m_140a7a720 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledFixedString {
    void* handle;  // 00
};

void BSFixedString_ctor(PooledFixedString* string, const PooledFixedString* other);  // BSFixedString's copy constructor
void BSFixedString_op_assign(PooledFixedString* string, const PooledFixedString* other);  // BSFixedString's assignment

// src: reasoned name. The value kept by the optional, as its members are copied.
struct SetValue_s0_88_110_111_112 {
    PooledFixedString field00;  // 00
    uint64_t field08;  // 08
    uint8_t field10;  // 10
    uint8_t field11;  // 11
    uint8_t field12;  // 12
    char unk13[0x5];
};

// Constructs the value in place from the other one, member by member.
inline void ConstructCopy(SetValue_s0_88_110_111_112* self, const SetValue_s0_88_110_111_112* other)
{
    BSFixedString_ctor(&self->field00, &other->field00);
    self->field08 = other->field08;
    self->field10 = other->field10;
    self->field11 = other->field11;
    self->field12 = other->field12;
}

// src: reasoned name. An optional value with its flag at +0x18.
struct Optional_SetValue_s0_88_110_111_112 {
    SetValue_s0_88_110_111_112 value;  // 00
    bool present;  // 18
};

// src: reasoned name (one instance of an optional template, written out). Assigns the value member by member when
// one is held; otherwise constructs it member by member and marks it held.
void BSTOptional_SetValue(Optional_SetValue_s0_88_110_111_112* optional, const SetValue_s0_88_110_111_112* value)
{
    if (optional->present) {
        BSFixedString_op_assign(&optional->value.field00, &value->field00);
        optional->value.field08 = value->field08;
        optional->value.field10 = value->field10;
        optional->value.field11 = value->field11;
        optional->value.field12 = value->field12;
    } else {
        ConstructCopy(&optional->value, value);
        optional->present = true;
    }
}
}   // namespace f4m_140a7a720

// @f4 0x140a7a790
// BSTValueEventSource<ShowingPerkVaultBoyState>::SetValue   bstvalueevent.h:367
namespace f4m_140a7a7a0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSource<Event> for a one-byte event, seen as its fields: the held value, its
// flag and the lock guarding them.
struct ValueSourceFields1 {
    void* vtable;      // 00
    uint8_t value;     // 08
    bool present;      // 09
    char pad0A[2];     // 0A
    BSSpinLock lock;   // 0C
};

void BSTValueEventSource_BroadcastEvent(ValueSourceFields1* source) throw();  // sends the new value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, stores the value (marking it held) and sends it to the sinks.
void BSTValueEventSource_SetValue(ValueSourceFields1* source, const uint8_t* value)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->value = *value;
    } else {
        source->value = *value;
        source->present = true;
    }
    BSTValueEventSource_BroadcastEvent(source);
}
}   // namespace f4m_140a7a7a0

// @f4 0x140a7a830
// BSTEventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState> >::UnregisterSink   bstevent.h:166
namespace f4m_140a7a840 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_2(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink_2(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_2(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_2(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a7a840

// @f4 0x140a7a9d0
// BSTEventSource<HUDPerkVaultBoySwfDisplayEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140a7a9e0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_3(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_3(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a7a9e0

// @f4 0x142a804a0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a804b0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a804b0

// @f4 0x142bca770
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bca780 {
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
void DestroyNiPtrArray_142bca780() {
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
}   // namespace f4m_142bca780
