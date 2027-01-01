#pragma once
#include "bscore/bsprecisiontimer.h"
#include "game/interface/ipipboythrottledvalue.h"
#include "game/interface/pipboyprimitivevalue.h"

class PipboyThrottleManager;
class PipboyValue;
template <class T> struct PipboyThrottleSettings;

template <class T>
struct PipboyThrottleSettings {
    PipboyThrottleSettings();
    // TODO Predicate: its type differs between instantiations, such as ?
    static const float NO_DELAY;
    float DelayMs;
};

template <class T>
class PipboyPrimitiveThrottledValue : public PipboyPrimitiveValue<T>, public IPipboyThrottledValue {
public:
    PipboyPrimitiveThrottledValue(PipboyThrottleManager & arManager, T aValue, PipboyValue * apParent, const PipboyThrottleSettings<T> & arSettings);
    virtual ~PipboyPrimitiveThrottledValue();
    virtual void Update();
protected:
    virtual void OnValueChanged();
    // TODO Predicate: its type differs between instantiations, such as ?
private:
    PipboyThrottleManager & rManager;
    T LastCleanValue;
    BSPrecisionTimer LastUpdateTimer;
    float DelayMs;
};
