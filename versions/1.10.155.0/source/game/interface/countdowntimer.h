#pragma once

class CountdownTimer;

class CountdownTimer {
public:
    CountdownTimer(unsigned int arMilliSeconds);
    CountdownTimer();
    void StartCountdownMS(unsigned int arMilliSeconds);
    void CompleteCountdown();
    void DeactivateTimer();
    bool QIsActiveAndCountingDown() const;
    bool QIsActiveAndCountdownComplete() const;
    bool QIsActive() const;
    unsigned __int64 GetElapsedTime() const;
    unsigned __int64 GetTimeLeft() const;
    bool operator==(const CountdownTimer &) const;
private:
    unsigned __int64 StartTime;  // 0x0
    unsigned __int64 EndTime;  // 0x8
    bool IsActive;  // 0x10
};

class ManualCountdownTimer {
public:
    ManualCountdownTimer(unsigned int arMilliSeconds);
    ManualCountdownTimer();
    void StartCountdownMS(unsigned int arMilliSeconds);
    void CompleteCountdown();
    void DeactivateTimer();
    void TickTimerRealTime();
    float GetElapsedTime() const;
    float GetTimeLeft() const;
    unsigned int GetElapsedTimeMS() const;
    unsigned int GetTimeLeftMS() const;
    bool QIsActiveAndCountingDown() const;
    bool QIsActiveAndCountdownComplete() const;
    bool QIsActive() const;
private:
    float TimeRemaining;  // 0x0
    float CountdownDuration;  // 0x4
    bool IsActive;  // 0x8
};
