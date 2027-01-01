#include "bsmain/xinisetting.h"
#include "shared/fileio/tesfile.h"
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

bool TESModel::IsModelChunk(CHUNK_ID aChunk) {
    return aChunk == MODD_ID || aChunk == MOSD_ID || aChunk == MODL_ID || aChunk == MODT_ID;
}

void TESModel::LoadModelChildDataChunk(TESModel *apModel, TESFile *apFile) {
    if (apModel)
        LoadModelChildDataChunkIntoArrays(apModel->pTexturesA, apModel->uiNumTextures, apModel->uiNumTexturesSRGB, apModel->pAddonsA,
            apModel->uiNumAddons, apModel->pMaterialsA, apModel->NumMaterials, apFile);
}
