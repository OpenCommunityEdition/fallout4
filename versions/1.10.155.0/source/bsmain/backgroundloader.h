#pragma once

class BackgroundLoaderThread;

class BackgroundLoader {
public:
    enum LoadStatus {
        IDLE,
        LOADING,
        CANCELLING,
        PAUSED,
    };
    virtual ~BackgroundLoader();
private:
    virtual void BackgroundLoad();
    virtual void DoBackgroundLoadCleanup();
    virtual void DoBackgroundLoadFinish();
public:
    BackgroundLoader::LoadStatus BackgroundLoadPoll(bool);
    void BackgroundLoadWait(bool);
    void BackgroundLoadFinish(bool);
    void BackgroundLoadCancel(bool);
    void BackgroundLoadPause(bool);
    bool BackgroundLoadPaused() const;
    unsigned int GetThreadID() const;
protected:
    BackgroundLoader(bool, unsigned int, unsigned int, unsigned int, unsigned int);
    void BackgroundLoadActivate(const char *, unsigned int);
    void BackgroundLoadCleanup();
    void EnterCriticalSection(const char *);
    void LeaveCriticalSection();
    void BackgroundLoadBegin();
    bool ThreadExists() const;
    void SignalStartSemaphore();
    void WaitEndSemaphore();
    int GetEndCount();
private:
    bool m_bActive;
    BackgroundLoader::LoadStatus m_eStatus;
    BackgroundLoaderThread *m_pkThread;
};
