#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140a3dad0
// HUDMessages::HUDMessages   hudmessages.cpp:28
#pragma push_macro("SF_INLINE")
namespace f4m_140a3dae0 {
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
    SF_INLINE void SetString(const char* v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_String;
        mValue.pString = v;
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

}  // namespace GFx
}  // namespace Scaleform

// The colours of the HUD.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
};
// The colours of a shaded background.  src: PC_PDB_2019 (enum name); values src: reasoned
enum BackgroundColorTypes {
    kBackgroundColor_Normal = 0,
    kBackgroundColor_HUD = 1,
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

// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
struct ApplyColorUpdateEvent;

// The Scaleform callbacks an object takes.  src: PC_PDB_2019 (class name)
class UsesBSGFXFunctionHandler {
public:
    uint8_t pad00[0x18];
};
// A movie object the game holds.  src: PC_PDB_2019 (class name, bases and size)
class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    // src: PC_PDB_2019 (bound names)
    BSGFxObject(const Scaleform::GFx::Value& value);
    Scaleform::GFx::Value GetMember(const char* name) const;
};
// A display object of a movie.  src: PC_PDB_2019 (class name, bases and field names)
class BSGFxDisplayObject : public BSGFxObject {
public:
    virtual ~BSGFxDisplayObject();
    BSGFxDisplayObject* pParentDisplayObject;   // +40
    uint8_t InitialState[8];                    // +48
};
// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name, bases and field names)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    virtual ~BSGFxShaderFXTarget();
    // src: PC_PDB_2019 (bound names)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    void EnableVerticalGradient();

    uint8_t ShaderFX[0x38];                                  // +58
    PointerArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;     // +90
    HUDColorTypes eHUDColorType;                             // +A8
    BackgroundColorTypes eBackgroundColorType;               // +AC
};

// The HUD modes a part shows in.  src: PC_PDB_2019 (struct name)
struct HUDModeInitParams;

// The base of the HUD's parts.  src: PC_PDB_2019 (class name and layout)
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound name)
    HUDComponentBase(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName, const HUDModeInitParams& modes);
    // HUDComponentBase::DisableWidgetDisplay  // src: PC_PDB_2019 0x140a22ce0
    void HUDComponentBase_DisableWidgetDisplay();

    uint8_t padB0[0x48];
};

// The alpha of the shaded objects.  src: reasoned
extern float DAT_142c48d60;

// The HUD's modes.  src: PC_PDB_2019 (namespace name)
namespace nsHUDModes {
    // src: PC_PDB_2019 (bound name)
    const HUDModeInitParams& QMessagesModesA();
}

// A source of one event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    // src: PC_PDB_2019 (bound name)
    void RegisterSink(BSTEventSink<Event>* sink);
};
// The game's global event sources.  src: PC_PDB_2019 (class name); layout src: reasoned (the list of sources at +10)
class BSTGlobalEvent {
public:
    // One global event source.  src: PC_PDB_2019 (class name); layout src: reasoned (the source at +10)
    template <class Event>
    class EventSource {
    public:
        // src: PC_PDB_2019 (bound name)
        EventSource(void* sourceList);
        uint8_t pad00[0x10];
        BSTEventSource<Event> source;   // +10
    };

    uint8_t pad00[0x10];
    uint8_t eventSources[8];   // +10
};
// The global event singleton.  src: PC_PDB_2019 (BSTGlobalEvent* pinstanceS)
extern BSTGlobalEvent* DAT_1458cec18;

struct ClearHUDMessagesEvent;
// The clear-messages event's source, made on first use, and its storage.  src: PC_PDB_2019 (pinstanceS, cBuffer)
extern BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>* DAT_145a61b68;
extern uint64_t DAT_145a61bc0[];
// The clear-messages event's source.  src: reasoned (made in place on first use)
__forceinline BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>* GetClearHUDMessagesEventSource()
{
    if (!DAT_145a61b68) {
        DAT_145a61b68 = new (DAT_145a61bc0) BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>(DAT_1458cec18->eventSources);
    }
    return DAT_145a61b68;
}

