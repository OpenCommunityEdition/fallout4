#pragma once

class BSEventFlag;
namespace BSSystemFileStreamer { struct AsyncParams; struct ID; }

namespace BSSystemFileStreamer {

struct AsyncParams {
    AsyncParams(unsigned int aPriority, bool abCache, BSEventFlag * apEventFlag);
    AsyncParams();
    ~AsyncParams();
    void Wait() const;
    bool QCompleted() const;
    unsigned __int64 QBytesRead() const;
    BSSystemFileStreamer::AsyncParams & Reset(unsigned int aPriority, bool abCache);
private:
    BSEventFlag * pEventFlag;  // 0x0
    unsigned __int64 uiRead;  // 0x8
    volatile unsigned int uiSignal;  // 0x10
    unsigned int uiPriority;  // 0x14
    unsigned int uiSignalsToWait;  // 0x18
    bool bCache;  // 0x1c
};

struct ID {
    ID(const BSSystemFileStreamer::ID & arRhs);
    ID();
    ~ID();
    BSSystemFileStreamer::ID operator=(const BSSystemFileStreamer::ID & arRhs);
    operator unsigned int() const;
private:
    static const unsigned int uiInvalid;
    unsigned int uiID;  // 0x0
};

}  // namespace BSSystemFileStreamer
