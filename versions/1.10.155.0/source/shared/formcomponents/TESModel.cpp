#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesmodel.h"

SettingT<INISettingCollection> bWarnOnMissingFileEntry("bWarnOnMissingFileEntry:General", false);
SettingT<INISettingCollection> bUseOptimizedTextureLoading("bUseOptimizedTextureLoading:General", true);

TESModel::TESModel() {
    TESModel::InitializeDataComponent();
}

TESModel::~TESModel() {
    TESModel::ClearDataComponent();
}

void TESModel::SetModel(const char *apModel) {
    AutoMemContext tempMemContext46(MC_GAME_FORMS, false, __FILE__, __LINE__);
    cModel << apModel;
}

bool TESModel::IsModelChunk(CHUNK_ID aChunk) {
    return aChunk == MODD_ID || aChunk == MOSD_ID || aChunk == MODL_ID || aChunk == MODT_ID;
}

void TESModel::LoadModelChildDataChunk(TESModel *apModel, TESFile *apFile) {
    if (apModel)
        LoadModelChildDataChunkIntoArrays(apModel->pTexturesA, apModel->uiNumTextures, apModel->uiNumTexturesSRGB, apModel->pAddonsA,
            apModel->uiNumAddons, apModel->pMaterialsA, apModel->NumMaterials, apFile);
}

void TESModel::CopyComponent(BaseFormComponent *apCopyFC) {
    TESModel *pcopy = dynamic_cast<TESModel *>(apCopyFC);
    if (pcopy)
        SetModel(pcopy->GetModel());
}
