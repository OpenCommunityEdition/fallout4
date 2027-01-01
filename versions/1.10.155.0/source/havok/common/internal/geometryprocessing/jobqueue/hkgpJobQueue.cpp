#include "havok/common/internal/geometryprocessing/jobqueue/hkgpjobqueue.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/source/common/base/thread/semaphore/hksemaphore.h"
#include "havok/source/common/base/thread/thread/hkthread.h"

void hkgpJobQueue::waitForCompletion() {
    if (m_threads.getSize() > 1) {
        for (;;) {
            m_jobsLock->enter();
            bool busy = m_numPendings || m_jobs.getSize();
            m_jobsLock->leave();
            if (!busy)
                break;
            m_endJobEvent->acquire();
        }
    }
    while (m_jobsToDelete.getSize()) {
        delete m_jobsToDelete.back();
        m_jobsToDelete.popBack();
    }
}
