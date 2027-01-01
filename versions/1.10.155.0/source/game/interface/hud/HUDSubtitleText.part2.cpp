#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "Setting.h"
#include <memory>
#include <intrin.h>
#include <type_traits>

// @f4 0x140ad5440
// HUDSubtitleText::UpdateDisplayObject   hudsubtitletext.cpp:62
namespace f4m_140ad5450 {
extern SettingT<INISettingCollection> uMidSubtitleFontSize;
extern SettingT<INISettingCollection> uMinSubtitleFontSize;
extern SettingT<INISettingCollection> fMaxSubtitleWidth;
extern const float DAT_142c4b1a0; // Half of the width increase, applied to the text origin.
extern const float DAT_142c4b7a8; // Maximum width increase per pass.

class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS& rhs);
    ~BSFixedStringCS();
    const char* QString() const;

private:
    const void* entry;
};

namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        void ObjectAddRef(Value* value, void* object);
        void ObjectRelease(Value* value, void* object);
    };

    Value(const Value& rhs)
        : objectInterface(0), type(rhs.type), data(rhs.data), auxiliary(rhs.auxiliary) {
        if (IsManagedValue()) {
            objectInterface = rhs.objectInterface;
            objectInterface->ObjectAddRef(this, data.object);
        }
    }

    ~Value() {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = 0;
        }
        type = 0;
    }

private:
    bool IsManagedValue() const { return (type & 0x40) != 0; }

    ObjectInterface* objectInterface;
    unsigned int type;
    union {
        void* object;
        double number;
    } data;
    uintptr_t auxiliary;
};
}
}

class BSGFxFunctionBase;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray();
};

class BSGFxObject : public Scaleform::GFx::Value {
public:
    BSGFxObject();
    BSGFxObject(const Scaleform::GFx::Value& value);
    bool Invoke(const char* name, Scaleform::GFx::Value* result);
    template <class T>
    void InvokeT(const char* name, T arg);
    int GetMemberInt(const char* name) const;
    void SetMemberString(const char* name, const char* value);
    void SetMemberUInt(const char* name, unsigned int value);
    void SetMemberFloat(const char* name, float value);

private:
    BSTArray<std::unique_ptr<BSGFxFunctionBase> > functions;
};

class BSGFxDisplayObject {
public:
    virtual ~BSGFxDisplayObject();
    virtual void AppendShaderFXInfos();
    virtual void UpdateShaderFX();
    virtual void ResetShaderFX();
    bool SetText(const char* text);

    BSGFxObject object;

private:
    void* displayState;
    float width;
    float height;
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject {
private:
    unsigned char shaderState[0x60];
};

class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    virtual void UpdateDisplayObject();
    virtual void AdvanceDisplayObject();
    virtual void UpdateHUDColor();
    virtual bool Impl_IsVisible();
    virtual bool IsEnabledForHUDMode();
    void SetWidgetDisplayEnabled(bool enabled);

private:
    unsigned char widgetState[0x48];
};

struct HUDSubtitleDisplayData {
    BSFixedStringCS speaker;
    BSFixedStringCS subtitle;
};

class OptionalSubtitleData {
public:
    OptionalSubtitleData(const OptionalSubtitleData& rhs) : engaged(false) {
        if (rhs.engaged) {
            new (storage) HUDSubtitleDisplayData(rhs.Get());
            engaged = true;
        }
    }

    ~OptionalSubtitleData() { Reset(); }

    void Reset() {
        if (engaged) {
            Get().~HUDSubtitleDisplayData();
            engaged = false;
        }
    }

    bool HasValue() const { return engaged; }
    HUDSubtitleDisplayData& Get() { return *reinterpret_cast<HUDSubtitleDisplayData*>(storage); }
    const HUDSubtitleDisplayData& Get() const { return *reinterpret_cast<const HUDSubtitleDisplayData*>(storage); }

private:
    __declspec(align(8)) unsigned char storage[sizeof(HUDSubtitleDisplayData)];
    bool engaged;
};

class HUDSubtitleDisplayEvent {
public:
    typedef OptionalSubtitleData ValueType;
};

enum CopyEventDataAction {
    kClearDirty = 1,
    kClearValue = 2
};

template <class Event>
class BSTValueEventSink {
public:
    virtual ~BSTValueEventSink();

    struct BSTEventValueData {
        typename Event::ValueType value;
        bool dirty;
    };

    BSTEventValueData CopyEventData(CopyEventDataAction action) {
        BSAutoLock<BSSpinLock> guard(lock);
        BSTEventValueData result(eventData);
        if (action & kClearDirty) {
            eventData.dirty = false;
        }
        if (action & kClearValue) {
            eventData.value.Reset();
        }
        return result;
    }

private:
    virtual void OnEvent();
    BSTEventValueData eventData;
    BSSpinLock lock;
};

class ShowingLongSubtitleEvent;
class ShowingWideSubtitleEvent;

struct SubtitleVisibility {
    bool value;
    bool engaged;

    bool AssignIfDifferent(const bool& rhs) {
        const bool hasValue = engaged;
        unsigned int equal;
        if (hasValue && value == rhs) {
            equal = 1;
        } else {
            equal = 0;
        }
        const bool changed = static_cast<unsigned char>(equal) == 0;
        if (changed) {
            value = rhs;
            if (!hasValue) {
                engaged = true;
            }
        }
        return changed;
    }
};

template <class Event>
class BSTValueEventSource {
public:
    virtual ~BSTValueEventSource();
    void BroadcastEvent();

