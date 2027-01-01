#pragma once

class BSEventFlag;
namespace BSSystemFileStreamer { struct AsyncParams; struct ID; }

namespace BSSystemFileStreamer {

struct AsyncParams {
    AsyncParams(unsigned int aPriority, bool abCache, BSEventFlag *apEventFlag) :
        pEventFlag(apEventFlag),
        uiRead(0),
        uiSignal(0),
        uiPriority(aPriority),
        uiSignalsToWait(0),
        bCache(abCache) {
    }
    AsyncParams();
    ~AsyncParams();
    void Wait() const;
    bool QCompleted() const volatile { return uiSignal == uiSignalsToWait; }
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
    ID(const ID &arRhs) : uiID(arRhs.uiID) {}
    ID() : uiID(0xFFFFFFFF) {}
    ~ID();
    ID operator=(const ID &arRhs) {
        uiID = arRhs.uiID;
        return *this;
    }

    operator unsigned int() const { return uiID; }
private:
    static const unsigned int uiInvalid;
    unsigned int uiID;
};

}
