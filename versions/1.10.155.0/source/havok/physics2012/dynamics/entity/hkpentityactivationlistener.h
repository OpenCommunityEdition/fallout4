#pragma once

class hkpEntity;

class hkpEntityActivationListener {
public:
    virtual ~hkpEntityActivationListener() {}
    virtual void entityDeactivatedCallback(hkpEntity *) = 0;
    virtual void entityActivatedCallback(hkpEntity *) = 0;
};
