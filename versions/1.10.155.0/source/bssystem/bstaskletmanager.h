#pragma once
#include "bscore/bssemaphore.h"

class BSTasklet;
class BSTaskletData;
class BSTaskletGroup;
class BSTaskletGroupData;
class BSTaskletManager;
class BSTaskletManagerCallback;

class BSTaskletManagerCallback {
public:
    enum Phase {
        TMCB_STARTUP,
        TMCB_EXIT,
    };
    virtual ~BSTaskletManagerCallback();
private:
    virtual void operator()() = 0;
    BSTaskletManagerCallback(const BSTaskletManagerCallback & aePhase);
public:
    BSTaskletManagerCallback(BSTaskletManagerCallback::Phase aePhase);
private:
    const BSTaskletManagerCallback & operator=(const BSTaskletManagerCallback &);
};

class BSTaskletManager {
public:
    virtual ~BSTaskletManager();
    virtual void SetTaskletThreadPriority(unsigned int, int);
    virtual void ShutdownAllTasks() = 0;
    virtual bool IsTaskletThread(unsigned int) = 0;
private:
    virtual bool CreateTaskGroupData(BSTaskletGroupData *&) = 0;
    virtual bool OpenTaskGroupData(BSTaskletGroupData *) = 0;
    virtual bool AttachTaskData(BSTaskletGroupData *, BSTaskletData *, bool) = 0;
    virtual bool CloseTaskGroupData(BSTaskletGroupData *) = 0;
    virtual void DestroyTaskGroupData(BSTaskletGroupData *) = 0;
    virtual void InstanceAvailable();
public:
    static BSTaskletManager & QInstance();
    bool QAvailable() const;
    bool CreateTaskGroup(BSTaskletGroup & aResult);
    bool OpenTaskGroup(BSTaskletGroup & aGroup);
    bool AttachTask(BSTaskletGroup & aGroup, BSTasklet & aTask, bool abLastTask);
    bool CloseTaskGroup(BSTaskletGroup & aGroup);
    void DestroyTaskGroup(BSTaskletGroup & aGroup, bool abPoll);
    static bool RegisterOnStartupCallback(BSTaskletManagerCallback * apCallback);
    static bool RegisterOnExitCallback(BSTaskletManagerCallback * apCallback);
    void SignalInstanceAvailable();
protected:
    void OnStartup();
    void OnExit();
private:
    BSTaskletManager(const BSTaskletManager &);
protected:
    BSTaskletManager();
private:
    const BSTaskletManager & operator=(const BSTaskletManager &);
    static int siNumStartup;
    static int siNumExit;
    static BSTaskletManagerCallback * spOnStartup[16];
    static BSTaskletManagerCallback * spOnExit[16];
protected:
    bool bAvailable;  // 0x8
    bool bSignaled;  // 0x9
    BSCountedSemaphore InstanceSema;  // 0x10
};
