#pragma once
#include "bscore/bscoretypes.h"

class BSCompoundFrustum;

class DoClearVisibilityMap {
public:
    BSContainer::ForEachResult operator()(const void *, BSCompoundFrustum *);
};
