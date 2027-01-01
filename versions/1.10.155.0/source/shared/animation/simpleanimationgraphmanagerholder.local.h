#pragma once
#include "bsmain/iomanagerdef.h"
#include "shared/animation/ianimationgraphmanagerholder.h"

class IAnimationGraphManagerHolder;
class SimpleAnimationGraphManagerHolder;
template <class T> class BSScrapArray;
template <int T> class BSStaticStringT;

class SimpleAnimationGraphManagerLoadingTask : public IAnimationGraphManagerLoadingTask {
public:
    SimpleAnimationGraphManagerLoadingTask(SimpleAnimationGraphManagerHolder & arSimpleAnimGraphHolder, const BSScrapArray<BSStaticStringT<260> > & arProjectFilenameA, IO_TASK_PRIORITY aePriority);
    SimpleAnimationGraphManagerLoadingTask(SimpleAnimationGraphManagerHolder & arSimpleAnimGraphHolder, const char * arProjectFilenameA, IO_TASK_PRIORITY aePriority);
    virtual ~SimpleAnimationGraphManagerLoadingTask();
private:
    virtual IAnimationGraphManagerHolder & GetGraphManagerToLoad();
    virtual void ReportTaskFinished();
    SimpleAnimationGraphManagerHolder & rSimpleAnimGraphHolder;  // 0x318
};
