#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <memory>
#include <new>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <intrin.h>
#include <type_traits>

// @f4 0x140bb8770
// SPECIALMenu::SPECIALMenu   specialmenu.cpp:127
namespace f4m_140bb8780 {
namespace Scaleform {
// A counted pointer of Scaleform objects.  src: PC_PDB_2019 (class name)
template <class T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // How a movie fills its view.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
    enum ScaleModeType {
        kNoScale = 0,
        kShowAll = 1,
        kExactFit = 2,
        kNoBorder = 3,
    };
};
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    Value() : pObjectInterface(0), Type(0) {}
    void* pObjectInterface;
    uint32_t Type;
    void* pData;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The colours of the HUD.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
    kHUDColor3 = 3,
};
// The colours of a shaded background.  src: PC_PDB_2019 (enum name); values src: reasoned
enum BackgroundColorTypes {
    kBackgroundColor_Normal = 0,
    kBackgroundColor_HUD = 1,
};
// A colour.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class NiColor {
public:
    NiColor(float r, float g, float b) : r(r), g(g), b(b) {}
    float r;
    float g;
    float b;
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound names)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    void EnableShadedBackground(const NiColor& color, float alpha);
};

// A movie object the game holds.  src: PC_PDB_2019 (class name)
class BSGFxObject {
public:
    // Makes a T from the arguments and gives it to the pointer.  src: PC_PDB_2019 (bound names)
    template <class T, class A>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument);
    template <class T, class A, class B>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument1, B& argument2);
    // Makes a T, held through its base.  src: PC_PDB_2019 (bound name)
    template <class T, class Base, class A>
    static void make_unique_ptr(std::unique_ptr<Base>& pointer, A& argument);
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void push_back(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
    // Adds an item when there is room.  src: reasoned
    uint32_t Add(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != uint32_t(-1)) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
};

// A rectangle.  src: PC_PDB_2019 (struct name); layout src: modding community (CommonLibF4)
template <class T>
struct NiRect {
    T left;
    T right;
    T top;
    T bottom;
};

class UIMessage;
class IMenu;
class HUDModeType;

// Loads the menus' movies.  src: PC_PDB_2019 (class name)
class BSScaleformManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool LoadMovie(IMenu& menu, Scaleform::Ptr<Scaleform::GFx::Movie>& movie, const char* name, const char* rootPath,
        Scaleform::GFx::Movie::ScaleModeType scaleMode, float backgroundAlpha);
};
// The Scaleform manager singleton.  src: PC_PDB_2019 (BSScaleformManager* pinstanceS)
extern BSScaleformManager* DAT_1458de410;

// What a message to a menu asks.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Update = 0,
    kMessage_Show = 1,
    kMessage_Reshow = 2,
    kMessage_Hide = 3,
};
// The queue of messages to the menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
// The UI message queue.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* DAT_1458d0ac8;

// The alpha of the shaded objects.  src: reasoned
extern float DAT_142c48d60;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    uint8_t pad08[8];
};
// An object that takes input events.  src: PC_PDB_2019 (class name)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    bool inputEventHandlingEnabled;
};
// A menu.  src: PC_PDB_2019 (class name, bases and field names)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value MenuObj;                         // +20
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;        // +40
    BSFixedString CustomRendererName;                      // +48
    BSFixedString MenuName;                                // +50
    unsigned int uiMenuFlags;                              // +58
    uint8_t pad5C[8];
    unsigned char ucDepthPriority;                         // +64
    uint8_t pad65[3];
    unsigned int eInputContext;                            // +68
    uint8_t pad6C[4];
};
// A menu with shader-effect objects and a button bar.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    GameMenuBase();
    void SetUpButtonBar(BSGFxShaderFXTarget& buttonBar, const char* name, HUDColorTypes colorType);
    void SetMenuHUDMode(const HUDModeType& mode);

public:
    // src: PC_PDB_2019 (bound name)
    void SetViewportRect(const NiRect<float>& rect);

    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;    // +70
    std::unique_ptr<BSGFxShaderFXTarget> filterHolder;     // +88  src: modding community (CommonLibF4)
    uint8_t pad90[0x50];
};

// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// A mode of the HUD.  src: PC_PDB_2019 (class name)
namespace HUDMode {
    // src: PC_PDB_2019 (bound name)
    const HUDModeType& QSpecialMode();
}
// SendHUDMessage::PopHudMode  // src: PC_PDB_2019 0x140ae1ff0 (the Buffout 4 PDB calls it PushHudMode)
void SendHUDMessage_PushHudMode(const HUDModeType& mode);

// The events the player's input sends.  src: PC_PDB_2019 (namespace name)
namespace UserEvents {
    // The input contexts.  src: PC_PDB_2019 (enum name); value src: reasoned
    enum INPUT_CONTEXT_ID {
        kContext_Menu = 3,
    };
}
// The map of the game's controls.  src: PC_PDB_2019 (class name)
class ControlMap {
public:
    // src: PC_PDB_2019 (bound name)
    void PushInputContext(UserEvents::INPUT_CONTEXT_ID context);
};
// The control map.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* DAT_1459da210;

// A handle to a playing sound.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
struct BSSoundHandle {
    BSSoundHandle() : soundID(0xffffffff), assumeSuccess(false), state(0) {}
    uint32_t soundID;
    bool assumeSuccess;
    int8_t state;
};

// `anonymous namespace'::LoadValidChars  // src: PC_PDB_2019 0x140bba600 (the characters a name may use)
void LoadValidChars_f();

// The menu that sets the player's S.P.E.C.I.A.L. and name.  src: PC_PDB_2019 (class name and field names)
class SPECIALMenu : public GameMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    SPECIALMenu(const UIMessage& arMessage);
    virtual ~SPECIALMenu();

    bool bVirtualKeyboardPendingEvt;                              // +E0
    Scaleform::GFx::Value DataArray;                              // +E8
    BSSoundHandle hPerkSound;                                     // +108
    std::unique_ptr<BSGFxShaderFXTarget> pBackgroundBrackets_mc;  // +110
};

// Builds the S.P.E.C.I.A.L. menu: its input context and movie, the shaded filter holder and background, the button
// bar, the HUD mode and a viewport with a 5% margin; then loads the characters a name may use.
// src: PC_PDB_2019 0x140bb8780
SPECIALMenu::SPECIALMenu(const UIMessage&)
    : bVirtualKeyboardPendingEvt(false)
{
    uiMenuFlags |= 0x84184a9;
    DAT_1459da210->PushInputContext(UserEvents::kContext_Menu);
    DAT_1458de410->LoadMovie(*this, pUIMovie, "SPECIALMenu", "root1.Menu_mc", Scaleform::GFx::Movie::kNoBorder, 0.0f);
    BSGFxObject::make_unique_ptr(filterHolder, *pUIMovie.pObject, "root1.Menu_mc");
    filterHolder->CreateAndSetFiltersToHUD(kGameplayHUDColor, DAT_142c48d60);
    shaderFXObjects.push_back(filterHolder.get());
    BSGFxObject::make_unique_ptr(pBackgroundBrackets_mc, *filterHolder, "Background_mc");
    pBackgroundBrackets_mc->EnableShadedBackground(kBackgroundColor_HUD, DAT_142c48d60);
    shaderFXObjects.push_back(pBackgroundBrackets_mc.get());
    SetUpButtonBar(*filterHolder, "ButtonHintBar_mc", kGameplayHUDColor);
    SendHUDMessage_PushHudMode(HUDMode::QSpecialMode());
    NiRect<float> viewport = { 0.05f, 0.95f, 0.05f, 0.95f };
    SetViewportRect(viewport);
    LoadValidChars_f();
}
}   // namespace f4m_140bb8780

