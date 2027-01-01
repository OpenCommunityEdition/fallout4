#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include <memory>
#include "MemoryManager.h"
#include <new>

// @f4 0x14126d4d0
// FaderMenu::~FaderMenu   fadermenu.cpp:83
namespace f4m_14126d4e0 {
uint64_t BSTValueEventSource_dtor(uint64_t);
uint64_t GameMenuBase_dtor(uint64_t);
class DispatchInterface14126d4e0_89 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface14126d4e0_73 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface14126d4e0_5d {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface14126d4e0_40 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char DAT_142d870d8[];
extern unsigned char DAT_142d87188[];

struct ObservedLayout1 {
    uint8_t unknown0[224];
    uint64_t fielde0;
    uint64_t fielde8;
    uint64_t fieldf0;
};

uint64_t FaderMenu_dtor(const ObservedLayout1* typed1)
{
    *reinterpret_cast<uint64_t*>((reinterpret_cast<uintptr_t>(typed1) + 0xf8) - 0xf8) = reinterpret_cast<uintptr_t>(DAT_142d870d8);
    *reinterpret_cast<uint64_t*>((reinterpret_cast<uintptr_t>(typed1) + 0xf8) - 0xe8) = reinterpret_cast<uintptr_t>(DAT_142d87188);
    BSTValueEventSource_dtor((reinterpret_cast<uintptr_t>(typed1) + 0xf8));
    const uint64_t value491 = typed1->fieldf0;
    if (!(value491 == 0)) {
        const uint64_t value611 = *reinterpret_cast<const uint64_t*>(value491);
        reinterpret_cast<DispatchInterface14126d4e0_40*>(value491)->Invoke();
    }
    const uint64_t value671 = typed1->fieldf0;
    if (!(value671 == 0)) {
        const uint32_t atomicValue791 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value671)->value));
        if (!(atomicValue791 != 0)) {
            const uint64_t value851 = *reinterpret_cast<const uint64_t*>(value671);
            reinterpret_cast<DispatchInterface14126d4e0_5d*>(value671)->Invoke(1);
        }
    }
    const uint64_t value951 = typed1->fielde8;
    if (!(value951 == 0)) {
        const uint64_t value1071 = *reinterpret_cast<const uint64_t*>(value951);
        reinterpret_cast<DispatchInterface14126d4e0_73*>(value951)->Invoke(1);
    }
    const uint64_t value1171 = typed1->fielde0;
    if (!(value1171 == 0)) {
        const uint64_t value1291 = *reinterpret_cast<const uint64_t*>(value1171);
        reinterpret_cast<DispatchInterface14126d4e0_89*>(value1171)->Invoke(1);
    }
    return GameMenuBase_dtor(reinterpret_cast<uintptr_t>(typed1));
}
}   // namespace f4m_14126d4e0

