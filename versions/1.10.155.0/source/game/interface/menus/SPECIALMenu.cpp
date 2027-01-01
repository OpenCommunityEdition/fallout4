#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "Setting.h"
#include <string.h>
#include <ctype.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"

// @f4 0x140bb85a0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bb85b0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bb85b0

// @f4 0x140bb85f0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bb8600 {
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
}   // namespace f4m_140bb8600

// @f4 0x140bb8640
// SPECIALMenuEvent::RegisterSink   specialmenu.cpp:587
namespace f4m_140bb8650 {
struct Object;
struct Owner;
Owner* SPECIALMenuEvent_QSource(Object* object);
void BSTEventSource_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void SPECIALMenuEvent_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink(SPECIALMenuEvent_QSource(object), object);
}
}   // namespace f4m_140bb8650

// @f4 0x140bb8670
// SPECIALMenuEvent::UnregisterSink   specialmenu.cpp:592
namespace f4m_140bb8680 {
struct Object;
struct Owner;
Owner* SPECIALMenuEvent_QSource(Object* object);
void BSTEventSource_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void SPECIALMenuEvent_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink(SPECIALMenuEvent_QSource(object), object);
}
}   // namespace f4m_140bb8680

// @f4 0x140bb86a0
// SPECIALMenuEvent::Notify   specialmenu.cpp:597
namespace f4m_140bb86b0 {
char* SPECIALMenuEvent_QSource();
void BSTEventSource_Notify(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void SPECIALMenuEvent_Notify(char* arg0, uint8_t arg1)
{
    struct Local20 {
        char* f0;
        uint8_t f8;
    };
    Local20 out1;
    out1.f0 = arg0;
    out1.f8 = arg1;
    char* result1 = SPECIALMenuEvent_QSource();
    BSTEventSource_Notify(result1, &out1);
}
}   // namespace f4m_140bb86b0

// @f4 0x140bb86d0
// SPECIALMenuEvent::QSource   specialmenu.cpp:602
namespace f4m_140bb86e0 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_f(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140bb86e0 {
public:
    BSTEventSource_140bb86e0() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t DAT_145a68ae8;
extern BSTEventSource_140bb86e0 eventSource_f;
void QSource_2_destroy_eventSource();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140bb86e0* GetEventSource_140bb86e0()
{
    if (!(DAT_145a68ae8 & 1)) {
        DAT_145a68ae8 |= 1;
        eventSource_f.BSTEventSource_140bb86e0::BSTEventSource_140bb86e0();
        atexit_f(QSource_2_destroy_eventSource);
    }
    return &eventSource_f;
}
}   // namespace f4m_140bb86e0

// @f4 0x140bb8c00
// SPECIALMenu::OnButtonEventRelease   specialmenu.cpp:314
namespace f4m_140bb8c10 {
struct BSStringPoolEntry_140bb8c10;

struct BSFixedString_140bb8c10 {
    BSStringPoolEntry_140bb8c10* pData;
};

struct SPECIALMenu_140bb8c10 {
    uint64_t pad00[4];
    void* objectInterface;
    uint32_t flags;
    uint32_t pad2C;
    void* movieRoot;
};

struct GFxValue_140bb8c10 {
    void* object;
    uint32_t type;
    uint32_t pad0C;
    union {
        uint8_t boolean;
        void* pointer;
    } data;
};

extern BSFixedString_140bb8c10 DAT_145a66dc0;
extern uint32_t DAT_145a66dc8;
extern BSFixedString_140bb8c10 DAT_145a66db0;
extern uint32_t DAT_145a66db8;
extern uint8_t QYButton_2_destroy_YButtonStr;
extern uint8_t QXButton_2_destroy_XButtonStr;
extern const char DAT_142d252f8[];
extern const char DAT_142d18538[];
extern const char DAT_142d18530[];
extern const char DAT_142d25308[];

extern "C" BSFixedString_140bb8c10* BSFixedString_ctor(BSFixedString_140bb8c10* str, const char* text);
extern "C" void atexit_f(void* obj);
extern "C" bool Value_ObjectInterface_GetMember(void* objectInterface, void* movieRoot, const char* name, GFxValue_140bb8c10* value, bool isDisplay);
extern "C" void SPECIALMenu_ConfirmReset(SPECIALMenu_140bb8c10* menu);
extern "C" void SPECIALMenu_TryAccept(SPECIALMenu_140bb8c10* menu);
extern "C" const BSFixedString_140bb8c10* UserEvents_QAccept();
extern "C" const BSFixedString_140bb8c10* UserEvents_QCancel();
extern "C" bool Value_ObjectInterface_Invoke(void* objectInterface, void* movieRoot, GFxValue_140bb8c10* result, const char* name, const GFxValue_140bb8c10* args, uint64_t count, bool isDisplay);
extern "C" void Value_ObjectInterface_ObjectRelease(void* object, GFxValue_140bb8c10* value, void* data);

bool SPECIALMenu_OnButtonEventRelease(SPECIALMenu_140bb8c10* menu, const BSFixedString_140bb8c10* button)
{
    bool handled = true;
    GFxValue_140bb8c10 value;
    value.object = 0;
    value.type = 0;
    Value_ObjectInterface_GetMember(menu->objectInterface, menu->movieRoot, DAT_142d252f8, &value, (menu->flags & 0x8F) == 0xA);

    if (!(DAT_145a66dc8 & 1)) {
        DAT_145a66dc8 |= 1;
        BSFixedString_ctor(&DAT_145a66dc0, DAT_142d18538);
        atexit_f(&QYButton_2_destroy_YButtonStr);
    }
    if (button->pData == DAT_145a66dc0.pData) {
        if (!value.data.boolean)
            SPECIALMenu_ConfirmReset(menu);
    } else {
        if (!(DAT_145a66db8 & 1)) {
            DAT_145a66db8 |= 1;
            BSFixedString_ctor(&DAT_145a66db0, DAT_142d18530);
            atexit_f(&QXButton_2_destroy_XButtonStr);
        }
        if (button->pData == DAT_145a66db0.pData) {
            if (!value.data.boolean)
                SPECIALMenu_TryAccept(menu);
        } else if (button->pData == UserEvents_QAccept()->pData) {
            if (!value.data.boolean)
                Value_ObjectInterface_Invoke(menu->objectInterface, menu->movieRoot, 0, DAT_142d25308, 0, 0, (menu->flags & 0x8F) == 0xA);
        } else if (button->pData == UserEvents_QCancel()->pData) {
            if (!value.data.boolean)
                Value_ObjectInterface_Invoke(menu->objectInterface, menu->movieRoot, 0, "DecrementPoints", 0, 0, (menu->flags & 0x8F) == 0xA);
        } else {
            handled = false;
        }
    }

    if ((uint8_t)(value.type >> 6) & 1)
        Value_ObjectInterface_ObjectRelease(value.object, &value, value.data.pointer);

    return handled;
}
}   // namespace f4m_140bb8c10

// @f4 0x140bb8db0
// SPECIALMenu::MapCodeObjectFunctions   specialmenu.cpp:164
namespace f4m_140bb8dc0 {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void SPECIALMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "initMenu", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "modValue", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "startEditText", 2);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "endEditText", 3);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "tryCloseMenu", 4);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "playSound", 5);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "PlayPerkSound", 6);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "StopPerkSound", 7);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "confirmResetPoints", 8);
}
}   // namespace f4m_140bb8dc0

