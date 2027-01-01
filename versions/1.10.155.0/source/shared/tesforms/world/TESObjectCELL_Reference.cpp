#include "bsanimation/bshkbanimationgraph.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsdevices/xprefsettings.h"
#include "bshavok/bhkautoworldmark.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsjobs.h"
#include "game/ai/actor.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectcell_priv.h"
#include "shared/tesforms/world/tesobjectcell_reference.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\TESForms\\World\\TESObjectCELL_Reference.cpp"
extern MEM_CONTEXT etMemContextS;
extern BSFixedString NodeChildLockTag;
extern __declspec(thread) MEM_CONTEXT etMemContextS;
namespace  {
extern BSFixedString NodeChildLockTag;
}
namespace  {
extern BSSpinLock ChildLockLock;
}
namespace  {
extern BSNonReentrantSpinLock LoadedRefArrayLock;
}
namespace  {
extern BSTHashMap<BSTTuple<BSPointerHandle<TESObjectREFR>, unsigned int>, unsigned int> LoadedRefArrayRefOpMap;
}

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

BSFixedString NodeChildLockTag("NCL");

BSChildLockExtra::BSChildLockExtra() {
    SetName(NodeChildLockTag);
}

BSChildLockExtra::~BSChildLockExtra() {}

BSChildLockExtra::AutoLock::AutoLock(NiNode &arNode) : pLock(nullptr) {
    if (arNode.QHasLockedChildAccess()) {
        pLock = static_cast<BSChildLockExtra *>(arNode.GetExtraData(NodeChildLockTag));
        BSASSERT(164, pLock, "Found no child lock extra on child locked node.");
        if (pLock)
            pLock->Lock.Lock();
    }
}

BSChildLockExtra::AutoLock::~AutoLock() {
    if (pLock)
        pLock->Lock.Unlock();
}

BSSpinLock ChildLockLock;

void LockChildAccess(NiNode &arNode) {
    BSAutoLock<BSSpinLock> lock(ChildLockLock);

    if (!arNode.QHasLockedChildAccess()) {
        arNode.SetHasLockedChildAccess(true);
        arNode.GetOrCreateExtraDataType<BSChildLockExtra>(NodeChildLockTag);
    }
}

QueuedAttachData::QueuedAttachData(TESObjectREFR &aChildRef, const bool aRunMultiboundTest)
    : hChildRef(aChildRef.GetHandle()), RunMultiboundTest(aRunMultiboundTest) {
    NiNode *pparent = aChildRef.Get3D()->GetParent();
    if (pparent)
        LockChildAccess(*pparent);
}

void QueuedAttachData::Clear() const {
    hChildRef = BSPointerHandle<TESObjectREFR>::hNull;
}

bool QueuedAttachData::QRefMatches(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &ahTargetRef) const {
    return hChildRef == ahTargetRef;
}

void QueuedAttachData::PerformAttach(const NiPointer<NiNode> &aspParent, void (*apPerformAttachFunc)(TESObjectREFR &, NiNode *, bool)) const {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spchildRef(hChildRef);
    if (spchildRef && spchildRef->Get3D()) {
        BSASSERT(257, VerifyChildHasNotMoved(), "Child moved while waiting to be attached");
        BSASSERT(258, apPerformAttachFunc, "apPerformAttachFunc");
        apPerformAttachFunc(*spchildRef, aspParent, RunMultiboundTest);
    }
}

bool QueuedAttachData::VerifyChildHasNotMoved() const {
    return true;
}

QueuedNodeAttaches::QueuedNodeAttaches(const NiPointer<NiNode> &aspParentNode) : spParentNode(aspParentNode), pAttachFunc(nullptr) {}

void QueuedNodeAttaches::QParent(NiPointer<NiNode> &arspParent) const {
    arspParent = spParentNode;
}

void QueuedNodeAttaches::SetAttachFunc(void (*apFunc)(TESObjectREFR &, NiNode *, bool)) {
    pAttachFunc = apFunc;
}

void QueuedNodeAttaches::PerformAttaches() const {
    if (spParentNode) {
        // Makes room for all the children at once.
        unsigned int empty = spParentNode->GetMaxSize() - spParentNode->GetChildCount();
        if (empty < ChildrenToAttach.QSize()) {
            BSChildLockExtra::AutoLock lock(*spParentNode);
            unsigned int newCount = spParentNode->GetChildCount() + spParentNode->QGrowBy() + ChildrenToAttach.QSize();
            spParentNode->SetChildArraySize(newCount);
        }
    }

    for (const QueuedAttachData &attachData : ChildrenToAttach)
        attachData.PerformAttach(spParentNode, pAttachFunc);
}

