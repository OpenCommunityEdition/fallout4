#pragma once

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

class AITimer {
public:
    AITimer(float afTargetTime);
    AITimer();
    void Reset(float afTargetTime);
    void Extend(float afExtendTime);
    void Restart();
    bool Check() const;
    bool CheckTimeElapsed(float afTime) const;
    bool CheckTimeJustElapsed(float) const;
    float ElapsedTime() const;
    float RemainingTime() const;
    float ExcessTime() const;
    float DisplayElapsedTime() const;
    float ElapsedTimePercent() const;
    float QStartTime() const;
    float QTargetTime() const;
    float QEndTime() const;
    void SetTargetTime(float afTargetTime);
    void SetTargetTimeRemaining(float afTargetTime, float afRemainingTime);
    void ForceTrigger();
    void Start();
    void Clear();
    void ClearStart();
    void ClearTarget();
    bool IsSet() const;
    bool IsForced() const;
    bool IsStarted() const;
    static float QTimer();
    static float QLastTime();
    static float QDelta();
    static void UpdateTimer(float afElapsedTime);
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    static float fTimer;
    static float fLastTime;
    float fStartTime;  // 0x0
    float fTargetTime;  // 0x4
};

class AITimeStamp {
public:
    AITimeStamp(float afValue);
    AITimeStamp();
    bool IsSet() const;
    void Clear();
    void Reset();
    bool CheckTimeElapsed(float afTime) const;
    bool CheckTimeJustElapsed(float afTime) const;
    float ElapsedTime() const;
    float DisplayElapsedTime() const;
    float RemainingTime() const;
    float SetRemainingTime(float afSeconds);
    operator float() const;
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    float fTimeStamp;  // 0x0
};
