#include <float.h>
#include "bscore/bsassert.h"
#include "bscore/memorycontexttracker.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgssceneinfo.h"
#include "shared/misc/bgstextureusemap.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\Misc\\BGSSceneInfo.cpp"
extern TES *tes;
namespace { struct TextureTrack { static NiTMap<NiTexture *, bool> &QTextureTracker(); }; }
bool BGSSceneInfo::bAggregateInstances = true;
bool BGSSceneInfo::bIncludeAddons = true;
NiTMap<NiTexture *, bool> *BGSSceneInfo::pTextureIgnoreMap = nullptr;
NiTMap<BSGeometry *, bool> *BGSSceneInfo::pGeometryIgnoreMap = nullptr;
NiTMap<BSPointerHandle<TESObjectREFR>, bool> *BGSSceneInfo::pReferenceIgnoreMap = nullptr;

BSSimpleList<BGSSceneInfo *> BGSSceneInfo::CellInfoList;

BSSimpleList<BGSSceneInfo *> BGSSceneInfo::CellChildInfoList;

namespace {

NiTMap<NiTexture *, bool> &TextureTrack::QTextureTracker() {
    AutoMemContext tempMemContext(MC_GAME_SYSTEM, true, BS_FILE, 63);
    static NiTMap<NiTexture *, bool> TextureTracker;
    return TextureTracker;
}

}  // namespace

void BGSSceneInfoMapManager::KillSDM() {
    TextureTrack::QTextureTracker().RemoveAll();
}

BSSimpleList<unsigned int> BGSSceneInfo::Animated3DList;

BSTArray<SCENE_INFO_DATA_STRUCT> BGSSceneInfo::SceneDataAddonNodes;

SettingT<INISettingCollection> uRefCountBudgetCap("uRefCount:BudgetCaps", 700u);

SettingT<INISettingCollection> uActorRefCountBudgetCap("uActorRefCount:BudgetCaps", 20u);

SettingT<INISettingCollection> uActiveRefCountBudgetCap("uActiveRefCount:BudgetCaps", 100u);

SettingT<INISettingCollection> uAnimatedObjectsCountBudgetCap("uAnimatedObjectsCount:BudgetCaps", 50u);

SettingT<INISettingCollection> uParticlesCountBudgetCap("uParticlesCount:BudgetCaps", 5000u);

SettingT<INISettingCollection> uEmittersCountBudgetCap("uEmittersCount:BudgetCaps", 50u);

SettingT<INISettingCollection> uGeometryCountBudgetCap("uGeometryCount:BudgetCaps", 1000u);

SettingT<INISettingCollection> uTriangleCountBudgetCap("uTriangleCount:BudgetCaps", 100000u);

SettingT<INISettingCollection> uWaterCountBudgetCap("uWaterCount:BudgetCaps", 10u);

SettingT<INISettingCollection> uGeometryMemoryBudgetCap("uGeometryMemory:BudgetCaps", 5242880u);

SettingT<INISettingCollection> uTextureMemoryBudgetCap("uTextureMemory:BudgetCaps", 20971520u);

SettingT<INISettingCollection> uWaterMemoryBudgetCap("uWaterMemory:BudgetCaps", 5242880u);

SettingT<INISettingCollection> uLightCountBudgetCap("uLightCount:BudgetCaps", 10u);

SettingT<INISettingCollection> uLightExcessGeometryBudgetCap("uLightExcessGeometry:BudgetCaps", 100u);

SettingT<INISettingCollection> uDecalCountBudgetCap("uDecalCount:BudgetCaps", 500u);

SettingT<INISettingCollection> uHavokTriCountBudgetCap("uHavokTriCount:BudgetCaps", 5000u);

SettingT<INISettingCollection> uMaterialBudgetCap("uMaterialCount:BudgetCaps", 5000u);

SettingT<INISettingCollection> uRefCountBudgetCapInterior("uRefCountInterior:BudgetCaps", 1000u);

SettingT<INISettingCollection> uActorRefCountBudgetCapInterior("uActorRefCountInterior:BudgetCaps", 20u);

