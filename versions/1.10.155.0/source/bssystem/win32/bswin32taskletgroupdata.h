#pragma once
#include "bscore/bscriticalsection.h"
#include "bscore/bssemaphore.h"
#include "bssystem/bstaskletgroupdata.h"

class BSWin32TaskletGroupData : public BSTaskletGroupData {
public:
    BSWin32TaskletGroupData();
    virtual ~BSWin32TaskletGroupData();
    unsigned int QPriority() const { return uiPriority; }
    void SetPriority(unsigned char);
private:
    void SignalTaskCompletion() {
        bool bSignal;

        GroupDataLock.Lock();
        uiCompleted++;
        bSignal = !bAllowTaskAttach && uiCompleted == uiAttached;
        GroupDataLock.Unlock();

        if (bSignal) {
            CompletionSemaphore.Signal();
        }
    }

    virtual void WaitForCompletion(bool abPoll);
    virtual void ForceProcess(float afTimeInMS);
    virtual void Cancel() {
        GroupDataLock.Lock();
        bAllowTaskAttach = false;
        bCancelled = true;
        GroupDataLock.Unlock();
    }

    bool QCancelled() const { return bCancelled; }
    BSSemaphore CompletionSemaphore;
    BSCriticalSection GroupDataLock;
    bool bAttached;
    bool bAllowTaskAttach;
    bool bCancelled;
    unsigned int uiPriority;
    unsigned int uiAttached;
    unsigned int uiCompleted;
};
