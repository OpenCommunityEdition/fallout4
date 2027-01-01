#pragma once
#include "bssystem/bstsmartpointer.h"

template <class T> class MovementArbitrationScheme;
template <class T> class WeightedModifierVisitor;
template <class T> struct WeightedModifier;

template <class T>
class WeightedModifierVisitor {
public:
    virtual ~WeightedModifierVisitor();
    virtual bool GetFirst(WeightedModifier<T> &) = 0;
    virtual bool GetNext(WeightedModifier<T> &) = 0;
    WeightedModifierVisitor();
};

template <class T>
class MovementArbitrationScheme : public BSIntrusiveRefCounted {
public:
    virtual ~MovementArbitrationScheme();
    virtual bool Arbitrate(WeightedModifierVisitor<T> &, T &) = 0;
private:
    MovementArbitrationScheme(const MovementArbitrationScheme<T> &);
public:
    MovementArbitrationScheme();
private:
    const MovementArbitrationScheme<T> & operator=(const MovementArbitrationScheme<T> &);
};
