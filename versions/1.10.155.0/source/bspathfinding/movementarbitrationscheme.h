#pragma once
#include "bspathfinding/movementmodifiers.h"
#include "bssystem/bstsmartpointer.h"

// Goes through the proposals for a value.
template <class T>
class WeightedModifierVisitor {
public:
    WeightedModifierVisitor() {}
    virtual ~WeightedModifierVisitor() {}

    virtual bool GetFirst(WeightedModifier<T> &) = 0;
    virtual bool GetNext(WeightedModifier<T> &) = 0;
};

// Makes one value of several proposals. Arbitrate returns false if there is none.
template <class T>
class MovementArbitrationScheme : public BSIntrusiveRefCounted {
public:
    MovementArbitrationScheme() {}
    virtual ~MovementArbitrationScheme() {}

    virtual bool Arbitrate(WeightedModifierVisitor<T> &, T &) = 0;

private:
    MovementArbitrationScheme(const MovementArbitrationScheme<T> &);
    const MovementArbitrationScheme<T> &operator=(const MovementArbitrationScheme<T> &);
};