// Sends value events of one kind.  src: PC_PDB_2019 (class name)
template <class T>
class BSTValueEventSource {
public:
    // src: PC_PDB_2019 (bound name)
    BSTValueEventSource();
    uint8_t pad00[0x18];
};
// Receives the events of one kind and keeps the latest value.  src: PC_PDB_2019 (class name)
template <class T>
class BSTValueEventSink {
public:
    // src: PC_PDB_2019 (bound name)
    BSTValueEventSink();
    uint8_t pad00[0x28];
};
// The sink of the HUD message display events: BSTValueEventSink<HUDMessageDisplayDataEvent>, under the name the
// symbols bind its constructor to.  src: PC_PDB_2019 (class name)
class BSTValueEventSink_HUDMessageDisplayDataEvent {
public:
    // src: PC_PDB_2019 (bound name)
    BSTValueEventSink_HUDMessageDisplayDataEvent();
    uint8_t pad00[0x38];
};
class HasHUDMessagesEvent;
class CanDisplayNextHUDMessage;
class HUDQuestVaultBoySwfName;
class ShowingFeaturedItemVaultBoyEvent;

// The HUD's messages.  src: PC_PDB_2019 (class name, bases and field names)
class HUDMessages : public HUDComponentBase, public BSTEventSink<ClearHUDMessagesEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    HUDMessages(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName);
    virtual ~HUDMessages();

    BSGFxObject MessageArray;                                                      // +100
    BSTValueEventSource<HasHUDMessagesEvent> HasHUDMessages;                       // +138
    BSTValueEventSource<CanDisplayNextHUDMessage> CanShowNextMessage;              // +150
    BSTValueEventSink<HUDQuestVaultBoySwfName> QuestVaultBoySwfName;               // +168
    BSTValueEventSink_HUDMessageDisplayDataEvent NextMessageData;                  // +190
    BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent> ShowingFeaturedItemVaultBoy;  // +1C8
};

// Builds the HUD's messages with their HUD modes: the message list, the value events, and the clear event; then
// hides it.
// src: PC_PDB_2019 0x140a3dae0
HUDMessages::HUDMessages(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::QMessagesModesA()), MessageArray(GetMember("MessageArray"))
{
    GetClearHUDMessagesEventSource()->source.RegisterSink(this);
    HUDComponentBase_DisableWidgetDisplay();
}
}   // namespace f4m_140a3dae0
#pragma pop_macro("SF_INLINE")

// @f4 0x140a3e050
// HUDMessages::ProcessEvent   hudmessages.cpp:81
namespace f4m_140a3e060 {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool Value_ObjectInterface_SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Value_ObjectInterface_Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetElement  // src: modding community (Buffout 4 PDB)
        bool Value_ObjectInterface_GetElement(void* data, uint32_t index, Value* value);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsArray() const { return (Type & VTC_TypeMask) == VT_Array; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetUndefined()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->Value_ObjectInterface_ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Value_ObjectInterface_Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetElement(uint32_t index, Value* value) const { return pObjectInterface->Value_ObjectInterface_GetElement(mValue.pData, index, value); }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// A Scaleform object the game holds.  src: modding community (Buffout 4 PDB)
class BSGFxObject : public Scaleform::GFx::Value {
public:
    // BSGFxObject::Invoke  // src: modding community (Buffout 4 PDB)
    bool BSGFxObject_Invoke(const char* name, Scaleform::GFx::Value* result, Scaleform::GFx::Value* args, uint32_t count);
    // BSGFxObject::ClearElements  // src: modding community (Buffout 4 PDB)
    void BSGFxObject_ClearElements();
};

// Sent to clear the HUD's messages.  src: RTTI
class ClearHUDMessagesEvent;

template <class Event>
class BSTEventSource;

// What a sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue,
    BSEventNotifyControl_Stop
};

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// A part of the HUD.  src: RTTI
class HUDComponentBase {
public:
    virtual ~HUDComponentBase();

    // HUDComponentBase::DisableWidgetDisplay  // src: modding community (Buffout 4 PDB)
    void HUDComponentBase_DisableWidgetDisplay();

    BSGFxObject object;  // src: reasoned (+0x8)
    uint8_t pad028[0xd0];  // src: reasoned (the size is 0xf8)
};

// The HUD's message list.  src: RTTI
class HUDMessages : public HUDComponentBase, public BSTEventSink<ClearHUDMessagesEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const ClearHUDMessagesEvent& event, BSTEventSource<ClearHUDMessagesEvent>* source);

    BSGFxObject messages;  // src: reasoned (+0x100)
};

