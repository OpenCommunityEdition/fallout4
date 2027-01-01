#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bsmain/iomanager.h"

class BGSDynamicPersistenceManager;
class BSTArrayHeapAllocator;
class QueuedPromoteReferencesTask;
class TESForm;
class TESObjectREFR;
struct UnloadedRefData;
template <class T, class U> class BSPointerHandle;
template <class T> class NiPointer;
template <int T, int U> class BSUntypedPointerHandle;

class QueuedPromoteReferencesTask : public IOTask {
public:
    QueuedPromoteReferencesTask(TESForm * apOwner);
    virtual ~QueuedPromoteReferencesTask();
    virtual void Run();
    void AddReference(const UnloadedRefData & arUnloadedRefData);
    void QueueMe();
    virtual void Finish();
    virtual void Cancel(BS_TASK_STATE, void *);
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> * GetPromotedRefsArray() {
        return &PromotedRefsArray;
    }
    virtual void GenerateKey();
protected:
    BSTArray<UnloadedRefData, BSTArrayHeapAllocator> RefDataArray;  // 0x40
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> PromotedRefsArray;  // 0x58
    TESForm * pOwner;  // 0x70
};

class BGSDynamicPersistenceManager : public BSTSingletonExplicit<BGSDynamicPersistenceManager> {
public:
    struct RefPromoteAutoLock {
        RefPromoteAutoLock();
        ~RefPromoteAutoLock();
    };
    BGSDynamicPersistenceManager();
    ~BGSDynamicPersistenceManager();
    static void Create();
    static void Destroy();
    void PromoteReferences(const BSTArray<UnloadedRefData, BSTArrayHeapAllocator> * apRefDataArray, TESForm * apOwner, BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> * apPromotedReferences);
    void DemoteReferences(const BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> * apPromotedRefArray, TESForm * apOwner);
    bool PromoteReference(TESObjectREFR * apRef, TESForm * apOwner);
    bool DemoteReference(TESObjectREFR * apRef, TESForm * apOwner, bool abAllowActors);
    void DemoteQueuedActors();
    void QueueTask(QueuedPromoteReferencesTask * apTask);
    void RemoveTask(QueuedPromoteReferencesTask * apTask);
    void Pause();
    void Resume();
    void QueuePausedTasks();
    void RunQueuedTasks();
protected:
    BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSTArrayHeapAllocator> TaskArray;  // 0x0
    BSSpinLock TaskArrayLock;  // 0x18
    volatile int iPauseCount;  // 0x20
};
