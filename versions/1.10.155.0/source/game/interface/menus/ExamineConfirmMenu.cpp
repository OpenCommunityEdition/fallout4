#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <memory>
#include <atomic>

// @f4 0x140b14b90
// ExamineConfirmMenu::InitData::InitData   examineconfirmmenu.cpp:37
namespace f4m_140b14ba0 {
void BSFixedString_ctor(char*);
void BSFixedStringCS_ctor(char*, void*);
extern char DAT_142d1bd50[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* ExamineConfirmMenu_InitData_ctor(char* p0, void* p1, void* p2, uint8_t p3)
{
    *reinterpret_cast<char**>(((p0 + 0x8) - 0x8)) = DAT_142d1bd50;
    BSFixedString_ctor((p0 + 0x8));
    BSFixedStringCS_ctor((p0 + 0x10), p2);
    *reinterpret_cast<uint8_t*>((p0 + 0x1C)) = p3;
    *reinterpret_cast<uint32_t*>((p0 + 0x18)) = 0x0;
    return p0;
}
}   // namespace f4m_140b14ba0

// @f4 0x140b14bf0
// ExamineConfirmMenu::InitDataBuild::InitDataBuild   examineconfirmmenu.cpp:45
namespace f4m_140b14c00 {
uint64_t BSFixedString_ctor(uint64_t);
uint64_t BSFixedStringCS_ctor(uint64_t, uint64_t);
uint64_t BSTArrayHeapAllocator_ctor(uint64_t);
uint64_t BSTArrayBase_ctor(uint64_t);
uint64_t BSTArray_CopyTo(uint64_t, uint64_t);

extern unsigned char DAT_142d1bd50[];
extern unsigned char DAT_142d1bd60[];

uint64_t ExamineConfirmMenu_InitDataBuild_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = reinterpret_cast<uintptr_t>(DAT_142d1bd50);
    BSFixedString_ctor((arg1 + 8));
    BSFixedStringCS_ctor(arg1 + 0x10, arg3);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d1bd60);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 0;
    *reinterpret_cast<uint8_t*>(arg1 + 0x1c) = 1;
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = arg4;
    BSTArrayHeapAllocator_ctor(arg1 + 0x28);
    BSTArrayBase_ctor(arg1 + 0x38);
    BSTArray_CopyTo(arg5, arg1 + 0x28);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 1;
    return arg1;
}
}   // namespace f4m_140b14c00

// @f4 0x140b14c90
// ExamineConfirmMenu::InitDataScrap::InitDataScrap   examineconfirmmenu.cpp:55
namespace f4m_140b14ca0 {
uint64_t BSFixedString_ctor(uint64_t);
uint64_t BSFixedStringCS_ctor(uint64_t, uint64_t);
uint64_t BSTArrayHeapAllocator_ctor(uint64_t);
uint64_t BSTArrayBase_ctor(uint64_t);
uint64_t BSTArray_CopyTo_2(uint64_t, uint64_t);

extern unsigned char DAT_142d1bd50[];
extern unsigned char DAT_142d1bd70[];

uint64_t ExamineConfirmMenu_InitDataScrap_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = reinterpret_cast<uintptr_t>(DAT_142d1bd50);
    BSFixedString_ctor((arg1 + 8));
    BSFixedStringCS_ctor(arg1 + 0x10, arg3);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d1bd70);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 0;
    *reinterpret_cast<uint8_t*>(arg1 + 0x1c) = 1;
    BSFixedStringCS_ctor(arg1 + 0x20, arg4);
    BSTArrayHeapAllocator_ctor(arg1 + 0x28);
    BSTArrayBase_ctor(arg1 + 0x38);
    BSTArray_CopyTo_2(arg5, arg1 + 0x28);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 2;
    return arg1;
}
}   // namespace f4m_140b14ca0

// @f4 0x140b14d30
// ExamineConfirmMenu::InitDataRepairFailure::InitDataRepairFailure   examineconfirmmenu.cpp:63
namespace f4m_140b14d40 {
class TESForm;
class TESBoundObject;
class BSTDefaultScatterTable;
class BSScatterTable;

namespace BGSTypedFormValuePair {
    union SharedVal {
        unsigned int uiValue;
        float fValue;
    };
}

template <class T1, class T2> struct BSTTuple {
    T1 first;
    T2 second;
};

template <class T, class Alloc> class BSTArray;

// An interned string and its case-sensitive twin; both hold a pointer into the string table.
class BSFixedString {
public:
    BSFixedString(const char* apText);   // 0x141b41d40

    const char* pText;                   // 0x00
};

class BSFixedStringCS {
public:
    BSFixedStringCS(const char* apText); // 0x141b42740

    const char* pText;                   // 0x00
};

extern const char* const DAT_143732350;
extern const char DAT_142d1aa70[];
extern const char DAT_14377d50c;         // the empty table's sentinel object

// The map that records which components a repair needs, in its empty state.
template <class Key, class Value, class Hash>
class BSTHashMap {
public:
    BSTHashMap()
        : uiSize(0), uiMask(0), uiFree(0), pSentinel(&DAT_14377d50c), pAllocator(0)
    {
    }

    unsigned int uiCapacity;    // 0x00
    unsigned int uiFreeCount;   // 0x04
    unsigned int uiBucketCount; // 0x08
    unsigned int uiSize;        // 0x0c
    unsigned int uiMask;        // 0x10
    unsigned int uiFree;        // 0x14
    const char* pSentinel;      // 0x18
    unsigned int uiPad0;        // 0x20
    unsigned int uiPad1;        // 0x24
    void* pAllocator;           // 0x28
};

class ExamineConfirmMenu {
public:
    class InitData {
    public:
        InitData(const char* apName, const char* apNameCS)
            : strName(apName), strNameCS(apNameCS), uiType(0), bFlag(false)
        {
        }

        virtual ~InitData() {}

        BSFixedString strName;      // 0x08
        BSFixedStringCS strNameCS;  // 0x10
        unsigned int uiType;        // 0x18
        bool bFlag;                 // 0x1c
    };

    class InitDataRepairFailure : public InitData {
    public:
        typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> RequiredItemArray;

        InitDataRepairFailure(RequiredItemArray const& arRequiredItemsA);

        RequiredItemArray const& rRequiredItemsA;                                       // 0x20
        BSTHashMap<TESBoundObject*, unsigned int, BSTDefaultScatterTable> AvailableComponents; // 0x28
    };
};

// src: PC_PDB_2019 0x140b14d40
ExamineConfirmMenu::InitDataRepairFailure::InitDataRepairFailure(RequiredItemArray const& arRequiredItemsA)
    : InitData(DAT_143732350, DAT_142d1aa70)
    , rRequiredItemsA(arRequiredItemsA)
    , AvailableComponents()
{
    uiType = 3;
}
}   // namespace f4m_140b14d40

