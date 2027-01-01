#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/custompackages/custompackage.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsproceduretree.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/ai/tescondition.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\AI\\BGSProcedureTree.cpp"

void BGSProcedureTreeConditionalItem::Copy(const IProcedureTreeItem *apSource, TESForm *apOwner) {
    Condition.Copy(&static_cast<const BGSProcedureTreeConditionalItem *>(apSource)->Condition, apOwner);
}

void BGSProcedureTreeConditionalItem::InitItem(TESForm *apOwner) {
    Condition.InitItem(apOwner);
}

void BGSProcedureTreeConditionalItem::Load(TESFile *apFile) {
    Condition.LoadCompact(apFile);
    apFile->NextChunk();
}

IProcedureTreeExecState *BGSProcedureTreeConditionalItem::CreateExecState() const {
    const BSFixedString &kType = QType();
    const IBSTCreator<IProcedureTreeExecState> *pFactory = BSTSingletonImplicit<BSTFactoryManager<BSFixedString,
        IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> >::QInstance().GetFactory(kType);
    if (pFactory)
        return pFactory->Create();
    return 0;
}

bool BGSProcedureTreeConditionalItem::ValidateExecState(const IProcedureTreeExecState &arState) const {
    const BSFixedString &kType = arState.QType();
    return QType() == kType;
}

BGSProcedureTreeProcedure::BGSProcedureTreeProcedure() {
    pProcedure = 0;
}

BGSProcedureTreeProcedure::~BGSProcedureTreeProcedure() {
    IProcedure *pIProcedure = pProcedure;
    if (pIProcedure)
        delete pIProcedure;
}

void BGSProcedureTreeProcedure::InitItem(TESForm *apForm) {
    QCondition().InitItem(apForm);
    IProcedure *pIProcedure = pProcedure;
    if (pIProcedure)
        pIProcedure->InitItem(apForm);
}

bool BGSProcedureTreeProcedure::Validate(BGSProcessContext &arContext) const {
    return pProcedure->Validate(arContext);
}

bool BGSProcedureTreeProcedure::ValidateExecState(const IProcedureTreeExecState &arState) const {
    return pProcedure->ValidateExecState(arState);
}

void BGSProcedureTreeProcedure::SetParameterListToPointerMode(const BGSPackageDataList &aPackageDataList, bool bmode) {
    if (pProcedure)
        pProcedure->SetParameterListToPointerMode(aPackageDataList, bmode);
}

IProcedureTreeExecState *BGSProcedureTreeProcedure::CreateExecState() const {
    return pProcedure->CreateExecState();
}

const BGSPackageFlagOverrides *BGSProcedureTreeProcedure::GetFlagOverrides() const {
    return pProcedure->GetFlagOverrides();
}

void BGSProcedureTreeProcedure::SetFlagOverrides(BGSPackageFlagOverrides *apOverrides) {
    pProcedure->SetFlagOverrides(apOverrides);
}

bool BGSProcedureTreeProcedure::GetSuccessCompletesPackage() const {
    return pProcedure && pProcedure->GetSuccessCompletesPackage();
}

bool BGSProcedureTreeProcedure::GetCombatProcedure() const {
    return pProcedure && pProcedure->GetCombatProcedure();
}

void BGSProcedureTreeProcedure::SetProcedure(IProcedure *apProcedure) {
    delete pProcedure;
    pProcedure = apProcedure;
}

bool BGSProcedureTreeProcedure::GetCanSucceed() const {
    return pProcedure && pProcedure->GetCanSucceed();
}

bool BGSProcedureTreeProcedure::GetAllowPreferredSpeed() const {
    return pProcedure && pProcedure->GetAllowPreferredSpeed();
}

void BGSProcedureTreeProcedure::ReceiveVisitor(IProcedureTreeVisitor &arVisitor) const {
    arVisitor.VisitTreeNode(this);
    IProcedure *pIProcedure = pProcedure;
    if (pIProcedure)
        arVisitor.VisitProcedure(pIProcedure);
    arVisitor.EndVisitTreeNode(this);
}

#ifdef BETAVERSION
void BGSProcedureTreeProcedure::RenderDebugInfo(BGSProcedureTreeDebugInfoContext &arDebugInfoContext) const {
    if (pProcedure)
        pProcedure->RenderDebugInfo(arDebugInfoContext);
}
#endif

BGSProcedureTreeBranch::~BGSProcedureTreeBranch() {
    for (IProcedureTreeItem *&rIProcedureTreeItem : ChildrenA) {
        delete rIProcedureTreeItem;
        rIProcedureTreeItem = 0;
    }
}

void BGSProcedureTreeBranch::InitItem(TESForm *apForm) {
    QCondition().InitItem(apForm);
    unsigned int uiSize = ChildrenA.QSize();
    for (unsigned int i = 0; i < uiSize; ++i)
        ChildrenA[i]->InitItem(apForm);
}

void BGSProcedureTreeBranch::SetParameterListToPointerMode(const BGSPackageDataList &aPackageDataList, bool bmode) {
    unsigned int uiSize = ChildrenA.QSize();
    for (unsigned int i = 0; i < uiSize; ++i)
        ChildrenA[i]->SetParameterListToPointerMode(aPackageDataList, bmode);
}

void BGSProcedureTreeBranch::ReceiveVisitor(IProcedureTreeVisitor &arVisitor) const {
    arVisitor.VisitTreeNode(this);
    unsigned int uiSize = ChildrenA.QSize();
    for (unsigned int i = 0; i < uiSize; ++i) {
        if (arVisitor.IsDone())
            break;
        ChildrenA[i]->ReceiveVisitor(arVisitor);
    }
    arVisitor.EndVisitTreeNode(this);
}

