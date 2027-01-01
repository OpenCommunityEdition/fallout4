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
