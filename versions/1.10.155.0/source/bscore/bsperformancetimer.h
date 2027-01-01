#pragma once

class BSPerformanceTimer {
public:
    BSPerformanceTimer(const char *, const char *, bool, bool) {}
    BSPerformanceTimer() {}
    void SetName(const char *, const char *, bool, bool);
    void Start() {}
    void Stop() {}
    void Reset();
};

class BSPerformanceTimerManager {
public:
    BSPerformanceTimerManager();
    ~BSPerformanceTimerManager();
    static void Shutdown() {}
    static void BeginFrame() {}
    static void EndFrame() {}
    static int GetNumTimers(bool) { return 0; }
    static void GetTimerInfoByIndex(bool, int, const char *, const char *, bool &, int &, unsigned int &, unsigned int &, unsigned int &, unsigned int &) {
    }
    static void ResetAllTimers() {}
    static void Pause();
    static void Unpause();
    static void Broadcast();
};
