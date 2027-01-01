#pragma once
#include "bscore/bstimer.h"

extern BSTimer appTimer;

class CountdownTimer;

class CountdownTimer {
public:
    CountdownTimer(unsigned int arMilliSeconds) { StartCountdownMS(arMilliSeconds); }
    CountdownTimer() : StartTime(0), EndTime(0), IsActive(false) {}

    void StartCountdownMS(unsigned int arMilliSeconds) {
        StartTime = appTimer.QTimeMS();
        EndTime = appTimer.QTimeMS() + arMilliSeconds;
        IsActive = true;
    }

    void CompleteCountdown();
    void DeactivateTimer() { IsActive = false; }
    bool QIsActiveAndCountingDown() const { return IsActive && appTimer.QTimeMS() < EndTime; }
    bool QIsActiveAndCountdownComplete() const { return IsActive && appTimer.QTimeMS() >= EndTime; }
    bool QIsActive() const { return IsActive; }
    unsigned __int64 GetElapsedTime() const { return appTimer.QTimeMS() - StartTime; }
    unsigned __int64 GetTimeLeft() const { return EndTime - appTimer.QTimeMS(); }
    bool operator==(const CountdownTimer &) const;
private:
    unsigned __int64 StartTime;
    unsigned __int64 EndTime;
    bool IsActive;
};

class ManualCountdownTimer {
public:
    ManualCountdownTimer(unsigned int arMilliSeconds) { StartCountdownMS(arMilliSeconds); }
    ManualCountdownTimer() : TimeRemaining(0.0f), CountdownDuration(0.0f), IsActive(false) {}

    void StartCountdownMS(unsigned int arMilliSeconds) {
        TimeRemaining = arMilliSeconds * 0.001f;
        CountdownDuration = TimeRemaining;
        IsActive = true;
    }

    void CompleteCountdown() {
        TimeRemaining = 0;
        IsActive = true;
    }

    void DeactivateTimer() { IsActive = false; }

    void TickTimerRealTime() {
        TimeRemaining -= appTimer.QRealTimeDeltaSeconds();
        if (TimeRemaining < 0.0f)
            TimeRemaining = 0.0f;
    }

    float GetElapsedTime() const { return CountdownDuration - TimeRemaining; }
    float GetTimeLeft() const;
    unsigned int GetElapsedTimeMS() const { return static_cast<unsigned int>(GetElapsedTime() * 1000.0f); }
    unsigned int GetTimeLeftMS() const;
    bool QIsActiveAndCountingDown() const { return IsActive && TimeRemaining > 0.0f; }
    bool QIsActiveAndCountdownComplete() const { return IsActive && TimeRemaining == 0.0f; }
    bool QIsActive() const { return IsActive; }
private:
    float TimeRemaining;
    float CountdownDuration;
    bool IsActive;
};
