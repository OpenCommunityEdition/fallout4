#pragma once

template <class T> struct WeightedModifier;

template <class T>
struct WeightedModifier {
    WeightedModifier(const WeightedModifier<T> & aModifier);
    WeightedModifier(const T & aValue, float afWeight);
    WeightedModifier(const T & aModifier);
    WeightedModifier();
    const WeightedModifier<T> & operator=(const WeightedModifier<T> & aModifier);
private:
    bool operator==(const WeightedModifier<T> &) const;
    bool operator!=(const WeightedModifier<T> &) const;
public:
    float fWeight;
    T Value;
};
