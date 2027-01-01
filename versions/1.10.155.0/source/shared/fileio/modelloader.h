#pragma once
#include "bscore/bseventflags.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsstring.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/iomanager.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/nibslodnodeenums.h"
#include "bssystem/bsarchive.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/fileio/tesmodeldb.h"

class AttachDistant3DTask;
class BackgroundProcessThread;
class IOTask;
class ModelLoader;
class NiAVObject;
class NiBinaryStream;
class NiNode;
class QueuedFile;
class QueuedHead;
class QueuedReference;
class TESBoundObject;
class TESModel;
class TESObjectCELL;
class TESObjectREFR;
struct QueueData;
template <class T, class U, template <class, class> class V, class W, class X, int Y> struct BSTScatterTableTraits;
template <class T, class U, template <class, class> class V> struct BSTScatterTableEntry;
template <class T, class U> class BSPointerHandle;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, class U> struct BSTScatterTableDefaultKVStorage;
template <class T> class BSSimpleList;
template <class T> class NiPointer;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTScatterTableHeapAllocator;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <int T, int U> class BSUntypedPointerHandle;

class QueuedModel : public TESModelDB::TESQueuedHandles {
protected:
    virtual void QueueModels() = 0;
private:
    virtual void DoAttach() = 0;
public:
    virtual ~QueuedModel() {}
    virtual void PostProcess();
    virtual void GenerateKey();
protected:
    QueuedModel(IO_TASK_PRIORITY aePriority);
    void RequestBaseModel(TESModel *apTESModel, const BSModelDB::DBTraits::ArgsType &arArgs);
    virtual void DoRequestHandles();
    unsigned int uiBaseModelIndex;
};

class QueuedReference : public QueuedModel {
public:
    virtual void UseDistant3D();
    virtual void AttachDistant3D(NiNode *apNode);
    virtual void FinishAttach();
protected:
    virtual bool BackgroundClone();
public:
    QueuedReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, IO_TASK_PRIORITY aePriority);
    virtual ~QueuedReference();
    virtual bool Process();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QReference() const { return hRef; }
    NiAVObject *GetCloned3D() { return spCloned3D; }
    NiAVObject *GetRequestedHandle3D(unsigned int auiIndex) const;
    virtual bool GetDescription(char *apDescription, unsigned int auiBufferSize) const;
protected:
    virtual void DoRequestHandles();
    virtual void QueueModels();
    virtual void DoOnCanceled();
    void DoAttach3D();
private:
    static void DoTaskFinishedWork(void *apThis);
    virtual void DoAttach();
    virtual void DoOnCollectionFinished();
    bool PopulateProjectToLoadArray(const TESObjectREFR &arRefr, const NiAVObject *ap3D);
    bool NeedsToBeQueued() const;
    void QueueAnimationData(const NiPointer<TESObjectREFR> &aspHolder, bool abSetCallback);
    bool CreateAnimationGraph(const NiPointer<TESObjectREFR> &aspHolder);
public:
    static const unsigned int uiMostExpectedProjectsToLoad = 2;
protected:
    BSStaticStringT<260> ProjectToLoadA[2];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    NiPointer<NiAVObject> spCloned3D;
    NiPointer<AttachDistant3DTask> spAttachDistant3DTask;
    unsigned int WaitCount;
    bool bQueuedAnimations;
    bool bQueuedSwapTextures;
};

struct QueueData {
private:
    QueueData(const QueueData &);
public:
    QueueData(TESObjectREFR *apRef, QueuedReference *apQueue, BSModelDB::DBTraits::ArgsType *apArgs)
        : pRef(apRef), pQueue(apQueue), pArgs(apArgs), uiIndex(0) {}
private:
    QueueData &operator=(const QueueData &);
public:
    TESObjectREFR *pRef;
    QueuedReference *pQueue;
    BSModelDB::DBTraits::ArgsType *pArgs;
    unsigned int uiIndex;
};

class QueuedAnimationObject : public QueuedModel {
public:
    QueuedAnimationObject(TESModel *apModel, IO_TASK_PRIORITY aePriority);
    virtual ~QueuedAnimationObject();
    virtual bool GetDescription(char *apDescription, unsigned int auiBufferSize) const;
protected:
    virtual void QueueModels();
    virtual void DoOnCollectionFinished();
private:
    virtual void DoAttach();
protected:
    TESModel *pModel;
};

class BackgroundProcessThread : public BSTaskThread {
public:
    BackgroundProcessThread();
    virtual ~BackgroundProcessThread();
    virtual unsigned int ThreadProc();
    void Pause();
    void Resume();
    void AddTask(IOTask *apTask) {
        ProcessTaskQueue.Push(apTask);
        SignalTask();
    }
    unsigned int GetTotalCount() { return iRunningCount + ProcessTaskQueue.GetCount(); }
private:
    void SignalPause();
    void WaitPause();
    bool TestPause();
    IOManager::ProcessQueue ProcessTaskQueue;
    BSEventFlag PauseEvent;
    volatile int iRunningCount;
};

