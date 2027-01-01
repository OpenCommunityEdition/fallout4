#pragma once

class hkStepInfo;
class hkpWorld;

class hkpWorldPostIntegrateListener {
public:
    virtual ~hkpWorldPostIntegrateListener();
    virtual void postIntegrateCallback(hkpWorld *, const hkStepInfo &) = 0;
};
