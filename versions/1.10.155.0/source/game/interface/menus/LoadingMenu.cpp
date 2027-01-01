#include <windows.h>
#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsdevices/bsinputevent.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/playercharacter.h"
#include "game/interface/backgroundscreenmodel.h"
#include "game/interface/interface3drenderer.h"
#include "game/interface/menus/loadingmenu.h"
#include "game/interface/menus/loadingmenu.local.h"
#include "game/misc/main.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/vatseffectcontrol.h"
#include "shared/tesforms/gameplay/tesloadscreen.h"

extern SettingT<INISettingCollection> bLoadingModel_PlaySoundLoopDuringAutoSpin;
extern SettingT<INISettingCollection> uLoadingModel_DelayBeforeSoundLoopEnds;
extern SettingT<INISettingCollection> fLoadingMenuSceneLight2DiffuseColorB;
extern SettingT<INISettingCollection> fLoadingMenuSceneLight2DiffuseColorG;
extern SettingT<INISettingCollection> fLoadingMenuSceneLight2DiffuseColorR;
extern SettingT<INISettingCollection> fLoadingMenuSceneLight2DimmerValue;
extern SettingT<INISettingCollection> fLoadingMenuSceneLight2SpotFOV;
extern SettingT<INISettingCollection> fLoadingMenuSceneLight2X;
extern SettingT<INISettingCollection> fLoadingMenuSceneLight2Y;
extern SettingT<INISettingCollection> fLoadingMenuSceneLight2Z;
extern SettingT<INISettingCollection> fLoadingMenuSceneLight3DiffuseColorB;
extern SettingT<INISettingCollection> fLoadingMenuSceneLight3DiffuseColorG;
extern SettingT<INISettingCollection> fLoadingMenuSceneLight3DiffuseColorR;
extern SettingT<INISettingCollection> fLoadingMenuSceneLight3DimmerValue;
extern SettingT<INISettingCollection> fLoadingMenuSceneLight3SpotFOV;
extern SettingT<INISettingCollection> fLoadingMenuSceneLight3X;
extern SettingT<INISettingCollection> fLoadingMenuSceneLight3Y;
extern SettingT<INISettingCollection> fLoadingMenuSceneLight3Z;
extern SettingT<INISettingCollection> fLoadingMenuSceneLightDiffuseColorB;
extern SettingT<INISettingCollection> fLoadingMenuSceneLightDiffuseColorG;
extern SettingT<INISettingCollection> fLoadingMenuSceneLightDiffuseColorR;
extern SettingT<INISettingCollection> fLoadingMenuSceneLightDimmerValue;
extern SettingT<INISettingCollection> fLoadingMenuSceneLightRadius;
extern SettingT<INISettingCollection> fLoadingMenuSceneLightSpotFOV;
extern SettingT<INISettingCollection> fLoadingMenuSceneLightX;
extern SettingT<INISettingCollection> fLoadingMenuSceneLightY;
extern SettingT<INISettingCollection> fLoadingMenuSceneLightZ;
namespace UIUtils { void PlayMenuSound(const char *apSoundNameA); }
extern Main *appMain;
extern NiPointer<PlayerCharacter> pPlayer;
extern TES *tes;

