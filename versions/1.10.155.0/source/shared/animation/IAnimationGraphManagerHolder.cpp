#include <intrin.h>
#include <string.h>
#include "bsanimation/bsanimationgraphchannel.h"
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bsanimationupdatedata.h"
#include "bsanimation/bshkbanimationgraph.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/animation/ianimationgraphmanagerholder.local.h"

namespace AnimationSystemUtils { bool QueueAnimationsForProject(const char *pBehaviorProjectPath, BShkbHkxDB::QueuedHandles &arHandleQueue, BSFixedString &arProjectName); }

IAnimationGraphManagerHolder::IAnimationGraphManagerHolder() {
}

IAnimationGraphManagerHolder::~IAnimationGraphManagerHolder() {
}

bool IAnimationGraphManagerHolder::HasAnimationGraphManager() const {
    BSTSmartPointer<BSAnimationGraphManager> spmanager;
    bool found = const_cast<IAnimationGraphManagerHolder *>(this)->GetAnimationGraphManager(spmanager);
    return found;
}

void IAnimationGraphManagerHolder::InitializeGraph(const BSTSmartPointer<BShkbAnimationGraph> &arspAnimationGraph) {
    InitializeAnimationGraphVariables(arspAnimationGraph);
    SetupAnimEventSinks(arspAnimationGraph);
}

bool IAnimationGraphManagerHolder::SetAnimationGraphTargets(bool abMapBonesC) {
    bool breturnVal = false;
    BSScrapArray<NiAVObject *> nodeToAnimateA;
    if (PopulateGraphNodesToTarget(nodeToAnimateA)) {
        AutoMemContext guard(MC_HAVOK_BEHAVIOR, false, __FILE__, __LINE__);
        {
            BSTSmartPointer<BSAnimationGraphManager> spManager;
            bool bSet = false;
            if (GetAnimationGraphManagerImpl(spManager))
                bSet = spManager->SetTargets(nodeToAnimateA, abMapBonesC);
            breturnVal = bSet;
        }
        etMemContextS = guard.iOldMemContext;
    }
    return breturnVal;
}

bool IAnimationGraphManagerHolder::GetGraphVariableImpl(unsigned int aGraphVarId, float &arOut) const {
    return false;
}

bool IAnimationGraphManagerHolder::GetGraphVariableImpl(unsigned int aGraphVarId, bool &arOut) const {
    return false;
}

bool IAnimationGraphManagerHolder::GetGraphVariableImpl(unsigned int aGraphVarId, int &arOut) const {
    return false;
}

bool IAnimationGraphManagerHolder::Retarget3D(bool abRemapBones) {
    return SetAnimationGraphTargets(abRemapBones);
}

void IAnimationGraphManagerHolder::ClearAnimationGraphManager() {
    BSTSmartPointer<BSAnimationGraphManager> spempty;
    BSTSmartPointer<BSAnimationGraphManager> first;
    GetAnimationGraphManagerImpl(first);
    if (SetAnimationGraphManagerImpl(spempty) && spempty.GetPtr() != first.GetPtr())
        PostChangeAnimationManager(spempty, first);
}

bool IAnimationGraphManagerHolder::UpdateAnimationGraphManager(float afDeltaTime) {
    BSAnimationUpdateData updateData(afDeltaTime);
    bool updated = false;
    BSTSmartPointer<BSAnimationGraphManager> spmanager;
    if ((updateData.bForceUpdate || ShouldUpdateAnimation()) && GetAnimationGraphManagerImpl(spmanager)) {
        PreUpdateAnimationGraphManager(spmanager);
        spmanager->Update(updateData);
        PostUpdateAnimationGraphManager(spmanager);
        updated = true;
    }
    return updated;
}

bool IAnimationGraphManagerHolder::SetAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager> &aspAnimGraphMgr) {
    BSTSmartPointer<BSAnimationGraphManager> spoldManager;
    GetAnimationGraphManager(spoldManager);
    bool bretVal = SetAnimationGraphManagerImpl(aspAnimGraphMgr);
    if (bretVal && aspAnimGraphMgr != spoldManager.GetPtr())
        PostChangeAnimationManager(aspAnimGraphMgr, spoldManager);
    return bretVal;
}

ResetVariableFunctor::ResetVariableFunctor(const IAnimationGraphManagerHolder &arHolder) : rHolder(arHolder), bSuccessful(true) {}

bool ResetVariableFunctor::QSuccess() {
    return bSuccessful;
}

bool IAnimationGraphManagerHolder::CreateAnimationGraph(const BSStaticStringT<260> &arProjectFilename,
    BSTSmartPointer<BShkbAnimationGraph> &aspGraph) {
    bool initialized = ConstructAnimationGraph(aspGraph) && aspGraph->Init(arProjectFilename.QString());
    if (!initialized)
        DoFailedToLoadGraph();
    return initialized;
}

bool IAnimationGraphManagerHolder::PopulateGraphNodesToTarget(BSScrapArray<NiAVObject *> &) const {
    return false;
}

bool IAnimationGraphManagerHolder::InitializeAnimationGraphVariables(const BSTSmartPointer<BShkbAnimationGraph> &) const {
    return true;
}

bool IAnimationGraphManagerHolder::SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph> &) {
    return true;
}

void IAnimationGraphManagerHolder::DoFailedToLoadGraph() const {
}

bool IAnimationGraphManagerHolder::CreateAnimationChannels(BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel> > &) {
    return false;
}

bool IAnimationGraphManagerHolder::SetupAnimationChannels(const BSTSmartPointer<BSAnimationGraphManager> &aspAnimGraphMgr,
    BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel> > &arChannelA) const {
    if (aspAnimGraphMgr.GetPtr())
        return aspAnimGraphMgr->RegisterChannels(arChannelA);
    return false;
}

void IAnimationGraphManagerHolder::PostCreateAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager> &) {
}

void IAnimationGraphManagerHolder::ModifyInitialAnimationStateImpl(bool) {
}

void IAnimationGraphManagerHolder::EventSuccessfullyProcessed() {
}

void IAnimationGraphManagerHolder::PostChangeAnimationManager(const BSTSmartPointer<BSAnimationGraphManager> &,
    const BSTSmartPointer<BSAnimationGraphManager> &) {
}

bool IAnimationGraphManagerHolder::ShouldUpdateAnimation() const {
    return true;
}

unsigned int IAnimationGraphManagerHolder::GetGraphVariableCacheSize() const {
    return 0;
}

void IAnimationGraphManagerHolder::PreUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager> &) const {
}

void IAnimationGraphManagerHolder::PostUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager> &) const {
}

void IAnimationGraphManagerHolder::PreLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager> &) {
}

void IAnimationGraphManagerHolder::PostLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager> &) {
}

IAnimationGraphManagerLoadingTask::~IAnimationGraphManagerLoadingTask() {}

void IAnimationGraphManagerLoadingTask::SetDefaultTargets() {
    GetGraphManagerToLoad().SetAnimationGraphTargets(true);
}

void IAnimationGraphManagerLoadingTask::DoRequestHandles() {
    bool bdone = false;
    for (unsigned int ui = 0; ui < 2 && !bdone; ++ui) {
        if (ProjectFilenameA[ui].QLength()) {
            BSFixedString fixedStringProject;
            AnimationSystemUtils::QueueAnimationsForProject(ProjectFilenameA[ui].QString(), *this, fixedStringProject);
        } else {
            bdone = true;
        }
    }
}

void IAnimationGraphManagerLoadingTask::ReportTaskFinished() {
}
