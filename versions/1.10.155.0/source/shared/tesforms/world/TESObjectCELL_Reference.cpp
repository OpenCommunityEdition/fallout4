#include "bscore/bscoretypes.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsjobs.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectcell_priv.h"
#include "shared/tesforms/world/tesobjectcell_reference.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern MEM_CONTEXT etMemContextS;
extern BSFixedString NodeChildLockTag;

namespace {

BSContainer::ForEachResult UpdateAllDecalsRefFunctor::operator()(TESObjectREFR *apRef) const {
    if (apRef)
        apRef->UpdateDecal();
    return BSContainer::Continue;
}

BSContainer::ForEachResult ApplyAllDecalsRefFunctor::operator()(TESObjectREFR *apRef) const {
    if (apRef)
        apRef->ApplyDecal();
    return BSContainer::Continue;
}

BSChildLockExtra::BSChildLockExtra() {
    SetName(NodeChildLockTag);
}

BSChildLockExtra::~BSChildLockExtra() {}

bool QueuedAttachData::QRefMatches(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &ahTargetRef) const {
    return hChildRef == ahTargetRef;
}

bool QueuedAttachData::VerifyChildHasNotMoved() const {
    return true;
}

void QueuedNodeAttaches::QParent(NiPointer<NiNode> &arspParent) const {
    arspParent = spParentNode;
}

void QueuedNodeAttaches::SetAttachFunc(void (*apFunc)(TESObjectREFR &, NiNode *, bool)) {
    pAttachFunc = apFunc;
}

FindUserControlledClipGenerator::FindUserControlledClipGenerator() : bHasUserControlledGenerator(false) {}

}  // namespace

void TESObjectCELL::QueueAttachChild(TESObjectREFR *apRef, NiNode *apParent, bool aMultiboundTest) {
    AutoMemContext memContext(MC_GAME_CELL, true, __FILE__, __LINE__);
    if (apRef) {
        NiAVObject *pGet3D = apRef->Get3D();
        if (pGet3D) {
            if (pGet3D->GetParent() == apParent)
                QueuedCellAttachManager::QInstance().UnqueueAttach(*apRef);
            else
                QueuedCellAttachManager::QInstance().QueueAttach(apParent, *apRef, aMultiboundTest);
        }
    }
}

void TESObjectCELL::UnqueueAttachChild(TESObjectREFR *apRef) {
    AutoMemContext memContext(MC_GAME_CELL, true, __FILE__, __LINE__);
    if (apRef && apRef->Get3D())
        QueuedCellAttachManager::QInstance().UnqueueAttach(*apRef);
}

void TESObjectCELL::PerformQueuedChildAttaches() {
    AutoMemContext memContext(MC_GAME_CELL, true, __FILE__, __LINE__);
    QueuedCellAttachManager::QInstance().PerformAttaches(PerformCellNodeAttachHelper);
}

bool TESObjectCELL::DispatchQueuedChildAttachesToJobs(BSJobs::JobList &arJobList) {
    AutoMemContext memContext(MC_GAME_CELL, true, __FILE__, __LINE__);
    return QueuedCellAttachManager::QInstance().DispatchToJobs(PerformCellNodeAttachHelper, arJobList);
}

namespace {

bool IsValidAnimRef(LOADED_CELL_DATA *apData, const TESObjectREFR *apRef) {
    return apData && apRef && apRef->Get3D();
}

}  // namespace

unsigned int TESObjectCELL::GetNumAnimatedRefs() const {
    if (pLoadedData)
        return pLoadedData->AnimatedRefA.QSize();
    return 0;
}

int TESObjectCELL::RemoveDuplicateReferences(TESObjectREFR *apRefr1) {
    return 0;
}