// @f4 0x140bb8e80
// SPECIALMenu::Call   specialmenu.cpp:241
#pragma push_macro("SF_INLINE")
namespace f4m_140bb8e90 {
// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool PushBack(void* data, const Value& value);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    // src: PC_PDB_2019 (bound name; the game keeps it out of line)
    const Value& operator=(const Value& src);
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool IsString() const { return GetType() == VT_String; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsNumber() const { return GetType() == VT_Number; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool GetBool() const { return mValue.BValue; }
    int GetInt() const { return mValue.IValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    double GetNumber() const { return mValue.NValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    SF_INLINE void SetUInt(unsigned int v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_UInt;
        mValue.UIValue = v;
    }
    SF_INLINE void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }
    SF_INLINE void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

class Movie;

// A call from a movie into game code.  src: PC_PDB_2019 (class name and layout)
class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        unsigned int ArgCount;
        void* pUserData;
    };
};

}  // namespace GFx
}  // namespace Scaleform

// The SPECIAL points a new character gets.  src: PC_PDB_2019 (bound name)
extern SettingT<GameSettingCollection> uSPECIALPoints;

// The input context map.  src: PC_PDB_2019 (class name)
class ControlMap {
public:
    // src: PC_PDB_2019 (bound name)
    void SetTextEntryMode(bool enabled);
};
// The control map.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* DAT_1459da210;

// The on-screen keyboard.  src: PC_PDB_2019 (class name)
class BSVirtualKeyboardDevice {
public:
    // What the keyboard shows and where its text goes.  src: modding community (CommonLibF4 kbInfo); layout src:
    // reasoned (the stores below)
    struct kbInfo {
        kbInfo() : startingText(0), doneCallback(0), cancelCallback(0), userParam(0), maxChars(64), screenWidth(0),
            bReserved(false), bPassword(false) {}
        const char* startingText;
        void (*doneCallback)(void* userParam, const char* text);
        void (*cancelCallback)(void* userParam);
        void* userParam;
        unsigned int maxChars;
        unsigned int screenWidth;
        bool bReserved;
        bool bPassword;
    };
    virtual ~BSVirtualKeyboardDevice();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Start(const kbInfo& info);
};

// The input devices.  src: PC_PDB_2019 (class name)
class BSInputDeviceManager {
public:
    // src: PC_PDB_2019 (bound name)
    BSVirtualKeyboardDevice* QVkeyboard();
};
// The input device manager singleton.  src: reasoned
extern BSInputDeviceManager* DAT_145a5f668;

// The game's helpers for menus.  src: PC_PDB_2019 (namespace name)
class ActorValueInfo;
namespace UIUtils {
    // src: PC_PDB_2019 (bound names)
    void PlayMenuSound(const char* sound);
    const ActorValueInfo& GetSPECIALActorValueInfo(unsigned int index);
}

// Something with actor values.  src: PC_PDB_2019 (class name); virtual order src: modding community (CommonLibF4)
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info);
    virtual float GetPermanentActorValue(const ActorValueInfo& info);
    virtual float GetBaseActorValue(const ActorValueInfo& info);
    virtual void SetBaseActorValue(const ActorValueInfo& info, float value);
};

// A form's name.  src: PC_PDB_2019 (class name); virtual order src: modding community (CommonLibF4 BaseFormComponent
// and TESFullName)
class TESFullName {
public:
    virtual ~TESFullName();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(TESFullName* component);
    virtual void CopyComponentFrom(TESFullName* component, void* form);
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;
};

// A character form.  src: PC_PDB_2019 (class name); layout src: reasoned (the name component at +120)
class TESNPC {
public:
    uint8_t pad000[0x120];
    TESFullName fullName;   // +120
};

// An actor.  src: PC_PDB_2019 (class name); layout src: reasoned (the actor values at +58)
class Actor {
public:
    // src: PC_PDB_2019 (bound name)
    TESNPC* GetNPC() const;
    uint8_t pad00[0x58];
    ActorValueOwner actorValues;   // +58
};

// The player.  src: PC_PDB_2019 (class name)
class PlayerCharacter : public Actor {
};
// The player singleton.  src: reasoned
extern PlayerCharacter* pPlayer;

// A handle on a playing sound.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BSSoundHandle {
public:
    // BSSoundHandle::Stop  // src: PC_PDB_2019 0x141ac8110
    bool BSSoundHandle_Stop();
    bool Stop() { return BSSoundHandle_Stop(); }

    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;
};

