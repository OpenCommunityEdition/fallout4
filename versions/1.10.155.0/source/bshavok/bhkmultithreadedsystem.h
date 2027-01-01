#pragma once
#include "bscore/bseventflags.h"
#include "bscore/bstsingleton.h"
#include "bsmain/setting.h"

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
    hkJobQueue * QJobQueue() const;
    hkThreadPool * QThreadPool() const;
    bool IsInitialized() const;
    int QNumThreads() const;
    BSJobs::JobList * QJobList();
    void WaitJobsComplete();
    unsigned int QMaxNumHavokJobThreads() const;
private:
    void InitMTSystem(const unsigned int & arIdToAcquireFor, bool abLargerSPUBufferSize);
    void QuitMTSystem();
    SettingT<INISettingCollection> iNumThreads;  // 0x8
    unsigned int uiMTResourceOwner;  // 0x20
    hkJobQueue * pJobQueue;  // 0x28
    hkThreadPool * pJobThreadPool;  // 0x30
    BSEventFlag JobsComplete;  // 0x38
    BSJobs::JobList * pJobList;  // 0x40
};
