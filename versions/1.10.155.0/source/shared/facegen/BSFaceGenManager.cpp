#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "shared/facegen/bsfacegenmanager.h"
#include "shared/facegen/bsfacegenmanager.local.h"
#include "shared/facegen/bsfacegenninode.h"
#include "shared/tesforms/character/tesnpc.h"

SettingT<INISettingCollection> BSFaceGenManager::bUseFaceGenPreprocessedHeads("bUseFaceGenPreprocessedHeads:General", true);
SettingT<INISettingCollection> BSFaceGenManager::bDisableCustomFaceGeneration("bDisableCustomFaceGeneration:General", false);
SettingT<INISettingCollection> BSFaceGenManager::fLodDistance("fLodDistance:LOD", 500.0f);
SettingT<INISettingCollection> BSFaceGenManager::fTalkingDistance("fTalkingDistance:LOD", 2000.0f);
SettingT<INISettingCollection> BSFaceGenManager::bUseMultiThreadedFaceGen("bUseMultiThreadedFaceGen:BackgroundLoad", true);
SettingT<INISettingCollection> BSFaceGenManager::bUseEyeEnvMapping("bUseEyeEnvMapping:General", true);
SettingT<INISettingCollection> BSFaceGenManager::bUseRaceMorph("bUseRaceMorph:FaceGen", true);
SettingT<INISettingCollection> BSFaceGenManager::bUseCustomizationMorphs("bUseCustomizationMorphs:FaceGen", true);
SettingT<INISettingCollection> BSFaceGenManager::bApplyWrinkles("bApplyWrinkles:FaceGen", true);
SettingT<INISettingCollection> BSFaceGenManager::uiNumActorsAllowedToMorph("uiNumActorsAllowedToMorph:FaceGen", 10u);
SettingT<INISettingCollection> BSFaceGenManager::bLoadBackgroundFaceGen("bLoadBackgroundFaceGen:BackgroundLoad", false);

namespace {

ApplyCharGenMorphFunctor::ApplyCharGenMorphFunctor(BSFaceGenNiNode *apHeadNode, const TESNPC *apNPC, const BSFixedString &arsMorphName,
                                                   float afModifierValue) : pHeadNode(apHeadNode), pNPC(apNPC), sMorphName(arsMorphName),
                                                   fModifierValue(afModifierValue) {}

}  // namespace

void BSFaceGenManager::SignalFinishUpdateCustomization(const BSFaceGenManager::PendingCustomizationData &arData) {
    if (arData.spPendingHeadData)
        arData.spPendingHeadData->SetCustomizationPending(false);
    if (arData.pOnFinish)
        arData.pOnFinish(arData.pOnFinishData);
}