// The character's SPECIAL menu.  src: PC_PDB_2019 (class name); layout src: reasoned (the uses below)
class SPECIALMenu {
public:
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
    // src: PC_PDB_2019 (bound name)
    void SetPlayerName(const char* name);
protected:
    // src: PC_PDB_2019 (bound names)
    void InitMenu(Scaleform::GFx::Value& menuObj);
    void UpdateMenu();
    void TryAccept();
    void ConfirmReset();
    void PlayPerkSound(const char* sound);

    uint8_t pad08[0x100];
    BSSoundHandle hPerkSound;   // +108
};

// The keyboard's callbacks for the player's name; unnamed in the game's symbols.  src: reasoned
void SPECIALMenu_VirtualKeyboardDone(void* userParam, const char* text);
void SPECIALMenu_VirtualKeyboardUserCancelled(void* userParam);

// Handles a call from the SPECIAL menu's movie: sets the menu up, changes one SPECIAL value, asks for and sets the
// player's name, accepts or resets the menu, and plays and stops its sounds.
// src: PC_PDB_2019 0x140bb8e90
void SPECIALMenu::Call(const Scaleform::GFx::FunctionHandler::Params& params)
{
    switch (static_cast<int>(reinterpret_cast<intptr_t>(params.pUserData))) {
    case 0:
        InitMenu(params.pArgs[0]);
        UpdateMenu();
        params.pRetVal->SetUInt(uSPECIALPoints.uValue.u);
        break;
    case 1:
        if (params.ArgCount == 2 && params.pArgs[0].IsInt() && params.pArgs[1].IsInt()) {
            const ActorValueInfo& info = UIUtils::GetSPECIALActorValueInfo(params.pArgs[0].GetInt() - 1);
            ActorValueOwner& owner = pPlayer->actorValues;
            int change = params.pArgs[1].GetInt();
            owner.SetBaseActorValue(info, owner.GetBaseActorValue(info) + static_cast<float>(change));
        }
        UpdateMenu();
        break;
    case 2: {
        DAT_1459da210->SetTextEntryMode(true);
        params.pRetVal->SetBoolean(true);
        BSVirtualKeyboardDevice::kbInfo info;
        info.userParam = this;
        info.startingText = pPlayer->GetNPC()->fullName.GetFullName();
        info.doneCallback = SPECIALMenu_VirtualKeyboardDone;
        info.cancelCallback = SPECIALMenu_VirtualKeyboardUserCancelled;
        DAT_145a5f668->QVkeyboard()->Start(info);
        break;
    }
    case 3:
        if (params.ArgCount == 1 && params.pArgs[0].IsString()) {
            SetPlayerName(params.pArgs[0].GetString());
        }
        DAT_1459da210->SetTextEntryMode(false);
        break;
    case 4:
        TryAccept();
        break;
    case 5:
        UIUtils::PlayMenuSound(params.pArgs[0].GetString());
        break;
    case 8:
        ConfirmReset();
        break;
    case 6:
        if (params.ArgCount == 1 && params.pArgs[0].IsString()) {
            PlayPerkSound(params.pArgs[0].GetString());
        }
        break;
    case 7:
        hPerkSound.Stop();
        break;
    }
}
}   // namespace f4m_140bb8e90
#pragma pop_macro("SF_INLINE")

// @f4 0x140bb9150
// SPECIALMenu::SetPlayerName   specialmenu.cpp:498
namespace f4m_140bb9160 {
struct Object {
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Method4();
    virtual void Method5();
    virtual void Method6();
    virtual void Method7();
    virtual void Method8();
    virtual void Method9();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Update(uint32_t);
    void* f008;
    void* f010;
    void* f018;
    void* f020;
    void* f028;
    void* f030;
    void* f038;
    void* f040;
    void* f048;
    void* f050;
    void* f058;
    void* f060;
    void* f068;
    void* f070;
    void* f078;
    void* f080;
    void* f088;
    void* f090;
    void* f098;
    void* f0A0;
    void* f0A8;
    void* f0B0;
    void* f0B8;
    void* f0C0;
    void* f0C8;
    void* f0D0;
    void* f0D8;
    void* f0E0;
    void* f0E8;
    void* f0F0;
    void* f0F8;
    void* f100;
    void* f108;
    void* f110;
    void* f118;
    void* f120;
    void* component;
};
struct Event { void* value; bool flag; };
extern void* pPlayer;
extern __declspec(thread) int etMemContextS;
Object* Actor_GetNPC(void*);
void BGSLocalizedString_SetString(void*, void*);
void* SPECIALMenuEvent_QSource();
void BSTEventSource_Notify(void*, Event*);
void SPECIALMenu_SetPlayerName(void*, void* value)
{
    Object* object = Actor_GetNPC(pPlayer);
    int saved = etMemContextS;
    etMemContextS = 0x62;
    BGSLocalizedString_SetString(&object->component, value);
    etMemContextS = saved;
    Actor_GetNPC(pPlayer)->Update(0x20);
    Event event = { value, false };
    BSTEventSource_Notify(SPECIALMenuEvent_QSource(), &event);
}
}   // namespace f4m_140bb9160

// @f4 0x140bb9210
// SPECIALMenu::VirtualKeyboardDone   specialmenu.cpp:180
namespace f4m_140bb9220 {
class SPECIALMenu
{
public:
    void SetPlayerName(const char* playerName);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8;
    bool nameEntryDone;     // 0xe0
};

// Called by the virtual keyboard when the name entry ends; no text means that nothing was entered.
void SPECIALMenu_VirtualKeyboardDone(SPECIALMenu* menu, const char* enteredName)
{
    menu->nameEntryDone = true;
    if (enteredName)
        menu->SetPlayerName(enteredName);
}
}   // namespace f4m_140bb9220

// @f4 0x140bb9230
// SPECIALMenu::VirtualKeyboardUserCancelled   specialmenu.cpp:200
namespace f4m_140bb9240 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void SPECIALMenu_OnVirtualKeyboardCancel(void* apThis);

