#include "bsanimation/bshkbhkxdb.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/iomanager.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/animation/simpleanimationgraphmanagerholder.h"
#include "shared/animation/simpleanimationgraphmanagerholder.local.h"

SimpleAnimationGraphManagerLoadingTask::SimpleAnimationGraphManagerLoadingTask(SimpleAnimationGraphManagerHolder &arSimpleAnimGraphHolder,
                                                                               const BSScrapArray<BSStaticStringT<260> > &arProjectFilenameA, IO_TASK_PRIORITY aePriority) : IAnimationGraphManagerLoadingTask(arProjectFilenameA, aePriority), rSimpleAnimGraphHolder(arSimpleAnimGraphHolder) {}

SimpleAnimationGraphManagerLoadingTask::~SimpleAnimationGraphManagerLoadingTask() {
    if (eState < BS_TASK_STATE_FINISHED)
        CancelLoadingTask();
}

IAnimationGraphManagerHolder &SimpleAnimationGraphManagerLoadingTask::GetGraphManagerToLoad() {
    return rSimpleAnimGraphHolder;
}

bool SimpleAnimationGraphManagerHolder::HasAnimationLoadingTask() const {
    return spLoadingTask != 0;
}
