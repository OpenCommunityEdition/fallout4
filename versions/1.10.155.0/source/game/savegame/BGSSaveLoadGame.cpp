#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bspointerhandle.h"
#include "bsmenu/idebugtext.h"
#include "bssystem/bsfixedstring.h"
#include "game/misc/calendar.h"
#include "game/savegame/bgschangeflags.h"
#include "game/savegame/bgssaveloadchangesmap.h"
#include "game/savegame/bgssaveloaddefines.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/bgssaveloadgame.local.h"
#include "game/savegame/bgssaveloadglobaldata.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/bgsconstructformsinallfilesmap.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

void SaveGameWarning(const char *apMessage, ...);
extern BGSSaveLoadGame *pSaveLoadGame;
namespace DeferredDeleter { void Add(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &); }

namespace {

BSFixedString UnknownGameVersionC("<Unknown>");

}  // namespace

unsigned char BGSSaveLoadGame::GetCurrentMinorVersion() {
    return cCurrentMinorVersion;
}

void BGSSaveLoadGame::LoadCreatedReference(unsigned int auiRefID) {
    ReferencesMap.LoadChangedReference(auiRefID, 0);
}

namespace {

LoadReconstructedFormFunctor::LoadReconstructedFormFunctor(TESObjectCELL *apCell, BGSLoadFormBuffer &arBuffer) : pCell(apCell),
                                                           rBuffer(arBuffer) {}

BSContainer::ForEachResult LoadReconstructedFormFunctor::operator()(const ConstructFormData &arFormData) const {
    if (pCell && arFormData.pForm->IsReference())
        pCell->AddReference(static_cast<TESObjectREFR *>(arFormData.pForm), false);
    pSaveLoadGame->LoadForm(arFormData.pForm, rBuffer);
    return BSContainer::Continue;
}

}  // namespace

bool BGSSaveLoadGame::HasReferenceChangedCells(unsigned int aiFormID) {
    return ReferencesMap.GetMovedReference(aiFormID);
}

namespace BGSSaveLoadGameUtil {

InitPackageLocationsFunctor::InitPackageLocationsFunctor() {}

}  // namespace BGSSaveLoadGameUtil

void BGSSaveLoadGame::QueueMoveToEditorLocation(TESObjectREFR &arRef) {
    AddUnique<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<>>, BSTArrayHeapAllocator>(QueuedMoveToEditorLocationArray,
        arRef.GetHandle());
}

bool BGSSaveLoadGame::AddChange(TESForm *apForm, BGSChangeFlags aiChanges, bool abForceAdd) {
    if (!ShouldAddChanges(apForm, abForceAdd))
        return false;
    pChangesMap->AddChangeFlags(apForm->GetFormID(), aiChanges);
    return true;
}

bool BGSSaveLoadGame::GetChange(TESForm *apForm, BGSChangeFlags aiChanges) const {
    return pChangesMap->CheckChangeFlags(apForm->GetFormID(), aiChanges);
}

BGSChangeFlags BGSSaveLoadGame::GetChangeFlags(TESForm *apForm) const {
    return pChangesMap->GetChangeFlags(apForm->GetFormID());
}

bool BGSSaveLoadGame::ShouldRemoveChanges(TESForm *apForm) const {
    if (static_cast<unsigned char>(~iThreadSpecificFlags) & 1
        && static_cast<unsigned char>(~static_cast<int>(static_cast<unsigned char>(iGlobalFlags))) & 1 && !apForm->GetTemporary())
        return true;
    return false;
}

void BGSSaveLoadGame::ClearChanges(unsigned int aiFormID) {
    pChangesMap->RemoveChanges(aiFormID);
    if (pOldChangesMap)
        pOldChangesMap->RemoveChanges(aiFormID);
}

bool BGSSaveLoadGame::HasChanges(unsigned int aiFormID) const {
    return pChangesMap->HasChanges(aiFormID);
}

void BGSSaveLoadGame::QueueSubBuffer(QUEUED_SUB_BUFFER_TYPE aeType, BGSLoadFormBuffer *apLoadFormBuffer, TESForm *apParentForm) {
    QueuedSubBuffersMap.QueueSubBuffer(aeType, apLoadFormBuffer, apParentForm);
}