// @f4 0x140bb8990
// SPECIALMenu::~SPECIALMenu   specialmenu.cpp:154
namespace f4m_140bb89a0 {
struct EventSource;
extern EventSource* DAT_1459da210;
void ControlMap_PopInputContext(EventSource* source, uint32_t type);
struct MenuTimer;
void BSSoundHandle_Stop(MenuTimer* timer);
struct UIManager;
UIManager* HUDMode_QSpecialMode();
void SendHUDMessage_PopHudMode(UIManager* manager);
struct ScaleformTexture;
void Value_ObjectInterface_ObjectRelease(void* data, ScaleformTexture* texture, void* allocator);
class IMenu;
void GameMenuBase_dtor(IMenu* menu);

struct ScaleformTexture {
    bool IsManaged() const { return (flags >> 6) & 1; }
    __forceinline void Clear() {
        if (IsManaged()) {
            Value_ObjectInterface_ObjectRelease(data, this, allocator);
            data = 0;
        }
        flags = 0;
    }
    __forceinline ~ScaleformTexture() { Clear(); }

    void* data;
    uint32_t flags;
    uint32_t unk0c;
    void* allocator;
    uint64_t unk18;
};

class OwnedObject {
public:
    virtual ~OwnedObject();
};

struct OwnedPointer {
    __forceinline ~OwnedPointer() {
        if (object) {
            delete object;
        }
    }

    OwnedObject* object;
};

class __declspec(novtable) SWFToCodeFunctionHandler {
public:
    __forceinline virtual ~SWFToCodeFunctionHandler() {}

    uint64_t unk08;
};

class __declspec(novtable) BSInputEventUser {
public:
    __forceinline virtual ~BSInputEventUser() {}

    uint64_t unk18;
};

class __declspec(novtable) IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    __forceinline virtual ~IMenu() { GameMenuBase_dtor(this); }
    virtual void OnMenuStart();

    uint8_t unk20[0xc8];
};

class __declspec(novtable) GameMenuBase : public IMenu {
public:
    __forceinline virtual ~GameMenuBase() {}
    virtual void UpdateButtons();
};

class SPECIALMenu : public GameMenuBase {
public:
    __forceinline virtual ~SPECIALMenu() {
        ControlMap_PopInputContext(DAT_1459da210, 3);
        BSSoundHandle_Stop(reinterpret_cast<MenuTimer*>(&timer));
        SendHUDMessage_PopHudMode(HUDMode_QSpecialMode());
        texture.Clear();
    }

    ScaleformTexture texture;
    uint64_t timer;
    OwnedPointer owned;
};

// src: RTTI (SPECIALMenu dtor body, non-deleting)
void SPECIALMenu_dtor(SPECIALMenu* menu) {
    menu->SPECIALMenu::~SPECIALMenu();
}
}   // namespace f4m_140bb89a0

// @f4 0x140bb9250
// SPECIALMenu::OnVirtualKeyboardCancel   specialmenu.cpp:214
namespace f4m_140bb9260 {
// src: PC_PDB_2019 0x140bb9260 (SPECIALMenu::OnVirtualKeyboardCancel, Game/Interface/Menus/SPECIALMenu.cpp)
// Tells the menu movie to cancel the name edit, passing the player's current name.

namespace Scaleform {
namespace GFx {

// src: PC_PDB_2019 (Scaleform::GFx::Value, reduced)
class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // src: PC_PDB_2019 (Scaleform::GFx::Value::ObjectInterface)
    class ObjectInterface
    {
    public:
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs,
                    bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    Value& operator=(const char* ps)
    {
        SetString(ps);
        return *this;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    void SetString(const char* ps)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_String;
        mValue.pString = ps;
    }
    bool Invoke(const char* name, const Value* pargs, unsigned __int64 nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, 0, name, pargs, nargs, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;   // 00
    unsigned Type;                       // 08
    union
    {
        const char* pString;
        void* pData;
    } mValue;                            // 10
    unsigned __int64 DataAux;            // 18
};

}   // namespace GFx
}   // namespace Scaleform

// src: PC_PDB_2019 (TESFullName)
class TESFullName
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual const char* GetFullName() const;   // slot 8
};

// src: PC_PDB_2019 (TESNPC, reduced to its TESFullName part)
class TESNPC
{
public:
    TESFullName* AsFullName() { return reinterpret_cast<TESFullName*>(reinterpret_cast<char*>(this) + 0x120); }
};

// src: PC_PDB_2019 (Actor)
class Actor
{
public:
    TESNPC* GetNPC() const;
};

extern Actor* pPlayer;   // PlayerCharacter singleton

// src: PC_PDB_2019 (IMenu / GameMenuBase, reduced)
class GameMenuBase
{
public:
    void* vtable;                         // 00
    char unk08[0x18];                     // 08
    Scaleform::GFx::Value menuObj;        // 20
};

// src: PC_PDB_2019 (SPECIALMenu)
class SPECIALMenu : public GameMenuBase
{
public:
    void OnVirtualKeyboardCancel();
};

void SPECIALMenu::OnVirtualKeyboardCancel()
{
    if (pPlayer->GetNPC()->AsFullName()->GetFullName())
    {
        Scaleform::GFx::Value argsA;
        argsA = pPlayer->GetNPC()->AsFullName()->GetFullName();
        menuObj.Invoke("CancelVirtualKeyboardNameEdit", &argsA, 1);
    }
}
}   // namespace f4m_140bb9260

