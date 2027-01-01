#include <float.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/tesmodel.h"
#ifdef BETAVERSION
#include "sdk/jsoncpp/include/json/json.h"
#endif

#undef BS_FILE
#define BS_FILE "..\\Shared\\FormComponents\\BGSModelMaterialSwap.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

SettingT<INISettingCollection> bRenamePropertiesOnMaterialSwap("bRenamePropertiesOnMaterialSwap:General", false);

BGSModelMaterialSwap::BGSModelMaterialSwap() {
    TESModel::InitializeDataComponent();
    pSwapForm = 0;
    fColorRemappingIndex = FLT_MAX;
}

void BGSModelMaterialSwap::InitializeDataComponent() {
    TESModel::InitializeDataComponent();
    pSwapForm = 0;
    fColorRemappingIndex = FLT_MAX;
}

void BGSModelMaterialSwap::LoadColorRemappingIndexChunk(BGSModelMaterialSwap *apModel, TESFile *apFile) {
    AutoMemContext memContext(MC_GAME_FORMS, true, BS_FILE, 153);
    if (apFile && apModel)
        apFile->GetChunkData(&apModel->fColorRemappingIndex, 4);
}

void BGSModelMaterialSwap::CopyComponent(BaseFormComponent *apCopyFC) {
    AutoMemContext memContext(MC_GAME_FORMS, true, BS_FILE, 178);
    TESModel::CopyComponent(apCopyFC);
    BGSModelMaterialSwap *pModelMaterialSwap = dynamic_cast<BGSModelMaterialSwap *>(apCopyFC);
    if (pModelMaterialSwap)
        fColorRemappingIndex = pModelMaterialSwap->fColorRemappingIndex;
}

void BGSModelMaterialSwap::SwapMaterials(NiAVObject *ap3D) const {
    if (ap3D && (pSwapForm || FLT_MAX > fColorRemappingIndex))
        Apply(ap3D, pSwapForm, fColorRemappingIndex, FLT_MAX, 0);
}

namespace BGSModelMaterialSwapJSON {

#ifdef BETAVERSION
void ApplyValues(BGSModelMaterialSwap *apSwap, const Json::Value &arRoot) {}

void CollectValues(const BGSModelMaterialSwap *apSwap, Json::Value &arRoot) {}

void CollectMetaData(Json::Value &arRoot) {}
#endif

}  // namespace BGSModelMaterialSwapJSON