// @f4 0x140b14e50
// ExamineConfirmMenu::~ExamineConfirmMenu   examineconfirmmenu.cpp:82
namespace f4m_140b14e60 {
extern "C" void* DAT_142d1bd98;
extern "C" void* DAT_142d1be48;
extern "C" void Value_ObjectInterface_ObjectRelease(void* a, void* b, void* c);
extern "C" void GameMenuBase_dtor(void* self);

struct ExamineConfirmMenu_140b14e60 {
    void* vtable;
    uint64_t unk08;
    void* vtable10;
    uint8_t unk18[0xc8];
    void* unkE0;
    uint32_t unkE8;
    uint32_t unkEC;
    void* unkF0;
};

extern "C" void ExamineConfirmMenu_dtor(ExamineConfirmMenu_140b14e60* self)
{
    self->vtable = &DAT_142d1bd98;
    self->vtable10 = &DAT_142d1be48;
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0xe0;
    uint32_t eax = *reinterpret_cast<uint32_t*>(rbx + 8);
    eax >>= 6;
    if ((uint8_t)eax & 1) {
        void* r8 = *reinterpret_cast<void**>(rbx + 0x10);
        void* rcx = *reinterpret_cast<void**>(rbx);
        Value_ObjectInterface_ObjectRelease(rcx, rbx, r8);
        *reinterpret_cast<void**>(rbx) = nullptr;
    }
    *reinterpret_cast<uint32_t*>(rbx + 8) = 0;
    GameMenuBase_dtor(self);
}
}   // namespace f4m_140b14e60

// @f4 0x140b14ec0
// ExamineConfirmMenu::QLastResult   examineconfirmmenu.cpp:30
namespace f4m_140b14ed0 {
extern uint8_t nsExamineConfirmMenu_LastResult;

uint32_t ExamineConfirmMenu_QLastResult()
{
    return nsExamineConfirmMenu_LastResult;
}
}   // namespace f4m_140b14ed0

// @f4 0x140b14ed0
// ExamineConfirmMenu::SetConfirmCallback   examineconfirmmenu.cpp:301
namespace f4m_140b14ee0 {
extern "C" void* ExamineConfirmMenu_pConfirmCallback;
extern "C" uint8_t ExamineConfirmMenu_ConfirmDebounce;

extern "C" void ExamineConfirmMenu_SetConfirmCallback(void* obj)
{
    void* old = ExamineConfirmMenu_pConfirmCallback;
    if (old != nullptr) {
        void** vtable = *reinterpret_cast<void***>(old);
        reinterpret_cast<void (*)(void*, int)>(vtable[0])(old, 1);
    }
    ExamineConfirmMenu_pConfirmCallback = obj;
    ExamineConfirmMenu_ConfirmDebounce = (obj != nullptr) ? 1 : 0;
}
}   // namespace f4m_140b14ee0

// @f4 0x140b14f10
// ExamineConfirmMenu::AdvanceMovie   examineconfirmmenu.cpp:195
namespace f4m_140b14f20 {
// src: PC_PDB_2019 0x140b14f20
class GameMenuBase
{
public:
    virtual ~GameMenuBase();
    void AdvanceMovie(float afTimeDelta, unsigned int auiTime);
};

class ExamineConfirmMenu : public GameMenuBase
{
public:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
};

// src: PC_PDB_2019 0x140b14f20
void ExamineConfirmMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime)
{
    GameMenuBase::AdvanceMovie(afTimeDelta, static_cast<unsigned int>(auiTime));
}
}   // namespace f4m_140b14f20

// @f4 0x140b14f20
// ExamineConfirmMenu::Call   examineconfirmmenu.cpp:202
namespace f4m_140b14f30 {
// The event argument.  src: reasoned name
struct MenuEvent {
    char pad00[0x30];
    uint32_t state;  // +0x30
};

// The global "menu open" flag.  src: reasoned name
extern "C" uint8_t nsExamineConfirmMenu_LastResult;

// The string the cancel menu is registered under.  src: a string in the executable
extern "C" char DAT_142d17440[];

// The menu manager global.  src: reasoned name
extern "C" BSFixedString* DAT_1458d0ac8;

// Raises the cancel menu.  src: reasoned name
extern "C" void UIUtils_PlayMenuSound(const char* name);

// Returns the confirm menu's name.  src: reasoned name
extern "C" BSFixedString* InterfaceStrings_QExamineConfirmMenu();

// Shows the menu.  src: reasoned name
extern "C" void UIMessageQueue_AddMessage(BSFixedString* owner, BSFixedString* name, int mode);

// Opens either the cancel or the confirm menu depending on the event state.
// src: reasoned name
void ExamineConfirmMenu_Call(void* unused, MenuEvent* event)
{
    switch (event->state)
    {
    case 1:
        UIUtils_PlayMenuSound(DAT_142d17440);
        nsExamineConfirmMenu_LastResult = 0;
        break;

    default:
        nsExamineConfirmMenu_LastResult = 1;
        break;
    }

    BSFixedString* manager = DAT_1458d0ac8;
    BSFixedString* name = InterfaceStrings_QExamineConfirmMenu();
    UIMessageQueue_AddMessage(manager, name, 3);
}
}   // namespace f4m_140b14f30

// @f4 0x140b14f80
// ExamineConfirmMenu::MapCodeObjectFunctions   examineconfirmmenu.cpp:186
namespace f4m_140b14f90 {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void ExamineConfirmMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "onAcceptPress", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "onCancelPress", 1);
}
}   // namespace f4m_140b14f90

// @f4 0x140b14fc0
// ExamineConfirmMenu::ProcessMessage   examineconfirmmenu.cpp:226
namespace f4m_140b14fd0 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_DisplayObject = 10,
        VTC_TypeMask = 0x8f,
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound name)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
    };

    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        void* pData;
    } mValue;
    unsigned __int64 DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Show = 1,
    kMessage_Hide = 3,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_Handled = 0,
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
    union {
        bool b;
        unsigned int u;
        void* p;
    } data2;                      // +28
};

// A kind of HUD mode.  src: PC_PDB_2019 (class name)
class HUDModeType;

// The HUD's modes.  src: PC_PDB_2019 (namespace name)
namespace HUDMode {
    // src: PC_PDB_2019 (bound name)
    const HUDModeType& QMessageMode();
}

// SendHUDMessage::PushHudMode  // src: modding community (Buffout 4 PDB) 0x140ae1ff0
void SendHUDMessage_PushHudMode(const HUDModeType& mode);
// SendHUDMessage::PopHudMode  // src: modding community (Buffout 4 PDB) 0x140ae2030
void SendHUDMessage_PopHudMode(const HUDModeType& mode);

// The HUD's colour kinds.  src: PC_PDB_2019 (enum name)
enum HUDColorTypes {
    kHUDColor_Menu = 2,   // src: reasoned
};
// The default alpha of a HUD filter.  src: reasoned
extern const float DAT_142c48d60;

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound name)
    void CreateAndSetFiltersToHUD(HUDColorTypes colorType, float alpha);
};