void SPECIALMenu_VirtualKeyboardUserCancelled(void* apThis)
{
	if (apThis)
		SPECIALMenu_OnVirtualKeyboardCancel(apThis);
}
}   // namespace f4m_140bb9240

// @f4 0x140bb9c30
// SPECIALMenu::UpdateMenu   specialmenu.cpp:454
namespace f4m_140bb9c40 {
struct Movie;
struct MovieValue;
struct ObjectInterface { void* methods; Movie* movie; };
bool Value_ObjectInterface_SetMember(ObjectInterface*, void*, const char*, const MovieValue*, bool);
void Value_ObjectInterface_ObjectRelease(ObjectInterface*, MovieValue*, void*);
bool Value_ObjectInterface_GetElement(ObjectInterface*, void*, uint32_t, MovieValue*);

struct MovieValue {
    ObjectInterface* objectInterface;
    enum ValueType { Undefined, Boolean = 2, UInt = 4, Number = 5, String = 6, Array = 9, DisplayObject = 10, Mask = 0x8f };
    ValueType type;
    union {
        bool boolean;
        uint32_t integer;
        double number;
        const char* string;
        const char** managedString;
        void* object;
    } data;
    void* movieState;

    MovieValue() : objectInterface(0), type(Undefined) {}
    bool IsManaged() const { return (static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0; }
    ValueType Type() const { return static_cast<ValueType>(type & Mask); }
    void Set(const char* member, MovieValue& value) {
        Value_ObjectInterface_SetMember(objectInterface, data.object, member, &value, Type() == DisplayObject);
    }
    void Clear() {
        if (IsManaged()) {
            Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
    void AssignString(const char* value) {
        Clear();
        type = String;
        data.string = value;
    }
    void AssignUInt(uint32_t value) {
        Clear();
        type = UInt;
        data.integer = value;
    }
    bool At(uint32_t index, MovieValue& value) const { return Value_ObjectInterface_GetElement(objectInterface, data.object, index, &value); }
};

struct ActorValueInfo;
struct ActorValues {
    ActorValueInfo* absorbChance;
    ActorValueInfo* actionPoints;
    ActorValueInfo* aggression;
    ActorValueInfo* agility;
    ActorValueInfo* aimStability;
    ActorValueInfo* alchemy;
    ActorValueInfo* animationMult;
    ActorValueInfo* armorPerks;
    ActorValueInfo* assistance;
    ActorValueInfo* attackDamageMult;
    ActorValueInfo* blindness;
    ActorValueInfo* block;
    ActorValueInfo* bloodyMess;
    ActorValueInfo* bowSpeedBonus;
    ActorValueInfo* bowStaggerBonus;
    ActorValueInfo* brainCondition;
    ActorValueInfo* carryWeight;
    ActorValueInfo* charisma;
    ActorValueInfo* combatHealthRegenMult;
    ActorValueInfo* confidence;
    ActorValueInfo* critChance;
    ActorValueInfo* damageResist;
    ActorValueInfo* deafness;
    ActorValueInfo* enchanting;
    ActorValueInfo* endurance;
    ActorValueInfo* enduranceCondition;
    ActorValueInfo* experience;
    ActorValueInfo* health;
    ActorValueInfo* healRateMult;
    ActorValueInfo* idleChatterTimeMin;
    ActorValueInfo* idleChatterTimeMax;
    ActorValueInfo* ignoreCrippledLimbs;
    ActorValueInfo* intelligence;
    ActorValueInfo* invisibility;
    ActorValueInfo* kARMA;
    ActorValueInfo* leftAttackCondition;
    ActorValueInfo* leftItemCharge;
    ActorValueInfo* leftMobilityCondition;
    ActorValueInfo* leftWeaponSpeedMult;
    ActorValueInfo* lockpicking;
    ActorValueInfo* luck;
    ActorValueInfo* mass;
    ActorValueInfo* meleeDamage;
    ActorValueInfo* morality;
    ActorValueInfo* movementNoiseMult;
    ActorValueInfo* nightEye;
    ActorValueInfo* perception;
    ActorValueInfo* perceptionCondition;
    ActorValueInfo* pickpocket;
    ActorValueInfo* poisonResist;
    ActorValueInfo* powerArmorBattery;
    ActorValueInfo* powerArmorHeadCondition;
    ActorValueInfo* powerArmorTorsoCondition;
    ActorValueInfo* powerArmorLeftArmCondition;
    ActorValueInfo* powerArmorRightArmCondition;
    ActorValueInfo* powerArmorLeftLegCondition;
    ActorValueInfo* powerArmorRightLegCondition;
    ActorValueInfo* radHealthMax;
    ActorValueInfo* rads;
    ActorValueInfo* fatigueAPMax;
    ActorValueInfo* fatigue;
    ActorValueInfo* reflectDamage;
    ActorValueInfo* conditionRate;
    ActorValueInfo* rightAttackCondition;
    ActorValueInfo* rightItemCharge;
    ActorValueInfo* rightMobilityCondition;
    ActorValueInfo* rotationSpeedCondition;
    ActorValueInfo* shieldPerks;
    ActorValueInfo* shoutRecoveryMult;
    ActorValueInfo* sneak;
    ActorValueInfo* speechcraft;
    ActorValueInfo* speedMult;
    ActorValueInfo* unusedStamina;
    ActorValueInfo* strength;
};
struct ActorValueOwner {
    virtual ~ActorValueOwner();
    virtual float GetValue(ActorValueInfo*);
    virtual float GetPermanentValue(ActorValueInfo*);
    virtual float GetBaseValue(ActorValueInfo*);
};
struct Player { unsigned char referenceBase[0x58]; ActorValueOwner values; };
extern Player* pPlayer;
struct FullName;
struct FullNameMethods {
    void* componentMethods[8];
    const char* (*getName)(FullName*);
};
struct FullName { FullNameMethods* methods; };
struct ActorBase { unsigned char actorBaseData[0x120]; FullName name; };
ActorBase* Actor_GetNPC(Player*);
ActorValues* BSTSingletonImplicit_QInstance();
struct SpecialMenu { unsigned char menuBase[0xe8]; MovieValue entries; };

void SPECIALMenu_UpdateMenu(SpecialMenu* menu) {
    if (menu->entries.Type() != MovieValue::Array) return;
    MovieValue entry, value;
    menu->entries.At(0, entry);
    FullName& name = Actor_GetNPC(pPlayer)->name;
    value.AssignString(name.methods->getName(&name));
    entry.Set("text", value);
    menu->entries.At(1, entry);
    {
        ActorValueOwner& owner = pPlayer->values;
        ActorValueInfo* stat = BSTSingletonImplicit_QInstance()->strength;
        value.AssignUInt(static_cast<uint32_t>(owner.GetBaseValue(stat)));
    }
    entry.Set("value", value);
    menu->entries.At(2, entry);
    {
        ActorValueOwner& owner = pPlayer->values;
        ActorValueInfo* stat = BSTSingletonImplicit_QInstance()->perception;
        value.AssignUInt(static_cast<uint32_t>(owner.GetBaseValue(stat)));
    }
    entry.Set("value", value);
    menu->entries.At(3, entry);
    {
        ActorValueOwner& owner = pPlayer->values;
        ActorValueInfo* stat = BSTSingletonImplicit_QInstance()->endurance;
        value.AssignUInt(static_cast<uint32_t>(owner.GetBaseValue(stat)));
    }
    entry.Set("value", value);
    menu->entries.At(4, entry);
    {
        ActorValueOwner& owner = pPlayer->values;
        ActorValueInfo* stat = BSTSingletonImplicit_QInstance()->charisma;
        value.AssignUInt(static_cast<uint32_t>(owner.GetBaseValue(stat)));
    }
    entry.Set("value", value);
    menu->entries.At(5, entry);
    {
        ActorValueOwner& owner = pPlayer->values;
        ActorValueInfo* stat = BSTSingletonImplicit_QInstance()->intelligence;
        value.AssignUInt(static_cast<uint32_t>(owner.GetBaseValue(stat)));
    }
    entry.Set("value", value);
    menu->entries.At(6, entry);
    {
        ActorValueOwner& owner = pPlayer->values;
        ActorValueInfo* stat = BSTSingletonImplicit_QInstance()->agility;
        value.AssignUInt(static_cast<uint32_t>(owner.GetBaseValue(stat)));
    }
    entry.Set("value", value);
    menu->entries.At(7, entry);
    {
        ActorValueOwner& owner = pPlayer->values;
        ActorValueInfo* stat = BSTSingletonImplicit_QInstance()->luck;
        value.AssignUInt(static_cast<uint32_t>(owner.GetBaseValue(stat)));
    }
    entry.Set("value", value);
    value.Clear();
    entry.Clear();
}
}   // namespace f4m_140bb9c40

// @f4 0x140bba160
// SPECIALMenu::PlayPerkSound   specialmenu.cpp:568
namespace f4m_140bba170 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x108];
    unsigned char m108; // +0x108
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

Object2* BGSAudio_GetSoundDescriptor(void*, void*);
void BSSoundHandle_Play(void*);
void BSSoundHandle_Stop(void*);
void* BSAudioManager_QInstance();
void BSAudioManager_GetSoundHandle(void*, void*, void*, float, int, __int64);

void SPECIALMenu_PlayPerkSound(Object* __restrict apArg1, void* apArg2)
{
    Object2* result = (Object2*)(BGSAudio_GetSoundDescriptor(apArg2, apArg2));
    BSSoundHandle_Stop(&apArg1->m108);
    if (result != 0)
    {
        BSAudioManager_GetSoundHandle((BSAudioManager_QInstance()), &apArg1->m108, &result->m20, 0.0f, 0x10u, 0);
        BSSoundHandle_Play(&apArg1->m108);
    }
}
}   // namespace f4m_140bba170

// @f4 0x140bba5f0
// `anonymous namespace'::LoadValidChars   specialmenu.cpp:55
namespace f4m_140bba600 {
struct BSResourceNiBinaryStream {
    struct Functions {
        void (*destroy)(BSResourceNiBinaryStream*);
        bool (*valid)(BSResourceNiBinaryStream*);
    } *functions;
    size_t streamPosition;
    void* stream;
    void* buffer;
    size_t position;
    unsigned lastError;
    bool valid() { return functions->valid(this); }
    void BSResourceNiBinaryStream_ctor(const char* path, bool writeable, void* location, bool flag);
    int BSResourceNiBinaryStream_GetLine(char* dst, unsigned size, int delimiter);
    void BSResourceNiBinaryStream_dtor();
};
extern char DAT_145a68840[512];
extern const char* DAT_1437822e8;
static char* findNameKey(char* line, char* key) {
    int lineLength = int(strlen(line));
    int keyLength = int(strlen(key));

    for (int start = 0; start < lineLength - keyLength + 1; ++start) {
        int j;
        for (j = 0; j < keyLength; ++j)
            if (tolower(line[start + j]) != tolower(key[j]))
                break;
        if (j == keyLength)
            return line + start;
    }
    return 0;
}
// The configuration option is named "validNameChars".
extern const char DAT_142d25248[15];
void LoadValidChars_f() {
    char key[sizeof(DAT_142d25248)];
    memcpy(key, DAT_142d25248, sizeof(key));
    if (!DAT_145a68840[0] && *DAT_1437822e8) {
        BSResourceNiBinaryStream stream;
        stream.BSResourceNiBinaryStream_ctor(DAT_1437822e8, 0, 0, false);
        if (stream.valid()) {
            char line[1024];
            bool found = false;
            while (!found && stream.BSResourceNiBinaryStream_GetLine(line, sizeof(line), '\n')) {
                char* keyAt = findNameKey(line, key);
                if (!keyAt) continue;
                keyAt += sizeof(key) - 1;
                if (strlen(keyAt) < sizeof(DAT_145a68840)) {
                    strcpy_s(DAT_145a68840, sizeof(DAT_145a68840), keyAt);
                    found = true;
                }
            }
        }
        stream.BSResourceNiBinaryStream_dtor();
    }
}
}   // namespace f4m_140bba600

// @f4 0x140bba840
// nsSPECIALMenu::ShowMenu   specialmenu.cpp:100
namespace f4m_140bba850 {
extern void* DAT_1458d0ac8;

void* InterfaceStrings_QSPECIALMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

void nsSPECIALMenu_ShowMenu()
{
    void* value = DAT_1458d0ac8;
    UIMessageQueue_AddMessage(value, InterfaceStrings_QSPECIALMenu(), 1);
}
}   // namespace f4m_140bba850

// @f4 0x140bba880
// <lambda_eda7781f55d3f87ee1380ed0acc270ca>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bba890 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_eda7781f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bba890

// @f4 0x140bba900
// <lambda_ab9564da090c5cf39541e201836119b2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bba910 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_ab9564da_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bba910

// @f4 0x140bba990
// <lambda_3d52713a0cfd09df815d459d7edbf093>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bba9a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_3d52713a_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140bba9a0

// @f4 0x140bba9b0
// <lambda_3d52713a0cfd09df815d459d7edbf093>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bba9c0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_3d52713a(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140bba9c0

// @f4 0x140bbaa00
// <lambda_6cad098c315437fb7459a5ba52e12549>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bbaa10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6cad098c_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140bbaa10

// @f4 0x140bbaa50
// <lambda_6cad098c315437fb7459a5ba52e12549>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bbaa60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6cad098c(ManagedObject* const& object)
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
}   // namespace f4m_140bbaa60