// @f4 0x140bba200
// SPECIALMenu::ConfirmReset   specialmenu.cpp:506
namespace f4m_140bba210 {
class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace Scaleform { namespace GFx {

class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0,
        VT_DisplayObject = 10,
        VT_TypeMask = 0x8f,
        VT_ManagedBit = 0x40
    };

    class ObjectInterface
    {
    public:
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }

    bool IsManagedValue() const { return (static_cast<uint8_t>(Type >> 6) & 1) != 0; }
    bool IsDisplayObject() const { return (Type & VT_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }

    bool GetMember(const char* name, Value* pval) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    union ValueUnion
    {
        double NValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    ObjectInterface* pObjectInterface;
    unsigned int Type;
    ValueUnion mValue;
    size_t DataAux;
};

} }

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    unsigned int uiRefCount;
};

class IMessageBoxCallback : public BSIntrusiveRefCounted
{
public:
    virtual ~IMessageBoxCallback();
    virtual void operator()(unsigned char buttonIndex) = 0;

    void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    void operator delete(void* memory);
};

enum WARNING_TYPES
{
};

class MessageMenuManager
{
public:
    void Create(const char* pHeader, const char* pBody, IMessageBoxCallback* pCallback, WARNING_TYPES eWarningType,
        const char* pButton1, const char* pButton2, const char* pButton3, const char* pButton4, bool bAllowRepeat);


};

extern MessageMenuManager* DAT_1458d0ae8;

class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();
    int RefCount;
};

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    bool bInputEventHandlingEnabled;
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    Scaleform::GFx::Value menuObj;
};

class GameMenuBase : public IMenu
{
};

class SPECIALMenu : public GameMenuBase
{
protected:
    void ConfirmReset();
};

namespace nsSPECIALMenu {

class ConfirmResetPointsCallback : public IMessageBoxCallback
{
public:
    ConfirmResetPointsCallback(Scaleform::GFx::Value* apMenuObj) : pMenuObj(apMenuObj) {}
    virtual ~ConfirmResetPointsCallback();
    virtual void operator()(unsigned char buttonIndex);

    Scaleform::GFx::Value* pMenuObj;
};

}

// src: PC_PDB_2019 0x140bba210
void SPECIALMenu::ConfirmReset()
{
    Scaleform::GFx::Value ret;
    menuObj.GetMember("isDirty", &ret);
    if (ret.GetBool())
    {
        DAT_1458d0ae8->Create("", "$SpecialConfirmResetPoints",
            new nsSPECIALMenu::ConfirmResetPointsCallback(&menuObj), static_cast<WARNING_TYPES>(0x1a), "$OK",
            "$Cancel", 0, 0, false);
    }
}
}   // namespace f4m_140bba210

// @f4 0x140bba320
// SPECIALMenu::TryAccept   specialmenu.cpp:519
namespace f4m_140bba330 {
class TESFullName : public BaseFormComponent // src: RTTI and named virtual functions
{
public:
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;