// A display object of a menu's movie.  src: PC_PDB_2019 (class name)
class BSGFxObject {
public:
    // src: PC_PDB_2019 (bound name)
    template <class T, class Source>
    static void make_unique_ptr(std::unique_ptr<T>& object, Source& source);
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
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: reasoned (the menu's movie object at +20)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
    uint8_t pad40[0x30];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4
// GameMenuBase)
class GameMenuBase : public IMenu {
public:
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;   // +70
    std::unique_ptr<BSGFxShaderFXTarget> filterHolder;    // +88
    uint8_t pad90[0x50];
};

// The menu that asks to confirm an action at a workbench.  src: PC_PDB_2019 (class name); layout src: reasoned
class ExamineConfirmMenu : public GameMenuBase {
public:
    // What the menu is opened with.  src: PC_PDB_2019 (struct name)
    struct InitData {
        virtual ~InitData();
    };

    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

private:
    // src: PC_PDB_2019 (bound name)
    void Initialize(InitData* data);

public:
    Scaleform::GFx::Value ConfirmObj;   // +E0
};

// Handles a message to the confirm menu: opening it finds its confirm clip, colours the menu for the HUD, sets the
// HUD's message mode and fills the menu from the data it came with, which it then frees; closing it ends the
// message mode.
// src: PC_PDB_2019 0x140b14fd0
UI_MESSAGE_RESULTS ExamineConfirmMenu::ProcessMessage(UIMessage& arMessage)
{
    switch (arMessage.eType) {
    case kMessage_Show: {
        menuObj.GetMember("Confirm_mc", &ConfirmObj);
        BSGFxObject::make_unique_ptr(filterHolder, menuObj);
        filterHolder->CreateAndSetFiltersToHUD(kHUDColor_Menu, DAT_142c48d60);
        shaderFXObjects.push_back(filterHolder.get());
        SendHUDMessage_PushHudMode(HUDMode::QMessageMode());
        InitData* data = static_cast<InitData*>(static_cast<BSUIMessageData*>(arMessage.QData())->data2.p);
        Initialize(data);
        delete data;
        break;
    }
    case kMessage_Hide:
        SendHUDMessage_PopHudMode(HUDMode::QMessageMode());
        break;
    default:
        IMenu::ProcessMessage(arMessage);
        break;
    }
    return kMessageResult_Handled;
}
}   // namespace f4m_140b14fd0

// @f4 0x140b15110
// ExamineConfirmMenu::ShouldHandleEvent   examineconfirmmenu.cpp:264
namespace f4m_140b15120 {
// src: PC_PDB_2019 0x140b15120

extern "C" int atexit(void (*)());

class BSFixedString
{
public:
    BSFixedString() throw();
    BSFixedString(char const* apText) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(BSFixedString const& arOther) throw();
    char const* m_data;
};

namespace UserEvents
{
    BSFixedString const& QActivate();
    BSFixedString const& QCancel();
}

class InputEvent
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual BSFixedString* GetName() const;
    unsigned int eDevice;
    int iDeviceID;
    unsigned int eEventType;
    InputEvent* pNext;
    unsigned int uiTimeCode;
    unsigned int eHandled;
    void* pUserData;
};

class ExamineConfirmMenu
{
public:
    virtual bool ShouldHandleEvent(InputEvent const* apEvent);
};

extern "C" BSFixedString DAT_145a671a8;
extern "C" unsigned int DAT_145a671b0;
extern "C" char DAT_142d1bd38[];
extern "C" void QLeftStick_2_destroy_LeftStickStr();

extern "C" BSFixedString DAT_145a67198;
extern "C" unsigned int DAT_145a671a0;
extern "C" char DAT_142cde5d0[];
extern "C" void QAccept_2_destroy_AcceptStr();

inline void* operator new(size_t, void* apWhere) throw() { return apWhere; }

bool ExamineConfirmMenu::ShouldHandleEvent(InputEvent const* apEvent)
{
    if (!(DAT_145a671b0 & 1))
    {
        DAT_145a671b0 |= 1;
        new (&DAT_145a671a8) BSFixedString(DAT_142d1bd38);
        atexit(QLeftStick_2_destroy_LeftStickStr);
    }

    if (apEvent->GetName()->m_data != DAT_145a671a8.m_data)
    {
        if (!(DAT_145a671a0 & 1))
        {
            DAT_145a671a0 |= 1;
            new (&DAT_145a67198) BSFixedString(DAT_142cde5d0);
            atexit(QAccept_2_destroy_AcceptStr);
        }

        if (apEvent->GetName()->m_data != DAT_145a67198.m_data)
        {
            if (apEvent->eEventType != 0 || apEvent->pUserData != UserEvents::QActivate().m_data)
            {
                BSFixedString const* cancel = &UserEvents::QCancel();
                if (apEvent->GetName()->m_data != cancel->m_data)
                    return false;
            }
        }
    }

    return true;
}
}   // namespace f4m_140b15120

// @f4 0x140b15200
// ExamineConfirmMenu::HandleEvent   examineconfirmmenu.cpp:290
namespace f4m_140b15210 {
struct ExamineMenuValue;

bool Value_ObjectInterface_Invoke(void* objectInterface, void* data, ExamineMenuValue* result, const char* name, const ExamineMenuValue* args,
                   size_t count, bool isDisplayObject) throw();               // the movie's ObjectInterface::Invoke
void Value_ObjectInterface_ObjectRelease(void* objectInterface, ExamineMenuValue* value, void* data) throw();  // its ObjectRelease

// src: modding community (Scaleform GFx::Value as the game uses it: object interface, type, data). Only what this
// function needs: a uint value, the managed-bit release, the display-object test and Invoke.
struct ExamineMenuValue {
    void* objectInterface;  // 00
    uint32_t type;          // 08 4 = unsigned int; 0x40 = managed
    uint32_t pad0C;
    void* data;             // 10

    ExamineMenuValue(uint32_t value) : objectInterface(0), type(4)
    {
        *reinterpret_cast<uint32_t*>(&data) = value;
    }
    ~ExamineMenuValue()
    {
        if (IsManagedValue()) {
            Value_ObjectInterface_ObjectRelease(objectInterface, this, data);
        }
    }
    bool IsManagedValue() const
    {
        return ((type >> 6) & 1) != 0;
    }
    bool IsDisplayObject() const
    {
        return (type & 0x8F) == 10;
    }
    bool Invoke(const char* name, ExamineMenuValue* result, const ExamineMenuValue* args, size_t count)
    {
        return Value_ObjectInterface_Invoke(objectInterface, data, result, name, args, count, IsDisplayObject());
    }
};

// src: reasoned layout from this function: the thumbstick event (its id at +0x30, the stick at +0x40, the direction at +0x44)
struct ExamineThumbstickEvent {
    uint8_t unk00[0x30];
    int eventId;        // 30
    uint8_t unk34[0xc];
    int stick;          // 40 0 = left
    uint32_t direction; // 44
};

// src: RTTI (.?AVExamineConfirmMenu@@, its BSInputEventUser part); fields from this function
struct ExamineConfirmMenuInputView {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    ExamineMenuValue menuObject;  // D0 the menu's movie object
};

// src: modding community (BSInputEventUser::OnThumbstickEvent, slot 4) and RTTI (ExamineConfirmMenu). Passes a
// left-thumbstick direction to the menu's movie as onLeftThumbstickInput.
void OnThumbstickEvent(ExamineConfirmMenuInputView* menu, ExamineThumbstickEvent* event)
{
    if (event->eventId == 0xb && event->stick == 0 && event->direction != 0) {
        ExamineMenuValue direction(event->direction);
        menu->menuObject.Invoke("onLeftThumbstickInput", 0, &direction, 1);
    }
}
}   // namespace f4m_140b15210

