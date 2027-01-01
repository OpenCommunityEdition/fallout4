#pragma once

class BSEventFlag {
public:
    BSEventFlag(bool abManual, bool abInitialState, const char * apName);
    ~BSEventFlag();
    void Signal() const;
    bool Test() const;
    unsigned int Wait(unsigned int auiWaitTime, bool abAlertable) const;
    void Reset() const;
private:
    void * hEvent;  // 0x0
};
