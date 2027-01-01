#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/iomanager.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceentry.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/facegen/bsfacegenmanager.h"
#include "shared/facegen/bsfacegenmanager.local.h"
#include "shared/facegen/bsfacegenmorphdata.h"
#include "shared/facegen/bsfacegenninode.h"
#include "shared/facegen/bsfacegenutils.h"
#include "shared/tesforms/character/bgsheadpart.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern IOManager *pIOManager;
namespace BSFaceGenDB { void FlushReleases(bool); }
namespace BSFaceGenUtils { BSFaceGenMorphDataHair *GetFaceGenMorphDataHair(BSTriShape *); }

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

void BSFaceGenManager::UnloadAllCachedFaceGenData() {
    BSFaceGenDB::FlushReleases(true);
}

void BSFaceGenManager::UnloadAllCachedModelMeshData() {
    ModelMap.UnloadAllMeshData();
    BSFaceGenDB::FlushReleases(true);
}

namespace {

ApplyCharGenMorphFunctor::ApplyCharGenMorphFunctor(BSFaceGenNiNode *apHeadNode, const TESNPC *apNPC, const BSFixedString &arsMorphName,
                                                   float afModifierValue) : pHeadNode(apHeadNode), pNPC(apNPC), sMorphName(arsMorphName),
                                                   fModifierValue(afModifierValue) {}

BSContainer::ForEachResult ApplyCharGenMorphFunctor::operator()(BGSHeadPart *apPart) const {
    if (apPart)
        BSFaceGenManager::QInstance().ApplyCharGenMorphToHeadPart(pHeadNode, apPart, sMorphName, fModifierValue);
    return BSContainer::Continue;
}

}  // namespace

void BSFaceGenManager::ApplyHairMorph(BSTriShape *apGeom, float afModifierValue) {
    if (apGeom && afModifierValue >= 0.0f) {
        BSFaceGenMorphDataHair *pFaceGenMorphDataHair = BSFaceGenUtils::GetFaceGenMorphDataHair(apGeom);
        if (pFaceGenMorphDataHair) {
            RefreshMeshFromBaseMorphExtraData(apGeom);
            pFaceGenMorphDataHair->ApplyMorph(apGeom, afModifierValue);
        }
    }
}

const NiPoint3 &BSFaceGenManager::GetCameraPosition() const {
    return *(pWorldCamera ? &pWorldCamera->GetWorldLocation() : &NiPoint3::ZERO);
}

void BSFaceGenManager::QueueCustomizationTexturesForNPC(TESNPC *apNPC, NiAVObject *ap3D, bool abUpdateBodyTint, bool abInitialize,
    BSFaceGenPendingHeadData *apPendingHeadData, const BSTSmartPointer<BSFaceGenUtils::FaceGenData> &aspFaceGenData) {
    QueueCustomizationTexturesForNPC(apNPC, ap3D, abUpdateBodyTint, abInitialize, apPendingHeadData, 0, 0, 0, aspFaceGenData);
}

void BSFaceGenManager::QueueCustomizationTexturesForNPC(TESNPC *apNPC, NiAVObject *ap3D, bool abUpdateBodyTint, bool abInitialize,
    void (*apOnQueued)(void *), void (*apOnFinish)(void *), void *apData,
    const BSTSmartPointer<BSFaceGenUtils::FaceGenData> &aspFaceGenData) {
    QueueCustomizationTexturesForNPC(apNPC, ap3D, abUpdateBodyTint, abInitialize, 0, apOnQueued, apOnFinish, apData, aspFaceGenData);
}

void BSFaceGenManager::QueueCustomizationTexturesForNPC(TESNPC *apNPC, NiAVObject *ap3D, bool abUpdateBodyTint, bool abInitialize,
    const BSTSmartPointer<BSFaceGenUtils::FaceGenData> &aspFaceGenData) {
    QueueCustomizationTexturesForNPC(apNPC, ap3D, abUpdateBodyTint, abInitialize, 0, 0, 0, 0, aspFaceGenData);
}

void BSFaceGenManager::SignalFinishUpdateCustomization(const BSFaceGenManager::PendingCustomizationData &arData) {
    if (arData.spPendingHeadData)
        arData.spPendingHeadData->SetCustomizationPending(false);
    if (arData.pOnFinish)
        arData.pOnFinish(arData.pOnFinishData);
}

unsigned int BSFaceGenManager::GetNextPreloadingIndex(unsigned int aCurrent) {
    if (uiCurrentPresetPreloading == 4294967294)
        return uiPresetPreloadingPivot;
    if (uiPresetPreloadingPivot && aCurrent > uiPresetPreloadingPivot && aCurrent)
        return aCurrent - 1;
    uiPresetPreloadingPivot = 0;
    if (aCurrent < CachedNPCsA.QSize() - 1)
        return aCurrent + 1;
    return 0xFFFFFFFF;
}

BSFaceGenPendingHeadData::BSFaceGenPendingHeadData(TESNPC *apNPC,
                                                   BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahActor, bool abChargen,
                                                   bool abPrepareForShaders, bool abUpdateBodyTint, IO_TASK_PRIORITY aePriority,
                                                   QueuedFile *apParent) : QueuedFile(aePriority, apParent, true), pNPC(apNPC),
                                                   hActor(ahActor), bChargen(abChargen), bPrepareForShaders(abPrepareForShaders),
                                                   bCreated(false), bCustomizationPending(false), bForceBake(false),
                                                   bUpdateBodyTint(abUpdateBodyTint) {}

void BSFaceGenPendingHeadData::DoOnChildrenFinished() {
    if (GetTaskPending())
        pIOManager->AddTask(this);
}

void BSFaceGenPendingHeadData::DoOnTaskFinished() {
    pIOManager->AddPostProcessTask(this);
}

bool BSFaceGenPendingHeadData::TryCompleteTask() {
    return UpdateLoadState();
}