    BSFixedString fullName;
};

class TESActorBaseComponents : public TESForm // src: RTTI, with the component offset recovered from the calls
{
    // The bounds and actor data, container, spell list, and AI components precede TESFullName.
    std::aligned_storage<0x100, 8>::type actorComponents;
};

class TESActorBase : public TESActorBaseComponents, public TESFullName {}; // src: RTTI
class TESNPC : public TESActorBase {}; // src: RTTI
class TESObjectREFR // src: PC_PDB_2019 0x14040bc60
{
public:
    const char* GetBaseFullName() const;
};

class Actor : public TESObjectREFR // src: PC_PDB_2019 0x140da4320
{
public:
    TESNPC* GetNPC() const;
};

namespace Scaleform { namespace GFx {
class Value // src: PC_PDB_2019 member names, inline bodies as in the other matched Scaleform users
{
public:
    enum ValueType {
        TypeUndefined = 0, TypeDisplayObject = 10, ManagedFlag = 0x40, TypeMask = 0x8f
    };
    class ObjectInterface
    {
    public:
        bool GetMember(void*, const char*, Value*, bool) const;
        bool Invoke(void*, Value*, const char*, const Value*, unsigned __int64, bool);
        void ObjectRelease(Value*, void*);
    };

    Value() : pObjectInterface(0), Type(TypeUndefined) {}
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }
    int GetInt() const { return mValue.IValue; }
    bool GetMember(const char* name, Value* result) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, result, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, 0, 0, IsDisplayObject());
    }
protected:
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

private:
    bool IsManagedValue() const { return (Type & ManagedFlag) != 0; }
    bool IsDisplayObject() const { return (Type & TypeMask) == TypeDisplayObject; }
    union ValueUnion { int IValue; void* pData; };
    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};
}}

class BSInputEventUser // src: RTTI
{
public:
    virtual ~BSInputEventUser();

private:
    bool bUnknown08;
};

class BSScaleformMovie;
class BSWFToCodeFunctionHandler // src: RTTI and modding community
{
public:
    virtual ~BSWFToCodeFunctionHandler();

private:
    BSScaleformMovie* movie;
};

class IMenu : public BSWFToCodeFunctionHandler, public BSInputEventUser // src: modding community
{
protected:
    Scaleform::GFx::Value stage;
};

class GameMenuBase : public IMenu {}; // src: RTTI

class SPECIALMenu : public GameMenuBase // src: PC_PDB_2019 0x140bba330
{
protected:
    void TryAccept();
};

class IMessageBoxCallback;
enum WARNING_TYPES { WARNING_SPECIAL_MENU = 0x1a }; // src: reasoned from the validation messages
class MessageMenuManager // src: PC_PDB_2019 0x1412ad190
{
public:
    void Create(const char* title, const char* message, IMessageBoxCallback* callback,
                WARNING_TYPES type, const char* button1, const char* button2,
                const char* button3, const char* button4, bool modal);
};

namespace SPECIALMenuEvent {
struct NameChangedEvent // src: PC_PDB_2019 0x140bbb240, with fields inferred from the notification
{
    const char* name;
    bool accepted;
};
}

template <class Event>
class BSTEventSource // src: PC_PDB_2019 0x140bbb240
{
public:
    void Notify(const Event& event);
};

namespace InterfaceStrings {
const BSFixedString& QSPECIALMenu(); // src: PC_PDB_2019 0x14204c3f0
}

enum UI_MESSAGE_TYPE { kHide = 3 }; // src: modding community
class UIMessageQueue // src: PC_PDB_2019 0x14204cb90
{
public:
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};