// @f4 0x140b15380
// ExamineConfirmMenu::Initialize   examineconfirmmenu.cpp:88
namespace f4m_140b15390 {
struct Value_140b15390
{
    void* interfacePtr;        
    uint32_t flags;            
    uint8_t unk0c[4];          
    union
    {
        const char* text;      
        uint8_t byteText;      
    };
};

struct ArrayElement_140b15390
{
    void* pointer;             
    uint32_t value;            
    uint8_t unk0c[4];          
};

struct ElementArray_140b15390
{
    ArrayElement_140b15390* data;   
    uint32_t capacity;              
    uint8_t unk0c[4];               
    uint32_t count;                 
    __forceinline ArrayElement_140b15390* begin() { if (!count) return 0; return data; }
    __forceinline ArrayElement_140b15390* end() { if (!count) return 0; return data + count; }
};

class ExamineConfirmMenu
{
public:
    struct InitData;
private:
    void Initialize(InitData* apData);
};

struct ExamineConfirmMenu::InitData
{
    uint8_t unk00[8];                    
    uint8_t confirmQuestion[8];          
    uint8_t acceptButtonText[8];         
    uint32_t kind;                       
    uint8_t showCancel;                  
    uint8_t unk1d[3];                    
    ElementArray_140b15390* arrayPtr;    
    ElementArray_140b15390 inlineArray;  
};
typedef ExamineConfirmMenu::InitData InitData_140b15390;

struct Menu_140b15390
{
    uint8_t unk00[0xe0];            
    void* interfacePtr;             
    uint32_t flags;                 
    uint8_t unkec[4];               
    void* gfxObject;                
};

struct Context_140b15390
{
    InitData_140b15390* initData;   
};

struct Holder_140b15390
{
    Context_140b15390* context;     
    void* owner;                    
    Holder_140b15390() {}
    Holder_140b15390(Context_140b15390* c, void* o) : context(c), owner(o) {}
};

static inline bool IsConfirmFlag_140b15390(uint32_t flags)
{
    return (flags & 0x8f) == 0xa;
}

static inline bool NeedsRelease_140b15390(uint32_t flags)
{
    return ((uint8_t)(flags >> 6) & 1) != 0;
}


const char* BSFixedString_QString(void* string);
const char* BSFixedStringCS_QString(void* string);
bool Value_ObjectInterface_SetMember(void* iface, void* object, const char* name, const Value_140b15390& value, bool flag);
void Value_ObjectInterface_ObjectRelease(void* iface, Value_140b15390* value, const char* text);
bool Value_ObjectInterface_Invoke(void* iface, void* object, void* result, const char* name, const Value_140b15390* args, uint64_t count, bool flag);
int lambda_fb438109_op_call(void* holder, void* pointer, uint32_t value);
int lambda_739269c8_op_call(void* holder, const ArrayElement_140b15390* element);
void BGSTypedFormValuePair_ForEachPair(const Holder_140b15390& holder, ElementArray_140b15390* array);

// src: PC_PDB_2019 0x140b15390
void ExamineConfirmMenu::Initialize(InitData* initData)
{
    Menu_140b15390* menu = reinterpret_cast<Menu_140b15390*>(this);
    {
    Value_140b15390 value;
    const char* question = BSFixedString_QString(&initData->confirmQuestion);
    void* object = menu->gfxObject;
    void* iface = menu->interfacePtr;
    value.text = question;
    bool flag = IsConfirmFlag_140b15390(menu->flags);
    value.flags = 6;
    value.interfacePtr = 0;
    Value_ObjectInterface_SetMember(iface, object, "confirmQuestion", value, flag);
    if (NeedsRelease_140b15390(value.flags))
        Value_ObjectInterface_ObjectRelease(value.interfacePtr, &value, value.text);

    }
    {
    Value_140b15390 value;
    const char* acceptText = BSFixedStringCS_QString(&initData->acceptButtonText);
    void* object = menu->gfxObject;
    void* iface = menu->interfacePtr;
    value.text = acceptText;
    bool flag = IsConfirmFlag_140b15390(menu->flags);
    value.interfacePtr = 0;
    value.flags = 6;
    Value_ObjectInterface_SetMember(iface, object, "acceptButtonText", value, flag);
    if (NeedsRelease_140b15390(value.flags))
        Value_ObjectInterface_ObjectRelease(value.interfacePtr, &value, value.text);
    }

    switch (initData->kind)
    {
    case 1:
    {
        Context_140b15390 context;
        context.initData = initData;
        BGSTypedFormValuePair_ForEachPair(Holder_140b15390(&context, menu), context.initData->arrayPtr);
        break;
    }
    case 2:
    {
        Context_140b15390 context;
        context.initData = initData;
        Holder_140b15390 holder;
        holder.owner = menu;
        holder.context = &context;
        for (ArrayElement_140b15390* element = initData->inlineArray.begin(), *end = initData->inlineArray.end(); element != end; ++element)
        {
            ArrayElement_140b15390 temp;
            temp.pointer = element->pointer;
            temp.value = element->value;
            if (lambda_739269c8_op_call(&holder, &temp) != 1)
                break;
        }
        break;
    }
    case 3:
    {
        Context_140b15390 context;
        context.initData = initData;
        Holder_140b15390 holder;
        holder.owner = menu;
        holder.context = &context;
        ElementArray_140b15390* pArray = initData->arrayPtr;
        if (pArray != 0)
        {
            for (ArrayElement_140b15390* element = pArray->begin(), *end = pArray->end(); element != end; ++element)
            {
                if (lambda_fb438109_op_call(&holder, element->pointer, element->value) == 0)
                    break;
            }
        }
        break;
    }
    }

    void* buildIface = menu->interfacePtr;
    void* buildObject = menu->gfxObject;
    bool buildFlag = IsConfirmFlag_140b15390(menu->flags);
    Value_ObjectInterface_Invoke(buildIface, buildObject, 0, "Build", 0, 0, buildFlag);

    if (initData->showCancel == 0)
    {
        Value_140b15390 value;
        value.interfacePtr = 0;
        value.flags = 2;
        value.byteText = 0;
        buildIface = menu->interfacePtr;
        buildObject = menu->gfxObject;
        buildFlag = IsConfirmFlag_140b15390(menu->flags);
        Value_ObjectInterface_SetMember(buildIface, buildObject, "hasCancelButton", value, buildFlag);
        if (NeedsRelease_140b15390(value.flags))
            Value_ObjectInterface_ObjectRelease(value.interfacePtr, &value, value.text);
    }
}
}   // namespace f4m_140b15390

