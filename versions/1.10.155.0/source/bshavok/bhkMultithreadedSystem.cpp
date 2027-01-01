#include "bscore/bseventflags.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bshavok/bhkmultithreadedsystem.local.h"
#include "bssystem/bsjobs.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/thread/pool/hkthreadpool.h"

bhkThreadPool::bhkThreadPool(BSJobs::JobList *apJobList, BSEventFlag *apWaitJobListEventFlag, unsigned int auiNumThreads) : pJobList(apJobList), pWaitJobListEventFlag(apWaitJobListEventFlag), uiNumThreads(auiNumThreads) {}
