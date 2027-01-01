#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>
#include <type_traits>
#include "BSTArray.h"

// @f4 0x140ae00f0
// HUDTutorialText::UpdateDisplayObject   hudtutorialtext.cpp:29
namespace f4m_140ae0100 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString&);
    ~BSFixedString();
    const char* QString() const;

private:
    const char* data;
};

namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    explicit Value(const char* text) : objectInterface(nullptr), type(VT_String) { data.string = text; }

    ~Value() {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = nullptr;
        }
        type = VT_Undefined;
    }

private:
    enum ValueType : unsigned int { VT_Undefined = 0, VT_String = 6 };
    bool IsManagedValue() const { return (static_cast<unsigned char>(type >> 6) & 1) != 0; }
    ObjectInterface* objectInterface;
    ValueType type;
    union {
        const char* string;
        void* object;
    } data;
    size_t auxiliary;
};
}
}

class BSGFxObject {
public:
    bool Invoke(const char* method, Scaleform::GFx::Value* result, const Scaleform::GFx::Value* arguments,
                unsigned int argumentCount);

private:
    unsigned char objectState[0x38];
};

class HUDComponentBase {
public:
    virtual void UpdateDisplayObject();

protected:
    BSGFxObject widget;

private:
    unsigned char componentState[0xB8];
};

template <class T>
class BSTOptional {
public:
    BSTOptional(const BSTOptional& other) : hasValue(false) {
        if (other.hasValue) {
            new (&storage) T(other.Get());
            hasValue = true;
        }
    }

    ~BSTOptional() {
        if (hasValue) {
            reinterpret_cast<T*>(&storage)->~T();
        }
    }

    bool HasValue() const { return hasValue; }
    const T& Get() const { return *reinterpret_cast<const T*>(&storage); }

private:
    typename std::aligned_storage<sizeof(T), __alignof(T)>::type storage;
    bool hasValue;
};

class HUDTutorialTextEvent {
public:
    typedef BSFixedString ValueType;
};

template <class Event>
class BSTValueEventSink {
public:
    class BSTEventValueData {
    public:
        BSTOptional<typename Event::ValueType> value;
        bool eventReceived;
    };

    BSTEventValueData CopyEventData() {
        BSAutoLock<BSSpinLock> guard(lock);
        BSTEventValueData snapshot = eventData;
        eventData.eventReceived = false;
        return snapshot;
    }

private:
    void* vtable;
    BSTEventValueData eventData;
    BSSpinLock lock;
};

void HUDComponentBase_EnableWidgetDisplay(HUDComponentBase* component);
void HUDComponentBase_DisableWidgetDisplay(HUDComponentBase* component);

class HUDTutorialText : public HUDComponentBase {
    void UpdateDisplayObject() override;

    BSTValueEventSink<HUDTutorialTextEvent> tutorialText;
};

// src: PC_PDB_2019 0x140ae0100
void HUDTutorialText::UpdateDisplayObject() {
    const auto copyEvent = tutorialText.CopyEventData();
    if (copyEvent.eventReceived) {
        if (copyEvent.value.HasValue()) {
            Scaleform::GFx::Value text(copyEvent.value.Get().QString());
            widget.Invoke("SetText", nullptr, &text, 1);
            HUDComponentBase_EnableWidgetDisplay(this);
        } else {
            HUDComponentBase_DisableWidgetDisplay(this);
        }
    }
    HUDComponentBase::UpdateDisplayObject();
}
}   // namespace f4m_140ae0100
