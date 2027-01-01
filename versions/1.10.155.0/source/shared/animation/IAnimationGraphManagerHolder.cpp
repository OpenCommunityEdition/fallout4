#include "bsanimation/bsanimationgraphchannel.h"
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bshkbanimationgraph.h"
#include "bscore/bsscraparray.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/animation/ianimationgraphmanagerholder.local.h"

IAnimationGraphManagerHolder::IAnimationGraphManagerHolder() {
}

IAnimationGraphManagerHolder::~IAnimationGraphManagerHolder() {
}

void IAnimationGraphManagerHolder::InitializeGraph(const BSTSmartPointer<BShkbAnimationGraph> &arspAnimationGraph) {
    InitializeAnimationGraphVariables(arspAnimationGraph);
    SetupAnimEventSinks(arspAnimationGraph);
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

ResetVariableFunctor::ResetVariableFunctor(const IAnimationGraphManagerHolder &arHolder) : rHolder(arHolder), bSuccessful(true) {}

bool ResetVariableFunctor::QSuccess() {
    return bSuccessful;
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

void IAnimationGraphManagerLoadingTask::ReportTaskFinished() {
}
