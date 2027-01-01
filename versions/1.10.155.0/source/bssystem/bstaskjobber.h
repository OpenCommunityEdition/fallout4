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
        Task(const BSTaskJobber::Task &);
    public:
        Task();
        void TaskYield();
    private:
        BSTaskJobber::Task & operator=(const BSTaskJobber::Task &);
        BSTaskJobber::Task * pNext;  // 0x8
        BSTaskJobber * pOwner;  // 0x10
    };
    virtual ~BSTaskJobber();
private:
    BSTaskJobber(const BSTaskJobber &);
public:
    BSTaskJobber(bool abSharedSlots, unsigned int auiMaxJobs);
    bool Initialize(const BSFixedString & arName0, const BSFixedString & arName1, unsigned char aPrioritiy, unsigned int aNumThreads, bool abFavorSecondaryIfAvailable);
    void Shutdown();
    bool AttachTask(BSTaskJobber::Task * apTask);
    void ForceProcess(float afUpdateBudgetMS);
    void YieldTask(BSTaskJobber::Task * apTask);
    void Flush();
    void Reset();
private:
    BSTaskJobber & operator=(const BSTaskJobber &);
    static void JobFn(void * apData);
    bool AddTaskJob(BSTaskJobber::Task * apTask);
    bool GetJobListAvailable();
    void SubmitCurrentJobListAndSwap();
    void PushYield(BSTaskJobber::Task * apTask);
    BSTaskJobber::Task * PopYield();
    BSJobs::JobList * pJobListA[2];  // 0x8
    BSTaskJobber::Task ** pJobListAddingHeads;  // 0x18
    BSTaskJobber::Task *** ppJobListAddingTails;  // 0x20
    BSTaskJobber::Task * pYieldingTaskHead;  // 0x28
    BSTaskJobber::Task ** ppYieldingTaskTail;  // 0x30
    unsigned int uiMaxJobs;  // 0x38
    unsigned int uiWhichJoblistAdding;  // 0x3c
    unsigned int uiAddedCount[2];  // 0x40
    BSNonReentrantSpinLock kListProtect;  // 0x48
    BSNonReentrantSpinLock kAddProtect;  // 0x4c
    bool bSharedSlots;  // 0x50
};
