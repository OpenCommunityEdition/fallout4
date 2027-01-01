#include <string.h>
#include <windows.h>
#include "bscore/bsassert.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoremessage.h"
#include "bscore/bscoretypes.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsjobs.h"
#include "bssystemutilities/bsgamedatasystemutility.h"
#include "game/ai/playercharacter.h"
#include "game/savegame/bgssaveloadgame.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "shared/ai/actorvalue.h"
#include "shared/fileio/tes.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesdatahandler.local.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/xgamesetting.h"
#include "shared/pathfinding/navmeshinfo/navmeshinfomap.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/bgsaddonnode.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"

static BSSpinLock NextIDLock;
extern unsigned int iFormsLoaded;
namespace BGSMessageHandler { const char *QWarningFileName(WARNING_TYPES); }
#undef BS_FILE
#define BS_FILE "..\\Shared\\FileIO\\TESDataHandler.cpp"
extern BGSSaveLoadGame *pSaveLoadGame;
extern TES *tes;
extern __declspec(thread) MEM_CONTEXT etMemContextS;

#ifdef BETAVERSION
extern const char pcombined[5];
#endif

SettingT<INISettingCollection> sResourcePrefixList("sResourcePrefixList:Archive",
    "TEXTURES\\, MESHES\\, FACEGEN\\, INTERFACE\\ , MUSIC\\, SOUND\\, SCRIPTS\\, MAXHEIGHTS\\, VIS\\, GRASS\\, STRINGS\\, MATERIALS\\, LODSETTINGS\\, MISC\\, SHADERSFX\\, PROGRAMS\\");

SettingT<INISettingCollection> sDLCDefaultVoiceSuffix("sDLCDefaultVoiceSuffix:Archive", "en");
BGSDefaultObject CookingMenuCraftingLoopSound_DO("CraftingLoopSound_Cooking_DO", SNDR_ID, "Loop played while cooking a recipe.");
BGSDefaultObject ChemlabMenuCraftingLoopSound_DO("CraftingLoopSound_Chemlab_DO", SNDR_ID, "Loop played while cooking a recipe.");

BGSDefaultObject ExamineMenuCraftingLoopSound_DO("CraftingLoopSound_Examine_DO", SNDR_ID,
                                                 "Loop played while crafting a mod via the examine menu.");

BGSDefaultObject VendorKeywordLinkedRefFormList("VendorKeywordLinkedRefFormList", FLST_ID,
                                                "Formlist of keywords used to find a ref's vendor chests.");

SettingT<INISettingCollection> bDisableDuplicateReferenceCheck_G("bDisableDuplicateReferenceCheck:General", true);
SettingT<INISettingCollection> sLocalMasterPath("sLocalMasterPath:General", "Data\\");
SettingT<INISettingCollection> sLocalSavePath("sLocalSavePath:General", "Saves\\");
SettingT<INISettingCollection> bLoadTheMap("bCreate Maps Enable:General", false);
SettingT<INISettingCollection> sMasterMismatch("sMasterMismatchWarning:GeneralWarnings", "One of the files that \"%s\" is dependent on has changed since the last save.");
SettingT<INISettingCollection> sGMMismatch("sGeneralMasterMismatchWarning:GeneralWarnings", "One or more plugins could not find the correct versions of the master files they depend on. Errors may occur during load or game play. Check the \"Warnings.txt\" file for more information.\r\n");
SettingT<INISettingCollection> bFileSkipModelChecks("bFileSkipModelChecks:TestAllCells", false);
SettingT<INISettingCollection> bFileCheckModelCollision("bFileCheckModelCollision:TestAllCells", false);
SettingT<INISettingCollection> bFileGoneMessage("bFileGoneMessage:TestAllCells", true);
SettingT<INISettingCollection> bFileNeededMessage("bFileNeededMessage:TestAllCells", true);
SettingT<INISettingCollection> bFileTestLoad("bFileTestLoad:TestAllCells", false);
SettingT<INISettingCollection> bFileUnusedObject("bFileUnusedObject:TestAllCells", false);
SettingT<INISettingCollection> bFileSkipIconChecks("bFileSkipIconChecks:TestAllCells", false);
SettingT<INISettingCollection> bFileShowIcons("bFileShowIcons:TestAllCells", true);
SettingT<INISettingCollection> bFileShowTextures("bFileShowTextures:TestAllCells", true);
SettingT<GameSettingCollection> iUpdateESMVersion("iUpdateESMVersion", 0);

