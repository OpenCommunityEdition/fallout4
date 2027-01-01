#pragma once

class hkpSimulationIsland;

class hkpIslandActivationListener {
public:
    virtual ~hkpIslandActivationListener();
    virtual void islandActivatedCallback(hkpSimulationIsland *) = 0;
    virtual void islandDeactivatedCallback(hkpSimulationIsland *) = 0;
};