BSFixedString LoadingMenuZoomTargetName("LoadingMenuZoomTarget");
SettingT<INISettingCollection> bUseAllNonDefaultLoadScreensFirst("bUseAllNonDefaultLoadScreensFirst:Interface", false);
SettingT<INISettingCollection> sForcedLoadScreenEditorID("sForcedLoadScreenEditorID:Interface", "");
SettingT<INISettingCollection> fLoadingModel_KeyToPanSpeed("fLoadingModel_MouseToRotateSpeed:Interface", 0.005f);
SettingT<INISettingCollection> fLoadingModel_MouseToRotateSpeed("fLoadingModel_MouseToRotateSpeed:Interface", 0.1f);
SettingT<INISettingCollection> fLoadingModel_MouseToZoomSpeed("fLoadingModel_MouseToZoomSpeed:Interface", 0.025f);
SettingT<INISettingCollection> fLoadingModel_ThumbstickToRotateSpeed("fLoadingModel_ThumbstickToRotateSpeed:Interface", 0.6f);
SettingT<INISettingCollection> fLoadingModel_TriggerZoomSpeed("fLoadingModel_TriggerZoomSpeed:Interface", 0.02f);
SettingT<INISettingCollection> fLoadingModel_ThumbstickToPanSpeed("fLoadingModel_ThumbstickToPanSpeed:Interface", 0.2f);
SettingT<INISettingCollection> fLoadingModel_DefaultSpinRate("fLoadingModel_DefaultSpinRate:Interface", 0.08f);
SettingT<INISettingCollection> uLoadingModel_DelayBeforeAutoSpin("uLoadingModel_DelayBeforeAutoSpin:Interface", 1000u);
SettingT<INISettingCollection> uLoadingModel_DelayBeforeSoundLoopEnds("uLoadingModel_DelayBeforeSoundLoopEnds:Interface", 100u);
SettingT<INISettingCollection> bLoadingModel_PlaySoundLoopDuringAutoSpin("bLoadingModel_PlaySoundLoopDuringAutoSpin:Interface", false);
SettingT<INISettingCollection> fLoadingModel_MaxZoomDistance("fLoadingModel_MaxZoomDistance:Interface", 1.0f);
SettingT<INISettingCollection> fLoadingModel_MinZoomDistance("fLoadingModel_MinZoomDistance:Interface", -1.0f);
SettingT<INISettingCollection> fLoadingModel_ThumbstickAxisMin("fLoadingModel_ThumbstickAxisMin:Interface", 0.35f);
SettingT<INISettingCollection> fLoadingModel_TriggerRepeatRate("fLoadingModel_TriggerRepeatRate:Interface", 0.016666f);
SettingT<INISettingCollection> fLoadingModel_MinScreenThresholdX("fLoadingModel_MinScreenThresholdX:Interface", 0.15f);
SettingT<INISettingCollection> fLoadingModel_MaxScreenThresholdX("fLoadingModel_MaxScreenThresholdX:Interface", 0.85f);
SettingT<INISettingCollection> fLoadingModel_MinScreenThresholdY("fLoadingModel_MinScreenThresholdX:Interface", 0.35f);
SettingT<INISettingCollection> fLoadingModel_MaxScreenThresholdY("fLoadingModel_MaxScreenThresholdX:Interface", 0.65f);
SettingT<INISettingCollection> fLoadingMenuSceneLightX("fLoadingMenuSceneLightX:Interface", -1800.0f);
SettingT<INISettingCollection> fLoadingMenuSceneLightY("fLoadingMenuSceneLightY:Interface", 1000.0f);
SettingT<INISettingCollection> fLoadingMenuSceneLightZ("fLoadingMenuSceneLightZ:Interface", 1500.0f);
SettingT<INISettingCollection> fLoadingMenuSceneLightDiffuseColorR("fLoadingMenuSceneLightDiffuseColorR:Interface", 1.0f);
SettingT<INISettingCollection> fLoadingMenuSceneLightDiffuseColorG("fLoadingMenuSceneLightDiffuseColorG:Interface", 1.0f);
SettingT<INISettingCollection> fLoadingMenuSceneLightDiffuseColorB("fLoadingMenuSceneLightDiffuseColorB:Interface", 0.9f);
SettingT<INISettingCollection> fLoadingMenuSceneLightRadius("fLoadingMenuSceneLightRadius:Interface", 5000.0f);
SettingT<INISettingCollection> fLoadingMenuSceneLightDimmerValue("fLoadingMenuSceneLightDimmerValue:Interface", 8.5f);
SettingT<INISettingCollection> fLoadingMenuSceneLightSpotFOV("fLoadingMenuSceneLightSpotFOV:Interface", 10.0f);
SettingT<INISettingCollection> fLoadingMenuSceneLight2X("fLoadingMenuSceneLight2X:Interface", 1450.0f);
SettingT<INISettingCollection> fLoadingMenuSceneLight2Y("fLoadingMenuSceneLight2Y:Interface", 2400.0f);
SettingT<INISettingCollection> fLoadingMenuSceneLight2Z("fLoadingMenuSceneLight2Z:Interface", 1700.0f);
SettingT<INISettingCollection> fLoadingMenuSceneLight2DiffuseColorR("fLoadingMenuSceneLight2DiffuseColorR:Interface", 0.64f);
SettingT<INISettingCollection> fLoadingMenuSceneLight2DiffuseColorG("fLoadingMenuSceneLight2DiffuseColorG:Interface", 0.78f);
SettingT<INISettingCollection> fLoadingMenuSceneLight2DiffuseColorB("fLoadingMenuSceneLight2DiffuseColorB:Interface", 0.74f);
SettingT<INISettingCollection> fLoadingMenuSceneLight2Radius("fLoadingMenuSceneLight2Radius:Interface", 4000.0f);
SettingT<INISettingCollection> fLoadingMenuSceneLight2DimmerValue("fLoadingMenuSceneLight2DimmerValue:Interface", 12.0f);
SettingT<INISettingCollection> fLoadingMenuSceneLight2SpotFOV("fLoadingMenuSceneLight2SpotFOV:Interface", 10.0f);
SettingT<INISettingCollection> fLoadingMenuSceneLight3X("fLoadingMenuSceneLight3X:Interface", 400.0f);
SettingT<INISettingCollection> fLoadingMenuSceneLight3Y("fLoadingMenuSceneLight3Y:Interface", -800.0f);
SettingT<INISettingCollection> fLoadingMenuSceneLight3Z("fLoadingMenuSceneLight3Z:Interface", 220.0f);
SettingT<INISettingCollection> fLoadingMenuSceneLight3DiffuseColorR("fLoadingMenuSceneLight3DiffuseColorR:Interface", 0.8f);
SettingT<INISettingCollection> fLoadingMenuSceneLight3DiffuseColorG("fLoadingMenuSceneLight3DiffuseColorG:Interface", 0.82f);
SettingT<INISettingCollection> fLoadingMenuSceneLight3DiffuseColorB("fLoadingMenuSceneLight3DiffuseColorB:Interface", 0.74f);
SettingT<INISettingCollection> fLoadingMenuSceneLight3Radius("fLoadingMenuSceneLight3Radius:Interface", 5000.0f);
SettingT<INISettingCollection> fLoadingMenuSceneLight3DimmerValue("fLoadingMenuSceneLight3DimmerValue:Interface", 1.2f);
SettingT<INISettingCollection> fLoadingMenuSceneLight3SpotFOV("fLoadingMenuSceneLight3SpotFOV:Interface", 10.0f);
SettingT<INISettingCollection> bDefRenderLoadingMenu("bDefRenderLoadingMenu:Interface", true);
SettingT<INISettingCollection> sLoadScreenLUT("sLoadScreenLUT:Display", "Textures\\Effects\\LUTs\\LoadingMenuColorLUT.dds");

