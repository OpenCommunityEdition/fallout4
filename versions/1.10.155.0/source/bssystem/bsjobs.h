#pragma once
#include "bscore/bsthread.h"

class BSEventFlag;
class BSFixedString;
namespace BSJobs { class JobList; class JobListLocal; }

namespace BSJobs {

struct ThreadProperties {
    BSThread::StackSize eStackSize;  // 0x0
    unsigned int uiAffinity;  // 0x4
    int iPriority;  // 0x8
};

enum SyncType {
    SYNC_NONE,
    SYNC_SIGNAL,
    SYNC_SYNCHRONIZE,
};

class JobList {
public:
    JobList(const BSFixedString & arName, unsigned char aPriority, unsigned int aNumThreads, unsigned int auiMaxJobs, unsigned int auiMaxSyncs, bool abStatic, BSEventFlag * apEventFlag, bool abFavorSecondaryIfAvailable);
    ~JobList();
    void AddJob(void (*aFunction)(void *), void * apData, const char * apName);
    void InsertSyncPoint(BSJobs::SyncType aeSyncType);
    void SetConcurrencyParameters(unsigned char aPriority, unsigned int aNumThreads);
    bool GetSingleThreaded() const;
    unsigned int GetNumPendingJobsInList() const;
    unsigned int GetNumUsedThreads() const;
    void Submit(BSJobs::JobList * apWaitForJobList, bool abSingleThreaded);
    void Wait();
    bool TryWait();
    void Reset();
    bool IsSubmitted() const;
    const BSFixedString & GetName() const;
    static unsigned int GetNumJobLists();
    static unsigned int GetNumFreeJobLists();
    static void WaitForAll();
protected:
    BSJobs::JobListLocal * pJob;  // 0x0
};

}  // namespace BSJobs
