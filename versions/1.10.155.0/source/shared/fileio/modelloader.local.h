#pragma once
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
template <int T, int U> class BSUntypedPointerHandle;
namespace BSModelDB { struct DBTraits; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }

class QueuedHead : public BSFaceGenPendingHeadData {
public:
    QueuedHead(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahActor, bool abChargen, bool abPrepareForShaders, bool abUpdateBodyTint, IO_TASK_PRIORITY aePriority, QueuedFile * apParent);
private:
    virtual bool TryCompleteTask();
    virtual void DoOnTaskFinished();
    bool bGeneticsApplied;  // 0x88
    bool bCustomMorphsApplied;  // 0x89
};

class AttachDistant3DTask : public IOTask {
public:
    AttachDistant3DTask(TESObjectREFR * apRef, NiNode * apNode);
    virtual ~AttachDistant3DTask();
    virtual void Run();
    virtual void Finish();
    virtual void PostProcess();
private:
    TESObjectREFR * pRef;  // 0x40
    NiPointer<NiNode> spNode;  // 0x48
};

class QueuedTree : public QueuedReference {
public:
    QueuedTree(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, IO_TASK_PRIORITY aePriority);
    virtual void QueueModels();
    virtual bool BackgroundClone();
    virtual void DoAttach();
    void AddTreeToManager(NiAVObject * ap3D);
};

class QueuedActor : public QueuedReference {
public:
    QueuedActor(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, IO_TASK_PRIORITY aePriority);
protected:
    virtual void DoRequestHandles();
    virtual void QueueModels();
};

class QueuedCharacter : public QueuedActor {
public:
    QueuedCharacter(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, IO_TASK_PRIORITY aePriority);
    virtual bool BackgroundClone();
    virtual void FinishAttach();
    void AttachHeadParts();
protected:
    virtual void QueueModels();
    NiPointer<QueuedHead> spQueuedHead;  // 0x328
};

class QueuedPlayer : public QueuedCharacter {
public:
    QueuedPlayer(IO_TASK_PRIORITY aePriority);
protected:
    virtual void QueueModels();
    virtual bool BackgroundClone();
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > hFirstPersonSkeletonModel;  // 0x330
};

namespace `anonymous-namespace' {

struct CancelRefData {
    CancelRefData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > &, const NiPointer<QueuedReference> &);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x0
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spRef;  // 0x8
    NiPointer<QueuedReference> spTask;  // 0x10
};

struct PriorityUpdater {
    PriorityUpdater(TESObjectCELL *);
    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, const NiPointer<QueuedReference> &) const;
    TESObjectCELL * pCritical;  // 0x0
};

}  // namespace `anonymous-namespace'
