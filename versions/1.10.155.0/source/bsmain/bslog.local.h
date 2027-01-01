#pragma once
#include "bscore/bseventflags.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthread.h"
#include "bscore/bstsingleton.h"

class BSLog;
class BSTArrayHeapAllocator;

namespace `anonymous-namespace' {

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
    BSEventFlag HaveWork;  // 0x50
    bool bRunThread;  // 0x58
    bool bWaitOnThread;  // 0x59
    BSSpinLock kArrayLock;  // 0x5c
    BSTArray<BSLog *, BSTArrayHeapAllocator> kLogs;  // 0x68
};

}  // namespace `anonymous-namespace'
