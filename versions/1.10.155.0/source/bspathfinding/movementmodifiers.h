#pragma once

// A value with a weight, for arbitration between the agents that propose one.
template <class T>
struct WeightedModifier {
    WeightedModifier() : fWeight(0.0f) {}
    WeightedModifier(const T &aModifier) : fWeight(1.0f), Value(aModifier) {}
    WeightedModifier(const T &aValue, float afWeight) : fWeight(afWeight), Value(aValue) {}
    template <class U>
    WeightedModifier(const U &aValue, float afWeight) : fWeight(afWeight), Value(aValue) {}
    WeightedModifier(const WeightedModifier<T> &aModifier) : fWeight(aModifier.fWeight), Value(aModifier.Value) {}

    const WeightedModifier<T> &operator=(const WeightedModifier<T> &aModifier) {
        fWeight = aModifier.fWeight;
        Value = aModifier.Value;
        return *this;
    }

private:
    bool operator==(const WeightedModifier<T> &) const;
    bool operator!=(const WeightedModifier<T> &) const;

public:
    float fWeight;
    T Value;
};