void QueuedNodeAttaches::QueueAttach(TESObjectREFR &aChildRef, bool aRunMultiboundTest) {
    if (Find(ChildrenToAttach, aChildRef.GetHandle(), FindAttachData) == 0xFFFFFFFF)
        ChildrenToAttach.Add(QueuedAttachData(aChildRef, aRunMultiboundTest));
}

void QueuedNodeAttaches::UnqueueAttach(TESObjectREFR &aChildRef) {
    BSPointerHandle<TESObjectREFR> handle = aChildRef.GetHandle();

    for (const QueuedAttachData &attachData : ChildrenToAttach) {
        if (attachData.QRefMatches(handle)) {
            attachData.Clear();
            break;
        }
    }
}

bool QueuedNodeAttaches::FindAttachData(const QueuedAttachData &arData, const BSPointerHandle<TESObjectREFR> &ahTarget) {
    return arData.QRefMatches(ahTarget);
}

QueuedCellAttachManager::QueuedCellAttachManager() {}

void QueuedCellAttachManager::Clear() {
    BSAutoLock<BSNonReentrantSpinLock> autoLock(DataLock);
    ClearImpl();
}

void QueuedCellAttachManager::QueueAttach(const NiPointer<NiNode> &apParentNode, TESObjectREFR &aChildRef, const bool aRunMultiboundTest) {
    BSAutoLock<BSNonReentrantSpinLock> autolock(DataLock);

    NiPointer<NiNode> spprevParentDummy;
    UnqueueAttachImpl(aChildRef, spprevParentDummy);
    QueueAttachImpl(apParentNode, aChildRef, aRunMultiboundTest);
}

void QueuedCellAttachManager::UnqueueAttach(TESObjectREFR &aChildRef, NiPointer<NiNode> &arspTargetParent) {
    BSAutoLock<BSNonReentrantSpinLock> autolock(DataLock);
    UnqueueAttachImpl(aChildRef, arspTargetParent);
}

void QueuedCellAttachManager::UnqueueAttach(TESObjectREFR &aChildRef) {
    NiPointer<NiNode> spoldParentDummy;
    UnqueueAttach(aChildRef, spoldParentDummy);
}

bool QueuedCellAttachManager::DispatchToJobs(void (*apPerformAttachFunc)(TESObjectREFR &, NiNode *, bool), BSJobs::JobList &arJobList) {
    BSTArray<std::unique_ptr<QueuedNodeAttaches> > localQueue;
    {
        BSAutoLock<BSNonReentrantSpinLock> autolock(DataLock);
        localQueue.Swap(QueuedAttaches);
        ClearImpl();
    }

    bool bret = !localQueue.QEmpty();
    for (std::unique_ptr<QueuedNodeAttaches> &spattaches : localQueue) {
        spattaches->SetAttachFunc(apPerformAttachFunc);
        arJobList.AddJob(RunCellAttachJob, spattaches.release(), nullptr);
    }
    return bret;
}

void QueuedCellAttachManager::PerformAttaches(void (*apPerformAttachFunc)(TESObjectREFR &, NiNode *, bool)) {
    bool hasAttachesToProcess = false;

    // The attached children can queue others.
    do {
        BSTArray<std::unique_ptr<QueuedNodeAttaches> > localQueue;
        {
            BSAutoLock<BSNonReentrantSpinLock> autolock(DataLock);
            localQueue.Swap(QueuedAttaches);
            ClearImpl();
        }

        hasAttachesToProcess = !localQueue.QEmpty();
        for (std::unique_ptr<QueuedNodeAttaches> &spattaches : localQueue) {
            spattaches->SetAttachFunc(apPerformAttachFunc);
            spattaches->PerformAttaches();
        }
    } while (hasAttachesToProcess);
}

void QueuedCellAttachManager::ClearImpl() {
    QueuedAttaches.Clear(true);
    QueuedReferenceMap.Clear();
}

void QueuedCellAttachManager::QueueAttachImpl(const NiPointer<NiNode> &apParentNode, TESObjectREFR &aChildRef, const bool aRunMultiboundTest) {
    unsigned int uilistIndex = Find(QueuedAttaches, apParentNode, 0, FindAttachList);
    if (uilistIndex == 0xFFFFFFFF) {
        std::unique_ptr<QueuedNodeAttaches> spnewList(new QueuedNodeAttaches(apParentNode));
        uilistIndex = QueuedAttaches.QSize();
        QueuedAttaches.Add(std::move(spnewList));
        if (apParentNode)
            LockChildAccess(*apParentNode);
    }

    QueuedAttaches[uilistIndex]->QueueAttach(aChildRef, aRunMultiboundTest);
    QueuedReferenceMap.SetAt(aChildRef.GetHandle(), uilistIndex);
}

