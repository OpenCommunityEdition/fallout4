#pragma once
#include "bspathfinding/imovementselectidle.h"

class NullMovementSelectIdleResult : public IMovementPlayIdleResult {
    virtual void OnPlayIdleResult(const unsigned int, bool);
};
