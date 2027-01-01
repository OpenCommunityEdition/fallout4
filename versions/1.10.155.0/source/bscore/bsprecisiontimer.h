#pragma once
#include "bscore/bscoretypes.h"
#ifdef BETAVERSION
#include "bscore/bsspinlock.h"
#endif

// Measures time with the performance counter. The times that go in and out are in milliseconds.
class BSPrecisionTimer {
public:
    BSPrecisionTimer() : iStartTime(0), iTargetTime(0) {}
    BSPrecisionTimer(float afTarget) { Reset(afTarget); }

    static void Initialize();
    static __int64 GetTimer();
    static float GetFrequency() { return fFrequencyMS; }
    static float GetFrequencyRecip() { return fFrequencyMSRecip; }

    void Reset(float afTargetTime) {
        iStartTime = GetTimer();
        iTargetTime = static_cast<__int64>(fFrequencyMS * afTargetTime);
    }

    // Returns whether the time is over.
    bool Check() const { return GetTimer() - iStartTime > iTargetTime; }
    float ElapsedTime() const { return (GetTimer() - iStartTime) * fFrequencyMSRecip; }
    float RemainingTime() const { return (iStartTime + iTargetTime - GetTimer()) * fFrequencyMSRecip; }

    void Clear() { iTargetTime = 0; }
    bool IsSet() const { return iTargetTime != 0; }

protected:
    static float fFrequencyMS;
    static float fFrequencyMSRecip;

    __int64 iStartTime;
    __int64 iTargetTime;
};

class BSPrecisionTimeStamp {
public:
    BSPrecisionTimeStamp() { Reset(); }

    void Reset() { iTimeStamp = BSPrecisionTimer::GetTimer(); }
    float ElapsedTime() const { return BSPrecisionTimer::GetFrequencyRecip() * (BSPrecisionTimer::GetTimer() - iTimeStamp); }

protected:
    __int64 iTimeStamp;
};

// A timer for a loop that has to end in time: it looks at the clock only once in a number of steps.
class PeriodicUpdateTimer : public BSPrecisionTimer {
public:
    PeriodicUpdateTimer() : uiUpdateCount(0), bStopped(false) {}

    void Reset(float afTime) {
        uiUpdateCount = 0;
        bStopped = false;
        BSPrecisionTimer::Reset(afTime);
    }

    bool CheckStop(unsigned int auiCount) {
        if (!bStopped) {
            ++uiUpdateCount;
            if (uiUpdateCount >= auiCount) {
                uiUpdateCount = 0;
                bStopped = Check();
            }
        }
        return bStopped;
    }

private:
    unsigned int uiUpdateCount;
    bool bStopped;
};

#ifdef BETAVERSION
class BSDebugPrecisionTimer {
public:
    BSDebugPrecisionTimer(const char *);
    void AddTime(float);
    const char *pName;
    unsigned int uiCount;
    float fMin;
    float fMax;
    float fTotal;
    BSSpinLock Lock;
};
#endif

#ifdef BETAVERSION
class BSDebugPrecisionTimer;

class BSAutoDebugPrecisionTimer {
public:
    BSAutoDebugPrecisionTimer(const BSAutoDebugPrecisionTimer &);
    BSAutoDebugPrecisionTimer(BSDebugPrecisionTimer &);
    ~BSAutoDebugPrecisionTimer();
    BSAutoDebugPrecisionTimer &operator=(const BSAutoDebugPrecisionTimer &);
    BSDebugPrecisionTimer &rTimer;
    BSPrecisionTimeStamp TimeStamp;
};
#endif