// @f4 0x14126d570
// FaderMenu::ProcessMessage   fadermenu.cpp:126
namespace f4m_14126d580 {
class BSGFxShaderFXTarget;

namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_DisplayObject = 10,
        VTC_TypeMask = 0x8f,
    };
    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound name)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, unsigned __int64 argCount,
            bool isDisplayObject);
    };
    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsUndefined() const { return GetType() == VT_Undefined; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool Invoke(const char* name, Value* result, const Value* args, unsigned __int64 argCount)
    {
        return pObjectInterface->Invoke(pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    void* pData;
    void* DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Show = 1,
    kMessage_Reshow = 2,
    kMessage_Hide = 3,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_Handled = 0,
    kMessageResult_Ignore = 1,
    kMessageResult_PassOn = 2,
};

class IUIMessageData;

// A message to a menu.  src: PC_PDB_2019 (class name and layout)
class UIMessage {
public:
    virtual ~UIMessage();
    virtual void Unknown08();
    // The message's data, if any.  src: PC_PDB_2019 (bound name)
    virtual IUIMessageData* QData();

    BSFixedString Menu;           // +08
    UI_MESSAGE_TYPE eType;        // +10
};

// The data of a UI message.  src: PC_PDB_2019 (class name)
class IUIMessageData : public UIMessage {
};

class BSString;

// A UI message's data of a string, a name and a value.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4 BSUIMessageData)
class BSUIMessageData : public IUIMessageData {
public:
    BSString* data;               // +18
    BSFixedString fixedData;      // +20
};

// What a fade is opened with.  src: PC_PDB_2019 (struct name); layout src: reasoned (the controls flag at +31)
struct FaderData : public IUIMessageData {
    uint8_t pad18[0x19];
    bool blockPlayerInput;        // +31
};

// The names of the game's UI events.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QClosingAllMenus();
}

// The player's controls.  src: PC_PDB_2019 (class name); layout src: reasoned (a flag at +251)
class PlayerControls {
public:
    uint8_t pad00[0x251];
    bool unknown251;              // +251
};
// The player controls singleton.  src: PC_PDB_2019 (PlayerControls* pinstanceS)
extern PlayerControls* DAT_1459da218;

// Whether a fade may be closed.  src: PC_PDB_2019 (bound name)
extern SettingT<INISettingCollection> bCloseMenu;

// What the fader shows.  src: PC_PDB_2019 (class name)
class FaderMenuDisplayState;

// An event source that keeps the last value it sent.  src: PC_PDB_2019 (class name); layout src: reasoned
template <class T>
class BSTValueEventSource {
public:
    virtual ~BSTValueEventSource();
    // src: PC_PDB_2019 (bound name)
    void ClearValueIfHasValue();
    uint8_t pad08[0x20];
};

// The callback a fade runs when it ends.  src: reasoned (the virtual destructor, the count at +8)
class FadeCallback {
public:
    virtual ~FadeCallback();
    volatile long refCount;           // +08
};

// A pointer that keeps its object alive with the object's own count.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    void reset()
    {
        T* object = pointer;
        if (object) {
            pointer = 0;
            if (_InterlockedDecrement(&object->refCount) == 0) {
                delete object;
            }
        }
    }
    T* pointer;
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: reasoned (the movie object at +20)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
    uint8_t pad40[0xa0];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The screen fade.  src: PC_PDB_2019 (class name and layout)
class FaderMenu : public GameMenuBase {
public:
    // Holds the fade's callback.  src: PC_PDB_2019 (class name)
    class FadeCallbackAccessor : public BSTSmartPointer<FadeCallback> {
    };

    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

protected:
    // src: PC_PDB_2019 (bound name)
    void InitFade(const FaderData& data, bool show);

public:
    std::unique_ptr<BSGFxShaderFXTarget> FadeRect_mc;               // +E0
    std::unique_ptr<BSGFxShaderFXTarget> LoadingIcon;               // +E8
    FadeCallbackAccessor m_FadeCallback;                            // +F0
    BSTValueEventSource<FaderMenuDisplayState> FaderDisplayState;   // +F8
    bool bFadeIsVisible;                                            // +120
    bool bFadeIsBlack;                                              // +121
    bool bFadeIsActive;                                             // +122
    bool bRemainVisible;                                            // +123
    bool bBlockPlayerInput;                                         // +124
};

// Handles a message to the fader: opening it (starts the fade, unless one runs, and may lock the player's controls),
// reopening it, and closing it (unless all menus close at once), which clears the fade and unlocks the controls.
// src: PC_PDB_2019 0x14126d580
UI_MESSAGE_RESULTS FaderMenu::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS result = kMessageResult_PassOn;
    switch (arMessage.eType) {
    case kMessage_Show:
        if (!menuObj.IsDisplayObject()) {
            result = kMessageResult_Ignore;
        } else if (arMessage.QData()) {
            const FaderData* data = static_cast<const FaderData*>(arMessage.QData());
            if (!bFadeIsActive) {
                InitFade(*data, true);
                result = kMessageResult_Handled;
            }
            bBlockPlayerInput = data->blockPlayerInput;
            if (bBlockPlayerInput) {
                DAT_1459da218->unknown251 = true;
            }
        }
        break;
    case kMessage_Reshow:
        if (bCloseMenu.uValue.b && arMessage.QData()) {
            InitFade(*static_cast<const FaderData*>(arMessage.QData()), false);
            result = kMessageResult_Handled;
        }
        break;
    case kMessage_Hide:
        if (!bCloseMenu.uValue.b
            || arMessage.QData() && static_cast<BSUIMessageData*>(arMessage.QData())->fixedData == InterfaceStrings::QClosingAllMenus()) {
            result = kMessageResult_Ignore;
            break;
        }
        FaderDisplayState.ClearValueIfHasValue();
        bFadeIsVisible = false;
        bFadeIsActive = false;
        m_FadeCallback.reset();
        result = kMessageResult_Handled;
        if (bBlockPlayerInput) {
            DAT_1459da218->unknown251 = false;
        }
        break;
    }
    return result;
}
}   // namespace f4m_14126d580