// Hides the widget and removes every message.
BSEventNotifyControl HUDMessages::ProcessEvent(const ClearHUDMessagesEvent&, BSTEventSource<ClearHUDMessagesEvent>*)
{
    HUDComponentBase_DisableWidgetDisplay();
    messages.BSGFxObject_ClearElements();
    Scaleform::GFx::Value arg(false);
    object.BSGFxObject_Invoke("RemoveMessages", 0, &arg, 1);
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a3e060

// @f4 0x140a3e0e0
// HUDMessages::AddQueuedMessage   hudmessages.cpp:39
namespace f4m_140a3e0f0 {
// src: PC_PDB_2019 0x140a3e0f0

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* QString() const;
    const char* data;
};

class BSFixedStringCS {
public:
    ~BSFixedStringCS();
    const char* data;
};

void BSTArray_dtor(void* array);   // BSTArray<unique_ptr<BSGFxFunctionBase>>::~BSTArray

namespace UIUtils {
void PlayMenuSound(const char* sound);
}

namespace Scaleform {
namespace GFx {
class Movie;
class Value {
public:
    enum ValueType { VT_Boolean = 2, VT_String = 6 };
    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* data);
    };

    Value(const char* s) : pObjectInterface(0), Type(VT_String) { mValue.pString = s; }
    Value(bool b) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = b; }
    ~Value() {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = 0;
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }

    union ValueUnion {
        const char* pString;
        bool BValue;
        void* pData;
    };

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}
}

class NamedValue_1420f0690 {
public:
    NamedValue_1420f0690(const char* name, void* data, unsigned int count);
    BSFixedStringCS name;
    void* data;
    unsigned int count;
};

class BSGFxObject : public Scaleform::GFx::Value {
public:
    struct BSGFxObjectInit : public NamedValue_1420f0690 {
        BSGFxObjectInit(const char* name, Scaleform::GFx::Value* data, unsigned int count) : NamedValue_1420f0690(name, data, count) {}
    };

    BSGFxObject(Scaleform::GFx::Movie& movie, const BSGFxObjectInit& init);
    ~BSGFxObject() { BSTArray_dtor(&functions); }
    unsigned int GetArraySize() const;
    void PushBack(const Scaleform::GFx::Value& value);
    Scaleform::GFx::Movie& GetParentMovie();

    unsigned char functions[0x18];
};

class BSGFxDisplayObject {
public:
    virtual void Slot0();

    BSGFxObject object;
    BSGFxDisplayObject* pParentDisplayObject;
    uint64_t InitialState;
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject {
public:
    virtual void Slot1();
    unsigned char pad[0xb0 - 0x50];
};

class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    virtual void Slot2();
    unsigned char pad2[0xf8 - 0xb0];
};

template <class T>
class BSTEventSink {
public:
    virtual void SinkSlot0();
};

class ClearHUDMessagesEvent;
class HasHUDMessagesEvent;
class CanDisplayNextHUDMessage;
class HUDQuestVaultBoySwfName;
class ShowingFeaturedItemVaultBoyEvent;

struct HUDMessageDisplayData {
    HUDMessageDisplayData(const HUDMessageDisplayData& other)
        : messageText(other.messageText), soundName(other.soundName), flag0(other.flag0), flag1(other.flag1), flag2(other.flag2) {}

    BSFixedString messageText;
    BSFixedString soundName;
    bool flag0;
    bool flag1;
    bool flag2;
};

struct HUDMessageDisplayDataEvent;

template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& other) : hasValue(false) {
        if (other.hasValue) {
            new (static_cast<void*>(buffer)) T(other.Get());
            hasValue = true;
        }
    }
    ~BSTOptional() {
        if (hasValue)
            Get().~T();
    }
    T& Get() { return *reinterpret_cast<T*>(buffer); }
    const T& Get() const { return *reinterpret_cast<const T*>(buffer); }

    uint64_t buffer[(sizeof(T) + 7) / 8];
    bool hasValue;
};

struct HUDMessageEventData {
    BSTOptional<HUDMessageDisplayData> Data;
    bool EventReceived;
};

template <class T>
class BSTValueEventSink {
public:
    virtual void SinkSlot0();
    __forceinline HUDMessageEventData GetEventData() {
        BSAutoLock<BSSpinLock> lock(DataLock);
        HUDMessageEventData data(EventDataStruct);
        EventDataStruct.EventReceived = false;
        return data;
    }

    HUDMessageEventData EventDataStruct;
    BSSpinLock DataLock;
};

template <class T>
class BSTValueEventSource {
public:
    virtual void SourceSlot0();
    bool value;
    bool hasValue;
    unsigned char pad[2];
    BSSpinLock DataLock;
};

template <class T>
class BSTValueEventSinkPad {
public:
    virtual void SinkSlot0();
    unsigned char pad[0x20];
};

template <class T>
class BSTValueEventSinkSmall {
public:
    virtual void SinkSlot0();
    unsigned char pad[0x10];
};