    bool SetValueIfDifferent(bool& value) {
        BSAutoLock<BSSpinLock> guard(lock);
        const bool changed = current.AssignIfDifferent(value);
        if (changed) {
            BroadcastEvent();
        }
        return changed;
    }

private:
    virtual void OnValueRequested();
    SubtitleVisibility current;
    BSSpinLock lock;
};

class HUDSubtitleText : public HUDComponentBase {
protected:
    virtual void UpdateDisplayObject();

private:
    BSGFxShaderFXTarget speakerName;
    BSGFxShaderFXTarget subtitleText;
    BSTValueEventSink<HUDSubtitleDisplayEvent> displayEvent;
    BSTValueEventSource<ShowingLongSubtitleEvent> showingLong;
    BSTValueEventSource<ShowingWideSubtitleEvent> showingWide;
    unsigned int fontSize;
    float textWidth;
    float textHeight;
    float textX;
    bool isLong;
    bool isWide;
};

static inline Scaleform::GFx::Value GetTextFormat(BSGFxObject& text) {
    BSGFxObject format;
    text.Invoke("getTextFormat", &format);
    return format;
}

// src: PC_PDB_2019 0x140ad5450
void HUDSubtitleText::UpdateDisplayObject() {
    const auto event = displayEvent.CopyEventData(kClearDirty);
    const bool hasSubtitle = event.value.HasValue();

    if (event.dirty) {
        isLong = false;
        isWide = false;
        SetWidgetDisplayEnabled(hasSubtitle);
        if (hasSubtitle) {
            object.SetMemberString("VerticalAutoSize", "none");
            speakerName.SetText(event.value.Get().speaker.QString());
            subtitleText.SetText(event.value.Get().subtitle.QString());

            BSGFxObject& text = subtitleText.object;
            int maxScroll = text.GetMemberInt("maxScrollV");
            BSGFxObject format(GetTextFormat(text));
            format.SetMemberUInt("size", fontSize);
            text.InvokeT<Scaleform::GFx::Value>("setTextFormat", format);
            text.SetMemberFloat("width", textWidth);
            text.SetMemberFloat("height", textHeight);
            text.SetMemberFloat("x", textX);

            unsigned int size = fontSize;
            float width = textWidth;
            float x = textX;
            while (maxScroll > 1 && size > uMidSubtitleFontSize.uValue.u) {
                --size;
                format.SetMemberUInt("size", size);
                text.InvokeT<Scaleform::GFx::Value>("setTextFormat", format);
                maxScroll = text.GetMemberInt("maxScrollV");
            }
            if (maxScroll > 1) {
                const float centerShiftPerUnit = DAT_142c4b1a0;
                do {
                    const float maxWidth = fMaxSubtitleWidth.uValue.f;
                    if (width >= maxWidth) {
                        break;
                    }
                    const float availableWidth = maxWidth - width;
                    float addedWidth = DAT_142c4b7a8;
                    if (!(availableWidth > addedWidth)) {
                        addedWidth = availableWidth;
                    }
                    width += addedWidth;
                    x -= addedWidth * centerShiftPerUnit;
                    text.SetMemberFloat("width", width);
                    text.SetMemberFloat("x", x);
                    maxScroll = text.GetMemberInt("maxScrollV");
                } while (maxScroll > 1);

                while (maxScroll > 1 && size > uMinSubtitleFontSize.uValue.u) {
                    --size;
                    format.SetMemberUInt("size", size);
                    text.InvokeT<Scaleform::GFx::Value>("setTextFormat", format);
                    maxScroll = text.GetMemberInt("maxScrollV");
                }
            }

            isLong = text.GetMemberInt("numLines") > 2;
            isWide = width > textWidth;
            object.SetMemberString("VerticalAutoSize", "top");
        }
    }

    bool longVisible = isLong && IsEnabledForHUDMode();
    showingLong.SetValueIfDifferent(longVisible);
    bool wideVisible = isWide && IsEnabledForHUDMode();
    showingWide.SetValueIfDifferent(wideVisible);
    HUDComponentBase::UpdateDisplayObject();
}
}   // namespace f4m_140ad5450

// @f4 0x140ad6130
// BSGFxObject::InvokeT<Scaleform::GFx::Value>   bsgfxobject.h:163
namespace f4m_140ad6140 {
namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        void ObjectAddRef(Value* val, void* pobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    enum ValueType {
        VT_Undefined = 0x00,
        VT_ManagedBit = 0x40
    };

    union ValueUnion {
        void* pData;
        uint64_t uVal;
    };

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;

    bool IsManagedValue() const {
        return (Type & VT_ManagedBit) != 0;
    }

    Value(const Value& src)
        : pObjectInterface(0), Type(src.Type) {
        mValue = src.mValue;
        DataAux = src.DataAux;
        if (IsManagedValue()) {
            pObjectInterface = src.pObjectInterface;
            pObjectInterface->ObjectAddRef(this, mValue.pData);
        }
    }

    ~Value() {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = VT_Undefined;
    }
};

} // namespace GFx
} // namespace Scaleform

class UsesBSGFXFunctionHandler {
public:
    uint64_t reserved[3];
};

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    bool Invoke(const char* apMemberName, Scaleform::GFx::Value* apResult, const Scaleform::GFx::Value* apArgs, unsigned int auiNumArgs);

    template <typename T>
    void InvokeT(const char* apMemberName, T aArg0);
};

// src: PC_PDB_2019 0x140ad6140
template <>
void BSGFxObject::InvokeT<Scaleform::GFx::Value>(const char* apMemberName, Scaleform::GFx::Value aArg0) {
    Scaleform::GFx::Value pargsA[1] = { aArg0 };
    Invoke(apMemberName, 0, pargsA, 1);
}
}   // namespace f4m_140ad6140
