#include "bscore/bscoretypes.h"
#include "bscore/bstscraphashmap.h"
#include "bsdevices/bsinputenablemanager.h"
#include "game/savegame/bgsreconstructformsinallfilesmap.h"
#include "game/savegame/bgssaveloadfile.h"
#include "game/savegame/bgssaveloadglobaldata.h"
#include "game/savegame/bgssaveloadglobaldata.local.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadstoragewrappers.h"
#include "game/script/bgsgamevm.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/tesglobal.h"

void SaveGameWarning(const char *, ...);

bool BGSSaveLoadGlobalData::SaveGlobalData(unsigned int auiGlobalDataType, BGSSaveLoadFile *apSaveGameBuffer) {
    SaveStorageWrapper kSaveStorageWrapper(*apSaveGameBuffer);
    if (auiGlobalDataType != 9) {
        if (auiGlobalDataType != 1001) {
            SaveGameWarning("Unknown global data type %u in SaveGlobalData()", auiGlobalDataType);
            return false;
        }
        GameVM::QInstance().SaveGame(kSaveStorageWrapper);
        return true;
    }
    return BSInputEnableManager::QInstance().SaveGame(kSaveStorageWrapper);
}

void BGSSaveLoadGlobalData::RevertGlobalDataRange(unsigned int auiStart, unsigned int auiEnd, bool abFullRevert) {
    BGSLoadGameBuffer kLoadGameBuffer;
    for (unsigned int i = auiStart; i < auiEnd; ++i)
        RevertGlobalData(i, &kLoadGameBuffer, abFullRevert);
}

namespace {

SaveGlobalsFunctor::SaveGlobalsFunctor(BGSSaveGameBuffer *apSave) : apSaveGameBuffer(apSave), uiSaveGameCount(0) {}

AddToGlobalsMapFunctor::AddToGlobalsMapFunctor(BSTScrapHashMap<TESGlobal *, bool> &arGlobalsMap) : rGlobalsMap(arGlobalsMap) {}

RevertGlobalsFunctor::RevertGlobalsFunctor(BGSReconstructFormsInAllFilesMap &arReconstructForms) : rReconstructForms(arReconstructForms) {}

BSContainer::ForEachResult RevertGlobalsFunctor::operator()(TESForm *apForm) {
    rReconstructForms.AddForm(apForm, 0);
    return BSContainer::Continue;
}

}  // namespace
