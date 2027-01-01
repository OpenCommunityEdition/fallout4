#pragma once
#include "bscore/bslineartaskthread.h"
#include "bscore/bstarray.h"

class BGSLOSGenParallelTask;
class BGSLOSGenParallelTaskManager;
class BGSLOSGenParallelTaskThread;
class BSTArrayHeapAllocator;

class BGSLOSGenParallelTask {
public:
    virtual ~BGSLOSGenParallelTask() {}
    virtual void RunTask() = 0;
};

template <class T>
class BGSLOSGenParallelTaskDelegate : public BGSLOSGenParallelTask {
public:
    typedef void (T::*MemberFunction)();
    BGSLOSGenParallelTaskDelegate(T *apClass, void (T::*apMemberFunction)());
    virtual void RunTask();
protected:
    T *pClass;
    void (T::*pFunction)();
};

class BGSLOSGenParallelTaskThread : public BSLinearTaskThread {
public:
    BGSLOSGenParallelTaskThread();
    virtual void RunLinearTasks();
    void StartTask(BGSLOSGenParallelTask *apTask);
    void WaitForTask();
protected:
    BGSLOSGenParallelTask *pTask;
};

class BGSLOSGenParallelTaskManager {
public:
    BGSLOSGenParallelTaskManager();
    ~BGSLOSGenParallelTaskManager();
protected:
    BSTArray<BGSLOSGenParallelTaskThread *, BSTArrayHeapAllocator> ThreadArray;
};

template <class T>
class BGSLOSGenParallelTaskDispatcher {
public:
    BGSLOSGenParallelTaskDispatcher(const BGSLOSGenParallelTaskManager *apParallelTaskManager);
    void RunParallelTask(void (T::*apMemberFunction)());
protected:
    int GetNextParallelTaskIndex();
    const BGSLOSGenParallelTaskManager *pParallelTaskManager;
    volatile int iTaskIndex;
};
