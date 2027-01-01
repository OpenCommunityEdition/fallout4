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
