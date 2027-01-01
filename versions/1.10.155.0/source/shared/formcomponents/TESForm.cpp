#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bscore/memorymanager.h"
#include "bscore/scrapheap.h"
#include "bsmain/iomanager.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgssoundtagcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesform.local.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/tesforms/objects/bgsmod_bridge.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectdef.h"

namespace { extern bool bFormFactoriesInitialized; }
namespace { extern IFormFactory *pFormFactoriesA[159]; }
extern BaseFormComponent * (*pComponentAccessFuncA[159])(TESForm *, unsigned int);
extern BGSSaveLoadGame *pSaveLoadGame;
extern IOManager *pIOManager;

RegisterComponentAccessFunction::RegisterComponentAccessFunction(unsigned char aeFormType,
                                                                 BaseFormComponent * (*apfnFunc)(TESForm *, unsigned int)) {
    pComponentAccessFuncA[aeFormType] = apfnFunc;
}

namespace {

void InitializeFactories() {
    if (!bFormFactoriesInitialized) {
        memset(pFormFactoriesA, 0, 1272);
        bFormFactoriesInitialized = true;
    }
}

ObjectFactoryVisitor::ObjectFactoryVisitor(IFormFactory::IFactoryVisitor &arVisitor) : rVisitor(arVisitor) {}

BSContainer::ForEachResult ObjectFactoryVisitor::VisitFactory(const IFormFactory &arFactory) {
    if (arFactory.GetObjectType() != OBJECT_COUNT)
        return rVisitor.VisitFactory(arFactory);
    return BSContainer::Continue;
}

ObjectTypeFinder::ObjectTypeFinder(OBJECT_TYPE aeType) : eType(aeType), pFactory(0) {}

}  // namespace

IFormFactory::~IFormFactory() {}

IFormFactory::IFactoryVisitor::~IFactoryVisitor() {}

IFormFactory *IFormFactory::GetFormFactory(unsigned char aucType) {
    if (!bFormFactoriesInitialized) {
        memset(&pFormFactoriesA, 0, 1272);
        bFormFactoriesInitialized = true;
    }
    if (aucType < 159)
        return pFormFactoriesA[aucType];
    return 0;
}

void IFormFactory::RegisterFormFactory(unsigned char aucType, IFormFactory *apFactory) {
    if (!bFormFactoriesInitialized) {
        memset(&pFormFactoriesA, 0, 1272);
        bFormFactoriesInitialized = true;
    }
    if (aucType < 159)
        pFormFactoriesA[aucType] = apFactory;
}

void IFormFactory::UnregisterFormFactory(unsigned char aucType) {
    if (!bFormFactoriesInitialized) {
        memset(&pFormFactoriesA, 0, 1272);
        bFormFactoriesInitialized = true;
    }
    if (aucType < 159)
        pFormFactoriesA[aucType] = 0;
}

const char *IFormFactory::GetObjectName() const {
    return 0;
}

OBJECT_TYPE IFormFactory::GetObjectType() const {
    return OBJECT_COUNT;
}

OBJECT_CATEGORY_TYPE IFormFactory::GetObjectCategory() const {
    return CATEGORY_COUNT;
}

const BGSMod::Property::BridgeI *IFormFactory::GetPropertyBridge() const {
    return 0;
}

const char *TESForm::GetFormTypeName(unsigned char acFormID) {
    if (!bFormFactoriesInitialized) {
        memset(&pFormFactoriesA, 0, 1272);
        bFormFactoriesInitialized = true;
    }
    if (acFormID < 159 && pFormFactoriesA[acFormID])
        return pFormFactoriesA[acFormID]->GetFormName();
    return "UNKNOWN";
}

const char *TESForm::GetFormTypeName() const {
    return GetFormTypeName(cFormType);
}

BaseFormComponent *TESForm::GetFormComponentFromForm(TESForm *apForm, unsigned int auiFormType, unsigned int auiComponentType) {
    if (pComponentAccessFuncA[auiFormType])
        return pComponentAccessFuncA[auiFormType](apForm, auiComponentType);
    return 0;
}