// @f4 0x140b15670
// <lambda_880ec738a4cda600df73641111c0e93f>::operator()   examineconfirmmenu.cpp:98
namespace f4m_140b15680 {
struct WorkItem {
    void* form;
    char pad[8];
};

struct WorkArray {
    char pad0[0x28];
    WorkItem* first;
    char pad1[8];
    unsigned int count;
};

struct FormHolder {
    WorkArray* work;
};

struct ExamineForm {
    FormHolder* holder;
    void* sourceFiles;
};

struct SearchContext {
    void** needed;
    void** sourceFiles;
    int* count;
};

extern "C" int lambda_bf116c57_op_call(SearchContext* ctx, WorkItem* item);

extern "C" __int64 lambda_880ec738_op_call(ExamineForm* apForm, void* aNeeded, int a3)
{
    WorkItem* end = nullptr;
    SearchContext ctx;
    void*& apForma = aNeeded;
    WorkItem* cur = end;
    ctx.needed = &apForma;
    ctx.sourceFiles = &apForm->sourceFiles;
    int count = a3;
    ctx.count = &count;

    WorkArray*& work = apForm->holder->work;
    unsigned int n = work->count;
    if (n) {
        cur = work->first;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        WorkItem*& t1 = cur;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        end = n + t1;
        std::atomic_signal_fence(std::memory_order_seq_cst);
    }
    while (1) {
        WorkItem* t0 = end;
        WorkItem*& t6 = t0;
        WorkItem* t8 = t6;
        WorkItem*& t9 = cur;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        WorkItem*& t7 = t9;
        WorkItem* t10 = t8;
        if (cur == t10)
            break;
        WorkItem*& t3 = cur;
        WorkItem*& t4 = t7;
        WorkItem*& t2 = t4;
        if (lambda_bf116c57_op_call(&ctx, t2) != 1)
            break;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        cur = t3 + 1;
    }
    return 1;
}
}   // namespace f4m_140b15680

// @f4 0x140b15de0
// <lambda_bf116c57200c65a436c30d4cb4b2db37>::operator()   examineconfirmmenu.cpp:100
namespace f4m_140b15df0 {
struct MovieValue;
struct ObjectInterface;
void Value_ObjectInterface_ObjectRelease(ObjectInterface*, MovieValue*, void*);
void Value_ObjectInterface_ObjectAddRef(ObjectInterface*, MovieValue*, void*);
bool Value_ObjectInterface_Invoke(ObjectInterface*, void*, MovieValue*, const char*, const MovieValue*, size_t, bool);

struct MovieValue {
    ObjectInterface* objectInterface;
    enum ValueType { Undefined, UInt = 4, String = 6, DisplayObject = 10, Mask = 0x8f };
    ValueType type;
    union { void* object; const char* string; uint32_t integer; } data;
    void* movieState;

    MovieValue() : objectInterface(0), type(Undefined) {}
    explicit MovieValue(const char* value) : objectInterface(0), type(String) { data.string = value; }
    explicit MovieValue(uint32_t value) : objectInterface(0), type(UInt) { data.integer = value; }
    bool Managed() const { return (static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0; }
    void Release() {
        if (Managed()) {
            Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
    void Copy(const MovieValue& source) {
        Release();
        type = source.type;
        data.object = source.data.object;
        movieState = source.movieState;
        if (Managed()) {
            objectInterface = source.objectInterface;
            Value_ObjectInterface_ObjectAddRef(objectInterface, this, data.object);
        }
    }
    void SetArg(MovieValue& source) {
        Copy(source);
        source.Release();
    }
    void Invoke(const MovieValue* args) {
        Value_ObjectInterface_Invoke(objectInterface, data.object, 0, "AddComponentSource", args, 4, (type & Mask) == DisplayObject);
    }
};

struct FullName;
struct NameMethods { void* componentMethods[8]; const char* (*getName)(FullName*); };
struct FullName { NameMethods* methods; };
struct ComponentArray;
struct BaseForm {
    unsigned char formHeader[0x1a];
    uint8_t formType;
};
struct MiscItem : BaseForm {
    unsigned char modelData[0x68 - sizeof(BaseForm)];
    FullName fullName;
    unsigned char itemData[0x158 - 0x70];
    ComponentArray* components;
};
struct InventoryItem { BaseForm* object; uint32_t count; };
struct CraftingMenu { unsigned char menuState[0xe0]; MovieValue componentList; };
struct ComponentVisitor { BaseForm** component; CraftingMenu** menu; int32_t* remaining; };
const char* TESFullName_GetFullName(BaseForm*);
int32_t BGSTypedFormValuePair_GetFormValue(ComponentArray*, BaseForm*);
int32_t lambda_bf116c57_op_call(ComponentVisitor* visitor, InventoryItem* entry) {
    BaseForm* requested = *visitor->component;
    BaseForm* object = entry->object;
    if (object == requested) {
        MovieValue args[4];
        { MovieValue name(TESFullName_GetFullName(requested)); args[0].SetArg(name); }
        { MovieValue count(entry->count); args[1].SetArg(count); }
        { MovieValue sourceName(""); args[2].SetArg(sourceName); }
        { MovieValue quantity(0u); args[3].SetArg(quantity); }
        (*visitor->menu)->componentList.Invoke(args);
        MovieValue* end = args + 4;
        for (int i = 3; i >= 0; --i) (--end)->Release();
    } else if (object->formType == 0x23) {
        MiscItem* source = static_cast<MiscItem*>(object);
        int32_t count = BGSTypedFormValuePair_GetFormValue(source->components, requested) * entry->count;
        if (count) {
            if (count > *visitor->remaining) count = *visitor->remaining;
            MovieValue args[4];
            { MovieValue name(source->fullName.methods->getName(&source->fullName)); args[0].SetArg(name); }
            { MovieValue stackCount(entry->count); args[1].SetArg(stackCount); }
            { MovieValue componentName(TESFullName_GetFullName(*visitor->component)); args[2].SetArg(componentName); }
            { MovieValue quantity(static_cast<uint32_t>(count)); args[3].SetArg(quantity); }
            (*visitor->menu)->componentList.Invoke(args);
            *visitor->remaining -= count;
            MovieValue* end = args + 4;
            for (int i = 3; i >= 0; --i) (--end)->Release();
        }
    }
    return *visitor->remaining != 0;
}
}   // namespace f4m_140b15df0

// @f4 0x140b16410
// <lambda_e58296b95199868a7db8d613c5e4d2bc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b16420 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_e58296b9_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b16420

// @f4 0x140b16490
// <lambda_c56ecb9e1d29d5225a3035a2281395bb>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140b164a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_c56ecb9e_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b164a0

// @f4 0x140b16520
// <lambda_d9a41000e9c7524935f68bab2821c3d9>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b16530 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b16530 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b16530 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b16530* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140b16530* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_d9a41000_op_call(void* context, Entry140b16530** item)
{
    EntryManager140b16530* manager = DAT_1438ccfd0;
    Entry140b16530* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b16530

// @f4 0x140b16570
// <lambda_d9a41000e9c7524935f68bab2821c3d9>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b16580 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d9a41000(ManagedObject* const& object)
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
}   // namespace f4m_140b16580

// @f4 0x140b165f0
// <lambda_84e8574bde9aec4376ebe19b2096fe99>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140b16600 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_84e8574b_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b16600

// @f4 0x140b16610
// <lambda_84e8574bde9aec4376ebe19b2096fe99>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140b16620 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_84e8574b(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b16620

// @f4 0x140b16640
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSTArrayHeapAllocator>::CopyTo<BSTTuple<TESBoundObject *,unsigned int>,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_140b16650 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b16650Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown140b16650Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown140b16650Iterator {
public:
    explicit Unknown140b16650Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140b16650Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140b16650Iterator& other) const { return item != other.item; }

    T* item;
};

// An item of the array: a pointer and a 32-bit value.
struct Unknown140b16650Item {
    Unknown140b16650Item(const Unknown140b16650Item& other) : unk00(other.unk00), unk08(other.unk08) {}
    Unknown140b16650Item& operator=(const Unknown140b16650Item& other)
    {
        if (&other != this) {
            unk00 = other.unk00;
            unk08 = other.unk08;
        }
        return *this;
    }

