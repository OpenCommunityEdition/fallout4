#pragma once

class hkpAction;

class hkpActionListener {
public:
    virtual ~hkpActionListener();
    virtual void actionAddedCallback(hkpAction *);
    virtual void actionRemovedCallback(hkpAction *);
};