void TESForm::InitializeData() {}

void TESForm::InitializeDataComponent() {}

void TESForm::ClearData() {}

void TESForm::ClearDataComponent() {
    SetFormEditorID("");
}

ENUM_FORM_ID TESForm::GetFormTypeByNumericID(unsigned int aiSearchID) {
    TESForm *pFormByNumericID = GetFormByNumericID(aiSearchID);
    if (pFormByNumericID)
        return static_cast<ENUM_FORM_ID>(pFormByNumericID->cFormType);
    return TESFile::GetTypeForTransientFormID(aiSearchID);
}

void TESForm::SetTemporary() {
    RemoveFromDataStructures();
    if (pSaveLoadGame)
        pSaveLoadGame->RemoveChanges(this);
    iFormFlags |= 0x4000;
}

void TESForm::SetMaster(bool abMaster) {
    if (abMaster)
        iFormFlags |= 1;
    else
        iFormFlags &= 0xFFFFFFFE;
}

void TESForm::SetNonOccluder(bool abNonOccluder) {
    if (abNonOccluder)
        iFormFlags |= 16;
    else
        iFormFlags &= 0xFFFFFFEF;
}

void TESForm::SetIgnore(bool abIgnore) {
    if (abIgnore)
        iFormFlags |= 0x1000;
    else
        iFormFlags &= 0xFFFFEFFF;
}

void TESForm::SetEmpty(bool abEmpty) {
    if (abEmpty)
        iFormFlags |= 0x2000;
    else
        iFormFlags &= 0xFFFFDFFF;
}

void TESForm::SetResetDestruct(bool abVal) {
    if (abVal)
        iFormFlags |= 0x2000;
    else
        iFormFlags &= 0xFFFFDFFF;
}

void TESForm::SetDestructible(bool abVal) {
    if (abVal)
        iFormFlags |= 0x1000000;
    else
        iFormFlags &= 0xFEFFFFFF;
}

void TESForm::SetHasResults(bool abHasResults) {
    if (abHasResults)
        iFormFlags |= 0x2000;
    else
        iFormFlags &= 0xFFFFDFFF;
}

void TESForm::SetTreatAsPowerFlag(bool abPower) {
    if (abPower)
        iFormFlags |= 128;
    else
        iFormFlags &= 0xFFFFFF7F;
}

void TESForm::SetRandomAnim(bool abVal) {
    if (abVal)
        iFormFlags |= 0x10000;
    else
        iFormFlags &= 0xFFFEFFFF;
}

void TESForm::SetNeedToChangeProcess(bool abChange) {
    if (abChange)
        iFormFlags |= 0x20000;
    else
        iFormFlags &= 0xFFFDFFFF;
}

void TESForm::SetBorderRegion(bool abBorder) {
    if (abBorder)
        iFormFlags |= 64;
    else
        iFormFlags &= 0xFFFFFFBF;
}

void TESForm::SetIgnoreFriendlyHits(bool abIgnoreFriendlyHits) {
    if (abIgnoreFriendlyHits)
        iFormFlags |= 0x100000;
    else
        iFormFlags &= 0xFFEFFFFF;
}

void TESForm::SetObstacle(bool abObstacle) {
    if (abObstacle)
        iFormFlags |= 0x2000000;
    else
        iFormFlags &= 0xFDFFFFFF;
}

void TESForm::SetChildCanUse(bool abChild) {
    if (abChild)
        iFormFlags |= 0x20000000;
    else
        iFormFlags &= 0xDFFFFFFF;
}

void TESForm::SetPersistentFlag(bool abValue) {
    if (abValue)
        iFormFlags |= 1024;
    else
        iFormFlags &= 0xFFFFFBFF;
}

void TESForm::SetOnLocalMap(bool abVal) {
    if (abVal)
        iFormFlags &= 0xFFFFFDFF;
    else
        iFormFlags |= 512;
}

void TESForm::SetNoAIAcquire(bool abNoAcquire) {
    if (abNoAcquire)
        iFormFlags |= 0x2000000;
    else
        iFormFlags &= 0xFDFFFFFF;
}