    void* unk00;
    uint32_t unk08;
};

// A BSTArray of 16-byte items on the heap allocator.
class Unknown140b16650 {
public:
    Unknown140b16650Iterator<const Unknown140b16650Item> begin() const
    {
        const Unknown140b16650Item* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown140b16650Iterator<const Unknown140b16650Item>(first);
    }
    Unknown140b16650Iterator<const Unknown140b16650Item> end() const
    {
        const Unknown140b16650Item* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown140b16650Iterator<const Unknown140b16650Item>(last);
    }

    Unknown140b16650Item* Data() const { return static_cast<Unknown140b16650Item*>(allocator.data); }
    Unknown140b16650Item& operator[](uint32_t index) const { return Data()[index]; }

    void BSTArray_SetSize(uint32_t count);

    void Push(const Unknown140b16650Item& item)
    {
        Unknown140b16650Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 16);
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (Data() + index) Unknown140b16650Item(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies source into dest, reusing dest's items and growing its block first when it is too small; false when the
// block could not grow.
bool BSTArray_CopyTo_2(const Unknown140b16650& source, Unknown140b16650& dest)
{
    if (dest.base.size >= source.base.size) {
        uint32_t i = 0;
        for (auto& item : source) {
            dest[i++] = item;
        }
        dest.BSTArray_SetSize(source.base.size);
        return true;
    }
    if (dest.allocator.capacity < source.base.size) {
        Unknown140b16650Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &dest.allocator;
        bool grown = BSTArrayBase_SetAllocSize(&dest.base, functor, dest.allocator.capacity, source.base.size, 16);
        functor.vtable = DAT_142c496c8;
        if (!grown) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = dest.base.size;
    for (auto& item : source) {
        if (i < count) {
            dest[i++] = item;
        } else {
            dest.Push(item);
        }
    }
    return true;
}
}   // namespace f4m_140b16650

// @f4 0x140b167d0
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSTArrayHeapAllocator>::ForEach<<lambda_739269c8c3c7aa23fb2cd3745b179630> >   bstarray.h:700
namespace f4m_140b167e0 {
struct FormEntry {
    __forceinline FormEntry(const FormEntry& other) : form(other.form), count(other.count) {}

    void* form;
    uint32_t count;
};

struct EntryVisitor;
uint32_t lambda_739269c8_op_call(EntryVisitor* visitor, FormEntry entry);

struct FormEntryArray {
    FormEntry* begin() { return size == 0 ? 0 : data; }
    FormEntry* end() { return size ? data + size : 0; }

    uint32_t BSTArray_ForEach(EntryVisitor* visitor);

    FormEntry* data;
    uint64_t unk08;
    uint32_t size;
};

// Visits each entry until the visitor stops (returns != 1).
uint32_t FormEntryArray::BSTArray_ForEach(EntryVisitor* visitor) {
    uint32_t result = 1;
    for (FormEntry* it = begin(), *last = end(); it != last; ++it) {
        result = lambda_739269c8_op_call(visitor, *it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140b167e0

// @f4 0x140b16850
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSTArrayHeapAllocator>::ForEach<<lambda_bf116c57200c65a436c30d4cb4b2db37> >   bstarray.h:700
namespace f4m_140b16860 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t lambda_bf116c57_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_2(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = lambda_bf116c57_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b16860

// @f4 0x140b168c0
// BGSTypedFormValuePair::ForEachPair<<lambda_880ec738a4cda600df73641111c0e93f> >   tesform.h:1571
namespace f4m_140b168d0 {
// addr: 0x140b168d0
// src: public symbol name, PC_PDB_2019 0x140b168d0

class TESForm_140b168d0;

struct FormValue_140b168d0
{
    unsigned int value;                     // 0x00
};

struct FormValuePair_140b168d0
{
    TESForm_140b168d0* pForm;               // 0x00
    FormValue_140b168d0 kValue;             // 0x08
};

struct PairIterator_140b168d0
{
    FormValuePair_140b168d0* pCurrent;      // 0x00

    PairIterator_140b168d0(FormValuePair_140b168d0* apCurrent) : pCurrent(apCurrent) {}
    FormValuePair_140b168d0& operator*() const { return *pCurrent; }
    PairIterator_140b168d0& operator++() { ++pCurrent; return *this; }
    bool operator!=(const PairIterator_140b168d0& arOther) const { return pCurrent != arOther.pCurrent; }
};

struct PairArray_140b168d0
{
    FormValuePair_140b168d0* pData;         // 0x00
    unsigned int uiCapacity;                // 0x08
    unsigned int uiPad0c;                   // 0x0c
    unsigned int uiSize;                    // 0x10

    PairIterator_140b168d0 begin() const { return PairIterator_140b168d0(uiSize == 0 ? 0 : pData); }
    PairIterator_140b168d0 end() const { return PairIterator_140b168d0(uiSize == 0 ? 0 : pData + uiSize); }
};

struct PairOwner_140b168d0
{
    char unk00[0x28];
    PairArray_140b168d0 kPairs;             // 0x28
};

struct PairOwnerHolder_140b168d0
{
    PairOwner_140b168d0* pOwner;            // 0x00
};

struct InnerFunctor_140b168d0
{
    TESForm_140b168d0** ppForm;             // 0x00
    void* const* ppCapture;                 // 0x08
    FormValue_140b168d0* pValue;            // 0x10
};

int lambda_bf116c57_op_call(InnerFunctor_140b168d0* apFunc, const FormValuePair_140b168d0* apPair);

struct OuterFunctor_140b168d0
{
    PairOwnerHolder_140b168d0* pHolder;     // 0x00
    void* pCapture;                         // 0x08

    void operator()(FormValue_140b168d0 aValue, TESForm_140b168d0* apForm) const
    {
        InnerFunctor_140b168d0 kInner = { &apForm, &pCapture, &aValue };
        const PairArray_140b168d0& arPairs = pHolder->pOwner->kPairs;
        for (PairIterator_140b168d0 iter = arPairs.begin(), last = arPairs.end(); iter != last; ++iter)
        {
            if (lambda_bf116c57_op_call(&kInner, &*iter) != 1)
                break;
        }
    }
};

class BGSTypedFormValuePair_140b168d0
{
public:
    static void BGSTypedFormValuePair_ForEachPair(const OuterFunctor_140b168d0& arFunc, const PairArray_140b168d0* apPairs);
};

void BGSTypedFormValuePair_140b168d0::BGSTypedFormValuePair_ForEachPair(const OuterFunctor_140b168d0& arFunc, const PairArray_140b168d0* apPairs)
{
    if (!apPairs)
        return;

    for (PairIterator_140b168d0 iter = apPairs->begin(), last = apPairs->end(); iter != last; ++iter)
        arFunc((*iter).kValue, (*iter).pForm);
}
}   // namespace f4m_140b168d0

// @f4 0x140b169d0
// BGSTypedFormValuePair::ForEachPair<<lambda_fb438109b76026087756d29d044119a2> >   tesform.h:1571
namespace f4m_140b169e0 {
extern "C" int lambda_fb438109_op_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_2(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!lambda_fb438109_op_call(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140b169e0

// @f4 0x140b16a40
// BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:342
namespace f4m_140b16a50 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace f4m_140b16a50

// @f4 0x140b16ab0
// BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:962
namespace f4m_140b16ac0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140b16ac0

// @f4 0x140b16b70
// BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140b16b80 {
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
}   // namespace f4m_140b16b80

// @f4 0x140b16c60
// TMenuFactory<ExamineConfirmMenu,&g_pExamineConfirmMenuNameA>::TMenuFactory<ExamineConfirmMenu,&g_pExamineConfirmMenuNameA>   tmenufactory.h:39
namespace f4m_140b16c70 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the ExamineConfirmMenu creator with the UI, creating the UI on first use.  src: STRING "ExamineConfirmMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "ExamineConfirmMenu", TMenuFactory_CreateMenu, argument);
    return registration;
}
}   // namespace f4m_140b16c70

// @f4 0x140b16d00
// BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:1024
namespace f4m_140b16d10 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140b16d10

// @f4 0x140b16df0
// ExamineConfirmMenu::InitData::~InitData   examineconfirmmenu.h:72
namespace f4m_140b16e00 {
void BSFixedString_dtor(char*);
void BSFixedStringCS_dtor(char*);
extern char DAT_142d1bd50[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ExamineConfirmMenu_InitData_dtor(char* p0)
{
    *reinterpret_cast<char**>(((p0 + 0x10) - 0x10)) = DAT_142d1bd50;
    BSFixedStringCS_dtor((p0 + 0x10));
    BSFixedString_dtor((p0 + 0x8));
}
}   // namespace f4m_140b16e00

// @f4 0x140b16e20
// ExamineConfirmMenu::InitDataBuild::~InitDataBuild
namespace f4m_140b16e30 {
class BSFixedString
{
public:
    ~BSFixedString() throw();
    void* pData;
};

class BSFixedStringCS
{
public:
    ~BSFixedStringCS() throw();
    void* pData;
};

class TESForm;
class TESBoundObject;
struct BGSTypedFormValuePair { union SharedVal { unsigned int i; float f; }; };
template <class A, class B> struct BSTTuple { A first; B second; };

class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T, class A>
class BSTArray_Stand : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_Stand() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class ExamineConfirmMenu
{
public:
    struct InitData
    {
        virtual ~InitData() throw() {}

        BSFixedString strName;      // 0x08
        BSFixedStringCS strSound;   // 0x10
        int iType;                  // 0x18
        bool bFlag;                 // 0x1c
        char pad1d[3];
    };

    struct __declspec(novtable) InitDataBuild : public InitData
    {
        virtual ~InitDataBuild() throw();

        const void* rRequiredItemsA;    // 0x20
        BSTArray_Stand<BSTTuple<TESBoundObject*, unsigned int>, BSTArrayHeapAllocator> ConsumedItemsA;  // 0x28
    };
};

// src: PC_PDB_2019 0x140b16e30
ExamineConfirmMenu::InitDataBuild::~InitDataBuild() throw()
{
}
}   // namespace f4m_140b16e30

// @f4 0x140b16e80
// ExamineConfirmMenu::InitDataRepairFailure::~InitDataRepairFailure
namespace f4m_140b16e90 {
void BSTScatterTableBase_dtor(char*);
void BSFixedString_dtor(char*);
void BSFixedStringCS_dtor(char*);
extern char DAT_142d1bd50[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void ExamineConfirmMenu_InitDataRepairFailure_dtor(char* p0)
{
    BSTScatterTableBase_dtor((p0 + 0x30));
    *reinterpret_cast<char**>(p0) = DAT_142d1bd50;
    BSFixedStringCS_dtor((p0 + 0x10));
    BSFixedString_dtor((p0 + 0x8));
}
}   // namespace f4m_140b16e90

// @f4 0x140b16f28
// ??_EExamineConfirmMenu@@WBA@EAAPEAXI@Z
namespace f4m_140b16f38 {
struct ExamineConfirmMenuPrimaryBase_140b16f38 {
    virtual ~ExamineConfirmMenuPrimaryBase_140b16f38();
    char pad[0x8];
};

struct ExamineConfirmMenuSecondaryBase_140b16f38 {
    virtual ~ExamineConfirmMenuSecondaryBase_140b16f38();
};

class ExamineConfirmMenu : public ExamineConfirmMenuPrimaryBase_140b16f38, public ExamineConfirmMenuSecondaryBase_140b16f38 {
public:
    // src: RTTI 0x140b16f38
    virtual ~ExamineConfirmMenu();
};


template <class T>
void InstantiateVtable_140b16f38() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140b16f38<ExamineConfirmMenu>();
}   // namespace f4m_140b16f38

// @f4 0x140b16f40
// BSTScatterTableEntry<TESBoundObject *,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140b16f50 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140b16f50

// @f4 0x140b16f90
// ExamineConfirmMenu::`scalar deleting destructor'
#pragma push_macro("GameMenuBase_140b16fa0")
#pragma push_macro("ObjectInterface_140b16fa0")
#pragma push_macro("Value_140b16fa0")
namespace f4m_140b16fa0 {
// addr: 0x140b16fa0
// src: RTTI, PC_PDB_2019 0x140b16fa0

#define Value_140b16fa0 Value
#define ObjectInterface_140b16fa0 ObjectInterface
#define GameMenuBase_140b16fa0 GameMenuBase

// ExamineConfirmMenu scalar deleting destructor: restores vtables, releases the confirm value,
// runs the base destructor, then optionally frees the object.

namespace Scaleform { namespace GFx {
class Value_140b16fa0 {
public:
    class ObjectInterface_140b16fa0 {
    public:
        void ObjectRelease(Value_140b16fa0* apVal, void* apData);
    };
    bool IsManagedValue() const { return (Type >> 6) & 1; }
    void Clear()
    {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue);
            pObjectInterface = 0;
        }
        Type = 0;
    }
    ObjectInterface_140b16fa0* pObjectInterface;
    uint32_t Type;
    uint32_t pad;
    void* mValue;
};
} }

class Allocator_140b16fa0 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* p);
};

extern Allocator_140b16fa0* Scaleform_Memory_pGlobalHeap;
extern void* DAT_142d1bd98[];
extern void* DAT_142d1be48[];

class GameMenuBase_140b16fa0 {
public:
    uint8_t unk08[0xe0 - 0x08];
protected:
    virtual ~GameMenuBase_140b16fa0();
};

class ExamineConfirmMenu : public GameMenuBase_140b16fa0 {
public:
    Scaleform::GFx::Value_140b16fa0 ConfirmObj;
    uint8_t unk100[0x20];
    void* ExamineConfirmMenu_scalar_deleting_destructor(uint32_t flags);
    ~ExamineConfirmMenu();
};

void* ExamineConfirmMenu::ExamineConfirmMenu_scalar_deleting_destructor(uint32_t flags)
{
    *(void***)this = DAT_142d1bd98;
    *(void***)((uint8_t*)this + 0x10) = DAT_142d1be48;
    ConfirmObj.Clear();
    this->GameMenuBase::~GameMenuBase_140b16fa0();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace f4m_140b16fa0
#pragma pop_macro("GameMenuBase_140b16fa0")
#pragma pop_macro("ObjectInterface_140b16fa0")
#pragma pop_macro("Value_140b16fa0")

// @f4 0x140b17020
// ExamineConfirmMenu::InitData::`scalar deleting destructor'
namespace f4m_140b17030 {
extern "C" void* DAT_142d1bd50;
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct InitData_140b17030 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" InitData_140b17030* ExamineConfirmMenu_InitData_scalar_deleting_destructor(InitData_140b17030* self, uint32_t flags)
{
    self->vtable = &DAT_142d1bd50;
    BSFixedStringCS_dtor(&self->unk10);
    BSFixedString_dtor(&self->unk08);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140b17030

// @f4 0x140b17090
// ExamineConfirmMenu::InitDataBuild::`scalar deleting destructor'
namespace f4m_140b170a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    void* m28; // +0x28
    uint8_t pad30[0x8];
    int m38; // +0x38
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d1bd50[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);
void* BSFixedString_dtor(void*);
void* BSFixedStringCS_dtor(void*);

Object* ExamineConfirmMenu_InitDataBuild_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m28 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m28, apArg2);
        apArg1->m38 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m38);
    BSTArrayHeapAllocator_dtor(&apArg1->m28);
    apArg1->m0 = DAT_142d1bd50;
    BSFixedStringCS_dtor(&apArg1->m10);
    BSFixedString_dtor(&apArg1->m8);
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
}   // namespace f4m_140b170a0

// @f4 0x140b17130
// ExamineConfirmMenu::InitDataRepairFailure::`scalar deleting destructor'
namespace f4m_140b17140 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x1f];
    unsigned char m30; // +0x30
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d1bd50[];
extern unsigned char DAT_1438cc980[];
void* BSTScatterTableBase_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* BSFixedStringCS_dtor(void*);

void* ExamineConfirmMenu_InitDataRepairFailure_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor(&apArg1->m30, apArg2);
    apArg1->m0 = DAT_142d1bd50;
    BSFixedStringCS_dtor(&apArg1->m10);
    BSFixedString_dtor(&apArg1->m8);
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
}   // namespace f4m_140b17140

// @f4 0x140b171b0
// ExamineConfirmMenu::InitDataScrap::`scalar deleting destructor'
namespace f4m_140b171c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void ExamineConfirmMenu_InitDataScrap_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ExamineConfirmMenu_InitDataScrap_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ExamineConfirmMenu_InitDataScrap_dtor(apArg1, apArg2);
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
}   // namespace f4m_140b171c0

// @f4 0x140b17290
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESBoundObject *,unsigned int,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140b172a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140b172a0

// @f4 0x140b172f0
// BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:301
namespace f4m_140b17300 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140b17300

// @f4 0x140b17350
// BSTScatterTableBase<BSTScatterTableTraits<TESBoundObject *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTScatterTableHeapAllocator<BSTScatterTableE   bstscattertable.h:1133
namespace f4m_140b17360 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_140b17360

// @f4 0x140b17440
// BSTScatterTableKernel<BSTScatterTableTraits<TESBoundObject *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESBoundObject *>,BSTScatterTableHeapAllocator<BSTScatterTabl   bstscattertable.h:148
namespace f4m_140b17450 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140b17450

// @f4 0x140b17450
// UserEvents::QAccept   usereventdefines.h:100
namespace f4m_140b17460 {
extern int DAT_145a671a0;
extern unsigned char DAT_145a67198[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QAccept_2_destroy_AcceptStr_2();

void* UserEvents_QAccept()
{
    if ((DAT_145a671a0 & 1) == 0)
    {
        DAT_145a671a0 = DAT_145a671a0 | 1;
        BSFixedString_ctor(DAT_145a67198, "Accept");
        atexit_f(QAccept_2_destroy_AcceptStr_2);
    }
    return DAT_145a67198;
}
}   // namespace f4m_140b17460

// @f4 0x140b174d0
// UserEvents::QLeftStick   usereventdefines.h:129
namespace f4m_140b174e0 {
extern int DAT_145a671b0;
extern unsigned char DAT_145a671a8[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QLeftStick_2_destroy_LeftStickStr_2();

void* UserEvents_QLeftStick()
{
    if ((DAT_145a671b0 & 1) == 0)
    {
        DAT_145a671b0 = DAT_145a671b0 | 1;
        BSFixedString_ctor(DAT_145a671a8, "LeftStick");
        atexit_f(QLeftStick_2_destroy_LeftStickStr_2);
    }
    return DAT_145a671a8;
}
}   // namespace f4m_140b174e0

// @f4 0x142a835a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a835b0 {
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
}   // namespace f4m_142a835b0

// @f4 0x142a835d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a835e0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a835e0

// @f4 0x142a835e0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a835f0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a835f0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a835f0

// @f4 0x142a83630
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a83640 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a83640

// @f4 0x142a83640
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a83650 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a83650

// @f4 0x142a83650
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a83660 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a83660

// @f4 0x142a83660
// `dynamic initializer for 'g_ExamineConfirmMenuFactory''   examineconfirmmenu.cpp:11
namespace f4m_142a83670 {
extern "C" void* DAT_1458d0898;
extern "C" char DAT_145a66dd0;
extern "C" void* UI_ctor(void* p);
extern "C" void UI_RegisterMenu(void* p, const char* name, void (*fn)(), int flags);
extern "C" void TMenuFactory_CreateMenu();

void init_g_ExamineConfirmMenuFactory()
{
    void* p = DAT_1458d0898;
    if (!p) {
        p = UI_ctor(&DAT_145a66dd0);
        DAT_1458d0898 = p;
    }
    UI_RegisterMenu(p, "ExamineConfirmMenu", TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142a83670

// @f4 0x142bcbf00
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcbf10 {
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
}   // namespace f4m_142bcbf10

// @f4 0x142bcbf60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bcbf70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bcbf70

// @f4 0x142bcbf70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bcbf80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bcbf80

// @f4 0x142bcbf80
// `UserEvents::QAccept'::`2'::`dynamic atexit destructor for 'AcceptStr''
namespace f4m_142bcbf90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a67198;
void BSFixedString_dtor(void *object);

void QAccept_2_destroy_AcceptStr_2() { BSFixedString_dtor(&DAT_145a67198); }
}   // namespace f4m_142bcbf90

// @f4 0x142bcbf90
// `UserEvents::QLeftStick'::`2'::`dynamic atexit destructor for 'LeftStickStr''
namespace f4m_142bcbfa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a671a8;
void BSFixedString_dtor(void *object);

void QLeftStick_2_destroy_LeftStickStr_2() { BSFixedString_dtor(&DAT_145a671a8); }
}   // namespace f4m_142bcbfa0
