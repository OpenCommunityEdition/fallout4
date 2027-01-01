#pragma once
#include "bscore/bseventflags.h"
#include "bscore/bstsingleton.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"

class INISettingCollection;
class bhkMultithreadedSystem;
class hkJobQueue;
class hkThreadPool;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace BSJobs { class JobList; }

class bhkMultithreadedSystem : public BSTSingletonSDM<bhkMultithreadedSystem, BSTSingletonSDMOpStaticBuffer> {
public:
    bhkMultithreadedSystem();
    ~bhkMultithreadedSystem();
    void AcquireMTResources(bool abLargerSPUBufferSize);
    hkJobQueue *QJobQueue() const;
    hkThreadPool *QThreadPool() const { return pJobThreadPool; }
    bool IsInitialized() const;
    int QNumThreads() const;
    BSJobs::JobList *QJobList() { return pJobList; }
    void WaitJobsComplete();
    unsigned int QMaxNumHavokJobThreads() const;
private:
    void InitMTSystem(const unsigned int &arIdToAcquireFor, bool abLargerSPUBufferSize);
    void QuitMTSystem();
    SettingT<INISettingCollection> iNumThreads;
    unsigned int uiMTResourceOwner;
    hkJobQueue *pJobQueue;
    hkThreadPool *pJobThreadPool;
    BSEventFlag JobsComplete;
    BSJobs::JobList *pJobList;
};