class TESCamera;
enum CameraStates { kDialogue = 12 }; // src: modding community
class BSIntrusiveRefCounted // src: modding community
{
public:
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    long DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

class TESCameraState : public BSIntrusiveRefCounted, public BSInputEventUser // src: RTTI and modding community
{
public:
    virtual ~TESCameraState();

private:
    TESCamera* camera;

public:
    CameraStates stateID;
};

class DialogueCameraState : public TESCameraState // src: PC_PDB_2019 0x14083b340
{
public:
    void ForceBackToLastSpeaker(unsigned int speaker);
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount // src: modding community
{
    static void Acquire(T* ptr) { ptr->IncRef(); }
    static void Release(T* ptr)
    {
        if (ptr->DecRef() == 0)
            delete ptr;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer // src: modding community
{
public:
    BSTSmartPointer(const BSTSmartPointer& aOther)
    {
        T* pObject = aOther.pPtr;
        pPtr = pObject;
        if (aOther.pPtr)
            RefManager<T>::Acquire(pObject);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager<T>::Release(pObject);
    }

    T* pPtr;
};

class NiNode;
class TESCamera // src: RTTI and modding community
{
public:
    virtual ~TESCamera();

    float yawInput;
    float pitchInput;
    NiPoint3 translationInput;
    float zoomInput;
    NiNode* cameraRoot;
    BSTSmartPointer<TESCameraState> currentState;
};

class PlayerCamera : public TESCamera // src: PC_PDB_2019 0x14124e7f0
{
    bool QCameraEquals(unsigned int state) const;
    friend class SPECIALMenu;
};

extern Actor* pPlayer;
extern MessageMenuManager* DAT_1458d0ae8;
extern const char DAT_142c4bb83[];
extern const char DAT_142d1aa70[];
extern const char DAT_145a68840[];
extern const char* DAT_1437822d0;
extern UIMessageQueue* DAT_1458d0ac8;
extern PlayerCamera* DAT_1458ceb28;

// SPECIALMenuEvent::QSource; the symbol map binds this address under another name.
BSTEventSource<SPECIALMenuEvent::NameChangedEvent>& SPECIALMenuEvent_QSource();

extern "C" __declspec(dllimport) size_t __cdecl strspn(const char* str, const char* charset);
extern "C" __declspec(dllimport) unsigned long __cdecl strtoul(const char* str, char** endptr, int radix);

// src: PC_PDB_2019 0x140bba330
void SPECIALMenu::TryAccept()
{
    if (pPlayer->GetNPC()->GetFullNameLength() == 0)
    {
        DAT_1458d0ae8->Create(DAT_142c4bb83, "$SpecialNameEmpty", 0, WARNING_SPECIAL_MENU, DAT_142d1aa70, 0, 0, 0, false);
        return;
    }

    if (strspn(pPlayer->GetNPC()->GetFullName(), DAT_145a68840) != pPlayer->GetNPC()->GetFullNameLength())
    {
        DAT_1458d0ae8->Create(DAT_142c4bb83, "$SpecialNameCharacter", 0, WARNING_SPECIAL_MENU, DAT_142d1aa70, 0, 0, 0, false);
        return;
    }

    Scaleform::GFx::Value ret;
    stage.GetMember("pointsRemaining", &ret);
    if (ret.GetInt() > 0)
    {
        DAT_1458d0ae8->Create(DAT_142c4bb83, "$SpecialPointsRemaining", 0, WARNING_SPECIAL_MENU, DAT_142d1aa70, 0, 0, 0, false);
    }
    else
    {
        SPECIALMenuEvent::NameChangedEvent event;
        event.name = pPlayer->GetBaseFullName();
        event.accepted = true;
        SPECIALMenuEvent_QSource().Notify(event);

        UIMessageQueue* queue = DAT_1458d0ac8;
        queue->AddMessage(InterfaceStrings::QSPECIALMenu(), kHide);
        stage.Invoke("onExitButtonClicked");

        if (DAT_1458ceb28->QCameraEquals(kDialogue))
        {
            BSTSmartPointer<TESCameraState> spState(DAT_1458ceb28->currentState);
            if (spState.pPtr && spState.pPtr->stateID == kDialogue)
            {
                unsigned int speaker = 0;
                if (*DAT_1437822d0)
                    speaker = strtoul(DAT_1437822d0, 0, 16);
                static_cast<DialogueCameraState*>(spState.pPtr)->ForceBackToLastSpeaker(speaker);
            }
        }
    }
}
}   // namespace f4m_140bba330
