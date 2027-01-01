#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/newoverloads.h"
#include "bscore/scrapheap.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/iomanager.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/savegame/bgschangeflags.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/bgssaveloadstructs.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsbipedobjectform.h"
#include "shared/formcomponents/bgssoundtagcomponent.h"
#include "shared/formcomponents/formcomponentcollection.h"
#include "shared/formcomponents/tesattackdamageform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesform.local.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/teshealthform.h"
#include "shared/formcomponents/tesvalueform.h"
#include "shared/formcomponents/tesweightform.h"
#include "shared/tesforms/objects/bgsmod_bridge.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#ifdef BETAVERSION
#include "sdk/jsoncpp/include/json/json.h"
#endif

namespace { extern IFormFactory *pFormFactoriesA[159]; }
namespace { extern bool bFormFactoriesInitialized; }
#undef BS_FILE
#define BS_FILE "..\\Shared\\FormComponents\\TESForm.cpp"
extern BaseFormComponent *(*pComponentAccessFuncA[159])(TESForm *, unsigned int);
extern BaseFormComponent * (*pComponentAccessFuncA[159])(TESForm *, unsigned int);
extern BGSSaveLoadGame *pSaveLoadGame;
extern IOManager *pIOManager;

#ifdef BETAVERSION
namespace TESFormJSON { namespace { extern const char *SOUND_LEVEL_JSON_NAME; } }
namespace TESFormJSON { namespace { extern const char *STAGGER_VALUE_JSON_NAME; } }
namespace { extern const TESForm *pWarningScopeForm; }
#endif