void QueuedCellAttachManager::UnqueueAttachImpl(TESObjectREFR &aChildRef, NiPointer<NiNode> &arspTargetParent) {
    arspTargetParent = nullptr;

    BSPointerHandle<TESObjectREFR> refHandle = aChildRef.GetHandle();
    unsigned int uilistIndex;
    if (QueuedReferenceMap.GetAt(refHandle, uilistIndex) && uilistIndex <= QueuedAttaches.QSize()) {
        std::unique_ptr<QueuedNodeAttaches> &spcurList = QueuedAttaches[uilistIndex];
        spcurList->QParent(arspTargetParent);
        spcurList->UnqueueAttach(aChildRef);
        QueuedReferenceMap.Remove(refHandle);
    }
}

bool QueuedCellAttachManager::FindAttachList(const std::unique_ptr<QueuedNodeAttaches> &aspData, const NiPointer<NiNode> &aspParent) {
    NiPointer<NiNode> spcurParent;
    aspData->QParent(spcurParent);
    return aspParent == spcurParent;
}

void QueuedCellAttachManager::RunCellAttachJob(void *apQueuedNodeAttaches) {
    std::unique_ptr<QueuedNodeAttaches> spattaches(static_cast<QueuedNodeAttaches *>(apQueuedNodeAttaches));
    spattaches->PerformAttaches();
}

}  // namespace

void TESObjectCELL::InitQueuedAttachSystem() {
    AutoMemContext tempMemContext(MC_GAME_CELL, true, BS_FILE, 615);
    QueuedCellAttachManager::InitSDM();
}

TESObjectREFR *TESObjectCELL::GetFirstRefr() {
    if (ReferencesA.QSize() > 0)
        return ReferencesA[0];
    return 0;
}

TESObjectREFR *TESObjectCELL::GetFirstRefr(char *apObjectID, bool abSkipDeleted) {
    TESObject *pFormByEditorID = dynamic_cast<TESObject *>(TESForm::GetFormByEditorID(apObjectID));
    if (!pFormByEditorID)
        return 0;
    return GetFirstRefr(pFormByEditorID, abSkipDeleted);
}

namespace {

BSSpinLock AddRefLock;

FindUserControlledClipGenerator::FindUserControlledClipGenerator() : bHasUserControlledGenerator(false) {}

BSContainer::ForEachResult FindUserControlledClipGenerator::operator()(BShkbAnimationGraph &arhkbGraph) {
    BSContainer::ForEachResult eresult = BSContainer::Continue;
    if (arhkbGraph.QHasUserControlledClipGenerators()) {
        bHasUserControlledGenerator = true;
        eresult = BSContainer::Stop;
    }
    return eresult;
}

}  // namespace

void TESObjectCELL::PerformCellNodeAttachHelper(TESObjectREFR &aRef, NiNode *apParent, bool aMultiboundTest) {
    if (aRef.GetParentCell())
        aRef.GetParentCell()->PerformCellNodeAttach(&aRef, apParent, aMultiboundTest);
}

void TESObjectCELL::QueueAttachChild(TESObjectREFR *apRef, NiNode *apParent, bool aMultiboundTest) {
    AutoMemContext memContext(MC_GAME_CELL, true, BS_FILE, 1869);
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
    AutoMemContext memContext(MC_GAME_CELL, true, BS_FILE, 1909);
    QueuedCellAttachManager::QInstance().PerformAttaches(PerformCellNodeAttachHelper);
}

bool TESObjectCELL::DispatchQueuedChildAttachesToJobs(BSJobs::JobList &arJobList) {
    AutoMemContext memContext(MC_GAME_CELL, true, BS_FILE, 1919);
    return QueuedCellAttachManager::QInstance().DispatchToJobs(PerformCellNodeAttachHelper, arJobList);
}

void TESObjectCELL::PerformQueuedLoadedRefArrayOperations() {
    BSAutoLock<BSNonReentrantSpinLock> lock(LoadedRefArrayLock);
    LoadedRefArrayRefOpMap.ClearEach([](BSTTuple<BSPointerHandle<TESObjectREFR>, unsigned int> aRefData, unsigned int aOpFlags) -> BSContainer::ForEachResult {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(aRefData.First);
        TESForm *pform = TESForm::GetFormByNumericID(aRefData.Second);
        TESObjectCELL *pcell = pform && pform->GetFormType() == CELL_ID ? static_cast<TESObjectCELL *>(pform) : nullptr;
        if (spref && tes->IsCellLoaded(pcell, false) && spref->Get3D()) {
            if (aOpFlags & (1 << ADD_ANIM_REF))
                pcell->AddAnimatedRef(spref);
            if (aOpFlags & (1 << REMOVE_ANIM_REF))
                pcell->RemoveAnimatedRef(aRefData.First, *spref, false);
            if (aOpFlags & (1 << ADD_MOVING_REF))
                pcell->AddMovingRef(aRefData.First);
            if (aOpFlags & (1 << REMOVE_MOVING_REF))
                pcell->RemoveMovingRef(aRefData.First);
        }
        return BSContainer::Continue;
    });
}