#ifdef BETAVERSION
SettingT<INISettingCollection> bAllowGameStartFromEditor("bAllowGameStartFromEditor:General", false);
#endif

SettingT<INISettingCollection> bSkipAnimationTextExport("bSkipAnimationTextExport:Animation", false);

namespace {

InitJL::InitJL(const BSFixedString &arName, TESDataHandler *apHandler) : BSJobs::JobList(arName, 1, 4, 2048, 8, false, 0, false),
               pHandler(apHandler) {}

void InitJL::Signal() {
    spInitJL->InsertSyncPoint(BSJobs::SYNC_SIGNAL);
}

void InitJL::Sync() {
    spInitJL->InsertSyncPoint(BSJobs::SYNC_SYNCHRONIZE);
}

void InitJL::CopyPhasesAndActions() {
    spInitJL->AddJob(DoCopyPhasesAndActions, 0, "CopyPhasesAndActions");
}

void InitJL::InitAV() {
    spInitJL->AddJob(DoInitAV, 0, "InitAV");
}

void InitJL::InitStoryNodes() {
    spInitJL->AddJob(DoInitStoryNodes, 0, "InitStoryNodes");
}

void InitJL::TemplateActorBC() {
    spInitJL->AddJob(DoTemplateActorBaseCopy, 0, "TemplateActorBC");
}

void InitJL::GetNVInfoMap() {
    if (tes->GetNavMeshInfoMap())
        spInitJL->AddJob(DoGetNVInfoMap, 0, "GetNVInfoMap");
}

void InitJL::ExtInit() {
    spInitJL->AddJob(DoExtInit, 0, "ExtInit");
}

void InitJL::IntInit() {
    spInitJL->AddJob(DoIntInit, 0, "IntInit");
}

void InitJL::DoInitAV(void *apBuffer) {
    ActorValue::InitializeActorValues();
}

void InitJL::DoTemplateActorBaseCopy(void *apBuffer) {
    spInitJL->pHandler->TemplateActorBaseCopy();
}

void InitJL::DoGetNVInfoMap(void *apBuffer) {
    tes->GetNavMeshInfoMap()->InitItem();
}

}  // namespace

void TESDataHandler::ClearFileList() {
    AutoMemContext memContext(MC_GAME_SYSTEM, true, BS_FILE, 787);
    TESFile::DeleteFileList(&listFiles);
}

bool TESDataHandler::LoadForm(TESForm *apForm, TESFile *apFile) {
    bool success = apForm->GetMaster();
    bool master = apForm->Load(apFile);
    if (!success)
        apForm->SetMaster(apFile->GetMaster());
    else
        apForm->SetMaster(true);
    if (apFile->GetActive())
        apForm->SetAltered(true);
    return master;
}

const char *TESDataHandler::GetFormName(unsigned char aeType) const {
    const char *name = 0;
    IFormFactory *pfactory = IFormFactory::GetFormFactory(aeType);
    if (pfactory)
        name = pfactory->GetFormName();
    return name;
}

void TESDataHandler::CloseAllTES(bool abForceClose) {
    BSSimpleList<TESFile *> *pList = GetFileList();
    if (pList) {
        do {
            TESFile *pfile = pList->GetItem();
            if (!pfile)
                break;
            pfile->CloseTES(abForceClose);
            if (abForceClose)
                pfile->ClearThreadSafeFiles();
            pList = pList->GetNext();
        } while (pList);
    }
}

