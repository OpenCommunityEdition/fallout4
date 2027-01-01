#pragma once
#include "bscore/bsthread.h"

class BSEventFlag;
class BSFixedString;
namespace BSJobs { class JobList; class JobListLocal; }

namespace BSJobs {

struct ThreadProperties {
    BSThread::StackSize eStackSize;
    unsigned int uiAffinity;
    int iPriority;
};

enum SyncType {
    SYNC_NONE,
    SYNC_SIGNAL,
    SYNC_SYNCHRONIZE,
};

class JobList {
public:
    JobList(const BSFixedString &arName, unsigned char aPriority, unsigned int aNumThreads, unsigned int auiMaxJobs, unsigned int auiMaxSyncs, bool abStatic, BSEventFlag *apEventFlag, bool abFavorSecondaryIfAvailable);
    ~JobList();
    void AddJob(void (*aFunction)(void *), void *apData, const char *apName);
    void InsertSyncPoint(SyncType aeSyncType);
    void SetConcurrencyParameters(unsigned char aPriority, unsigned int aNumThreads);
    bool GetSingleThreaded() const;
    unsigned int GetNumPendingJobsInList() const;
    unsigned int GetNumUsedThreads() const;
    void Submit(JobList *apWaitForJobList, bool abSingleThreaded);
    void Wait();
    bool TryWait();
    void Reset();
    bool IsSubmitted() const;
    const BSFixedString &GetName() const;
    static unsigned int GetNumJobLists();
    static unsigned int GetNumFreeJobLists();
    static void WaitForAll();
protected:
    JobListLocal *pJob;
#ifdef BETAVERSION
public:
    void SetCheckSyncs(bool abTF);
    unsigned int GetNumExecutedJobs() const;
    unsigned int GetNumSyncs() const;
    unsigned __int64 GetSubmitTimeMicroSec() const;
    unsigned __int64 GetStartTimeMicroSec() const;
    unsigned __int64 GetFinishTimeMicroSec() const;
    unsigned __int64 GetWaitTimeMicroSec() const;
    unsigned __int64 GetTotalProcessingTimeMicroSec() const;
    unsigned __int64 GetTotalWastedTimeMicroSec() const;
    unsigned __int64 GetUnitProcessingTimeMicroSec(int aiUnit) const;
    unsigned __int64 GetUnitWastedTimeMicroSec(int aiUnit) const;
#endif
};

}

#ifdef BETAVERSION
namespace BSJobs {

class Registration {
public:
    Registration(void (*)(void *), const char *);
    unsigned int uiID;
};

}  // namespace BSJobs
#endif