class HUDMessages : public HUDComponentBase, public BSTEventSink<ClearHUDMessagesEvent> {
    void AddQueuedMessage();

public:
    BSGFxObject MessageArray;
    BSTValueEventSource<HasHUDMessagesEvent> HasHUDMessages;
    BSTValueEventSource<CanDisplayNextHUDMessage> CanShowNextMessage;
    BSTValueEventSinkPad<HUDQuestVaultBoySwfName> QuestVaultBoySwfName;
    BSTValueEventSink<HUDMessageDisplayDataEvent> NextMessageData;
    BSTValueEventSinkSmall<ShowingFeaturedItemVaultBoyEvent> ShowingFeaturedItemVaultBoy;
};

void HUDMessages::AddQueuedMessage() {
    if (MessageArray.GetArraySize() == 0) {
        HUDMessageEventData nextMessage = NextMessageData.GetEventData();
        if (nextMessage.EventReceived && nextMessage.Data.hasValue) {
            const HUDMessageDisplayData& data = nextMessage.Data.Get();
            Scaleform::GFx::Value newData[3] = { data.messageText.QString(), data.flag1, data.flag2 };
            BSGFxObject::BSGFxObjectInit initParams("HUDMessageItemData", newData, 3);
            BSGFxObject initObj(object.GetParentMovie(), initParams);
            MessageArray.PushBack(initObj);
            UIUtils::PlayMenuSound(data.soundName.QString());
        }
    }
}
}   // namespace f4m_140a3e0f0

// @f4 0x140a3f300
// BSGFxObject::InvokeT<bool>   bsgfxobject.h:163
namespace f4m_140a3f310 {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VTC_ManagedBit = 0x40
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->Value_ObjectInterface_ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// A Scaleform object the game holds.  src: modding community (Buffout 4 PDB)
class BSGFxObject {
public:
    // BSGFxObject::Invoke  // src: modding community (Buffout 4 PDB)
    bool BSGFxObject_Invoke(const char* name, Scaleform::GFx::Value* result, Scaleform::GFx::Value* args, uint32_t count);

    // BSGFxObject::InvokeT<bool>  // src: modding community (Buffout 4 PDB)
    void BSGFxObject_InvokeT(const char* name, bool arg);
};

// Calls a function of the object with one argument and no result.  src: modding community (Buffout 4 PDB)
void BSGFxObject::BSGFxObject_InvokeT(const char* name, bool arg)
{
    Scaleform::GFx::Value args(arg);
    BSGFxObject_Invoke(name, 0, &args, 1);
}
}   // namespace f4m_140a3f310

// @f4 0x140a445c0
// BSTValueEventSink<HUDMessageDisplayDataEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_140a445d0 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& a_other);
    ~BSFixedString();

    void* data;
};

struct ShowHUDMessageEvent {
    BSFixedString MessageText;
    BSFixedString SoundName;
    bool CanBeThrottled;
    bool IsWarningMessage;
    bool IsRadioMessage;
};

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.Value());
            hasValue = true;
        }
    }
    ~BSTOptional() { Reset(); }
    const T& Value() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }
    T& Value() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    void Reset()
    {
        if (hasValue) {
            Value().~T();
            hasValue = false;
        }
    }

    union {
        double alignment;
        char bytes[24];
    } AlignedBuffer;     // +0x00
    bool hasValue;       // +0x18
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

class HUDMessageDisplayDataEvent : public BSTValueEvent<ShowHUDMessageEvent> {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<ShowHUDMessageEvent> OptionalValue;     // +0x00
        bool EventReceived;     // +0x20
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x30
};

// src: PC_PDB_2019 0x140a445d0
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<HUDMessageDisplayDataEvent>::BSTEventValueData
BSTValueEventSink<HUDMessageDisplayDataEvent>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace f4m_140a445d0

// @f4 0x140a446b0
// BSTValueEventSink<HUDQuestVaultBoySwfName>::CopyEventData   bstvalueevent.h:238
namespace f4m_140a446c0 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& a_other);
    ~BSFixedString();

    void* data;
};

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.Value());
            hasValue = true;
        }
    }
    ~BSTOptional() { Reset(); }
    const T& Value() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }
    T& Value() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    void Reset()
    {
        if (hasValue) {
            Value().~T();
            hasValue = false;
        }
    }

    union {
        double alignment;
        char bytes[8];
    } AlignedBuffer;     // +0x00
    bool hasValue;       // +0x08
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

class HUDQuestVaultBoySwfName : public BSTValueEvent<BSFixedString> {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<BSFixedString> OptionalValue;     // +0x00
        bool EventReceived;     // +0x10
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x20
};

// src: PC_PDB_2019 0x140a446c0
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<HUDQuestVaultBoySwfName>::BSTEventValueData
BSTValueEventSink<HUDQuestVaultBoySwfName>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace f4m_140a446c0