void TESDataHandler::EnumReferencesCloseToPoint(const NiPoint3 &aPoint1, float afRadius1, const NiPoint3 &aPoint2, float afRadius2,
                                                bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData) {
    if (tes->GetInterior())
        TESObjectCELL::EnumReferencesCloseToPointFromInterior(tes->GetInterior(), aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc,
            aiEnumData);
    else if (tes->GetWorldSpace())
        tes->GetWorldSpace()->EnumReferencesCloseToPoint(aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData);
}

void TESDataHandler::EnumReferencesCloseToRef(TESObjectREFR *apRef, float afRadius1, const NiPoint3 &aPoint2, float afRadius2,
    bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData) {
    if (!apRef)
        return;
    TESObjectCELL *pint = apRef->GetParentCell();
    if (pint && !pint->GetInterior())
        pint = 0;
    TESWorldSpace *pworld = apRef->GetWorldSpace();
    if (pint) {
        TESObjectCELL::EnumReferencesCloseToPointFromInterior(pint, apRef->GetLocationOnReference(), afRadius1, aPoint2, afRadius2,
            apfnEnumFunc, aiEnumData);
    } else if (pworld)
        pworld->EnumReferencesCloseToPoint(apRef->GetLocationOnReference(), afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData);
}

unsigned char TESDataHandler::NotUniqueID(const char *newID) {
    unsigned __int64 iTestIDLen = BSstrlen(newID) + 1;
    MemoryManager::AutoScrapBuffer buff(iTestIDLen, 8);
    const char *pTestID = static_cast<const char *>(buff.QPtr());
    BSstrcpy(const_cast<char *>(pTestID), iTestIDLen, newID);
    TESForm *pForm = TESForm::GetFormByEditorID(pTestID);
    unsigned char uiValue = pForm ? pForm->GetFormTypeAsChar() : 0;
    return uiValue;
}

BGSAddonNode *TESDataHandler::GetAddonNode(unsigned int aiIndex) {
    if (aiIndex >= arrayAddonNodes.GetSize())
        return 0;
    return arrayAddonNodes.GetAt(aiIndex);
}

TESForm *TESDataHandler::GetFormOfTypeAtIndex(unsigned char aeType, unsigned int uiIndex) {
    if (uiIndex < pFormArrayA[aeType].QSize())
        return pFormArrayA[aeType][uiIndex];
    return 0;
}

unsigned int TESDataHandler::GetIndexOfTypeForm(unsigned char aeType, const TESForm *apForm) {
    BSTArray<TESForm *> *array = &pFormArrayA[aeType];
    unsigned int found = 0xFFFFFFFF;
    unsigned int count = array->QSize();
    for (unsigned int index = 0; index < count; ++index) {
        if (found != 0xFFFFFFFF)
            break;
        if ((&array->GetFirst())[index] == apForm)
            found = index;
    }
    return found;
}

bool TESDataHandler::IsIndexValidForType(unsigned char aeType, unsigned int uiIndex) {
    return uiIndex < pFormArrayA[aeType].QSize();
}

unsigned int TESDataHandler::GetSizeOfFormList(unsigned char aeType) {
    return pFormArrayA[aeType].QSize();
}

namespace {

int SortScriptArray(TESForm *apFormID1, TESForm *apFormID2) {
    int i_stricmp = _stricmp(apFormID1->GetFormEditorID(), apFormID2->GetFormEditorID());
    if (i_stricmp > 0)
        return 1;
    return i_stricmp >= 0 ? 0 : -1;
}

}  // namespace

void TESDataHandler::SortScriptList() {}

unsigned int TESDataHandler::GetInteriorCellCount() const {
    return arrayInteriorCells.GetEffectiveSize();
}

TESObjectCELL *TESDataHandler::GetInteriorCellByIndex(unsigned int aiIndex) {
    arrayInteriorCells.Compact();
    return arrayInteriorCells.QBase()[aiIndex];
}

