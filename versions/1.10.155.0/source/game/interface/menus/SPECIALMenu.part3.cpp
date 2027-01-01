#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "Setting.h"
#include <string.h>
#include <ctype.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"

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