SettingT<INISettingCollection> uActiveRefCountBudgetCapInterior("uActiveRefCountInterior:BudgetCaps", 100u);

SettingT<INISettingCollection> uAnimatedObjectsCountBudgetCapInterior("uAnimatedObjectsCountInterior:BudgetCaps", 50u);

SettingT<INISettingCollection> uParticlesCountBudgetCapInterior("uParticlesCountInterior:BudgetCaps", 5000u);

SettingT<INISettingCollection> uEmittersCountBudgetCapInterior("uEmittersCountInterior:BudgetCaps", 50u);

SettingT<INISettingCollection> uGeometryCountBudgetCapInterior("uGeometryCountInterior:BudgetCaps", 1000u);

SettingT<INISettingCollection> uTriangleCountBudgetCapInterior("uTriangleCountInterior:BudgetCaps", 100000u);

SettingT<INISettingCollection> uWaterCountBudgetCapInterior("uWaterCountInterior:BudgetCaps", 10u);

SettingT<INISettingCollection> uGeometryMemoryBudgetCapInterior("uGeometryMemoryInterior:BudgetCaps", 10485760u);

SettingT<INISettingCollection> uTextureMemoryBudgetCapInterior("uTextureMemoryInterior:BudgetCaps", 104857600u);

SettingT<INISettingCollection> uWaterMemoryBudgetCapInterior("uWaterMemoryInterior:BudgetCaps", 10485760u);

SettingT<INISettingCollection> uLightCountBudgetCapInterior("uLightCountInterior:BudgetCaps", 10u);

SettingT<INISettingCollection> uLightExcessGeometryBudgetCapInterior("uLightExcessGeometryInterior:BudgetCaps", 5u);

SettingT<INISettingCollection> uDecalCountBudgetCapInterior("uDecalCountInterior:BudgetCaps", 500u);

SettingT<INISettingCollection> uHavokTriCountBudgetCapInterior("uHavokTriCountInterior:BudgetCaps", 5000u);

SettingT<INISettingCollection> uMaterialBudgetCapInterior("uMaterialCount:BudgetCaps", 5000u);

SettingT<INISettingCollection> fMsRefCountBudgetCap("fMsRefCount:BudgetCaps", 0.021f);

SettingT<INISettingCollection> fMsActorRefCountBudgetCap("fMsActorRefCount:BudgetCaps", 0.245f);

SettingT<INISettingCollection> fMsActiveRefCountBudgetCap("fMsActiveRefCount:BudgetCaps", 0.05f);

SettingT<INISettingCollection> fMsAnimatedObjectsCountBudgetCap("fMsAnimatedObjectsCount:BudgetCaps", 0.05f);

SettingT<INISettingCollection> fMsParticlesCountBudgetCap("fMsParticlesCount:BudgetCaps", 0.001f);

SettingT<INISettingCollection> fMsEmittersCountBudgetCap("fMsEmittersCount:BudgetCaps", 0.01f);

SettingT<INISettingCollection> fMsGeometryCountBudgetCap("fMsGeometryCount:BudgetCaps", 0.01f);

SettingT<INISettingCollection> fMsTriangleCountBudgetCap("fMsTriangleCount:BudgetCaps", 0.0001f);

SettingT<INISettingCollection> fMsWaterCountBudgetCap("fMsWaterCount:BudgetCaps", 0.1f);

SettingT<INISettingCollection> fMsLightExcessGeometryBudgetCap("fMsLightExcessGeometry:BudgetCaps", 0.01f);

SettingT<INISettingCollection> fMsLightCountBudgetCap("fMsLightCount:BudgetCaps", 0.01f);

SettingT<INISettingCollection> fMsDecalCountBudgetCap("fMsDecalCount:BudgetCaps", 0.001f);

SettingT<INISettingCollection> fMsHavokTriCountBudgetCap("fMsHavokTriCount:BudgetCaps", 0.001f);

SettingT<INISettingCollection> fMaxMsUsagePerFrame("fMaxMsUsagePerFrame:BudgetCaps", 28.0f);

SettingT<INISettingCollection> uLoadedAreaNonActorMemoryBudgetCap("uLoadedAreaNonActorMemoryBudgetCap:BudgetCaps", 185597952u);

