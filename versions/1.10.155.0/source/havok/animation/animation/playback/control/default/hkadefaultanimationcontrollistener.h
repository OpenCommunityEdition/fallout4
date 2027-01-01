#pragma once

class hkaDefaultAnimationControl;

class hkaDefaultAnimationControlListener {
public:
    virtual void loopOverflowCallback(hkaDefaultAnimationControl *, float, unsigned int);
    virtual void loopUnderflowCallback(hkaDefaultAnimationControl *, float, unsigned int);
    virtual void easedInCallback(hkaDefaultAnimationControl *, float);
    virtual void easedOutCallback(hkaDefaultAnimationControl *, float);
    virtual ~hkaDefaultAnimationControlListener();
};
