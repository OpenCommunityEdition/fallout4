#include <windows.h>
#include "bscore/bseventflags.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsthread.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/iomanager.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/filefinder.h"
#include "game/misc/main.h"
#include "game/misc/memorylevelmanager.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/bgssaveloadgame.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "shared/facegen/bsfacegenmanager.h"
#include "shared/fileio/modelloader.h"
#include "shared/fileio/modelloader.local.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/misc/bgsdynamicpersistencemanager.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern IOManager *pIOManager;
namespace BSModelDB { void OutputCache(NiBinaryStream *apStream, unsigned int auiMinReferences); }
#undef BS_FILE
#define BS_FILE "..\\Shared\\FileIO\\ModelLoader.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;
namespace BGSCombinedCellGeometryDB { void PurgeCache(bool); }
extern BGSSaveLoadGame *pSaveLoadGame;
namespace BSStaticTriShapeDB { void FlushReleases(bool); }
extern TES *tes;

SettingT<INISettingCollection> fLODBoundRadiusMult("fLODBoundRadiusMult:LOD", 10.0f);
SettingT<INISettingCollection> fLODFadeOutPercent("fLODFadeOutPercent:LOD", 0.6f);

void QueuedHead::DoOnTaskFinished() {
}

AttachDistant3DTask::AttachDistant3DTask(TESObjectREFR *apRef, NiNode *apNode) : IOTask(IO_TASK_PRIORITY_CRITICAL, true), pRef(apRef),
                                         spNode(apNode) {}

AttachDistant3DTask::~AttachDistant3DTask() {}

void AttachDistant3DTask::Run() {
}

void AttachDistant3DTask::Finish() {
}

void AttachDistant3DTask::PostProcess() {
    if (pRef && !pRef->TESObjectREFR::Get3D()) {
        pRef->Set3DSimple(spNode, true);
        tes->AttachModel(pRef, pRef->GetParentCell(), 0, false, 0);
        pRef->SetHasTemp3D(true);
    } else {
        spNode = 0;
    }
}

void QueuedModel::DoRequestHandles() {
    QueueModels();
}

void QueuedModel::PostProcess() {
    DoAttach();
}

bool QueuedReference::Process() {
    return BackgroundClone();
}

void QueuedReference::DoAttach() {
    DoAttach3D();
}

void QueuedReference::FinishAttach() {
}

QueuedTree::QueuedTree(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, IO_TASK_PRIORITY aePriority) :
                       QueuedReference(ahRef, aePriority) {}

bool QueuedTree::BackgroundClone() {
    return QueuedReference::BackgroundClone();
}

QueuedActor::QueuedActor(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, IO_TASK_PRIORITY aePriority) :
                         QueuedReference(ahRef, aePriority) {}

void QueuedCharacter::FinishAttach() {
    AutoMemContext tempMemContext59(eContext, false, __FILE__, __LINE__);
    if (!spCloned3D)
        AttachHeadParts();
}

QueuedAnimationObject::QueuedAnimationObject(TESModel *apModel, IO_TASK_PRIORITY aePriority) : QueuedModel(aePriority), pModel(apModel) {
}

void QueuedAnimationObject::DoOnCollectionFinished() {
    if (!spParent && eState != BS_TASK_STATE_CANCELED)
        pIOManager->AddPostProcessTask(this);
}

void QueuedAnimationObject::DoAttach() {
    TaskQueueInterface::GetInstance()->QueueAttachAnimationObject(this);
}

bool QueuedAnimationObject::GetDescription(char *apDescription, unsigned int auiBufferSize) const {
    const char *name = pModel->GetModel();
    BSsprintf(apDescription, auiBufferSize, "Queued animation object '%s'", name);
    return true;
}

void BackgroundProcessThread::SignalPause() {
    PauseEvent.Signal();
}

bool BackgroundProcessThread::TestPause() {
    return PauseEvent.Test();
}

void BackgroundProcessThread::Resume() {
    if (GetThreadID() != GetCurrentThreadId()) {
        SignalTask();
        PauseEvent.Signal();
    }
}

namespace {

void UpdateQueueCallback() {}

void LoadQueuedPriorityCallback(float afPercent) {
    Main::CheckForExit();
    BSTSingletonImplicit<MemoryLevelManager>::QInstance().CheckMemoryLevel(false);
    if (&BSFaceGenManager::QInstance())
        BSFaceGenManager::QInstance().UpdatePendingCustomizationTextures();
}

void LoadQueuedPriorityStartedCallback() {
    BGSDynamicPersistenceManager::QInstance().QueuePausedTasks();
    BSTSingletonImplicit<MemoryLevelManager>::QInstance().CheckMemoryLevel(false);
}

}  // namespace

unsigned int ModelLoader::SetTextureLoadLevel(unsigned int auiLoadLevel) {
    unsigned int uiTextureLoadLevel2 = uiTextureLoadLevel;
    uiTextureLoadLevel = auiLoadLevel;
    return uiTextureLoadLevel2;
}

void ModelLoader::OutputModelMapContents(NiBinaryStream *apFile, unsigned int auiMinReferences) {
    BSModelDB::OutputCache(apFile, auiMinReferences);
}

bool ModelLoader::IsReferenceQueued(const TESObjectREFR *apRef) const {
    return apRef->IsModelStateQueued();
}

namespace {

PriorityUpdater::PriorityUpdater(TESObjectCELL *apCritical) : pCritical(apCritical) {}

}  // namespace

void ModelLoader::DisplayBackgroundLoadDebugText(int aiFontHeight, int *aiLeftHeight, int *aiRightHeight, bool abShowList) {
}

BSSimpleList<const char *> *ModelLoader::BuildFileList(const char *apSearchName, const char *apBaseFilename,
                                                       BSSimpleList<const char *> *apFileList) {
    return FileFinder::BuildFileList(apSearchName, apBaseFilename, 1, apFileList);
}

bool ModelLoader::IsFileQueuedForCell(TESObjectCELL *apCell, bool abCriticalOnly) {
    return apCell && (abCriticalOnly ? apCell->GetCriticalQueuedRefCount() > 0 : apCell->GetQueuedRefCount() > 0);
}

void ModelLoader::ClearUnusedModels(bool abMemoryPass) {
    AutoMemContext memContext(MC_FILE_MODELDB, true, BS_FILE, 2420);
    BGSCombinedCellGeometryDB::PurgeCache(abMemoryPass);
    if (!abMemoryPass && pSaveLoadGame && pSaveLoadGame->GetSaveGameLoading()) {
        bHasDelayedFree = true;
    } else {
        BSResource::EntryDB<BSModelDB::DBTraits>::QInstance().FlushReleases(abMemoryPass);
        BSStaticTriShapeDB::FlushReleases(abMemoryPass);
        bHasDelayedFree = false;
    }
}

bool ModelLoader::UpdateAttachDistant3DQueue() {
    NiPointer<IOTask> spPointer(0);
    AttachDistant3DTaskQueue.Pop(spPointer);
    for (IOTask *pIOTask = spPointer; pIOTask; pIOTask = spPointer) {
        pIOTask->PostProcess();
        AttachDistant3DTaskQueue.Pop(spPointer);
    }
    return true;
}

void ModelLoader::QueueAttachDistant3DTask(AttachDistant3DTask *apTask) {
    AttachDistant3DTaskQueue.Push(apTask);
}

void ModelLoader::SetThreadAffinityEnabled(bool aEnabled) {
}
