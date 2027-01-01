#pragma once
#include "bscore/bseventflags.h"
#include "bscore/bsthread.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bsjobs.h"
#include "game/misc/joblistmanager.h"

class BSFixedString;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace JobListManager { class ServingThread; struct JOBFUNC; }

namespace JobListManager {

class ServingThread : public BSThread, public BSTSingletonSDM<JobListManager::ServingThread, BSTSingletonSDMOpStaticBuffer> {
public:
    ServingThread();
    virtual ~ServingThread();
    unsigned int WaitWorkDone(unsigned int auiWaitTime);
    void SetWorkToDo();
    bool CheckState(JobListManager::RUNNING_STATE aeState);
    void Start(JobListManager::RUNNING_STATE aeState);
    void Stop();
    void Wait(JobListManager::RUNNING_STATE aeState);
    void RunSingleJob(unsigned int auiJobIndex);
private:
    void RunJobLists();
    virtual unsigned int ThreadProc();
    void DisplayLoadingScreen();
    BSEventFlag NewWork;
    BSEventFlag WorkDone;
    JobListManager::RUNNING_STATE eState;
    volatile bool bShutDown;
    volatile bool bProcessing;
    volatile bool bRunning;
};

struct JOBFUNC {
    void operator()(void *apValue) const;
    bool IsPostRunFunc();
    bool IsSignal();
    bool IsSync();
    bool IsSigSync();
    static void Signal(void *);
    static void Sync(void *);
    static void SigSync(void *);
    static const char JobListEnd[0];
    void (*pFunc)(void *);
    const char *pName;
};

class ManagerJL : public BSJobs::JobList {
public:
    ManagerJL(const BSFixedString &arName, unsigned char aPrioritiy, unsigned int aNumThreads, unsigned int auiMaxJobs,
              unsigned int auiMaxSyncs, bool abStatic);
    void Run();
    void SetEndFunc(const JobListManager::JOBFUNC *apEnd);
    void WaitOnEvent();
private:
    BSEventFlag JobsDone;
    const JobListManager::JOBFUNC *pEndFunc;
};

}  // namespace JobListManager