void BGSProcedureTreeOneChildExecState::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer, CustomActorPackageData *apCustomData) {
    if (pChildState) {
        apSaveGameBuffer->SaveString(pChildState->QType().QString(), 0);
        pChildState->SaveGame(apSaveGameBuffer, apCustomData);
    } else {
        apSaveGameBuffer->SaveString("", 0);
    }
}

void BGSProcedureTreeOneChildExecState::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    if (pChildState)
        pChildState->InitLoadGame(apLoadGameBuffer);
}

void BGSProcedureTreeSequenceExecState::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer, CustomActorPackageData *apCustomData) {
    BGSProcedureTreeOneChildExecState::SaveGame(apSaveGameBuffer, apCustomData);
    apSaveGameBuffer->SaveData(&iNodeIndex, 4, 0);
}

void BGSProcedureTreeSequenceExecState::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer, CustomActorPackageData *apCustomData) {
    BGSProcedureTreeOneChildExecState::LoadGame(apLoadGameBuffer, apCustomData);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&iNodeIndex), 4);
}

void BGSProcedureTreeSequenceExecState::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    IProcedureTreeExecState *obj = QChildState();
    if (obj)
        obj->InitLoadGame(apLoadGameBuffer);
}

void BGSProcedureTreeStackedExecState::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer, CustomActorPackageData *apCustomData) {
    BGSProcedureTreeOneChildExecState::SaveGame(apSaveGameBuffer, apCustomData);
    apSaveGameBuffer->SaveData(&iNodeIndex, 4, 0);
}

void BGSProcedureTreeStackedExecState::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer, CustomActorPackageData *apCustomData) {
    BGSProcedureTreeOneChildExecState::LoadGame(apLoadGameBuffer, apCustomData);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&iNodeIndex), 4);
}

void BGSProcedureTreeStackedExecState::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    IProcedureTreeExecState *obj = QChildState();
    if (obj)
        obj->InitLoadGame(apLoadGameBuffer);
}

void BGSProcedureTreeSimultaneous::SetFlagOverrides(BGSPackageFlagOverrides *apOverrides) {
    BGSPackageFlagOverrides *oldPtr = pFlagOverrides;
    if (oldPtr)
        MemoryManager::Instance().Deallocate(oldPtr);
    pFlagOverrides = apOverrides;
}

void BGSProcedureTreeSimultaneous::Load(TESFile *apFile) {
    AutoMemContext tempMemContext(MC_AI_PROCESS, true, BS_FILE, 1216);
    BGSProcedureTreeBranch::Load(apFile);
    CHUNK_ID echunkID = apFile->GetTESChunk();
    if (echunkID == PFO2_ID) {
        pFlagOverrides = new BGSPackageFlagOverrides;
        pFlagOverrides->Load(apFile);
    } else if (echunkID == PFOR_ID) {
        pFlagOverrides = new BGSPackageFlagOverrides;
        pFlagOverrides->Load_DEPRECATED(apFile);
    }
}

bool BGSProcedureTreeSimultaneous::GetCanSucceed() const {
    bool bresult = false;
    unsigned int ichildrenCount = ChildrenA.QSize();
    for (unsigned int i = 0; i < ichildrenCount; ++i) {
        if (bresult)
            break;
        bresult = ChildrenA[i]->GetCanSucceed();
    }
    return bresult;
}

void BGSProcedureTreeSimultaneousExecState::ChildInfo::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    if (pExecState)
        pExecState->InitLoadGame(apLoadGameBuffer);
}

void BGSProcedureTreeSimultaneousExecState::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer, CustomActorPackageData *apCustomData) {
    unsigned int uiLoadVariableSizedValue = apLoadGameBuffer->LoadVariableSizedValue();
    ChildInfoA.SetSize(uiLoadVariableSizedValue);
    for (unsigned int i = 0; i < uiLoadVariableSizedValue; ++i)
        ChildInfoA[i].LoadGame(apLoadGameBuffer, apCustomData);
}

void BGSProcedureTreeSimultaneousExecState::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    ChildInfo *first;
    if (ChildInfoA.QEmpty())
        first = 0;
    else
        first = &ChildInfoA.GetFirst();
    void *last;
    if (ChildInfoA.QEmpty())
        last = 0;
    else
        last = &ChildInfoA[ChildInfoA.QSize()];
    for (ChildInfo *child = first; child != last; ++child) {
        if (child->pExecState)
            child->pExecState->InitLoadGame(apLoadGameBuffer);
    }
}

void BGSProcedureTreeRandomExecState::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer, CustomActorPackageData *apCustomData) {
    BGSProcedureTreeOneChildExecState::LoadGame(apLoadGameBuffer, apCustomData);
    apLoadGameBuffer->LoadData(&iPermutationArrayIndex, 4);
    unsigned int saveGameArrayCount = apLoadGameBuffer->LoadVariableSizedValue();
    iPermutationA.SetSize(saveGameArrayCount);
    for (unsigned int arrayLoop = 0; arrayLoop < saveGameArrayCount; ++arrayLoop)
        apLoadGameBuffer->LoadData(&iPermutationA[arrayLoop], 4);
}

void BGSProcedureTreeRandomExecState::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    IProcedureTreeExecState *obj = QChildState();
    if (obj)
        obj->InitLoadGame(apLoadGameBuffer);
}
