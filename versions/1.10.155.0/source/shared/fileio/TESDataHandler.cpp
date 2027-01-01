#include <windows.h>
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsjobs.h"
#include "game/savegame/bgssaveloadgame.h"
#include "shared/ai/actorvalue.h"
#include "shared/fileio/tes.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesdatahandler.local.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/pathfinding/navmeshinfo/navmeshinfomap.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern unsigned int iFormsLoaded;
extern MEM_CONTEXT etMemContextS;
extern BGSSaveLoadGame *pSaveLoadGame;
extern TES *tes;

SettingT<INISettingCollection> sResourcePrefixList("sResourcePrefixList:Archive",
    "TEXTURES\\, MESHES\\, FACEGEN\\, INTERFACE\\ , MUSIC\\, SOUND\\, SCRIPTS\\, MAXHEIGHTS\\, VIS\\, GRASS\\, STRINGS\\, MATERIALS\\, LODSETTINGS\\, MISC\\, SHADERSFX\\, PROGRAMS\\");

SettingT<INISettingCollection> sDLCDefaultVoiceSuffix("sDLCDefaultVoiceSuffix:Archive", "en");
SettingT<INISettingCollection> bDisableDuplicateReferenceCheck_G("bDisableDuplicateReferenceCheck:General", true);
SettingT<INISettingCollection> sLocalMasterPath("sLocalMasterPath:General", "Data\\");
SettingT<INISettingCollection> sLocalSavePath("sLocalSavePath:General", "Saves\\");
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
    AutoMemContext memContext(MC_GAME_SYSTEM, true, __FILE__, __LINE__);
    TESFile::DeleteFileList(&listFiles);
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

void TESDataHandler::UpdateCachedFiles() {}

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

void TESDataHandler::SetActiveFile(TESFile *pFile) {
    pActiveFile = pFile;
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

void TESDataHandler::DataError(DAT_ERROR error) {}

namespace {

BSContainer::ForEachResult FormAdder::operator()(TESForm *apForm) {
    TESDataHandler::QInstance().AddFormToDataHandler(apForm);
    return BSContainer::Continue;
}

}  // namespace

void TESDataHandler::RemoveDuplicateReferences() {}

BarterFindFunctor::BarterFindFunctor(TESObjectREFR &arRef) : rRef(arRef), bFound(false),
                                     hOriginalRef(BSUntypedPointerHandle<21, 5>::hNull) {}

bool BarterFindFunctor::QFound() const {
    return bFound;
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