// @f4 0x140bbaae0
// Find<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *,ArrayEqualFunctor<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *,BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *>,BSTArrayHeapAllocator,B   bstarrayalg.h:197
namespace f4m_140bbaaf0 {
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
}   // namespace f4m_140bbaaf0

// @f4 0x140bbab30
// Find<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *,BSTArrayHeapAllocator,BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *>   bstarrayalg.h:220
namespace f4m_140bbab40 {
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
}   // namespace f4m_140bbab40

// @f4 0x140bbab80
// IsInArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *,ArrayEqualFunctor<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *,BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *>,BSTArrayHeapAlloca   bstarrayalg.h:305
namespace f4m_140bbab90 {
struct BSTEventSinkSPECIALMenuEvent_NameChangedEvent;  // BSTEventSink<SPECIALMenuEvent::NameChangedEvent>

// BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkSPECIALMenuEvent_NameChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<SPECIALMenuEvent::NameChangedEvent>*, BSTEventSink<SPECIALMenuEvent::NameChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkSPECIALMenuEvent_NameChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkSPECIALMenuEvent_NameChangedEvent* a, const BSTEventSinkSPECIALMenuEvent_NameChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkSPECIALMenuEvent_NameChangedEventPtrArray& array, BSTEventSinkSPECIALMenuEvent_NameChangedEvent*& key, BSTEventSinkSPECIALMenuEvent_NameChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkSPECIALMenuEvent_NameChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140bbab90

// @f4 0x140bbabe0
// IsInArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *,BSTArrayHeapAllocator,BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *>   bstarrayalg.h:310
namespace f4m_140bbabf0 {
struct BSTEventSinkSPECIALMenuEvent_NameChangedEvent;  // BSTEventSink<SPECIALMenuEvent::NameChangedEvent>

// BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkSPECIALMenuEvent_NameChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkSPECIALMenuEvent_NameChangedEventPtrArray& array, BSTEventSinkSPECIALMenuEvent_NameChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkSPECIALMenuEvent_NameChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140bbabf0

// @f4 0x140bbac40
// BSGFxObject::make_unique_ptr<BSGFxShaderFXTarget,BSGFxShaderFXTarget,char const [14]>   bsgfxobject.h:91
namespace f4m_140bbac50 {
struct Object {
    virtual void* Destroy(unsigned int flags);
};

Object* BSGFxShaderFXTarget_ctor(void* memory, void* source, void* argument);
void* MemoryManager_Allocate(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Constructs a new object from a source and stores it in a smart-pointer slot, releasing the old one.
void BSGFxObject_make_unique_ptr(Object** slot, char* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    Object* created;
    if (memory) {
        if (source)
            source += 8;
        created = BSGFxShaderFXTarget_ctor(memory, source, argument);
    } else {
        created = 0;
    }
    void* self = &slot;
    if (slot != self) {
        if (created != *slot) {
            if (*slot)
                (*slot)->Destroy(1);
            *slot = created;
        }
    } else if (created) {
        created->Destroy(1);
    }
}
}   // namespace f4m_140bbac50

// @f4 0x140bbad10
// BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140bbad20 {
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
}   // namespace f4m_140bbad20

// @f4 0x140bbad50
// BSTEventSource<SPECIALMenuEvent::NameChangedEvent>::BSTEventSource<SPECIALMenuEvent::NameChangedEvent>   bstevent.h:126
namespace f4m_140bbad60 {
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
struct LockedLists140BBAD60 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140BBAD60();
};

// Starts unlocked with empty lists.
LockedLists140BBAD60::LockedLists140BBAD60() : flag(false)
{
}
}   // namespace f4m_140bbad60

// @f4 0x140bbadc0
// TMenuFactory<SPECIALMenu,&g_pSPECIALMenuNameA>::TMenuFactory<SPECIALMenu,&g_pSPECIALMenuNameA>   tmenufactory.h:39
namespace f4m_140bbadd0 {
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

// Registers the SPECIALMenu creator with the UI, creating the UI on first use.  src: STRING "SPECIALMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "SPECIALMenu", TMenuFactory_CreateMenu, argument);
    return registration;
}
}   // namespace f4m_140bbadd0

