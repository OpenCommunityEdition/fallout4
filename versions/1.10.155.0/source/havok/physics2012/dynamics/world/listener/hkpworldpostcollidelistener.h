#pragma once

class hkStepInfo;
class hkpWorld;

class hkpWorldPostCollideListener {
public:
    virtual ~hkpWorldPostCollideListener();
    virtual void postCollideCallback(hkpWorld *, const hkStepInfo &) = 0;
};