RegisterComponentAccessFunction::RegisterComponentAccessFunction(unsigned char aeFormType,
                                                                 BaseFormComponent *(*apfnFunc)(TESForm *, unsigned int)) {
    BSASSERT(281, aeFormType < 159, "Invalid form type passed to RegisterComponentAccessFunction");
    BSASSERT(282, !pComponentAccessFuncA[aeFormType], "RegisterComponentAccessFunction already called for type");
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

IFormFactory *GetFormFactory(const char *apName) {
    IFormFactory *presult = 0;
    if (!bFormFactoriesInitialized) {
        BSmemset(pFormFactoriesA, 0, 1272);
        bFormFactoriesInitialized = true;
    }
    for (unsigned int i = 0; i < 159; ++i) {
        if (pFormFactoriesA[i]) {
            const char *pformName = pFormFactoriesA[i]->GetFormName();
            if (pformName && !BSstricmp(apName, pformName)) {
                presult = pFormFactoriesA[i];
                i = 159;
            }
        }
    }
    return presult;
}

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

void IFormFactory::VisitFormFactories(IFormFactory::IFactoryVisitor &arVisitor) {
    if (bFormFactoriesInitialized) {
        unsigned int uiValue = 1;
        for (unsigned int i = 0; i < 159; ++i) {
            if (uiValue != 1)
                return;
            IFormFactory *pIFormFactory = pFormFactoriesA[i];
            if (pIFormFactory)
                uiValue = arVisitor.VisitFactory(*pIFormFactory);
        }
    }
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

BSReadWriteLock TESForm::AllFormsMapLock;
BSReadWriteLock TESForm::AllFormsEditorIDMapLock;

TESForm::~TESForm() {
    AutoMemContext tempMemContext41(MC_GAME_FORMS, false, __FILE__, __LINE__);
    RemoveFromDataStructures();
    iTotalFormCount += -1;
    if (!iTotalFormCount)
        ReleaseFormDataStructures();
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

#ifndef BETAVERSION
void TESForm::ClearDataComponent() {
    SetFormEditorID("");
}
#endif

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

void TESForm::SetDelete(bool abDeleted) {
    unsigned int flags = iFormFlags;
    bool wasDeleted = (flags >> 5 & 1) != 0;
    if (wasDeleted != abDeleted) {
        iFormFlags = abDeleted ? flags | 32 : flags & 0xFFFFFFDF;
        AddChange(1);
    }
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

void TESForm::SetDestroyed(bool abVal) {
    unsigned int mask = 0x800000;
    if ((iFormFlags & mask ? true : false) != abVal) {
        if (abVal)
            iFormFlags |= mask;
        else
            iFormFlags &= ~mask;
        AddChange(1);
    }
}

void TESForm::SetDestructible(bool abVal) {
    if (abVal)
        iFormFlags |= 0x1000000;
    else
        iFormFlags &= 0xFEFFFFFF;
}

void TESForm::SetFormRetainsID(bool aVal) {
    unsigned int f = iFormFlags;
    if ((f & 0x400000 ? true : false) != aVal) {
        if (aVal)
            f |= 0x400000;
        else
            f &= ~0x400000;
        iFormFlags = f;
        if (IsReference())
            AddChange(1);
    }
}

void TESForm::SetHasResults(bool abHasResults) {
    if (abHasResults)
        iFormFlags |= 0x2000;
    else
        iFormFlags &= 0xFFFFDFFF;
}

void TESForm::SetAltered(bool abAltered) {
    AutoMemContext tempMemContext45(MC_GAME_SYSTEM, false, __FILE__, __LINE__);
    if (abAltered)
        iFormFlags |= 2;
    else
        iFormFlags &= ~0x2;
}

void TESForm::SetHasSpokenFlag(bool abSpoke) {
    unsigned int f = iFormFlags;
    if ((static_cast<unsigned char>(f >> 6) & 1) != abSpoke) {
        if (abSpoke)
            iFormFlags = f | 64;
        else
            iFormFlags = f & 0xFFFFFFBF;
        AddChange(1);
    }
}

void TESForm::SetKnownFlag(bool abKnown) {
    if ((iFormFlags >> 6 & 1 ? true : false) != abKnown) {
        if (abKnown)
            iFormFlags |= 0x40;
        else
            iFormFlags &= ~0x40;
        AddChange(1);
    }
}

void TESForm::SetUnlockedFlag(bool abUnlocked) {
    unsigned int f = iFormFlags;
    bool current = (f >> 16 & 1) != 0;
    if (current == abUnlocked)
        return;
    if (abUnlocked)
        f |= 0x10000;
    else
        f &= ~0x10000;
    iFormFlags = f;
    AddChange(1);
}

void TESForm::SetTreatAsPowerFlag(bool abPower) {
    if (abPower)
        iFormFlags |= 128;
    else
        iFormFlags &= 0xFFFFFF7F;
}

void TESForm::SetHavokDeath(bool abDeath) {
    unsigned int mask = 0x10000;
    if ((iFormFlags & mask ? true : false) != abDeath) {
        if (abDeath)
            iFormFlags |= mask;
        else
            iFormFlags &= ~mask;
        AddChange(1);
    }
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
    BSASSERT(1618, (~(iFormFlags >> 14) & 1) != 0, "Setting temporary ref persistent");
    if (abValue)
        iFormFlags |= 0x400;
    else
        iFormFlags &= ~0x400;
}

bool TESForm::GetHiResFirstPerson() const {
    bool bResult = false;
    unsigned int type = cFormType;
    if (type == 43 || type == 105)
        bResult = (iFormFlags >> 30 & 1) != 0;
    return bResult;
}

void TESForm::SetOnLocalMap(bool abVal) {
    if (abVal)
        iFormFlags &= 0xFFFFFDFF;
    else
        iFormFlags |= 512;
}

void TESForm::SetInPlaceableWater(bool abVal) {
    unsigned int f = iFormFlags;
    if ((static_cast<unsigned char>(f >> 6) & 1) != abVal) {
        if (abVal)
            iFormFlags = f | 64;
        else
            iFormFlags = f & 0xFFFFFFBF;
        AddChange(1);
    }
}

bool TESForm::CanBeOnLocalMap(ENUM_FORM_ID aeID) {
    switch (aeID) {
    case ACTI_ID:
    case TACT_ID:
    case STAT_ID:
    case SCOL_ID:
    case MSTT_ID:
    case TREE_ID:
        return true;
    default:
        return false;
    }
}

bool TESForm::IsCreated() const {
    return TESDataHandler::QInstance().IsFormIDCreated(GetFormID());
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

void TESForm::SetDisabled(bool abDisabled) {
    unsigned int mask = 2048;
    if ((iFormFlags & mask ? true : false) != abDisabled) {
        if (abDisabled)
            iFormFlags |= mask;
        else
            iFormFlags &= ~mask;
        AddChange(1);
    }
}

bool TESForm::IsDefaultForm(unsigned int aiID) {
    if (aiID >= 1 && aiID <= 2047)
        return true;
    return false;
}

bool TESForm::FindInFileFast(TESFile *a0) {
    return false;
}

bool TESForm::CheckSaveGame(BGSSaveFormBuffer *a0) const {
    return true;
}

void TESForm::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(1)) {
        apSaveGameBuffer->SaveData(&iFormFlags, 4, 0);
        apSaveGameBuffer->SaveData(&sInGameFormFlags, 2, 0);
    }
}

void TESForm::InitLoadGame(BGSLoadFormBuffer *a0) {}

void TESForm::FinishLoadGame(BGSLoadFormBuffer *a0) {}

void TESForm::Revert(BGSLoadFormBuffer *a0) {}

BSVMLoadTask::BSVMLoadTask(void *apBuffer, unsigned int auiBufferSize, unsigned __int64 akObjHandle, TESFile *apDestFile,
    bool abReference) : IOTask(static_cast<IO_TASK_PRIORITY>(abReference != false), true) {
    pBuffer = apBuffer;
    pDestFile = apDestFile;
    uiBufferSize = auiBufferSize;
    kObjHandle = akObjHandle;
}

bool BSVMLoadTask::GetDescription(char *apDescription, unsigned int aiSize) const {
    BSstrcpy(apDescription, aiSize, "VMLoadTask");
    return true;
}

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

TESFile *TESForm::GetFile(int aiIndex) const {
    return SourceFiles.GetFile(aiIndex);
}

TESFile *TESForm::GetOwnerMaster() const {
    return SourceFiles.GetMaster(false);
}

void TESForm::LoadForm(TESFile *apFile) {
    apFile->LoadForm(this);
}

#ifdef BETAVERSION
const TESForm *TESForm::QWarningScopeForm() {
    return pWarningScopeForm;
}

void TESForm::SetWarningScopeForm(const TESForm *apForm) {
    pWarningScopeForm = apForm;
}
#endif

void TESForm::Copy(TESForm *apCopy) {}

void TESForm::CopyAllComponents(TESForm *apCopy) {
    FormComponentCollection components;
    FormComponentCollection copyComponents;
    components.InitFormComponentArray(this);
    copyComponents.InitFormComponentArray(apCopy);
    components.CopyAllComponents(&copyComponents);
}

void TESForm::InitAllComponents() {
    FormComponentCollection components;
    components.InitFormComponentArray(this);
    components.InitAllComponents(this);
}

bool TESForm::BelongsInGroup(FORM *apGroupFORM, bool, bool) {
    bool bretval = false;
    if (apGroupFORM && apGroupFORM->form == formEnumString[2].iFormString && !apGroupFORM->iFormID) {
        if (apGroupFORM->flags == formEnumString[cFormType].iFormString)
            bretval = true;
    }
    return bretval;
}

void TESForm::CreateGroupData(FORM *apOutGroupFORM, FORM_GROUP *apParentGroup) {
    if (apOutGroupFORM && !apParentGroup) {
        apOutGroupFORM->form = formEnumString[2].iFormString;
        apOutGroupFORM->iFormID = 0;
        apOutGroupFORM->flags = formEnumString[cFormType].iFormString;
        apOutGroupFORM->length = 0;
        apOutGroupFORM->iVersionControl = 0;
        apOutGroupFORM->sFormVersion = 0;
        apOutGroupFORM->sVCVersion = 0;
    }
}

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

void TESForm::LoadData(TESFile *apFile, void *apData, unsigned short asSize) {
    unsigned short svalue = apFile->GetChunkSize();
    unsigned int sOffset = asSize;
    MemoryManager::AutoScrapBuffer buff(static_cast<unsigned __int64>(svalue), 8);
    char *pData = static_cast<char *>(buff.QPtr());
    unsigned int ivalue = svalue;
    apFile->GetChunkData(pData, svalue);
    if (apData) {
        if (svalue < asSize)
            asSize = svalue;
        ourMemcpy(apData, pData, asSize);
    }
    TESValueForm *pValue = dynamic_cast<TESValueForm *>(this);
    TESHealthForm *pHealth = dynamic_cast<TESHealthForm *>(this);
    TESWeightForm *pWeight = dynamic_cast<TESWeightForm *>(this);
    TESAttackDamageForm *pAttack = dynamic_cast<TESAttackDamageForm *>(this);
    if (pValue && sOffset < ivalue) {
        int iVal;
        ourMemcpy(&iVal, &pData[sOffset], 4);
        sOffset += 4;
        pValue->SetFormValue(iVal);
    }
    if (sOffset < ivalue && pHealth) {
        unsigned int uiHealth;
        ourMemcpy(&uiHealth, &pData[sOffset], 4);
        sOffset += 4;
        pHealth->SetFormHealth(uiHealth);
    }
    if (pWeight && sOffset < ivalue) {
        float fWeight;
        unsigned int uiSize = 4;
        ourMemcpy(&fWeight, &pData[sOffset], uiSize);
        sOffset += uiSize;
        pWeight->SetFormWeight(fWeight);
    }
    if (pAttack && sOffset < ivalue) {
        unsigned short sDmg;
        ourMemcpy(&sDmg, &pData[sOffset], 2);
        pAttack->SetAttackDamage(sDmg);
    }
}

unsigned int TESForm::GetDataSizeAdded() {
    TESValueForm *pValue = dynamic_cast<TESValueForm *>(this);
    TESHealthForm *pHealth = dynamic_cast<TESHealthForm *>(this);
    TESWeightForm *pWeight = dynamic_cast<TESWeightForm *>(this);
    TESAttackDamageForm *pAttack = dynamic_cast<TESAttackDamageForm *>(this);
    unsigned int iretsize = 0;
    if (pValue)
        iretsize += 4;
    if (pHealth)
        iretsize += 4;
    if (pWeight)
        iretsize += 4;
    if (pAttack)
        iretsize += 2;
    return iretsize;
}

ENUM_FORM_ID TESForm::GetFormTypeFromString(const char *apFormTypeString) {
    unsigned int i = 0;
    if (apFormTypeString) {
        unsigned int index = 0;
        const char **entry = &formEnumString[0].pFormString;
        while (index < 159 && !i) {
            if (!BSstricmp(apFormTypeString, *entry))
                i = index;
            ++index;
            entry += 3;
        }
    }
    return static_cast<ENUM_FORM_ID>(i);
}

void TESForm::GetFormDetailedString(char *apDest, unsigned int auiSize) const {
    BSsprintf(apDest, auiSize, "%s Form '%s' (%08X)", GetFormTypeString(), "", GetFormID());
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

namespace TESFormJSON {

#ifdef BETAVERSION
bool ContainsSoundLevel(const Json::Value &arRoot) {
    return arRoot.isMember(SOUND_LEVEL_JSON_NAME);
}

bool ContainsStaggerValue(const Json::Value &arRoot) {
    return arRoot.isMember(STAGGER_VALUE_JSON_NAME);
}
#endif

}  // namespace TESFormJSON

unsigned int TESForm::GetFilledSlots() const {
    BGSBipedObjectForm *pform = BGSBipedObjectForm::GetFormAsBipedObject(const_cast<TESForm *>(this));
    if (pform)
        return pform->QFilledSlots();
    unsigned int uiretVal = const_cast<TESForm *>(this)->GetFilledSlotsImpl();
    if (uiretVal == 0xFFFFFFFF)
        uiretVal = 0;
    return uiretVal;
}

unsigned int TESForm::GetFilledSlotsImpl() const {
    return -1;
}

float TESForm::GetDesirability(TBO_InstanceData *a0, const TESForm *a1) const {
    return 0.0f;
}

namespace BGSTypedFormValuePair {

void SetFormValueFloat(BSTArray<BSTTuple<TESForm *, SharedVal>> *&arpPairs, const TESForm *apForm, float afValue) {
    BSTTuple<TESForm *, SharedVal> *ppair = 0;
    if (arpPairs) {
        for (BSTTuple<TESForm *, SharedVal> &rPair : *arpPairs) {
            if (rPair.First == apForm) {
                ppair = &rPair;
                break;
            }
        }
    }
    BSTTuple<TESForm *, SharedVal> *ploc = ppair;
    if (ploc) {
        ploc->Second.f = afValue;
    } else {
        if (!arpPairs)
            arpPairs = new BSTArray<BSTTuple<TESForm *, SharedVal>>;
        BSTTuple<TESForm *, SharedVal> pair;
        pair.First = const_cast<TESForm *>(apForm);
        pair.Second.f = afValue;
        arpPairs->Add(pair);
    }
}

unsigned int CountPairs(BSTArray<BSTTuple<TESForm *, SharedVal>, BSTArrayHeapAllocator> *apPairs) {
    if (apPairs)
        return apPairs->QSize();
    return 0;
}

unsigned int FindIndexForForm(const TESForm *apForm, BSTArray<BSTTuple<TESForm *, SharedVal>> *apPairs) {
    if (apPairs) {
        unsigned int uicount = 0;
        for (BSTTuple<TESForm *, SharedVal> &rTTuple : *apPairs) {
            if (rTTuple.First == apForm)
                return uicount;
            ++uicount;
        }
    }
    return 0xFFFFFFFF;
}

const BSTTuple<TESForm *, SharedVal> *GetPairAtIndex(BSTArray<BSTTuple<TESForm *, SharedVal>, BSTArrayHeapAllocator> *apPairs,
                                                     unsigned int auiIndex) {
    if (apPairs && auiIndex < apPairs->QSize())
        return &(*apPairs)[auiIndex];
    return 0;
}

void ChangeIntToFloat(BSTArray<BSTTuple<TESForm *, SharedVal>> *&arpPairs) {
    if (arpPairs) {
        for (BSTTuple<TESForm *, SharedVal> &rTTuple : *arpPairs)
            rTTuple.Second.f = rTTuple.Second.i;
    }
}

}  // namespace BGSTypedFormValuePair

Actor *GetAsActor(TESForm *apForm) {
    if (apForm && apForm->GetFormTypeAsChar() == 65)
        return static_cast<Actor *>(apForm);
    return 0;
}

const Actor *GetAsActor(const TESForm *apForm) {
    if (apForm && apForm->GetFormTypeAsChar() == 65)
        return static_cast<const Actor *>(apForm);
    return 0;
}

namespace {

BSReadWriteLock ReservedUnloadedFormSetLock;

}  // namespace

namespace TESFormUtils {

#ifdef BETAVERSION
FormListStringBuilder::FormListStringBuilder(char *apBuffer, unsigned __int64 auiBufferSize) : pBuffer(apBuffer),
                                             uiBufferSize(auiBufferSize), bFull(false) {}
#endif

}  // namespace TESFormUtils
