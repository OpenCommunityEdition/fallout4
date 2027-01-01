#pragma once
#include "bspathfinding/movementarbitrationscheme.h"

template <class T>
class MovementArbitrationAverage : public MovementArbitrationScheme<T> {
    // TODO MovementArbitrationAverage: DEPENDENT MovementArbitrationAverage()
    // TODO ~MovementArbitrationAverage: DEPENDENT ~MovementArbitrationAverage()
    // TODO Arbitrate: DEPENDENT Arbitrate(WeightedModifierVisitor<T> &, T &)
};

class MovementArbitrationAverageFloat : public MovementArbitrationAverage<float> {
};
