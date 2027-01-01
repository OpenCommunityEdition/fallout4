#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "Setting.h"
#include "BSSpinLock.h"
#include <type_traits>

// @f4 0x140a23cf0
// HUDCrosshair::UpdateCrosshairColor   hudcrosshair.cpp:116
namespace f4m_140a23d00 {
// src: PC_PDB_2019 0x140a23d00

// Bit flags for BSTValueEventSink::CopyEventData (enum name from the symbols; value names are descriptive).
enum CopyEventDataAction {
    CEDA_CLEAR_CHANGED = 1,
    CEDA_CLEAR_VALUE   = 2
};

template <class T>
class BSTOptional {
public:
    BSTOptional(const BSTOptional& arOther) : bHasValue(false) {
        if (arOther.bHasValue) {
            Value = arOther.Value;
            bHasValue = true;
        }
    }

    bool HasValue() const { return bHasValue; }
    const T& GetValue() const { return Value; }
    void Reset() {
        if (bHasValue) {
            bHasValue = false;
        }
    }

    T Value;
    bool bHasValue;
};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// Keeps the last event value received and whether it changed since it was last read.
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTEventValueData(const BSTOptional<T>& arValue, const bool& abChanged) : Value(arValue), bChanged(abChanged) {}

        BSTOptional<T> Value;
        bool bChanged;
    };

    BSTEventValueData CopyEventData(CopyEventDataAction aeAction) {
        BSAutoLock<BSSpinLock> kLock(Lock);
        BSTEventValueData kData(OptValue, bChanged);
        if ((aeAction & CEDA_CLEAR_CHANGED) != 0) {
            bChanged = false;
        }
        if ((aeAction & CEDA_CLEAR_VALUE) != 0) {
            OptValue.Reset();
        }
        return kData;
    }

    BSTOptional<T> OptValue;  // 0x08
    bool bChanged;            // 0x0A
    BSSpinLock Lock;          // 0x0C
};

struct HUDRolloverIsCrime {
    bool bIsCrime;
};

class HUDComponentBase {
public:
    virtual ~HUDComponentBase();

protected:
    void SetDisplayWarningColor(bool abWarning);

public:
    void* pUnknown008[30];  // 0x008 .. 0x0F7
};

class HUDCrosshair : public HUDComponentBase {
private:
    void UpdateCrosshairColor();

public:
    void* CrosshairBase_mc[154];                                // 0x0F8 (HUDCrosshair::FXCrosshairBase)
    void* CrosshairModeEvent[4];                                // 0x5C8 (BSTValueEventSink<PlayerCrosshairModeEvent>)
    BSTValueEventSink<HUDRolloverIsCrime> RolloverIsCrime;      // 0x5E8
};

// Switches the crosshair to the warning colour when the rollover target changed and is a crime.
void HUDCrosshair::UpdateCrosshairColor() {
    BSTValueEventSink<HUDRolloverIsCrime>::BSTEventValueData currentCrime = RolloverIsCrime.CopyEventData(CEDA_CLEAR_CHANGED);
    if (currentCrime.bChanged) {
        const bool bWarning = currentCrime.Value.HasValue() && currentCrime.Value.GetValue().bIsCrime;
        SetDisplayWarningColor(bWarning);
    }
}
}   // namespace f4m_140a23d00