class ModelLoader : public BSTSingletonSDM<ModelLoader, BSTSingletonSDMOpStaticBuffer> {
public:
    struct BoundObjectInfo {
    private:
        BoundObjectInfo(const ModelLoader::BoundObjectInfo &);
        BoundObjectInfo();
    public:
        BoundObjectInfo(TESBoundObject *apObject, TESObjectREFR *apQueuedForRef, bool aUse1stPersonModelIfAvailable);
        ~BoundObjectInfo() {}
    private:
        ModelLoader::BoundObjectInfo &operator=(const ModelLoader::BoundObjectInfo &);
    public:
        TESModel *pTESModel;
        const ENUM_LOD_MULT eLODFadeMult;
        bool bUseFirstPersonModelIfAvailable;
    };
    typedef BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, NiPointer<QueuedReference>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, NiPointer<QueuedReference>, BSTScatterTableDefaultKVStorage> >, 8> >::Iterator QueuedReferencesMapIterator;
    ModelLoader();
    ~ModelLoader();
    void OutputModelMapContents(NiBinaryStream *apFile, unsigned int auiMinReferences);
    void QueueHead(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahActor, NiPointer<QueuedHead> &aspQueuedHead, IO_TASK_PRIORITY aePriority, QueuedFile *apParent);
    void QueueReference(TESObjectREFR *apRef, IO_TASK_PRIORITY aePriority, bool abAllowQueueReferenceQueuing);
    void QueueFaceGenFile(const char *, IO_TASK_PRIORITY, QueuedFile *, IO_FILE_INDEX);
    void QueueEGMFile(TESModel *, IO_TASK_PRIORITY, QueuedFile *, int);
    void QueueTRIFile(TESModel *, IO_TASK_PRIORITY, QueuedFile *, int);
    void ReleaseModel(const char *, bool, unsigned int);
    void CancelReference(TESObjectREFR *apRef);
    void CancelReferencesForCell(TESObjectCELL *apCell);
    bool IsReferenceQueued(const TESObjectREFR *apRef) const;
    void UpdateQueuedReferencePriorities(TESObjectCELL *apCriticalCell);
    void PauseBackgroundProcessing();
    void ResumeBackgroundProcessing();
    void QueueAttachDistant3DTask(AttachDistant3DTask *apTask);
    bool UpdateAttachDistant3DQueue();
    bool UpdateReferencesToQueue();
    unsigned int SetTextureLoadLevel(unsigned int auiLoadLevel);
    unsigned int GetTextureLoadLevel() const { return uiTextureLoadLevel; }
    void UpgradeTextures(NiAVObject *);
    void DisplayBackgroundLoadDebugText(int aiFontHeight, int *aiLeftHeight, int *aiRightHeight, bool abShowList);
    void DisplayDebugLoadingText();
    void Shutdown();
    void AddBackgroundProcessTask(IOTask *apTask) { pBackgroundProcessThread->AddTask(apTask); }
    void RemoveReferenceFromMap(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    bool IsProcessing() const;
    unsigned int GetBackgroundProcessingCount() { return pBackgroundProcessThread->GetTotalCount(); }
    unsigned int GetQueuedReferenceCount() const;
    unsigned int GetDelayedQueuedReferenceCount() const;
    unsigned int GetQueuedHelmetCount() const;
    BSSimpleList<const char *> *BuildFileList(const char *apSearchName, const char *apBaseFilename, BSSimpleList<const char *> *apFileList);
    BSSimpleList<const char *> *BuildNIFFileList(const char *apBaseFilename);
    BSSimpleList<const char *> *CopyFilenameList(BSSimpleList<const char *> *apList, BSSimpleList<const char *> *apDestList);
    bool IsFileQueuedForCell(TESObjectCELL *apCell, bool abCriticalOnly);
    void CancelAllFiles();
    void ClearUnusedModels(bool abMemoryPass);
    void LoadAddonNodes(TESObjectREFR *apRef, NiNode *apNode);
    void LoadAddons(NiNode *apNode);
    bool QHasDelayedFree() const { return bHasDelayedFree; }
    ARCHIVE_TYPE_INDEX GetArchiveTypeIndexForIOFileIndex(IO_FILE_INDEX);
    IO_FILE_INDEX GetIOFileIndexForArchiveTypeIndex(ARCHIVE_TYPE_INDEX);
    void SetThreadAffinityEnabled(bool aEnabled);
private:
    void DebugMessage(const char *apMessage, ...);
    void CancelReferenceHelper(TESObjectREFR *apRef, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, QueuedReference *apTask);
    static __declspec(thread) unsigned int uiTextureLoadLevel;
    static bool bRemoveReferencesFromMap;
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, NiPointer<QueuedReference>, BSTDefaultScatterTable> QueuedReferences;
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, NiPointer<QueuedReference>, BSTDefaultScatterTable> DelayedQueue;
    BSReadWriteLock LockReferences;
    IOManager::ProcessQueue AttachDistant3DTaskQueue;
    BackgroundProcessThread *pBackgroundProcessThread;
    bool bHasDelayedFree;
};
