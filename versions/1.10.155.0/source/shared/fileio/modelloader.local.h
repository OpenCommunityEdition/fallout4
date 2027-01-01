#pragma once
#include "shared/misc/handlemanager.h"
#include "bscore/bscoretypes.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/iomanager.h"
#include "bsmain/iomanagerdef.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/facegen/bsfacegenmanager.h"
#include "shared/fileio/modelloader.h"

class HandleManager;
class NiAVObject;
class NiNode;
class QueuedFile;
class QueuedHead;
class QueuedReference;
class TESObjectCELL;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <class T, class U> class BSPointerHandleManagerInterface;
template <class T> class NiPointer;
namespace BSModelDB { struct DBTraits; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }

class QueuedHead : public BSFaceGenPendingHeadData {
public:
    QueuedHead(BSPointerHandle<TESObjectREFR> ahActor, bool abChargen, bool abPrepareForShaders, bool abUpdateBodyTint,
               IO_TASK_PRIORITY aePriority, QueuedFile *apParent);
private:
    virtual bool TryCompleteTask();
    virtual void DoOnTaskFinished();
    bool bGeneticsApplied;
    bool bCustomMorphsApplied;
};

class AttachDistant3DTask : public IOTask {
public:
    AttachDistant3DTask(TESObjectREFR *apRef, NiNode *apNode);
    virtual ~AttachDistant3DTask();
    virtual void Run();
    virtual void Finish();
    virtual void PostProcess();
private:
    TESObjectREFR *pRef;
    NiPointer<NiNode> spNode;
};

class QueuedTree : public QueuedReference {
public:
    QueuedTree(BSPointerHandle<TESObjectREFR> ahRef, IO_TASK_PRIORITY aePriority);
    virtual void QueueModels();
    virtual bool BackgroundClone();
    virtual void DoAttach();
    void AddTreeToManager(NiAVObject *ap3D);
};

class QueuedActor : public QueuedReference {
public:
    QueuedActor(BSPointerHandle<TESObjectREFR> ahRef, IO_TASK_PRIORITY aePriority);
protected:
    virtual void DoRequestHandles();
    virtual void QueueModels();
};

class QueuedCharacter : public QueuedActor {
public:
    QueuedCharacter(BSPointerHandle<TESObjectREFR> ahRef, IO_TASK_PRIORITY aePriority);
    virtual bool BackgroundClone();
    virtual void FinishAttach();
    void AttachHeadParts();
protected:
    virtual void QueueModels();
    NiPointer<QueuedHead> spQueuedHead;
};

class QueuedPlayer : public QueuedCharacter {
public:
    QueuedPlayer(IO_TASK_PRIORITY aePriority);
protected:
    virtual void QueueModels();
    virtual bool BackgroundClone();
    BSResource::EntryDB<BSModelDB::DBTraits>::HandleType hFirstPersonSkeletonModel;
};

namespace {

struct CancelRefData {
    CancelRefData(BSPointerHandle<TESObjectREFR>,
                  const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > &,
                  const NiPointer<QueuedReference> &);
    BSPointerHandle<TESObjectREFR> hRef;
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spRef;
    NiPointer<QueuedReference> spTask;
};

struct PriorityUpdater {
    PriorityUpdater(TESObjectCELL *);
    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR> &, const NiPointer<QueuedReference> &) const;
    TESObjectCELL *pCritical;
};

}
