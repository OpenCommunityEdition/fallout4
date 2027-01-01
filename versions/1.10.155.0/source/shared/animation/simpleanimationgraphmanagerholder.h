#pragma once
#include "bsmain/iomanagerdef.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/animation/ianimationgraphmanagerholder.h"

class BSAnimationGraphManager;
class BShkbAnimationGraph;
class NiAVObject;
class SimpleAnimationGraphManagerLoadingTask;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T> class BSStaticStringT;

class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder {
    virtual void BackgroundTaskFinishedLoading();
protected:
    SimpleAnimationGraphManagerHolder();
    virtual ~SimpleAnimationGraphManagerHolder();
    bool CreateBackgroundSimpleManager(NiAVObject & arProjectFilenameA, IO_TASK_PRIORITY aePriority);
    bool CreateBackgroundSimpleManager(const BSScrapArray<BSStaticStringT<260> > & arProjectFilenameA, IO_TASK_PRIORITY aePriority);
    bool HasAnimationLoadingTask() const;
    bool IsAnimationLoadingComplete() const;
    void ClearAnimationLoadingTask();
private:
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & arspAnimGraphMgr) const;
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & arspAnimGraphMgr);
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspAnimGraph);
    void ClearLoadingTask();
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spAnimationGraphManager;  // 0x8
    NiPointer<SimpleAnimationGraphManagerLoadingTask> spLoadingTask;  // 0x10
};