void TESObjectCELL::AddMovingRef(BSPointerHandle<TESObjectREFR> ahRef) {
    AutoMemContext tempMemContext(MC_GAME_CELL, true, BS_FILE, 2020);
    if (pLoadedData)
        AddUnique<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<>>, BSTArrayHeapAllocator>(pLoadedData->MovingRefs, ahRef);
}

namespace {

bool IsValidAnimRef(LOADED_CELL_DATA *apData, const TESObjectREFR *apRef) {
    return apData && apRef && apRef->Get3D();
}

}  // namespace

void TESObjectCELL::AddAnimatedRef(TESObjectREFR *apRef) {
    AutoMemContext tempMemContext(MC_GAME_CELL, false, __FILE__, __LINE__);
    if (pLoadedData && apRef) {
        NiAVObject *first = apRef->Get3D();
        if (first) {
            LOADED_CELL_DATA::AnimatedRefObject animatedRef = apRef->GetHandle();
            BSPointerHandle<TESObjectREFR> handle = animatedRef.rHandle;
            animatedRef.NumSkipFrames = 0;
            animatedRef.rHandle = handle;
            NiAVObject *other = apRef->Get3D();
            NiNode *obj = other->IsNode();
            if (obj)
                AddUnique(pLoadedData->AnimatedRefA, animatedRef);
        }
    }
}

void TESObjectCELL::KillRefVelocities(TESObjectREFR &arRef) {
    if (arRef.GetLoadedData()) {
        const hknpBSWorld *pphysicsWorld = GetbhkWorld() ? GetbhkWorld()->GetNPWorld() : nullptr;
        bhkAutoWorldMark writeMark(pphysicsWorld, bhkAutoWorldMark::Write);
        BSVisit::TraverseScenegraphNPCollision(arRef.Get3D(), [&writeMark, pphysicsWorld](bhkNPCollisionObject *apColObj) -> BSVisit::BSVisitControl {
            if (apColObj && apColObj->IsBodyStaticOrKeyframed() && !apColObj->IsBodyStatic()) {
                if (pphysicsWorld != apColObj->GetWorld())
                    writeMark = bhkAutoWorldMark(apColObj->GetWorld(), bhkAutoWorldMark::Write);
                apColObj->SetReset(true);
                apColObj->SetVelocity(hkVector4f::getZero(), hkVector4f::getZero());
            }
            return BSVisit::Continue;
        });
    }
}

unsigned int TESObjectCELL::GetNumAnimatedRefs() const {
    if (pLoadedData)
        return pLoadedData->AnimatedRefA.QSize();
    return 0;
}

void TESObjectCELL::AddSkyActorRef(Actor *apActor) {
    AutoMemContext tempMemContext(MC_GAME_CELL, true, BS_FILE, 2263);
    if (pLoadedData && apActor) {
        CellRefLockEnter();
        AddUnique<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<>>, BSTArrayHeapAllocator>(pLoadedData->SkyActorsA,
            apActor->GetHandle());
        CellRefLockLeave();
    }
}

void TESObjectCELL::RemoveSkyActorRef(Actor *apActor) {
    AutoMemContext tempMemContext(MC_GAME_CELL, true, BS_FILE, 2277);
    if (pLoadedData && apActor) {
        CellRefLockEnter();
        RemoveFirstEqual<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<>>, BSTArrayHeapAllocator, BSPointerHandle<TESObjectREFR,
            BSUntypedPointerHandle<>>>(pLoadedData->SkyActorsA, apActor->GetHandle());
        CellRefLockLeave();
    }
}

void TESObjectCELL::RemoveFlightAvoidArea(BSPointerHandle<TESObjectREFR> ahRef) {
    LOADED_CELL_DATA *pLOADED_CELL_DATA = pLoadedData;
    if (pLOADED_CELL_DATA)
        RemoveFirstEqual<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<>>, BSTArrayHeapAllocator, BSPointerHandle<TESObjectREFR,
            BSUntypedPointerHandle<>>>(pLOADED_CELL_DATA->FlightAvoidAreasA, ahRef);
}

void TESObjectCELL::RemoveWaterRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) {
    AutoMemContext memContext(MC_GAME_CELL, true, BS_FILE, 2358);
    if (pLoadedData) {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> autoLock(pLoadedData->kWaterLock);
        pLoadedData->WaterRefs.Remove(ahRef, 0, 0);
    }
}

BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > *TESObjectCELL::GetWaterRefList() {
    if (pLoadedData)
        return &pLoadedData->WaterRefs;
    return 0;
}

int TESObjectCELL::RemoveDuplicateReferences(TESObjectREFR *apRefr1) {
    return 0;
}