SettingT<INISettingCollection> uWastelandLODBudgetAdjustment("uWastelandLODBudgetAdjustment:BudgetCaps", 20971520u);

SettingT<INISettingCollection> uCityLODBudgetAdjustment("uCityLODBudgetAdjustment:BudgetCaps", 5242880u);

SettingT<INISettingCollection> uActorMemoryBudgetCap("uActorMemoryBudgetCap:BudgetCaps", 10485760u);

SCENE_INFO_INFO pSceneInfoInfo[SID_COUNT] = {
    {"References", &uRefCountBudgetCap, &uRefCountBudgetCapInterior, &fMsRefCountBudgetCap, false, true},
    {"Actors", &uActorRefCountBudgetCap, &uActorRefCountBudgetCapInterior, &fMsActorRefCountBudgetCap, false, true},
    {"Active Objects", &uActiveRefCountBudgetCap, &uActiveRefCountBudgetCapInterior, &fMsActiveRefCountBudgetCap, false, true},
    {"Unique Anims", &uAnimatedObjectsCountBudgetCap, &uAnimatedObjectsCountBudgetCapInterior, &fMsAnimatedObjectsCountBudgetCap, false, true},
    {"Particles", &uParticlesCountBudgetCap, &uParticlesCountBudgetCapInterior, &fMsParticlesCountBudgetCap, false, true},
    {"Emitters", &uEmittersCountBudgetCap, &uEmittersCountBudgetCapInterior, &fMsEmittersCountBudgetCap, false, true},
    {"Geometry Objects", &uGeometryCountBudgetCap, &uGeometryCountBudgetCapInterior, &fMsGeometryCountBudgetCap, false, true},
    {"Triangles", &uTriangleCountBudgetCap, &uTriangleCountBudgetCapInterior, &fMsTriangleCountBudgetCap, false, true},
    {"Water Objects", &uWaterCountBudgetCap, &uWaterCountBudgetCapInterior, &fMsWaterCountBudgetCap, false, true},
    {"Geometry Memory", &uGeometryMemoryBudgetCap, &uGeometryMemoryBudgetCapInterior, nullptr, true, false},
    {"Texture Memory", &uTextureMemoryBudgetCap, &uTextureMemoryBudgetCapInterior, nullptr, true, false},
    {"Water Memory", &uWaterMemoryBudgetCap, &uWaterMemoryBudgetCapInterior, nullptr, true, false},
    {"Lights", &uLightCountBudgetCap, &uLightCountBudgetCapInterior, &fMsLightCountBudgetCap, false, true},
    {"Lights w/Excess Geom", &uLightExcessGeometryBudgetCap, &uLightExcessGeometryBudgetCapInterior, &fMsLightExcessGeometryBudgetCap, false, true},
    {"Decal Count", &uDecalCountBudgetCap, &uDecalCountBudgetCapInterior, &fMsDecalCountBudgetCap, false, true},
    {"Havok Tri Count", &uHavokTriCountBudgetCap, &uHavokTriCountBudgetCapInterior, &fMsHavokTriCountBudgetCap, false, true},
    {"Materials", &uMaterialBudgetCap, &uMaterialBudgetCapInterior, nullptr, false, false},
};

BGSSceneInfo::BGSSceneInfo() {
    pAssociatedForm = nullptr;
}

BGSSceneInfo::~BGSSceneInfo() {}

unsigned int BGSSceneInfo::GetSceneData(SCENE_INFO_DATA aeIndex) {
    if (aeIndex >= 0 && aeIndex < SID_COUNT)
        return SceneData.pData[aeIndex];
    return 0;
}

float BGSSceneInfo::GetSceneDataPercent(SCENE_INFO_DATA aeIndex) {
    float fval = 0.0f;
    if (aeIndex >= 0 && aeIndex < SID_COUNT) {
        if (pSceneInfoInfo[aeIndex].bMemoryRelated) {
            unsigned int ival = GetSceneData(aeIndex);
            fval = static_cast<float>(ival) / static_cast<float>(GetBudgetCap(aeIndex, GetInterior()));
        } else
            fval = GetMsUsage(aeIndex) / fMaxMsUsagePerFrame.Float();
    }
    return fval * 100.0f;
}

