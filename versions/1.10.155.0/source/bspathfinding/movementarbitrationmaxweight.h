#pragma once
#include "bspathfinding/movementarbitrationscheme.h"

class IMovementParameters;
class NiPoint3;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class WeightedModifierVisitor;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

template <class T>
class MovementArbitrationMaxWeight : public MovementArbitrationScheme<T> {
public:
    MovementArbitrationMaxWeight();
    virtual ~MovementArbitrationMaxWeight();
    virtual bool Arbitrate(WeightedModifierVisitor<T> & arVisitor, T & arRetValue);
    static bool DoArbitrate(WeightedModifierVisitor<T> & arVisitor, T & arRetValue);
};

class MovementArbitrationMaxWeightParameters : public MovementArbitrationMaxWeight<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> > {
};

class MovementArbitrationMaxWeightPoint : public MovementArbitrationMaxWeight<NiPoint3> {
};
