#pragma once

class BSEventFlag;
namespace BSSystemFileStreamer { struct AsyncParams; struct ID; }

namespace BSSystemFileStreamer {

struct AsyncParams {
    AsyncParams(unsigned int aPriority, bool abCache, BSEventFlag *apEventFlag);
    AsyncParams();
    ~AsyncParams();
    void Wait() const;
    bool QCompleted() const;
    unsigned __int64 QBytesRead() const { return uiRead; }
    AsyncParams &Reset(unsigned int aPriority, bool abCache);
private:
    BSEventFlag *pEventFlag;
    unsigned __int64 uiRead;
    volatile unsigned int uiSignal;
    unsigned int uiPriority;
    unsigned int uiSignalsToWait;
    bool bCache;
};

struct ID {
    ID(const ID &arRhs);
    ID();
    ~ID();
    ID operator=(const ID &arRhs);
    operator unsigned int() const;
private:
    static const unsigned int uiInvalid;
    unsigned int uiID;
};

}