void BGSSceneInfo::SetSceneData(SCENE_INFO_DATA aeIndex, unsigned int aiVal) {
    if (aeIndex >= 0 && aeIndex < SID_COUNT)
        SceneData.pData[aeIndex] = aiVal;
}

TESForm *BGSSceneInfo::GetAssociatedForm() {
    return pAssociatedForm;
}

void BGSSceneInfo::SetAssociatedForm(TESForm *apForm) {
    pAssociatedForm = apForm;
}

void BGSSceneInfo::CollectSceneDataFromNode(NiNode *apNode, bool abIncludeAddonNodes, bool abTrackActors) {
    if (abIncludeAddonNodes && bIncludeAddons && SceneDataAddonNodes.QEmpty())
        CollectSceneDataFromAddonNodes();
    BSmemset(&SceneData, 0, sizeof(SceneData));
    CollectSceneDataRecursive(apNode, &SceneData, abTrackActors, nullptr);
    if (bAggregateInstances)
        TextureTrack::QTextureTracker().RemoveAll();
}

void BGSSceneInfo::CollectSceneDataFromNodeArray(NiNode **apNodeArray, unsigned int aiNodeCount, bool abIncludeAddonNodes) {
    Animated3DList.RemoveAll();
    if (SceneDataAddonNodes.QEmpty() && abIncludeAddonNodes)
        CollectSceneDataFromAddonNodes();
    BSmemset(&SceneData, 0, sizeof(SceneData));
    if (apNodeArray) {
        for (unsigned int i = 0; i < aiNodeCount; ++i)
            CollectSceneDataRecursive(apNodeArray[i], nullptr, false, nullptr);
    }
    TextureTrack::QTextureTracker().RemoveAll();
    Animated3DList.RemoveAll();
}

const char *BGSSceneInfo::GetSceneDataName(SCENE_INFO_DATA aeIndex) {
    if (aeIndex >= 0 && aeIndex < SID_COUNT)
        return pSceneInfoInfo[aeIndex].pSceneInfoName;
    return "";
}

float BGSSceneInfo::CalcMsUsage() {
    float ftotal = 0.0f;
    for (int i = 0; i < SID_COUNT; ++i) {
        if (!pSceneInfoInfo[i].bMemoryRelated) {
            float fval = GetSceneDataPercent(static_cast<SCENE_INFO_DATA>(i));
            float fms = GetMsUsage(static_cast<SCENE_INFO_DATA>(i));
            ftotal += fms * fval;
        }
    }
    return ftotal;
}

unsigned int BGSSceneInfo::GetBudgetCap(SCENE_INFO_DATA aeIndex, bool abInterior) {
    if (aeIndex >= 0 && aeIndex < SID_COUNT)
        return abInterior ? pSceneInfoInfo[aeIndex].pSceneInfoThreshholdInterior->UInt() : pSceneInfoInfo[aeIndex].pSceneInfoThreshhold->UInt();
    return 0;
}

void BGSSceneInfo::ReloadBudgetCaps() {
    for (int i = 0; i < SID_COUNT; ++i) {
        SettingT<INISettingCollection>::QCollection().ReadSetting(*pSceneInfoInfo[i].pSceneInfoThreshhold);
        SettingT<INISettingCollection>::QCollection().ReadSetting(*pSceneInfoInfo[i].pSceneInfoThreshholdInterior);
    }
}

unsigned int BGSSceneInfo::GetActorMemoryBudgetCap() {
    return uActorMemoryBudgetCap.UInt();
}

void BGSSceneInfo::ClearAnimated3DList() {
    Animated3DList.RemoveAll();
}

int BGSSceneInfo::TextureUse::operator()(NiTexture *apTexture) {
    AutoMemContext tempMemContext(MC_GAME_SYSTEM, true, BS_FILE, 1552);
    if (apTexture) {
        bool bused = false;
        if (!TextureTrack::QTextureTracker().GetAt(apTexture, bused) || !bused)
            TextureTrack::QTextureTracker().SetAt(apTexture, true);
    }
    return 0;
}
