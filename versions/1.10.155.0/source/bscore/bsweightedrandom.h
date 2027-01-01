#pragma once
#include "bscore/bsrandom.h"

// Picks one of up to Size results, each with a chance in proportion to its weight.
template <class T, int Size>
class BSWeightedRandom {
public:
    BSWeightedRandom() : iTotalWeight(0), iNextElement(0) {}
    ~BSWeightedRandom() {}

    // Returns whether there was a place for it.
    bool AddWeightedResult(T aResult, unsigned int aiWeight) {
        if (iNextElement < Size) {
            iTotalWeight += aiWeight;
            Weights[iNextElement] = aiWeight;
            Results[iNextElement] = aResult;
            ++iNextElement;
            return true;
        }
        return false;
    }

    T PickResult() const {
        unsigned int uiRandom = BSRandom::UnsignedInt(iTotalWeight);
        for (unsigned int i = 0; i < iNextElement; ++i) {
            if (uiRandom < Weights[i])
                return Results[i];
            uiRandom -= Weights[i];
        }
        return T();
    }

private:
    T Results[Size];
    unsigned int Weights[Size];
    unsigned int iTotalWeight;
    unsigned int iNextElement;
};
