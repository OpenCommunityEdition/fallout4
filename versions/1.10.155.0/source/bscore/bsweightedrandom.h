#pragma once
#include "bscore/bscoretypes.h"

template <class T, int U>
class BSWeightedRandom {
public:
    BSWeightedRandom();
    ~BSWeightedRandom();
    bool AddWeightedResult(T aResult, unsigned int aiWeight);
    T PickResult() const;
private:
    T Results[26];
    unsigned int Weights[26];
    unsigned int iTotalWeight;
    unsigned int iNextElement;
};