// @f4 0x140bbae50
// BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140bbae60 {
struct BSTEventSinkSPECIALMenuEvent_NameChangedEvent;  // BSTEventSink<SPECIALMenuEvent::NameChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkSPECIALMenuEvent_NameChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkSPECIALMenuEvent_NameChangedEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140bbae60

// @f4 0x140bbaeb0
// BSTEventSource<SPECIALMenuEvent::NameChangedEvent>::~BSTEventSource<SPECIALMenuEvent::NameChangedEvent>
namespace f4m_140bbaec0 {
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
}   // namespace f4m_140bbaec0

// @f4 0x140bbafb0
// nsSPECIALMenu::ConfirmResetPointsCallback::operator()   specialmenu.cpp:112
namespace f4m_140bbafc0 {
// Scaleform GFx::Value layout: object interface, type tag, object data.
struct GFxValue {
    void* objectInterface;
    unsigned int type;
    void* data;

    bool IsDisplayObject() const { return (type & 0x8f) == 0xa; }
};

struct ConfirmResetPointsCallback {
    char base[0x10];
    GFxValue* root;
};

// GFx::Value::ObjectInterface::Invoke(data, result, name, args, count, isDisplayObject)
extern void Value_ObjectInterface_Invoke(void* objectInterface, void* data, void* result,
                          const char* name, void* args, size_t count,
                          bool isDisplayObject);

static void Invoke(GFxValue* value, const char* name)
{
    Value_ObjectInterface_Invoke(value->objectInterface, value->data, NULL, name, NULL, 0,
                  value->IsDisplayObject());
}

void nsSPECIALMenu_ConfirmResetPointsCallback_op_call(ConfirmResetPointsCallback* callback, bool button)
{
    if (!button)
        Invoke(callback->root, "ResetPoints");
    else
        Invoke(callback->root, "CancelReset");
}
}   // namespace f4m_140bbafc0

