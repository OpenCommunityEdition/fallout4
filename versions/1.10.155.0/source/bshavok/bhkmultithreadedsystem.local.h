#pragma once
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bsttuple.h"
#include "havok/common/base/thread/jobqueue/hkjobqueue.h"
#include "havok/common/base/thread/pool/hkthreadpool.h"
#include "havok/common/base/thread/task/hktaskqueue.h"

class BSEventFlag;
class bhkThreadPool;
class hkJobQueue;
class hkMemoryAllocator;
struct hkTimerData;
template <class T> class hkArrayBase;
namespace BSJobs { class JobList; }

class bhkThreadPool : public hkThreadPool {
public:
    typedef BSTTuple<hkTaskQueue *, hkTaskQueue::WaitingMode> TaskQueueArgsType;
private:
    static void ProcessJobQueueFn(void *apData);
    static void ProcessTaskQueueFn(void *apData);
    bhkThreadPool(const bhkThreadPool &);
public:
    bhkThreadPool(BSJobs::JobList *apJobList, BSEventFlag *apWaitJobListEventFlag, unsigned int auiNumThreads);
    virtual ~bhkThreadPool();
    virtual void processJobQueue(hkJobQueue *, hkJobType);
    virtual void processTaskQueue(hkTaskQueue *apTaskQueue, hkTaskQueue::WaitingMode aeWaitingMode);
    virtual bool isProcessing() const;
    virtual void waitForCompletion();
    virtual int getNumThreads() const;
    virtual void setNumThreads(int numThreads);
    virtual void appendTimerData(hkArrayBase<hkTimerData> &timerDataOut, hkMemoryAllocator &alloc);
    virtual void clearTimerData();
    virtual void gcThreadMemoryOnNextCompletion();
private:
    bhkThreadPool &operator=(const bhkThreadPool &);
    BSTTuple<hkTaskQueue *, hkTaskQueue::WaitingMode> TaskQueueArgs;
    BSJobs::JobList *pJobList;
    BSEventFlag *pWaitJobListEventFlag;
    BSNonReentrantSpinLock JobListProtect;
    unsigned int uiNumThreads;
};
