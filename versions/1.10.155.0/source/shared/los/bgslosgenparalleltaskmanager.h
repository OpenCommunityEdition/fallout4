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
    BGSLOSGenParallelTaskDelegate(T *apClass, void (T::*apMemberFunction)()) : pClass(apClass), pFunction(apMemberFunction) {}
    virtual void RunTask() { (pClass->*pFunction)(); }
protected:
    T *pClass;
    void (T::*pFunction)();
};

class BGSLOSGenParallelTaskThread : public BSLinearTaskThread {
public:
    BGSLOSGenParallelTaskThread() : pTask(nullptr) {}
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

    // Every thread runs the function, and the caller waits until all have finished.
    template <class T>
    void RunParallelTask(T *apClass, void (T::*apMemberFunction)()) const;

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

#include "shared/los/bgslosgenparalleltaskmanager.inl"