// @f4 0x140bbb010
// nsSPECIALMenu::ConfirmResetPointsCallback::`scalar deleting destructor'
namespace f4m_140bbb020 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVConfirmResetPointsCallback@nsSPECIALMenu@@)
namespace nsSPECIALMenu {
    class ConfirmResetPointsCallback : public IMessageBoxCallback {
    public:
        virtual ~ConfirmResetPointsCallback() {}
    };
}

// src: RTTI (slot 0 of nsSPECIALMenu::ConfirmResetPointsCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsSPECIALMenu::ConfirmResetPointsCallback* object, unsigned int flags)
{
    object->nsSPECIALMenu::ConfirmResetPointsCallback::~ConfirmResetPointsCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140bbb020

// @f4 0x140bbb060
// SPECIALMenu::`scalar deleting destructor'
namespace f4m_140bbb070 {
extern "C" void SPECIALMenu_dtor(void *obj);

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
    void *SPECIALMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::SPECIALMenu_scalar_deleting_destructor(unsigned int flag)
{
    SPECIALMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_140bbb070

// @f4 0x140bbb0a0
// BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140bbb0b0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140bbb0b0

// @f4 0x140bbb100
// BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140bbb110 {
struct BSTEventSinkSPECIALMenuEvent_NameChangedEvent;  // BSTEventSink<SPECIALMenuEvent::NameChangedEvent>

// BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkSPECIALMenuEvent_NameChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkSPECIALMenuEvent_NameChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkSPECIALMenuEvent_NameChangedEvent*));
}
}   // namespace f4m_140bbb110

// @f4 0x140bbb140
// BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140bbb150 {
struct BSTEventSinkSPECIALMenuEvent_NameChangedEvent;  // BSTEventSink<SPECIALMenuEvent::NameChangedEvent>

// BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkSPECIALMenuEvent_NameChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkSPECIALMenuEvent_NameChangedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140bbb150

// @f4 0x140bbb1f0
// BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140bbb200 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140bbb200

// @f4 0x140bbb200
// BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140bbb210 {
struct BSTEventSinkSPECIALMenuEvent_NameChangedEvent;  // BSTEventSink<SPECIALMenuEvent::NameChangedEvent>

// BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkSPECIALMenuEvent_NameChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkSPECIALMenuEvent_NameChangedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkSPECIALMenuEvent_NameChangedEvent*));
}
}   // namespace f4m_140bbb210

// @f4 0x140bbb230
// BSTEventSource<SPECIALMenuEvent::NameChangedEvent>::Notify   bstevent.h:207
namespace f4m_140bbb240 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140bbb240Functor {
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
        Unknown140bbb240Functor functor;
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

class UnknownEvent140bbb240;
class Unknown140bbb240;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140bbb240 {
public:
    virtual ~UnknownSink140bbb240();
    virtual int ProcessEvent(const UnknownEvent140bbb240* event, Unknown140bbb240* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140bbb240 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140bbb240*> sinks;
    BSTArray<UnknownSink140bbb240*> pendingRegisters;
    BSTArray<UnknownSink140bbb240*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140bbb240* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140bbb240::BSTEventSource_Notify(const UnknownEvent140bbb240* event)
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
}   // namespace f4m_140bbb240

// @f4 0x140bbb530
// ActorValue::QINTELLIGENCE   actorvalue.h:223
namespace f4m_140bbb540 {
// ActorValue_QINTELLIGENCE: the pointer at +0x100 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_140bbb540 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    void*    value;  // 100
};

Inner_140bbb540* BSTSingletonImplicit_QInstance();

void* ActorValue_QINTELLIGENCE()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_140bbb540

// @f4 0x140bbb550
// BSTEventSource<SPECIALMenuEvent::NameChangedEvent>::RegisterSink   bstevent.h:131
namespace f4m_140bbb560 {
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
}   // namespace f4m_140bbb560

// @f4 0x140bbb700
// BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140bbb710 {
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
}   // namespace f4m_140bbb710

// @f4 0x140bbb760
// BSTEventSource<SPECIALMenuEvent::NameChangedEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140bbb770 {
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
}   // namespace f4m_140bbb770

