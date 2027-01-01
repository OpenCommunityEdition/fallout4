#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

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
