#pragma once
#include "bscore/bscoretypes.h"
#include "bspathfinding/imovementformidmanager.h"

class MovementControllerAI;

struct SetDebugRenderingFunctor : public IMovementControllerFunctor {
    SetDebugRenderingFunctor(bool abDebugRendering);
    virtual BSContainer::ForEachResult operator()(MovementControllerAI &arController);
    bool bDebugRendering;
};
