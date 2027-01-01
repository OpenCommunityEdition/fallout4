#pragma once
#include "bscore/bscoretypes.h"

static float DEG_TO_RAD = 0.01745329f;
static float RAD_TO_DEG = 57.295776f;

// Angles in radians.
const float DEG_1 = DEG_TO_RAD;
const float DEG_5 = DEG_1 * 5.0f;
const float DEG_10 = DEG_1 * 10.0f;
const float DEG_15 = DEG_1 * 15.0f;
const float DEG_30 = DEG_1 * 30.0f;
const float DEG_45 = DEG_1 * 45.0f;
const float DEG_60 = DEG_1 * 60.0f;
const float DEG_75 = DEG_1 * 75.0f;
const float DEG_90 = DEG_1 * 90.0f;
const float DEG_120 = DEG_1 * 120.0f;
const float DEG_135 = DEG_1 * 135.0f;
const float DEG_150 = DEG_1 * 150.0f;
const float DEG_180 = DEG_1 * 180.0f;
const float DEG_270 = DEG_1 * 270.0f;
const float DEG_360 = DEG_1 * 360.0f;

#include "bscore/win32/bscoremath_win32.inl"

// A number that threads change together.
template <class T>
class BSTAtomicValue {
public:
    BSTAtomicValue(T aValue) : Value(aValue) {}

    T Increment() { return BSAtomicIncrement(Value); }
    T Decrement() { return BSAtomicDecrement(Value); }
    T operator++(int) { return BSAtomicIncrement(Value) - 1; }
    T operator++() { return Increment(); }
    T operator--(int) { return BSAtomicDecrement(Value) + 1; }
    T operator--() { return Decrement(); }

    // These return the value before.
    T Add(T aValue) { return BSAtomicAdd(&Value, aValue); }
    T Sub(T aValue) { return BSAtomicSubtract(&Value, aValue); }
    T operator+=(T aValue) { return Add(aValue); }
    T operator-=(T aValue) { return Sub(aValue); }

    T Get() const { return Value; }
    operator T() const { return Value; }
    void Set(T aValue) { Value = aValue; }
    void AtomicSet(T aValue) { BSAtomicAssign(Value, aValue); }

    BSTAtomicValue<T> &operator=(T aValue) {
        Value = aValue;
        return *this;
    }

    // Sets auiNew if the value is auiExpect, and returns the value before.
    T CAS(T auiExpect, T auiNew) { return BSAtomicCompareExchange(&Value, auiExpect, auiNew); }

protected:
    T Value;
};

#include "bscore/bscoremath.inl"