// @f4 0x14126d9a0
// FaderMenu::MapCodeObjectFunctions   fadermenu.cpp:88
namespace f4m_14126d9b0 {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void FaderMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "onFadeDone", 0);
}
}   // namespace f4m_14126d9b0

// @f4 0x14126daa0
// FaderMenu::FadeCallbackAccessor::~FadeCallbackAccessor   fadermenu.cpp:36
namespace f4m_14126dab0 {
// Reference-counted object (NiRefObject-style: virtual destructor first, count at +8).
class RefCounted_14126dab0
{
public:
    virtual ~RefCounted_14126dab0();
    virtual void Stop();

    uint32_t refCount;      // 0x08
};

template <class T>
class SmartPointer_14126dab0
{
public:
    ~SmartPointer_14126dab0() throw()
    {
        T* pointer = object;
        if (pointer && _InterlockedDecrement((long*)&pointer->refCount) == 0)
            delete pointer;
    }

    T* object;
};

// Owns a running object: stops it, then drops the reference.
class ObjectHandle_FUN_14126dab0
{
public:
    ~ObjectHandle_FUN_14126dab0() throw()
    {
        if (object.object)
            object.object->Stop();
    }

    SmartPointer_14126dab0<RefCounted_14126dab0> object;
};

void FaderMenu_FadeCallbackAccessor_dtor(ObjectHandle_FUN_14126dab0* handle)
{
    handle->~ObjectHandle_FUN_14126dab0();
}
}   // namespace f4m_14126dab0

// @f4 0x14126daf0
// FaderMenu::FadeCallbackAccessor::Set   fadermenu.cpp:42
namespace f4m_14126db00 {
struct RefCounted_14126db00 {
    virtual void FUN_0000(int flag);
    virtual void FUN_0008();
    volatile long refCount;
};

extern "C" void FaderMenu_FadeCallbackAccessor_Set(RefCounted_14126db00** self, RefCounted_14126db00** other)
{
    RefCounted_14126db00* old = *self;
    if (old != nullptr) {
        old->FUN_0008();
    }
    RefCounted_14126db00* src = *other;
    RefCounted_14126db00* cur = *self;
    if (src != cur) {
        if (src != nullptr) {
            _InterlockedIncrement(&src->refCount);
        }
        *self = src;
        if (cur != nullptr) {
            if (_InterlockedDecrement(&cur->refCount) == 0) {
                cur->FUN_0000(1);
            }
        }
    }
}
}   // namespace f4m_14126db00

// @f4 0x14126dea0
// <lambda_15a60b391e84b8ba41626d115c67f1b5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14126deb0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_15a60b39_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14126deb0

// @f4 0x14126df20
// <lambda_a305c0107b977d0d2e7470f553be1a54>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14126df30 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a305c010_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14126df30

// @f4 0x14126dfb0
// <lambda_9b56ccc8a694b702a3afb6c258603bb4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14126dfc0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14126dfc0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14126dfc0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14126dfc0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry14126dfc0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_9b56ccc8_op_call(void* context, Entry14126dfc0** item)
{
    EntryManager14126dfc0* manager = DAT_1438ccfd0;
    Entry14126dfc0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14126dfc0

// @f4 0x14126e000
// <lambda_9b56ccc8a694b702a3afb6c258603bb4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14126e010 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9b56ccc8(ManagedObject* const& object)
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
}   // namespace f4m_14126e010

