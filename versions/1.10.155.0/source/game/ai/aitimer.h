#pragma once
#include <float.h>
#include "bscore/bscoremath.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

// Measures the time since it was started, against a target. A time that is not set is -FLT_MAX.
class AITimer {
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
    AITimer(float afTargetTime) { Reset(afTargetTime); }

    void Reset(float afTargetTime) {
        fStartTime = fTimer;
        fTargetTime = afTargetTime;
    }

    void Extend(float afExtendTime) { fTargetTime = fTimer + afExtendTime - fStartTime; }
    void Restart() { fStartTime = fTimer; }
    bool Check() const { return fTimer - fStartTime >= fTargetTime; }
    bool CheckTimeElapsed(float afTime) const { return fTimer - fStartTime >= afTime; }
    bool CheckTimeJustElapsed(float afTime) const { return fTimer - fStartTime >= afTime && fLastTime - fStartTime < afTime; }
    float ElapsedTime() const { return fTimer - fStartTime; }
    float RemainingTime() const { return QEndTime() - fTimer; }
    float ExcessTime() const { return fTimer - QEndTime(); }
    float DisplayElapsedTime() const { return BSMIN(1000.0f, ElapsedTime()); }
    float ElapsedTimePercent() const { return IsSet() ? ElapsedTime() / fTargetTime : 0.0f; }

    float QStartTime() const { return fStartTime; }
    float QTargetTime() const { return fTargetTime; }
    float QEndTime() const { return fStartTime + fTargetTime; }
    void SetTargetTime(float afTargetTime) { fTargetTime = afTargetTime; }
    void SetTargetTimeRemaining(float afTargetTime, float afRemainingTime) {
        fStartTime = fTimer + afRemainingTime - afTargetTime;
        fTargetTime = afTargetTime;
    }

    void ForceTrigger() { fTargetTime = -1.0f; }
    void Start() {
        if (!IsStarted())
            Restart();
    }

    void Clear() {
        fStartTime = -FLT_MAX;
        fTargetTime = -FLT_MAX;
    }

    void ClearStart() { fStartTime = -FLT_MAX; }
    void ClearTarget() { fTargetTime = -FLT_MAX; }
    bool IsSet() const { return fTargetTime > -FLT_MAX; }
    bool IsForced() const { return IsSet() && fTargetTime < 0.0f; }
    bool IsStarted() const { return fStartTime > -FLT_MAX; }

    static float QTimer() { return fTimer; }
    static float QLastTime() { return fLastTime; }
    static float QDelta() { return fTimer - fLastTime; }
    static void UpdateTimer(float afElapsedTime) {
        fLastTime = fTimer;
        fTimer += afElapsedTime;
    }

    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);

protected:
    static float fTimer;
    static float fLastTime;
    float fStartTime;
    float fTargetTime;
};

// A moment on the clock of AITimer.
class AITimeStamp {
public:
    AITimeStamp() : fTimeStamp(-FLT_MAX) {}
    AITimeStamp(float afValue) : fTimeStamp(afValue) {}

    bool IsSet() const { return fTimeStamp > -FLT_MAX; }
    void Clear() { fTimeStamp = -FLT_MAX; }
    void Reset() { fTimeStamp = AITimer::QTimer(); }
    bool CheckTimeElapsed(float afTime) const { return AITimer::QTimer() - fTimeStamp >= afTime; }
    bool CheckTimeJustElapsed(float afTime) const {
        return AITimer::QTimer() - fTimeStamp >= afTime && AITimer::QLastTime() - fTimeStamp < afTime;
    }

    float ElapsedTime() const { return AITimer::QTimer() - fTimeStamp; }
    float DisplayElapsedTime() const { return BSMIN(1000.0f, ElapsedTime()); }
    float RemainingTime() const { return fTimeStamp - AITimer::QTimer(); }
    float SetRemainingTime(float afSeconds) { return fTimeStamp = AITimer::QTimer() + afSeconds; }
    operator float() const { return fTimeStamp; }

    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);

protected:
    float fTimeStamp;
};
