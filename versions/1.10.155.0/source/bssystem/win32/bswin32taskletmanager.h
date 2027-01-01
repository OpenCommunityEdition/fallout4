#pragma once
#include "bscore/bscriticalsection.h"
#include "bscore/bssemaphore.h"
#include "bssystem/bstaskletmanager.h"

class BSTaskletData;
class BSTaskletGroupData;
class BSWin32TaskletData;
class BSWin32TaskletGroupData;
class BSWin32TaskletManager;

class BSWin32TaskletManager : public BSTaskletManager {
public:
    BSWin32TaskletManager(unsigned int auiNumThreads);
    virtual ~BSWin32TaskletManager();
    virtual void ShutdownAllTasks();
    unsigned int QThreadsAvailable() const;
    static BSWin32TaskletManager & QWin32Instance();
    void ProcessTasklet(BSWin32TaskletGroupData * apGroupData, bool abBlocking);
    virtual bool IsTaskletThread(unsigned int auiThreadID);
private:
    virtual bool CreateTaskGroupData(BSTaskletGroupData *& apResult);
    virtual bool OpenTaskGroupData(BSTaskletGroupData * apGroupData);
    virtual bool AttachTaskData(BSTaskletGroupData * apGroupData, BSTaskletData * apTaskData, bool abLastTask);
    virtual bool CloseTaskGroupData(BSTaskletGroupData * apGroupData);
    virtual void DestroyTaskGroupData(BSTaskletGroupData * apData);
    bool QueueTaskData(BSWin32TaskletData & arData);
    void ProcessQueue();
    void ResumeTaskletThreads();
    static unsigned int ThreadInitProc(BSWin32TaskletManager * apThis);
    static unsigned int ThreadProc(BSWin32TaskletManager * apThis);
    void * hInitThreadHandle;  // 0x20
    unsigned int uiNumThreads;  // 0x28
    unsigned int uiNumThreadsCreated;  // 0x2c
    void * hThreadHandles[6];  // 0x30
    unsigned int dwThreadIDs[6];  // 0x60
    bool bTerminated;  // 0x78
    BSCriticalSection QueueLock;  // 0x80
    BSWin32TaskletData * pQueueHead[64];  // 0xa8
    BSWin32TaskletData ** ppQueueTail[64];  // 0x2a8
    BSSemaphore StartSemaphore;  // 0x4a8
    char cThreadNames[1536];  // 0x4b0
};