namespace nsLoadingMenu {

BSFixedStringCS strForwardPCKey;
BSFixedStringCS strBackPCKey;
BSFixedStringCS strStrafeLeftPCKey;
BSFixedStringCS strStrafeRightPCKey;
BSFixedStringCS strVATSPCKey;

}  // namespace nsLoadingMenu

void LoadingMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("requestLoadingText", 0);
}

namespace {

CollectGoodLoadingScreensFunctor::CollectGoodLoadingScreensFunctor(LoadingMenu *apLoad, unsigned int &arNumNonDefaultScreens,
                                                                   BSScrapArray<TESLoadScreen *> &arArtScreensA,
                                                                   BSTArray<TESLoadScreen *, BSTArrayHeapAllocator> &arValidScreensA) :
                                                                   pLoad(apLoad), rNumNonDefaultScreens(arNumNonDefaultScreens),
                                                                   rArtScreensA(arArtScreensA), rValidScreensA(arValidScreensA),
                                                                   uiArtNonDefault(0) {}

}  // namespace

bool LoadingMenu::IsValidLoadScreen(TESLoadScreen *apScreen) const {
    if (appMain->GameReset())
        return (apScreen->GetFormFlags() & 0x400) ? true : false;
    return apScreen->CanDisplay();
}

void LoadingMenu::InitLighting() {
    if (!bInitForegroundModel)
        return;
    BackgroundScreenModel::QInstance().GetRenderer()->MainScreen_AddSpotLight(NiPoint3(fLoadingMenuSceneLightX.Float(),
        fLoadingMenuSceneLightY.Float(), fLoadingMenuSceneLightZ.Float()), NiPoint3::ZERO, spModel,
        fLoadingMenuSceneLightSpotFOV.Float(), NiColor(fLoadingMenuSceneLightDiffuseColorR.Float(),
        fLoadingMenuSceneLightDiffuseColorG.Float(), fLoadingMenuSceneLightDiffuseColorB.Float()), fLoadingMenuSceneLightRadius.Float(),
        fLoadingMenuSceneLightDimmerValue.Float(), true);
    BackgroundScreenModel::QInstance().GetRenderer()->MainScreen_AddSpotLight(NiPoint3(fLoadingMenuSceneLight2X.Float(),
        fLoadingMenuSceneLight2Y.Float(), fLoadingMenuSceneLight2Z.Float()), NiPoint3::ZERO, spModel,
        fLoadingMenuSceneLight2SpotFOV.Float(), NiColor(fLoadingMenuSceneLight2DiffuseColorR.Float(),
        fLoadingMenuSceneLight2DiffuseColorG.Float(), fLoadingMenuSceneLight2DiffuseColorB.Float()),
        fLoadingMenuSceneLightRadius.Float(), fLoadingMenuSceneLight2DimmerValue.Float(), true);
    BackgroundScreenModel::QInstance().GetRenderer()->MainScreen_AddSpotLight(NiPoint3(fLoadingMenuSceneLight3X.Float(),
        fLoadingMenuSceneLight3Y.Float(), fLoadingMenuSceneLight3Z.Float()), NiPoint3::ZERO, spModel,
        fLoadingMenuSceneLight3SpotFOV.Float(), NiColor(fLoadingMenuSceneLight3DiffuseColorR.Float(),
        fLoadingMenuSceneLight3DiffuseColorG.Float(), fLoadingMenuSceneLight3DiffuseColorB.Float()),
        fLoadingMenuSceneLightRadius.Float(), fLoadingMenuSceneLight3DimmerValue.Float(), true);
}

