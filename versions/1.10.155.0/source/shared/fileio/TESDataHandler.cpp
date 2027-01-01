#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsjobs.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesdatahandler.local.h"
#include "shared/fileio/tesfile.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern unsigned int iFormsLoaded;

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

void InitJL::Signal() {
    spInitJL->InsertSyncPoint(BSJobs::SYNC_SIGNAL);
}

void InitJL::Sync() {
    spInitJL->InsertSyncPoint(BSJobs::SYNC_SYNCHRONIZE);
}

}  // namespace

bool TESDataHandler::IsIndexValidForType(unsigned char aeType, unsigned int uiIndex) {
    return uiIndex < pFormArrayA[aeType].QSize();
}

void TESDataHandler::UpdateCachedFiles() {}

void TESDataHandler::SetActiveFile(TESFile *pFile) {
    pActiveFile = pFile;
}

void TESDataHandler::AdvanceNextID() {
    ++iNextID;
    if ((iNextID &0xFFFFFF) >= 0x3FFFFF)
        iNextID = (iNextID & ~0xFFFFFF) + 2048;
}

void TESDataHandler::DataError(DAT_ERROR error) {}

void TESDataHandler::RemoveDuplicateReferences() {}

BarterFindFunctor::BarterFindFunctor(TESObjectREFR &arRef) : rRef(arRef), bFound(false), hOriginalRef(BSUntypedPointerHandle<21, 5>::hNull) {}

bool BarterFindFunctor::QFound() const {
    return bFound;
}

bool TESDataHandler::GetGameSettingsLoaded() const {
    return ucGameSettingsLoadState == 2;
}

void TESDataHandler::ClearLoadedFormCount() {
    iFormsLoaded = 0;
}
