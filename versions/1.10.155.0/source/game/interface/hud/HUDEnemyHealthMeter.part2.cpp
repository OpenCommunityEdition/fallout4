#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <type_traits>
#include "BSSpinLock.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x140a2b970
// HUDEnemyHealthMeter::UpdateDisplayObject   hudenemyhealthmeter.cpp:47
namespace f4m_140a2b980 {
// src: PC_PDB_2019 0x140a2b980
// virtual void HUDEnemyHealthMeter::UpdateDisplayObject()
// Takes the latest enemy health event under the sink's lock and, when it changed, shows or hides the meter, sets the
// name, health and background percentages and the warning colour, and lines the legendary and skull icons up after
// the label.

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* QString() const;

    const char* data;
};

class BSGFxObject {
public:
    float GetMemberFloat(const char* name) const;
    void SetMemberBool(const char* name, bool value);
    void SetMemberFloat(const char* name, float value);

    uint8_t value[0x40];
};

class BSGFxShaderFXTarget {
public:
    void* vtable;          // 00
    BSGFxObject object;    // 08
    uint8_t unknown48[0x68];
};

struct HUDEnemyHealthDisplayEvent {
    BSFixedString sName;            // 00
    float fCurrentHealthPercent;    // 08
    float fBackgroundPercent;       // 0c
    bool bShowWarningColor;         // 10
    bool bLegendary;                // 11
    bool bShowSkull;                // 12
};

template <class T>
struct BSTOptional {
    uint64_t storage[(sizeof(T) + 7) / 8];
    bool hasValue;

    T& Value() { return *reinterpret_cast<T*>(storage); }
    const T& Value() const { return *reinterpret_cast<const T*>(storage); }

    BSTOptional(const BSTOptional& other) : hasValue(false)
    {
        if (other.hasValue) {
            new (storage) T(other.Value());
            hasValue = true;
        }
    }
    ~BSTOptional()
    {
        if (hasValue) {
            Value().~T();
        }
    }
};

template <class T>
struct BSTValueEventData {
    BSTOptional<T> optionalValue;   // 00
    bool valueChanged;              // 20
};

template <class T>
class BSTValueEventSink {
public:
    void* vtable;                    // 00
    BSTValueEventData<T> eventData;  // 08
    BSSpinLock dataLock;             // 30
};

struct BSAutoLock {
    BSSpinLock* lock;

    explicit BSAutoLock(BSSpinLock* spinLock) : lock(spinLock) { lock->Lock(); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

class HUDComponentBase {
public:
    virtual void UpdateDisplayObject();

protected:
    void SetDisplayWarningColor(bool warning);

public:
    uint8_t unknown08[0xf8];
    BSGFxObject displayObject;      // 100
};

void HUDComponentBase_EnableWidgetDisplay(HUDComponentBase* component);   // shows the widget
void HUDComponentBase_DisableWidgetDisplay(HUDComponentBase* component);   // hides the widget

class HUDMeterBase : public HUDComponentBase {
protected:
    void SetMeterPercent(float percent);
    void SetBackgroundPercent(float percent);
    void SetLabel(const char* label, bool show);

public:
    uint8_t unknown140[0x1f0];
};

class HUDMeter : public HUDMeterBase {
};

extern const char DAT_142c7b718[];   // "x"
extern const float DAT_143761390;    // gap between the label and an icon

class HUDEnemyHealthMeter : public HUDMeter {
public:
    virtual void UpdateDisplayObject();

    BSTValueEventSink<HUDEnemyHealthDisplayEvent> CurrentEnemyHealthData;  // 330
    BSGFxShaderFXTarget LegendaryIcon_mc;                                  // 368
    BSGFxShaderFXTarget SkullIcon_mc;                                      // 418
    float LegendaryWidth;                                                  // 4c8
    float SkullWidth;                                                      // 4cc
};

static inline BSTValueEventData<HUDEnemyHealthDisplayEvent> TakeEventData(
    BSTValueEventSink<HUDEnemyHealthDisplayEvent>& sink)
{
    BSAutoLock locker(&sink.dataLock);
    BSTValueEventData<HUDEnemyHealthDisplayEvent> eventDataCopy(sink.eventData);
    sink.eventData.valueChanged = false;
    return eventDataCopy;
}

void HUDEnemyHealthMeter::UpdateDisplayObject()
{
    BSTValueEventData<HUDEnemyHealthDisplayEvent> eventDataCopy(TakeEventData(CurrentEnemyHealthData));
    if (eventDataCopy.valueChanged) {
        if (eventDataCopy.optionalValue.hasValue) {
            const HUDEnemyHealthDisplayEvent& data = eventDataCopy.optionalValue.Value();
            HUDComponentBase_EnableWidgetDisplay(this);
            SetLabel(data.sName.QString(), true);
            SetMeterPercent(data.fCurrentHealthPercent);
            SetBackgroundPercent(data.fBackgroundPercent);
            SetDisplayWarningColor(data.bShowWarningColor);
            LegendaryIcon_mc.object.SetMemberBool("visible", data.bLegendary);
            SkullIcon_mc.object.SetMemberBool("visible", data.bShowSkull);
            if (data.bLegendary || data.bShowSkull) {
                const float labelX = displayObject.GetMemberFloat(DAT_142c7b718);
                float iconX = displayObject.GetMemberFloat("width") + labelX;
                if (data.bLegendary) {
                    LegendaryIcon_mc.object.SetMemberFloat(DAT_142c7b718, iconX);
                    iconX += DAT_143761390 + LegendaryWidth;
                }
                if (data.bShowSkull) {
                    SkullIcon_mc.object.SetMemberFloat(DAT_142c7b718, iconX);
                }
            }
        } else {
            HUDComponentBase_DisableWidgetDisplay(this);
        }
    }
    HUDComponentBase::UpdateDisplayObject();
}
}   // namespace f4m_140a2b980
