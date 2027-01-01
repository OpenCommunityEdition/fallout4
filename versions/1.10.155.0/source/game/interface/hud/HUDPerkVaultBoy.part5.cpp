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
