#pragma once
#include "bscore/bscriticalsection.h"
#include "bscore/bssemaphore.h"
#include "bssystem/bstaskletgroupdata.h"

class BSWin32TaskletGroupData : public BSTaskletGroupData {
public:
    BSWin32TaskletGroupData();
    virtual ~BSWin32TaskletGroupData();
    unsigned int QPriority() const;
    void SetPriority(unsigned char);
private:
    void SignalTaskCompletion();
    virtual void WaitForCompletion(bool abPoll);
    virtual void ForceProcess(float afTimeInMS);
    virtual void Cancel();
    bool QCancelled() const;
    BSSemaphore CompletionSemaphore;  // 0x10
    BSCriticalSection GroupDataLock;  // 0x18
    bool bAttached;  // 0x40
    bool bAllowTaskAttach;  // 0x41
    bool bCancelled;  // 0x42
    unsigned int uiPriority;  // 0x44
    unsigned int uiAttached;  // 0x48
    unsigned int uiCompleted;  // 0x4c
};