void BGSSaveLoadGame::RevertAllChanges() {
    iGlobalFlags |= 2;
    ReferencesMap.Clear();
    BGSSaveLoadGlobalData::RevertGlobalData(true);
    RevertCurrentChanges(0, 0);
    PerformQueuedInitPackageLocations();
    Calendar::QInstance().SetRawDaysPassed();
    iGlobalFlags &= ~0x2;
}

void BGSSaveLoadGame::ClearForm(TESForm *apForm) {
    if (!apForm)
        return;
    ENUM_FORM_ID eformType = apForm->GetFormType();
    switch (eformType) {
    case REFR_ID:
    case ACHR_ID:
    case PMIS_ID:
    case PARW_ID:
    case PGRE_ID:
    case PBEA_ID:
    case PFLA_ID:
    case PCON_ID:
    case PBAR_ID:
    case PHZD_ID:
    case RELA_ID:
        DeleteForm(apForm);
        break;
    case TXST_ID:
    case SCPT_ID:
    case LTEX_ID:
    case NPC__ID:
    case CELL_ID:
    case LAND_ID:
    case NAVM_ID:
    case PACK_ID:
        apForm->SetFormID(TESDataHandler::QInstance().GetNextID(), true);
        break;
    default:
        SaveGameWarning("FORMS: Form %08X with form type %i %s was re-numbered by BGSSaveLoadGame::ClearForm()", apForm->GetFormID(),
            eformType, TESForm::GetFormTypeString(eformType));
        apForm->SetFormID(TESDataHandler::QInstance().GetNextID(), true);
        break;
    }
}

void BGSSaveLoadGame::ClearFormID(unsigned int aiFormID) {
    ClearForm(TESForm::GetFormByNumericID(aiFormID));
}

void BGSSaveLoadGame::DeleteForm(TESForm *apForm) {
    TESDataHandler::QInstance().ReleaseForm(apForm);
    TESObjectREFR *pReference = apForm->IsReference();
    if (pReference) {
        if (pReference->GetPersistFlagValue() && (pReference->GetTemporarilyPersistent() || pReference->IsCreated()))
            pReference->SetRefPersists(false);
        if (pReference->GetParentCell())
            pReference->GetParentCell()->RemoveReference(pReference);
        DeferredDeleter::Add(pReference->GetHandle());
    } else {
        delete apForm;
    }
}

bool BGSSaveLoadGame::HasLoadFormBuffer(unsigned int aiFormID) const {
    for (BGSLoadFormData *pdata : FormDataArray) {
        if (pdata && pdata->GetFormID() == aiFormID)
            return true;
    }
    return false;
}

bool BGSSaveLoadGame::IsFormIDInUse(unsigned int aiFormID) const {
    return pChangesMap->HasChanges(aiFormID);
}

void BGSSaveLoadGame::SaveGameWarningFunction(const char *apText, char *aList) {
    History.AddNoteVarArgs(apText, aList);
}

namespace {

ExpiredCellMapEntry::ExpiredCellMapEntry() {
    iKey = 0;
    iValue = 0;
}

ExpiredCellMapEntry::~ExpiredCellMapEntry() {}

__int64 ExpiredCellMapEntry::QKey() const {
    return iKey;
}

int ExpiredCellMapEntry::QValue() const {
    return iValue;
}

void ExpiredCellMapEntry::Set(__int64 aiKey, int aiValue) {
    iKey = aiKey;
    iValue = aiValue;
}

void ExpiredCellMapEntry::SetValue(int aiValue) {
    iValue = aiValue;
}

}  // namespace

void BGSSaveLoadGame::PageUnloadedFormBuffers() const {}

void BGSSaveLoadGame::DisplayReferenceDebugText(TESObjectREFR *apSelectedReference, IDebugText *apDebugText) {}

void BGSSaveLoadGame::DisplayCellDebugText(TESObjectREFR *apSelectedReference, IDebugText *apDebugText) {}

void BGSSaveLoadGame::ClearSubBuffersForForm(TESForm *apForm) {
    QueuedSubBuffersMap.ClearQueuedSubBuffer(apForm);
}
