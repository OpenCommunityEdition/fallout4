#pragma once
#include "bscore/bsassert.h"
#include "bspathfinding/movementarbitrationscheme.h"

#undef BS_FILE
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSPathFinding\\MovementArbitrationAverage.h"

// Takes the sum of the proposals that have a weight, divided by the sum of the weights.
template <class T>
class MovementArbitrationAverage : public MovementArbitrationScheme<T> {
public:
    MovementArbitrationAverage() {}
    virtual ~MovementArbitrationAverage() {}

    virtual bool Arbitrate(WeightedModifierVisitor<T> &arVisitor, T &arRetValue) {
        WeightedModifier<T> modifier;
        if (arVisitor.GetFirst(modifier)) {
            while (modifier.fWeight == 0.0f) {
                if (!arVisitor.GetNext(modifier))
                    return false;
            }

            float fTotalWeight = modifier.fWeight;
            arRetValue = modifier.Value;

            while (arVisitor.GetNext(modifier)) {
                if (modifier.fWeight != 0.0f) {
                    arRetValue += modifier.Value;
                    fTotalWeight += modifier.fWeight;
                }
            }

            BSASSERT(80, fTotalWeight >= 0.0f, "Negative weight");
            if (fTotalWeight != 0.0f) {
                arRetValue /= fTotalWeight;
                return true;
            }
        }
        return false;
    }
};

class MovementArbitrationAverageFloat : public MovementArbitrationAverage<float> {};
