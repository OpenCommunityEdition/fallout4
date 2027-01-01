#pragma once
#include "bsmain/iomanagerdef.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/fileio/tesmodeldb.h"

class IAnimationGraphManagerHolder;
class QueuedFile;
class TESObjectREFR;
template <class T> class BSScrapArray;
template <int T> class BSStaticStringT;

namespace AnimationSystemUtils {

class QueuedReferenceAnimationTask : public IAnimationGraphManagerLoadingTask {
public:
    QueuedReferenceAnimationTask(const NiPointer<TESObjectREFR> & aspRefrAnimToLoad, const BSStaticStringT<260> * apProjectFilenameA, unsigned int auiCount, IO_TASK_PRIORITY aePriority);
    QueuedReferenceAnimationTask(const NiPointer<TESObjectREFR> & aspRefrAnimToLoad, const BSScrapArray<BSStaticStringT<260> > & arProjectFilenameA, IO_TASK_PRIORITY aePriority);
    void SetupTargets();
protected:
    virtual IAnimationGraphManagerHolder & GetGraphManagerToLoad();
private:
    const NiPointer<TESObjectREFR> spRefrAnimToLoad;  // 0x318
};

class TESModelAndAnimationHandles : public TESModelDB::TESQueuedHandles {
public:
    TESModelAndAnimationHandles(IO_TASK_PRIORITY aePriority, QueuedFile * apParent);
    void SetCallback(void *apArg, void (*apCallback)(void *)) {
        pArg = apArg;
        pCallback = apCallback;
    }
protected:
    virtual void DoOnCollectionFinished();
private:
    void * pArg;  // 0xd0
    void (*pCallback)(void *);  // 0xd8
};

}  // namespace AnimationSystemUtils
