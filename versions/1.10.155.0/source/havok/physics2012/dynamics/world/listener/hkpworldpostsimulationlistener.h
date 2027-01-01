#pragma once

class hkpEntity;
class hkpWorld;

class hkpWorldPostSimulationListener {
public:
    virtual ~hkpWorldPostSimulationListener() {}
    virtual void postSimulationCallback(hkpWorld *) = 0;
    virtual void inactiveEntityMovedCallback(hkpEntity *) {}
};
