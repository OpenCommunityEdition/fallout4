#pragma once
#include "bscore/bseventflags.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthread.h"
#include "bscore/bstsingleton.h"

class BSLog;
class BSTArrayHeapAllocator;

namespace {

class LogWriteThread : private BSThread, public BSTSingletonImplicit<LogWriteThread> {
public:
    LogWriteThread();
    virtual ~LogWriteThread();
    void AddLog(BSLog *);
    void RemoveLog(BSLog *);
    void SignalWork();
private:
    virtual unsigned int ThreadProc();
    static const unsigned int uiDestructSleepTimeC;
    BSEventFlag HaveWork;
    bool bRunThread;
    bool bWaitOnThread;
    BSSpinLock kArrayLock;
    BSTArray<BSLog *, BSTArrayHeapAllocator> kLogs;
};

}  // namespace