// @f4 0x142a8a790
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a8a7a0 {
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
}   // namespace f4m_142a8a7a0

// @f4 0x142a8a7c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a8a7d0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a8a7d0

// @f4 0x142a8a7d0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a8a7e0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a8a7e0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a8a7e0

// @f4 0x142a8a820
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a8a830 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a8a830

// @f4 0x142a8a830
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a8a840 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a8a840

// @f4 0x142a8a840
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a8a850 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a8a850

// @f4 0x142a8a850
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a8a860 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a8a860

// @f4 0x142a8a870
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a8a880 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a8a880

// @f4 0x142a8a890
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a8a8a0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a8a8a0

// @f4 0x142a8a8a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a8a8b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a8a8b0

// @f4 0x142a8a8c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a8a8d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a8a8d0

// @f4 0x142a8a8e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a8a8f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a8a8f0

// @f4 0x142a8a900
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a8a910 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a8a910

// @f4 0x142a8a920
// `dynamic initializer for 'g_SPECIALMenuFactory''   specialmenu.cpp:41
namespace f4m_142a8a930 {
// InitSPECIALMenuUI: lazily create the shared UI object in its static storage,
// then register the SPECIAL menu page with its callback.
// src: reasoned name from the "SPECIALMenu" argument and the registration callee.
extern "C" {
extern void* DAT_1458d0898;   // singleton instance pointer
extern char  DAT_145a66dd0[]; // in-place storage for the singleton
void* UI_ctor(void* p); // construct the object at p
void  UI_RegisterMenu(void* obj, const char* page, void (*cb)(void*), int flags);
void  TMenuFactory_CreateMenu(void* obj); // callback invoked for the menu page
}

void InitSPECIALMenuUI()
{
    void* obj = DAT_1458d0898;
    if (!obj)
    {
        obj = UI_ctor(DAT_145a66dd0);
        DAT_1458d0898 = obj;
    }
    UI_RegisterMenu(obj, "SPECIALMenu", TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142a8a930

// @f4 0x142a8a960
// `dynamic initializer for 'sSalesmanActorID''   specialmenu.cpp:46
namespace f4m_142a8a970 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting sSalesmanActorID_f;   // INISetting "sSalesmanActorID:Interface"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_sSalesmanActorID();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sSalesmanActorID:Interface": registers it with the INISettingCollection.
// src: STRING "sSalesmanActorID:Interface" (the key of the setting at sSalesmanActorID_f)
void InitINISetting_sSalesmanActorID_Interface()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&sSalesmanActorID_f);
    etMemContextS = uiSaved;
    atexit_f(destroy_sSalesmanActorID);
}
}   // namespace f4m_142a8a970

// @f4 0x142a8a9c0
// `anonymous namespace'::`dynamic initializer for 'sValidNameCharsFile''   specialmenu.cpp:52
namespace f4m_142a8a9d0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_1437822e0;   // INISetting "sValidNameCharsFile:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_sValidNameCharsFile();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sValidNameCharsFile:General": registers it with the INISettingCollection.
// src: STRING "sValidNameCharsFile:General" (the key of the setting at DAT_1437822e0)
void InitINISetting_sValidNameCharsFile_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1437822e0);
    etMemContextS = uiSaved;
    atexit_f(destroy_sValidNameCharsFile);
}
}   // namespace f4m_142a8a9d0

// @f4 0x142a8aa20
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a8aa30 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a68a84;
extern float DAT_145a68a88;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a68a84 = fBS2HkScaleSC_f;
    DAT_145a68a88 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a8aa30

// @f4 0x142a8aa50
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a8aa60 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a68a74;
extern float DAT_145a68a78;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a68a74 = fHk2BSScaleSC;
    DAT_145a68a78 = fHk2BSScaleSC;
}
}   // namespace f4m_142a8aa60

// @f4 0x142bcfea0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcfeb0 {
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
void DestroyNiPtrArray_142bcfeb0() {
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
}   // namespace f4m_142bcfeb0

// @f4 0x142bcff00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bcff10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bcff10

// @f4 0x142bcff10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bcff20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bcff20

// @f4 0x142bcff20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bcff30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bcff30

// @f4 0x142bcff30
// `SPECIALMenuEvent::QSource'::`2'::`dynamic atexit destructor for 'eventSource''
namespace f4m_142bcff40 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145a68ac8;
extern ElementArray DAT_145a68ab0;
extern ElementArray DAT_145a68a98;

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
void QSource_2_destroy_eventSource() {
    DestroyArray(&DAT_145a68ac8);
    DestroyArray(&DAT_145a68ab0);
    DestroyArray(&DAT_145a68a98);
}
}   // namespace f4m_142bcff40

// @f4 0x142bd0020
// `dynamic atexit destructor for 'sSalesmanActorID''
namespace f4m_142bd0030 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sSalesmanActorID:Interface".
extern SettingT<INISettingCollection> sSalesmanActorID_f;

// Exit-time destructor of the INI setting "sSalesmanActorID:Interface".  src: STRING "sSalesmanActorID:Interface" (the setting's key)
void DestroyINISetting_sSalesmanActorID_Interface()
{
    sSalesmanActorID_f.~SettingT();
}
}   // namespace f4m_142bd0030

// @f4 0x142bd0060
// `anonymous namespace'::`dynamic atexit destructor for 'sValidNameCharsFile''
namespace f4m_142bd0070 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sValidNameCharsFile:General".
extern SettingT<INISettingCollection> DAT_1437822e0;

// Exit-time destructor of the INI setting "sValidNameCharsFile:General".  src: STRING "sValidNameCharsFile:General" (the setting's key)
void DestroyINISetting_sValidNameCharsFile_General()
{
    DAT_1437822e0.~SettingT();
}
}   // namespace f4m_142bd0070