TESObjectCELL *TESDataHandler::GetCellFromCellCoord(int aiX, int aiY, TESWorldSpace *apWorldSpace, bool abCreateCell) {
    TESObjectCELL *pCell;
    if (apWorldSpace) {
        pCell = apWorldSpace->GetCellFromKey(TESWorldSpace::GetKeyForCellCoord(aiX, aiY & 0xFFFF));
        if (pCell)
            return pCell;
        if (!bSaveLoad && abCreateCell) {
            pCell = NewCell("", aiX, aiY, apWorldSpace);
            return pCell;
        }
    }
    return 0;
}

void TESDataHandler::RegenFileListIndexTables() {
    BSSimpleList<TESFile *> *pList = GetFileList();
    for (BSSimpleList<TESFile *> *entry = pList; entry; entry = entry->GetNext()) {
        if (entry->IsEmpty())
            break;
        entry->GetItem()->GenIndexTable(pList, false);
    }
}

void TESDataHandler::CreateThreadSafeFiles() {
    AutoMemContext memContext(MC_GAME_MASTERFILE, true, BS_FILE, 3517);
    for (BSSimpleList<TESFile *> *pSimpleList = &listFiles; pSimpleList; pSimpleList = pSimpleList->GetNext()) {
        if (!pSimpleList->GetNext() && !pSimpleList->GetItem())
            break;
        TESFile *const pItem = pSimpleList->GetItem();
        if (pItem->GetChecked())
            pItem->GetThreadSafeFile(0x4000);
    }
}

TESFile *TESDataHandler::GetListFile(const char *pname) {
    BSSimpleList<TESFile *> *pList;
    TESFile *pfile;
    int iValue;
    pList = GetFileList();
    if (pname) {
        for (; pList && (pfile = pList->GetItem(), pfile != 0); pList = pList->GetNext()) {
            iValue = BSstricmp(pname, pfile->GetFilename());
            if (!iValue)
                return pfile;
        }
    }
    return 0;
}

void TESDataHandler::UpdateCachedFiles() {}

int TESDataHandler::CountCheckedFiles(COUNT_TYPE type) {
    int count = 0;
    for (BSSimpleList<TESFile *> *pList = GetFileList(); pList; pList = pList->GetNext()) {
        TESFile *pfile = pList->GetItem();
        if (!pfile)
            break;
        switch (type) {
        case COUNT_ALL:
            if (pfile->GetChecked())
                ++count;
            break;
        case COUNT_MASTERS:
            if (pfile->GetMaster() && pfile->GetChecked())
                ++count;
            break;
        case COUNT_PLUGINS:
            if (!pfile->GetMaster() && pfile->GetChecked())
                ++count;
            break;
        case COUNT_ACTIVE:
            if (!pfile->GetMaster() && pfile->GetActive())
                ++count;
            break;
        }
    }
    return count;
}

bool TESDataHandler::CheckModsLoaded(bool abEverModded) {
    bool bmodded = false;

    if (abEverModded)
        bmodded = pPlayer && pPlayer->QEverModded();

    if (!bmodded) {
        CompiledFileCollection.ForEachFile([&](TESFile *apFile) -> BSContainer::ForEachResult {
            if (apFile && apFile->IsCompiledFile() && apFile->GetCompileIndex() && !BSGameDataSystemUtility::IsDLCMasterOrCCFile(apFile->GetFilename()))
                bmodded = true;
            return bmodded ? BSContainer::Stop : BSContainer::Continue;
        });
    }
    return bmodded;
}

namespace {

BSContainer::ForEachResult ObstacleAdder::operator()(TESObjectCELL &arCell) const {
    arCell.AddObstaclesAndDoors();
    return BSContainer::Continue;
}

BSContainer::ForEachResult ObstacleRemover::operator()(TESObjectCELL &arCell) const {
    arCell.RemoveObstaclesAndDoors();
    return BSContainer::Continue;
}

}  // namespace

#ifdef BETAVERSION
void TESDataHandler::SetDeferredHotLoadPluginName(const char *apPluginName) {
    strcpy_s(cDeferredHotLoadPluginName, 260, apPluginName);
}

void TESDataHandler::UpdateDeferredHotLoading() {
    if (cDeferredHotLoadPluginName[0] != 0) {
        HotLoadPlugin(cDeferredHotLoadPluginName);
        cDeferredHotLoadPluginName[0] = 0;
    }
}
#endif

