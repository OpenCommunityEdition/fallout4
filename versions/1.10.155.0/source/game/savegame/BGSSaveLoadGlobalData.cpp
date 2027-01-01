#include "bscore/bstscraphashmap.h"
#include "game/savegame/bgsreconstructformsinallfilesmap.h"
#include "game/savegame/bgssaveloadglobaldata.local.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/tesforms/gameplay/tesglobal.h"

namespace {

SaveGlobalsFunctor::SaveGlobalsFunctor(BGSSaveGameBuffer *apSave) : apSaveGameBuffer(apSave), uiSaveGameCount(0) {}

AddToGlobalsMapFunctor::AddToGlobalsMapFunctor(BSTScrapHashMap<TESGlobal *, bool> &arGlobalsMap) : rGlobalsMap(arGlobalsMap) {}

RevertGlobalsFunctor::RevertGlobalsFunctor(BGSReconstructFormsInAllFilesMap &arReconstructForms) : rReconstructForms(arReconstructForms) {}

}  // namespace
