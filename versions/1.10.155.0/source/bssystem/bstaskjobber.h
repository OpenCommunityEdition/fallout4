#pragma once
#include "bscore/bsnonreentrantspinlock.h"

class BSFixedString;
class BSTaskJobber;
namespace BSJobs { class JobList; }

class BSTaskJobber {
public:
    class Task {
    public:
        virtual ~Task();
    private:
        virtual void Process() = 0;
        Task(const Task &);
    public:
        Task();
        void TaskYield();
    private:
        Task &operator=(const Task &);
        Task *pNext;
        BSTaskJobber *pOwner;
    };
    virtual ~BSTaskJobber();
private:
    BSTaskJobber(const BSTaskJobber &);
public:
    BSTaskJobber(bool abSharedSlots, unsigned int auiMaxJobs);
    bool Initialize(const BSFixedString &arName0, const BSFixedString &arName1, unsigned char aPrioritiy, unsigned int aNumThreads, bool abFavorSecondaryIfAvailable);
    void Shutdown();
    bool AttachTask(Task *apTask);
    void ForceProcess(float afUpdateBudgetMS);
    void YieldTask(Task *apTask);
    void Flush();
    void Reset();
private:
    BSTaskJobber &operator=(const BSTaskJobber &);
    static void JobFn(void *apData);
    bool AddTaskJob(Task *apTask);
    bool GetJobListAvailable();
    void SubmitCurrentJobListAndSwap();
    void PushYield(Task *apTask);
    Task *PopYield();
    BSJobs::JobList *pJobListA[2];
    Task **pJobListAddingHeads;
    Task ***ppJobListAddingTails;
    Task *pYieldingTaskHead;
    Task **ppYieldingTaskTail;
    unsigned int uiMaxJobs;
    unsigned int uiWhichJoblistAdding;
    unsigned int uiAddedCount[2];
    BSNonReentrantSpinLock kListProtect;
    BSNonReentrantSpinLock kAddProtect;
    bool bSharedSlots;
};