SettingT<INISettingCollection> bKeepPlugin("bKeepPluginWhenMerging:General", false);

TESForm *TESDataHandler::CreateFormOfType(ENUM_FORM_ID aType) {
    AutoMemContext tempMemContext82(MC_GAME_FORMS, false, __FILE__, __LINE__);
    TESForm *presult = 0;
    IFormFactory *pfactory = IFormFactory::GetFormFactory(aType);
    if (pfactory)
        presult = pfactory->Create();
    return presult;
}

void TESDataHandler::SetActiveFile(TESFile *pFile) {
    pActiveFile = pFile;
}

void TESDataHandler::RemoveIDFromDataHandler(unsigned int aiID) {
    if (aiID && (aiID & 0xFF000000) == 0xFF000000 && !bDontRemoveIDs && aiID < iNextID && (aiID & 0xFFFFFF) > 2047) {
        BSAutoLock<BSSpinLock> lock(NextIDLock);
        ReleasedFormIDArray.Add(aiID);
    }
}

bool TESDataHandler::IsFormIDInUse(unsigned int aiFormID) {
    return TESForm::GetFormByNumericID(aiFormID) || pSaveLoadGame->IsFormIDInUse(aiFormID) || TESForm::IsUnloadedFormID(aiFormID);
}

void TESDataHandler::AdvanceNextID() {
    ++iNextID;
    if ((iNextID & 0xFFFFFF) >= 0x3FFFFF)
        iNextID = (iNextID & ~0xFFFFFF) + 2048;
}

bool TESDataHandler::IsFormIDCreated(unsigned int aiFormID) {
    return aiFormID >= 0xFF000000;
}

void TESDataHandler::DataError(DAT_ERROR error) {
    if (error != DAT_ERROR_UNKNOWN_FORM)
        BSWARNING(WARN_DEFAULT, "internal error");
    else
        BSWARNING(WARN_MASTERFILE, "unrecognized form\r\nLook in the %s file for more info.\r\n",
            BGSMessageHandler::QWarningFileName(WARN_MASTERFILE));
}

namespace {

BSContainer::ForEachResult FormAdder::operator()(TESForm *apForm) {
    TESDataHandler::QInstance().AddFormToDataHandler(apForm);
    return BSContainer::Continue;
}

#ifdef BETAVERSION
SettingT<INISettingCollection> iMinGeomTriCount("iMinGeomTriCount:TestAllCells", 40);

SettingT<INISettingCollection> iMinColTriCount("iMinColTriCount:TestAllCells", 40);

bool NotCombined(const char *apFileName) {
    return strncmp(apFileName, pcombined, 4) != 0;
}
#endif

}  // namespace

#ifdef BETAVERSION
void TESDataHandler::OutputModelSizeList() {}
#endif

void TESDataHandler::RemoveDuplicateReferences() {}

BarterFindFunctor::BarterFindFunctor(TESObjectREFR &arRef) : rRef(arRef), bFound(false),
                                     hOriginalRef(BSUntypedPointerHandle<21, 5>::hNull) {}

bool BarterFindFunctor::QFound() const {
    return bFound;
}

void TESDataHandler::ClearBarterContainer() {
    AutoMemContext memContext(MC_GAME_INVENTORY, true, BS_FILE, 11343);
    if (spBarterContainer) {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(spBarterContainer->GetHandle());
        spBarterContainer = 0;
    }
}

bool TESDataHandler::GetGameSettingsLoaded() const {
    return ucGameSettingsLoadState == 2;
}

namespace {

int SortGlobArray(TESForm *apFormID1, TESForm *apFormID2) {
    int i_stricmp = _stricmp(apFormID1->GetFormEditorID(), apFormID2->GetFormEditorID());
    if (i_stricmp > 0)
        return 1;
    return i_stricmp >= 0 ? 0 : -1;
}

}  // namespace

void TESDataHandler::ClearLoadedFormCount() {
    iFormsLoaded = 0;
}
