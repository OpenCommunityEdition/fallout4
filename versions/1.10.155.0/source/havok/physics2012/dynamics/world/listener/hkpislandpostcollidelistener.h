#pragma once

class hkStepInfo;
class hkpSimulationIsland;

class hkpIslandPostCollideListener {
public:
    virtual ~hkpIslandPostCollideListener();
    virtual void postCollideCallback(hkpSimulationIsland *, const hkStepInfo &) = 0;
};
