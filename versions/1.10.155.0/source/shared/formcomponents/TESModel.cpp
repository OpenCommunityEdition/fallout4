#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceid.h"
#include "bssystem/bsfixedstring.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesmodel.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\FormComponents\\TESModel.cpp"

SettingT<INISettingCollection> bWarnOnMissingFileEntry("bWarnOnMissingFileEntry:General", false);
SettingT<INISettingCollection> bUseOptimizedTextureLoading("bUseOptimizedTextureLoading:General", true);

TESModel::TESModel() {
    TESModel::InitializeDataComponent();
}

void TESModel::InitializeDataComponent() {
    AutoMemContext tempMemContext(MC_GAME_FORMS, true, BS_FILE, 73);
    cModel = BSFixedString::QEmptyString();
    pTexturesA = 0;
    pAddonsA = 0;
    pMaterialsA = 0;
    uiNumTextures = 0;
    uiNumTexturesSRGB = 0;
    uiNumAddons = 0;
    NumMaterials = 0;
    cFlags = 0;
}

TESModel::~TESModel() {
    TESModel::ClearDataComponent();
}

void TESModel::ClearDataComponent() {
    AutoMemContext tempMemContext(MC_GAME_FORMS, true, BS_FILE, 104);
    BSResource::ID *a = pTexturesA;
    MemoryManager::Instance().Deallocate(a);
    unsigned int *b = pAddonsA;
    pTexturesA = 0;
    uiNumTextures = 0;
    uiNumTexturesSRGB = 0;
    delete[] b;
    BSResource::ID *c = pMaterialsA;
    pAddonsA = 0;
    uiNumAddons = 0;
    MemoryManager::Instance().Deallocate(c);
    pMaterialsA = 0;
    NumMaterials = 0;
}

void TESModel::SetModel(const char *apModel) {
    AutoMemContext tempMemContext46(MC_GAME_FORMS, false, __FILE__, __LINE__);
    cModel << apModel;
}

void TESModel::GetDistantModelName(char *apModelName, TESForm *apForm) {
    if (apForm) {
        TESModel *pModel = dynamic_cast<TESModel *>(apForm);
        if (pModel)
            pModel->GetDistantModelName(apModelName);
    }
}

bool TESModel::IsModelChunk(CHUNK_ID aChunk) {
    return aChunk == MODD_ID || aChunk == MOSD_ID || aChunk == MODL_ID || aChunk == MODT_ID;
}

void TESModel::LoadModelChunk(TESModel *apModel, TESFile *apFile) {
    if (!apFile)
        return;
    if (!apModel)
        return;
    switch (apFile->GetTESChunk()) {
    case MODD_ID:
    case MOSD_ID: {
        unsigned char flags;
        apFile->GetChunkData(&flags, 1);
        apModel->SetFlags(flags);
        break;
    }
    case MODL_ID:
    case PNAM_ID: {
        MemoryManager::AutoScrapBuffer buff(apFile->GetChunkSize(), 8);
        char *pmessage = static_cast<char *>(buff.QPtr());
        apFile->GetChunkData(pmessage);
        apModel->SetModel(pmessage);
        break;
    }
    case MODT_ID:
        LoadModelChildDataChunk(apModel, apFile);
        break;
    }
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
