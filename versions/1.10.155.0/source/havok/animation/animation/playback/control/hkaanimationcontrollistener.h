#pragma once

class hkaAnimationControl;

class hkaAnimationControlListener {
public:
    virtual void controlDeletedCallback(hkaAnimationControl *);
    virtual ~hkaAnimationControlListener();
};
