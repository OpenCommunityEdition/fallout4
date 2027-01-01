#pragma once
#include <functional>
#include "bscore/bsprecisiontimer.h"
#include "game/interface/ipipboythrottledvalue.h"
#include "game/interface/pipboyprimitivevalue.h"
#include "game/interface/pipboythrottlemanager.h"

// When the companion app gets the new value of a throttled value: once DelayMs have passed, or at once when Predicate(old, new) says so.
template <class T>
struct PipboyThrottleSettings {

    PipboyThrottleSettings() {
        DelayMs = NO_DELAY;
        Predicate = nullptr;
    }

    static const float NO_DELAY;

    float DelayMs;
    std::function<bool(T, T)> Predicate;
};

template <class T>
const float PipboyThrottleSettings<T>::NO_DELAY = -1.0f;

template <class T>
class PipboyPrimitiveThrottledValue : public PipboyPrimitiveValue<T>, public IPipboyThrottledValue {
public:
    PipboyPrimitiveThrottledValue(PipboyThrottleManager &arManager, T aValue, PipboyValue *apParent,
                                  const PipboyThrottleSettings<T> &arSettings);
    virtual ~PipboyPrimitiveThrottledValue();
    virtual void Update();

protected:
    virtual void OnValueChanged();

private:
    PipboyThrottleManager &rManager;
    T LastCleanValue;
    BSPrecisionTimer LastUpdateTimer;
    float DelayMs;
    std::function<bool(T, T)> Predicate;
};

template <class T>
PipboyPrimitiveThrottledValue<T>::PipboyPrimitiveThrottledValue(PipboyThrottleManager &arManager, T aValue, PipboyValue *apParent,

                                                                const PipboyThrottleSettings<T> &arSettings)
    : PipboyPrimitiveValue<T>(aValue, apParent), rManager(arManager), LastCleanValue(aValue), DelayMs(arSettings.DelayMs),
      Predicate(arSettings.Predicate) {
    rManager.Register(this, this->GetId());
    if (DelayMs != PipboyThrottleSettings<T>::NO_DELAY)
        LastUpdateTimer.Reset(DelayMs);
}

template <class T>
PipboyPrimitiveThrottledValue<T>::~PipboyPrimitiveThrottledValue() {
    rManager.Unregister(this, this->GetId());
}

template <class T>
void PipboyPrimitiveThrottledValue<T>::Update() {
    if (DelayMs != PipboyThrottleSettings<T>::NO_DELAY && LastUpdateTimer.Check() && LastCleanValue != this->Value) {
        LastCleanValue = this->Value;
        LastUpdateTimer.Reset(DelayMs);
        this->SetDirtyToCompanion();
    } else if (Predicate && Predicate(LastCleanValue, this->Value)) {
        LastCleanValue = this->Value;
        if (DelayMs != PipboyThrottleSettings<T>::NO_DELAY)
            LastUpdateTimer.Reset(DelayMs);
        this->SetDirtyToCompanion();
    }
}

template <class T>
void PipboyPrimitiveThrottledValue<T>::OnValueChanged() {
    this->SetDirtyToGame();
}
