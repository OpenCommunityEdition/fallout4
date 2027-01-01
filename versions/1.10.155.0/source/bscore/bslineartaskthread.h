#pragma once
#include "bscore/bssemaphore.h"
#include "bscore/bsthread.h"

class BSLinearTaskThread;

class BSLinearTaskThread : public BSThread {
public:
    virtual void OnStartup();
    virtual void OnShutdown();
    virtual void OnFinish();
    virtual void RunLinearTasks() = 0;
    BSLinearTaskThread();
    virtual unsigned int ThreadProc();
    void StartProcessingTasks();
    void WaitForCompletion();
    void Shutdown();
protected:
    BSSemaphore StartProcessing;
    BSSemaphore FinishedProcessing;
    bool bKillThread;
};
