#pragma once
#include "bspathfinding/movementarbitrationscheme.h"

class MovementVector;
template <class T> class WeightedModifierVisitor;

class MovementArbitrationVectorAdd : public MovementArbitrationScheme<MovementVector> {
public:
    MovementArbitrationVectorAdd();
    virtual ~MovementArbitrationVectorAdd();
    virtual bool Arbitrate(WeightedModifierVisitor<MovementVector> & arVisitor, MovementVector & arRetValue);
};
