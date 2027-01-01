#pragma once
#include "bscore/bscoretypes.h"

// An event that threads wait for.
class BSEventFlag {
public:
    // A manual one stays signaled until Reset; another lets one thread through.
    BSEventFlag(bool abManual, bool abInitialState, const char *apName);
    ~BSEventFlag();

    void Signal() const;
    bool Test() const;
    unsigned int Wait(unsigned int auiWaitTime = 0xFFFFFFFF, bool abAlertable = false) const;
    void Reset() const;

private:
    void *hEvent;
};

#include "bscore/win32/bseventflags_win32.inl"