// @f4 0x14126e080
// <lambda_1f88eee2161112cd0a686e447ffa7315>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14126e090 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_1f88eee2_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14126e090

// @f4 0x14126e0a0
// <lambda_1f88eee2161112cd0a686e447ffa7315>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14126e0b0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_1f88eee2(void* item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14126e0b0

// @f4 0x14126e0e0
// BSTGlobalEvent::Notify<FaderMenuDisplayState>   bstglobalevent.h:86
namespace f4m_14126e0f0 {
struct Manager14126e0f0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source14126e0f0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager14126e0f0* DAT_145a64368;
extern Source14126e0f0* DAT_1458cec18;
extern char DAT_145a64a20[];
Manager14126e0f0* BSTGlobalEvent_EventSource_ctor(void* storage, void* source);
void BSTEventSource_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify(void* item)
{
    Manager14126e0f0* manager = DAT_145a64368;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor(DAT_145a64a20, DAT_1458cec18->data);
        DAT_145a64368 = manager;
    }
    BSTEventSource_Notify(manager->items, item);
}
}   // namespace f4m_14126e0f0

// @f4 0x14126e250
// BSTValueEventSource<FaderMenuDisplayState>::BSTValueEventSource<FaderMenuDisplayState>   bstvalueevent.h:323
namespace f4m_14126e260 {
extern "C" void* DAT_142d870b8[];
extern "C" uint8_t* DAT_145a64358;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a64940[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_2(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_RegisterSink(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_BroadcastEvent(void* self);

struct LockFields_14126e260 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_14126e260() : owningThread(0), lockCount(0) {}
};

struct PadBase_14126e260 {
    uint8_t pad00[0x10];
    uint8_t flag;
    PadBase_14126e260() { flag = 0; }
};

struct EventSink_14126e260 {
    void* vtbl;
    EventSink_14126e260() { vtbl = DAT_142d870b8; }
};

struct EventSource_14126e260 : EventSink_14126e260, PadBase_14126e260 {
    uint8_t pad_mid[0x3];
    LockFields_14126e260 lock;
    EventSource_14126e260();
};

// Constructs the 7_BSTValueEventSource_VFaderMenuDisplayState_6B value event source and registers it with its manager.
// src: reasoned name
EventSource_14126e260::EventSource_14126e260()
{
    if (!DAT_145a64358) {
        DAT_145a64358 = BSTGlobalEvent_EventSource_ctor_2(DAT_145a64940, DAT_1458cec18 + 0x10);
    }
    BSTEventSource_RegisterSink(DAT_145a64358 + 0x10, this);
    BSTValueEventSource_BroadcastEvent(this);
}
}   // namespace f4m_14126e260

// @f4 0x14126e2c0
// TMenuFactory<FaderMenu,&g_pFaderMenuNameA>::TMenuFactory<FaderMenu,&g_pFaderMenuNameA>   tmenufactory.h:39
namespace f4m_14126e2d0 {
extern unsigned char g_pFaderMenuNameA_f[];
extern void* DAT_1458d0898;
extern unsigned char DAT_145a66dd0[];

void TMenuFactory_CreateMenu();
void* UI_ctor(void*);
void UI_RegisterMenu(void*, void*, void (*)(), void*);

void* TMenuFactory_ctor(void* object, void* object2)
{
    if (DAT_1458d0898 == 0) {
        DAT_1458d0898 = UI_ctor(DAT_145a66dd0);
    }
    UI_RegisterMenu(DAT_1458d0898, g_pFaderMenuNameA_f, TMenuFactory_CreateMenu, object2);
    return object;
}
}   // namespace f4m_14126e2d0

// @f4 0x14126e3d0
// BSTValueEventSource<FaderMenuDisplayState>::~BSTValueEventSource<FaderMenuDisplayState>   bstvalueevent.h:343
namespace f4m_14126e3e0 {
extern "C" void* DAT_142d870b8[];
extern "C" void* DAT_142d870a0[];
extern "C" uint8_t* DAT_145a64358;
extern "C" void BSTEventSource_UnregisterSink(void* mgr, void* sink);
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
extern "C" void BSTValueEventSource_BroadcastEvent(void* self);

struct AutoSpinLock_14126e3e0 {
    BSSpinLock* lock;
    AutoSpinLock_14126e3e0(BSSpinLock* l) : lock(l) {
        BSSpinLock_Lock(l, 0);
    }
    ~AutoSpinLock_14126e3e0() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct FlagWrap_14126e3e0 {
    uint8_t val;
    ~FlagWrap_14126e3e0() {
        if (val) val = 0;
    }
};

struct EventSink_14126e3e0 {
    void* vtbl;
    ~EventSink_14126e3e0() {
        vtbl = DAT_142d870a0;
    }
};

struct EventSource_14126e3e0 : EventSink_14126e3e0 {
    uint8_t pad08[0x10];
    FlagWrap_14126e3e0 flag28;
    uint8_t padMid[0x3];
    BSSpinLock lock;

    ~EventSource_14126e3e0();
};

// Unregisters and clears the VFaderMenuDisplayState value event source under spin-lock.
// src: reasoned name
EventSource_14126e3e0::~EventSource_14126e3e0()
{
    vtbl = DAT_142d870b8;
    if (DAT_145a64358) {
        BSTEventSource_UnregisterSink(DAT_145a64358 + 0x10, this);
    }
    {
        AutoSpinLock_14126e3e0 guard(&lock);
        if (flag28.val) flag28.val = 0;
        BSTValueEventSource_BroadcastEvent(this);
    }
}
}   // namespace f4m_14126e3e0

// @f4 0x14126e470
// BSTSmartPointer<IFadeDoneCallback,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:194
namespace f4m_14126e480 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted14126e480 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer14126e480 {
    RefCounted14126e480* object;

    SmartPointer14126e480* BSTSmartPointer_op_assign(const SmartPointer14126e480& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer14126e480* SmartPointer14126e480::BSTSmartPointer_op_assign(const SmartPointer14126e480& other)
{
    RefCounted14126e480* newObject = other.object;
    RefCounted14126e480* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_14126e480

// @f4 0x14126e4b0
// BSTSmartPointer<IFadeDoneCallback,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_14126e4c0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_op_assign_2(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (apObject != pOld)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_14126e4c0

// @f4 0x14126e570
// BSTEventSink<BSTValueRequestEvent<FaderMenuDisplayState> >::`scalar deleting destructor'
namespace f4m_14126e580 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class FaderMenuDisplayState;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VFaderMenuDisplayState@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<FaderMenuDisplayState>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<FaderMenuDisplayState>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<FaderMenuDisplayState>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<FaderMenuDisplayState>>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14126e580

// @f4 0x14126e5c0
// BSTValueEventSource<FaderMenuDisplayState>::`scalar deleting destructor'
namespace f4m_14126e5d0 {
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
}   // namespace f4m_14126e5d0

// @f4 0x14126e620
// FaderMenu::`scalar deleting destructor'
namespace f4m_14126e630 {
extern "C" void FaderMenu_dtor(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FaderMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::FaderMenu_scalar_deleting_destructor(unsigned int flag)
{
    FaderMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_14126e630

// @f4 0x14126e770
// BSTValueEventSource<FaderMenuDisplayState>::ClearValue   bstvalueevent.h:392
namespace f4m_14126e780 {
extern "C" {
    void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
    void BSTValueEventSource_BroadcastEvent(void* obj);
}

struct _LockGuard_14126e780 {
    BSSpinLock* lock;
    _LockGuard_14126e780(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(l, 0); }
    ~_LockGuard_14126e780() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct _Obj_14126e780 {
    uint8_t pad00[0x18];
    uint8_t flag;
    uint8_t pad_mid[0x3];
    BSSpinLock lock;

    // Acquires the object spinlock, clears dirty flag, and calls reset helper.
    // src: reasoned name
    void LockedReset_14126e780();
};

void _Obj_14126e780::LockedReset_14126e780() {
    _LockGuard_14126e780 guard(&lock);
    if (flag) {
        flag = 0;
    }
    BSTValueEventSource_BroadcastEvent(this);
}
}   // namespace f4m_14126e780

// @f4 0x14126e8f0
// BSTEventSource<FaderMenuDisplayState>::Notify   bstevent.h:207
namespace f4m_14126e900 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14126e900Functor {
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
        Unknown14126e900Functor functor;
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

class UnknownEvent14126e900;
class Unknown14126e900;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink14126e900 {
public:
    virtual ~UnknownSink14126e900();
    virtual int ProcessEvent(const UnknownEvent14126e900* event, Unknown14126e900* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown14126e900 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink14126e900*> sinks;
    BSTArray<UnknownSink14126e900*> pendingRegisters;
    BSTArray<UnknownSink14126e900*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent14126e900* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown14126e900::BSTEventSource_Notify(const UnknownEvent14126e900* event)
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
}   // namespace f4m_14126e900

// @f4 0x14126ecb0
// BSTEventSource<BSTValueRequestEvent<FaderMenuDisplayState> >::RegisterSink   bstevent.h:131
namespace f4m_14126ecc0 {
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
}   // namespace f4m_14126ecc0

// @f4 0x14126ef20
// BSTValueEventSource<FaderMenuDisplayState>::SetValueIfDifferent   bstvalueevent.h:353
namespace f4m_14126ef30 {
struct SpinLock;
void BSSpinLock_Lock(SpinLock* lock, uint32_t spinCount);

struct SpinLock
{
    uint32_t ownerThread;
    long recursionCount;

    void Leave()
    {
        const long count = recursionCount;
        if (count - 1 == 0)
        {
            ownerThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&recursionCount, 0, count);
        }
        else
        {
            _InterlockedDecrement(&recursionCount);
        }
    }
};

struct UpdateAccess
{
    SpinLock* lock;

    void Enter(SpinLock& target)
    {
        lock = &target;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
            lock->Leave();
    }
};

struct Rectangle
{
    float left;
    float top;
    float right;
    float bottom;
};

struct OptionalRectangle
{
    Rectangle bounds;
    bool valid;
};

struct Viewport
{
    virtual ~Viewport();
    OptionalRectangle rectangle;
    SpinLock lock;

    bool BSTValueEventSource_SetValueIfDifferent(const Rectangle& bounds);
};

bool BSTOptional_SetValueIfDifferent(OptionalRectangle* current, const Rectangle& bounds);
void BSTValueEventSource_BroadcastEvent(Viewport* viewport);

bool Viewport::BSTValueEventSource_SetValueIfDifferent(const Rectangle& bounds)
{
    UpdateAccess access;
    access.Enter(lock);

    const bool changed = BSTOptional_SetValueIfDifferent(&rectangle, bounds);
    if (changed)
        BSTValueEventSource_BroadcastEvent(this);

    access.Leave();
    return changed;
}
}   // namespace f4m_14126ef30

// @f4 0x14126efb0
// BSTEventSource<BSTValueRequestEvent<FaderMenuDisplayState> >::UnregisterSink   bstevent.h:166
namespace f4m_14126efc0 {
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
}   // namespace f4m_14126efc0

// @f4 0x142ac8850
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ac8860 {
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
}   // namespace f4m_142ac8860

// @f4 0x142ac8880
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ac8890 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ac8890

// @f4 0x142ac8890
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142ac88a0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ac88a0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142ac88a0

// @f4 0x142ac88e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ac88f0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ac88f0

// @f4 0x142ac88f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ac8900 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ac8900

// @f4 0x142ac8900
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ac8910 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ac8910

// @f4 0x142ac8970
// `dynamic initializer for 'g_FaderMenuFactory''   fadermenu.cpp:20
namespace f4m_142ac8980 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreateMenu();

uint64_t init_g_FaderMenuFactory()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    }

    return UI_RegisterMenu(DAT_1458d0898, "FaderMenu", (void*)&TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142ac8980

// @f4 0x142bf1780
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf1790 {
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
void DestroyNiPtrArray_142bf1790() {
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
}   // namespace f4m_142bf1790

// @f4 0x142bf17e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bf17f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bf17f0

// @f4 0x142bf17f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bf1800 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bf1800
