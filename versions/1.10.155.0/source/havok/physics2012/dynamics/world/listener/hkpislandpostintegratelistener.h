#pragma once

class hkStepInfo;
class hkpSimulationIsland;

class hkpIslandPostIntegrateListener {
public:
    virtual ~hkpIslandPostIntegrateListener();
    virtual void postIntegrateCallback(hkpSimulationIsland *, const hkStepInfo &) = 0;
};
