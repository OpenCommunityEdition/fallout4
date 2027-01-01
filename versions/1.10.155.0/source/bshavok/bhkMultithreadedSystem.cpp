#include "bscore/bseventflags.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bshavok/bhkmultithreadedsystem.h"
#include "bshavok/bhkmultithreadedsystem.local.h"
#include "bssystem/bsjobs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/monitor/hkmonitorstream.h"
#include "havok/source/common/base/thread/jobqueue/hkjobqueue.h"
#include "havok/source/common/base/thread/pool/hkthreadpool.h"

void bhkThreadPool::ProcessJobQueueFn(void *apData) {
    static_cast<hkJobQueue *>(apData)->processAllJobs(true);
}

bhkThreadPool::bhkThreadPool(BSJobs::JobList *apJobList, BSEventFlag *apWaitJobListEventFlag, unsigned int auiNumThreads) :
                             pJobList(apJobList), pWaitJobListEventFlag(apWaitJobListEventFlag), uiNumThreads(auiNumThreads) {}

bool bhkThreadPool::isProcessing() const {
    return !pJobList->IsSubmitted() || !pJobList->TryWait();
}

int bhkThreadPool::getNumThreads() const {
    return uiNumThreads;
}

void bhkThreadPool::setNumThreads(int numThreads) {
    uiNumThreads = numThreads;
}

void bhkThreadPool::appendTimerData(hkArrayBase<hkTimerData> &timerDataOut, hkMemoryAllocator &alloc) {}

void bhkThreadPool::clearTimerData() {}

void bhkThreadPool::gcThreadMemoryOnNextCompletion() {}

unsigned int bhkMultithreadedSystem::QMaxNumHavokJobThreads() const {
    return 6;
}