bool LoadingMenu::ShouldHandleEvent(const InputEvent *apInputEvent) {
    return bInitForegroundModel || bTestingLoadingMenu_S;
}

void LoadingMenu::ToggleHoloMode() {
    if (hForegroundModel.operator->()) {
        unsigned int uicurrstate = hForegroundModel->QCtrl() & 0x70000000;
        if (uicurrstate == 0x30000000 || uicurrstate == 0x40000000) {
            HoloMode = !HoloMode;
            if (HoloMode) {
                BSTSmartPointer<VatsEffectTarget> spvatsTarget(new VatsEffectTarget(hForegroundModel->QData()));
                VatsEffectControl::AddTarget(spvatsTarget);
                VatsEffectControl::SetAlwaysRenderMask(true);
                UIUtils::PlayMenuSound("UILoadScreenShaderEnter");
            } else {
                VatsEffectControl::Disable(true);
                VatsEffectControl::SetAlwaysRenderMask(false);
                UIUtils::PlayMenuSound("UILoadScreenShaderExit");
            }
        }
    }
}

void LoadingMenu::StartTestingLoadingMenu() {
    bTestingLoadingMenu_S = true;
    tes->ShowLoadingMenu(pPlayer->QCurrentLocation(), false, false);
    while (bTestingLoadingMenu_S) {
        appMain->Run_WindowsMessageLoop();
        Sleep(50);
    }
    tes->HideLoadingMenu(0, false, -1.0f, false);
}

void LoadingMenu::StopTestingLoadingMenu() {
    bTestingLoadingMenu_S = false;
}

void LoadingMenu::InitializeSounds() {
    BSAudioManager::QInstance().GetSoundHandleByName(hRotationSoundLoop, "UILoadScreenRotateHorizontalLP", 0.0f, 0, 0);
    BSAudioManager::QInstance().GetSoundHandleByName(hZoomSoundLoop, "UILoadScreenZoomLP", 0.0f, 0, 0);
}

void LoadingMenu::ReleaseSounds() {
    if (hRotationSoundLoop.IsValid()) {
        hRotationSoundLoop.Stop();
        hRotationSoundLoop.Release(true);
    }
    if (hZoomSoundLoop.IsValid()) {
        hZoomSoundLoop.Stop();
        hZoomSoundLoop.Release(true);
    }
}

void LoadingMenu::UpdateSounds(unsigned __int64 aTime, bool aAutoRotating) {
    bool bResult = hRotationSoundLoop.IsValid();
    if (bResult) {
        if ((!aAutoRotating || bLoadingModel_PlaySoundLoopDuringAutoSpin.uValue.b)
            && aTime - LastRotationTime < static_cast<unsigned int>(uLoadingModel_DelayBeforeSoundLoopEnds.uValue.i))
            hRotationSoundLoop.Play();
        else
            hRotationSoundLoop.Stop();
    }
    bResult = hZoomSoundLoop.IsValid();
    if (bResult) {
        if (aTime - LastZoomTime < static_cast<unsigned int>(uLoadingModel_DelayBeforeSoundLoopEnds.uValue.i)
            || aTime - LastPanTime < static_cast<unsigned int>(uLoadingModel_DelayBeforeSoundLoopEnds.uValue.i))
            hZoomSoundLoop.Play();
        else
            hZoomSoundLoop.Stop();
    }
}