void TESForm::SetHasCurrents(bool abVal) {
    if (abVal)
        iFormFlags |= 0x80000;
    else
        iFormFlags &= 0xFFF7FFFF;
}

void TESForm::SetFireOff(bool abVal) {
    if (abVal)
        iFormFlags |= 128;
    else
        iFormFlags &= 0xFFFFFF7F;
}

void TESForm::SetReflectedByAutoWater(bool abVal) {
    if (abVal)
        iFormFlags |= 0x10000000;
    else
        iFormFlags &= 0xEFFFFFFF;
}

void TESForm::SetLockMultiBound(bool abVal) {
    if (abVal)
        iFormFlags |= 0x80000000;
    else
        iFormFlags &= 0x7FFFFFFF;
}

void TESForm::SetGlobalConstant(bool abValue) {
    if (abValue)
        iFormFlags |= 64;
    else
        iFormFlags &= 0xFFFFFFBF;
}

void TESForm::SetInitialized(bool abInit) {
    if (abInit)
        iFormFlags |= 8;
    else
        iFormFlags &= 0xFFFFFFF7;
}

bool TESForm::FindInFileFast(TESFile *a0) {
    return false;
}

bool TESForm::CheckSaveGame(BGSSaveFormBuffer *a0) const {
    return true;
}

void TESForm::InitLoadGame(BGSLoadFormBuffer *a0) {}

void TESForm::FinishLoadGame(BGSLoadFormBuffer *a0) {}

void TESForm::Revert(BGSLoadFormBuffer *a0) {}

void BSVMLoadTask::Finish() {
    pIOManager->AddPostProcessTask(this);
}

void BSVMLoadTask::PostProcess() {
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pBuffer);
}

SettingT<INISettingCollection> bBackgroundLoadVMData("bBackgroundLoadVMData:General", true);

void TESForm::LoadSoundTagComponent(TESFile *apFile) {
    BGSSoundTagComponent *pSoundTagComponent = GetSoundTagComponent();
    if (pSoundTagComponent)
        pSoundTagComponent->Load(apFile);
}

TESFile *TESForm::GetOwnerMaster() const {
    return SourceFiles.GetMaster(false);
}

void TESForm::LoadForm(TESFile *apFile) {
    apFile->LoadForm(this);
}

void TESForm::Copy(TESForm *apCopy) {}

bool TESForm::IsParentForm() {
    return false;
}

bool TESForm::IsParentFormTree() {
    return false;
}

unsigned int TESForm::GetFormIDWithoutIndex() const {
    return iFormID & 0xFFFFFF;
}

bool TESForm::FormIDMatchesWithoutIndex(unsigned int aiID) const {
    return ((iFormID ^ aiID) & 0xFFFFFF) == 0;
}

void TESForm::AddCompileIndex(unsigned int &aiID, TESFile *apFile) {
    if (aiID - 1 > 2046) {
        if (apFile) {
            TESFile *pIndexFile = apFile->GetIndexFile((aiID >> 24) + 1);
            (!pIndexFile ? apFile : pIndexFile)->AdjustFormIDFileIndex(aiID);
        }
    }
}

const char *TESForm::GetTextForParsedSubTag(const BSFixedString &aSubTag) const {
    return TESFullName::GetFullName(this);
}

void TESForm::SetInGameFormFlags(unsigned short ausFlags, bool abBool) {
    if (abBool)
        sInGameFormFlags |= ausFlags;
    else
        sInGameFormFlags &= ~ausFlags;
    AddChange(1);
}

float TESForm::GetDesirability(TBO_InstanceData *a0, const TESForm *a1) const {
    return 0.0f;
}

namespace BGSTypedFormValuePair {

unsigned int CountPairs(BSTArray<BSTTuple<TESForm *, SharedVal>, BSTArrayHeapAllocator> *apPairs) {
    if (apPairs)
        return apPairs->QSize();
    return 0;
}

}  // namespace BGSTypedFormValuePair
