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
