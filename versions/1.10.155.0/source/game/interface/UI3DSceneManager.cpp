#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bslight.h"
#include "bsshader/bsshaderutil.h"
#include "bsshader/shadowscenenode.h"
#include "game/gameenums.h"
#include "game/interface/ui3dscenemanager.h"
#include "game/interface/ui3dscenemanager.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

namespace BSGraphics { extern State gState; }

SettingT<INISettingCollection> UI3DSceneManager::fBookLightX("fBookLightX:Interface", 100.0f);
SettingT<INISettingCollection> UI3DSceneManager::fBookLightY("fBookLightY:Interface", 350.0f);
SettingT<INISettingCollection> UI3DSceneManager::fBookLightZ("fBookLightZ:Interface", 100.0f);
SettingT<INISettingCollection> UI3DSceneManager::fBookLightDiffuseColorR("fBookLightDiffuseColorR:Interface", 0.98f);
SettingT<INISettingCollection> UI3DSceneManager::fBookLightDiffuseColorG("fBookLightDiffuseColorG:Interface", 0.95f);
SettingT<INISettingCollection> UI3DSceneManager::fBookLightDiffuseColorB("fBookLightDiffuseColorB:Interface", 0.83f);
SettingT<INISettingCollection> UI3DSceneManager::fBookLightRadius("fBookLightRadius:Interface", 400.0f);
SettingT<INISettingCollection> UI3DSceneManager::fBookLightDimmerValue("fBookLightDimmerValue:Interface", 1.75f);
SettingT<INISettingCollection> UI3DSceneManager::fBookLight2X("fBookLight2X:Interface", 10.0f);
SettingT<INISettingCollection> UI3DSceneManager::fBookLight2Y("fBookLight2Y:Interface", 75.0f);
SettingT<INISettingCollection> UI3DSceneManager::fBookLight2Z("fBookLight2Z:Interface", 10.0f);
SettingT<INISettingCollection> UI3DSceneManager::fBookLight2DiffuseColorR("fBookLight2DiffuseColorR:Interface", 0.98f);
SettingT<INISettingCollection> UI3DSceneManager::fBookLight2DiffuseColorG("fBookLight2DiffuseColorG:Interface", 0.95f);
SettingT<INISettingCollection> UI3DSceneManager::fBookLight2DiffuseColorB("fBookLight2DiffuseColorB:Interface", 0.83f);
SettingT<INISettingCollection> UI3DSceneManager::fBookLight2Radius("fBookLight2Radius:Interface", 400.0f);
SettingT<INISettingCollection> UI3DSceneManager::fBookLight2DimmerValue("fBookLight2DimmerValue:Interface", 1.0f);
SettingT<INISettingCollection> fBackgroundScreenLightX("fBackgroundScreenLightX:Interface", -160.0f);
SettingT<INISettingCollection> fBackgroundScreenLightY("fBackgroundScreenLightY:Interface", -160.0f);
SettingT<INISettingCollection> fBackgroundScreenLightZ("fBackgroundScreenLightZ:Interface", 128.0f);
SettingT<INISettingCollection> fBackgroundScreenLightDiffuseColorR("fBackgroundScreenLightDiffuseColorR:Interface", 0.96f);
SettingT<INISettingCollection> fBackgroundScreenLightDiffuseColorG("fBackgroundScreenLightDiffuseColorG:Interface", 0.96f);
SettingT<INISettingCollection> fBackgroundScreenLightDiffuseColorB("fBackgroundScreenLightDiffuseColorB:Interface", 0.82f);
SettingT<INISettingCollection> fBackgroundScreenLightRadius("fBackgroundScreenLightRadius:Interface", 1500.0f);
SettingT<INISettingCollection> fBackgroundScreenLightDimmerValue("fBackgroundScreenLightDimmerValue:Interface", 1.6f);
SettingT<INISettingCollection> fBackgroundScreenLight2X("fBackgroundScreenLight2X:Interface", 160.0f);
SettingT<INISettingCollection> fBackgroundScreenLight2Y("fBackgroundScreenLight2Y:Interface", 96.0f);
SettingT<INISettingCollection> fBackgroundScreenLight2Z("fBackgroundScreenLight2Z:Interface", 160.0f);
SettingT<INISettingCollection> fBackgroundScreenLight2DiffuseColorR("fBackgroundScreenLight2DiffuseColorR:Interface", 0.7f);
SettingT<INISettingCollection> fBackgroundScreenLight2DiffuseColorG("fBackgroundScreenLight2DiffuseColorG:Interface", 0.81f);
SettingT<INISettingCollection> fBackgroundScreenLight2DiffuseColorB("fBackgroundScreenLight2DiffuseColorB:Interface", 0.8f);
SettingT<INISettingCollection> fBackgroundScreenLight2Radius("fBackgroundScreenLight2Radius:Interface", 1024.0f);
SettingT<INISettingCollection> fBackgroundScreenLight2DimmerValue("fBackgroundScreenLight2DimmerValue:Interface", 3.0f);
SettingT<INISettingCollection> fBackgroundScreenLight3X("fBackgroundScreenLight3X:Interface", 128.0f);
SettingT<INISettingCollection> fBackgroundScreenLight3Y("fBackgroundScreenLight3Y:Interface", -160.0f);
SettingT<INISettingCollection> fBackgroundScreenLight3Z("fBackgroundScreenLight3Z:Interface", -96.0f);
SettingT<INISettingCollection> fBackgroundScreenLight3DiffuseColorR("fBackgroundScreenLight3DiffuseColorR:Interface", 1.0f);
SettingT<INISettingCollection> fBackgroundScreenLight3DiffuseColorG("fBackgroundScreenLight3DiffuseColorG:Interface", 1.0f);
SettingT<INISettingCollection> fBackgroundScreenLight3DiffuseColorB("fBackgroundScreenLight3DiffuseColorB:Interface", 1.0f);
SettingT<INISettingCollection> fBackgroundScreenLight3Radius("fBackgroundScreenLight3Radius:Interface", 1024.0f);
SettingT<INISettingCollection> fBackgroundScreenLight3DimmerValue("fBackgroundScreenLight3DimmerValue:Interface", 0.1f);
SettingT<INISettingCollection> fUIRaceSexLightX("fUIRaceSexLightX:Interface", 0.5f);
SettingT<INISettingCollection> fUIRaceSexLightY("fUIRaceSexLightY:Interface", 600.0f);
SettingT<INISettingCollection> fUIRaceSexLightZ("fUIRaceSexLightZ:Interface", 60.5f);
SettingT<INISettingCollection> fUIRaceSexLightDiffuseColorR("fUIRaceSexLightDiffuseColorR:Interface", 0.98f);
SettingT<INISettingCollection> fUIRaceSexLightDiffuseColorG("fUIRaceSexLightDiffuseColorG:Interface", 0.95f);
SettingT<INISettingCollection> fUIRaceSexLightDiffuseColorB("fUIRaceSexLightDiffuseColorB:Interface", 0.83f);
SettingT<INISettingCollection> fUIRaceSexLightRadius("fUIRaceSexLightRadius:Interface", 1400.0f);
SettingT<INISettingCollection> fUIRaceSexLightDimmerValue("fUIRaceSexLightDimmerValue:Interface", 0.65f);
SettingT<INISettingCollection> fUIRaceSexLight2X("fUIRaceSexLight2X:Interface", 0.5f);
SettingT<INISettingCollection> fUIRaceSexLight2Y("fUIRaceSexLight2Y:Interface", 150.0f);
SettingT<INISettingCollection> fUIRaceSexLight2Z("fUIRaceSexLight2Z:Interface", 60.5f);
SettingT<INISettingCollection> fUIRaceSexLight2DiffuseColorR("fUIRaceSexLight2DiffuseColorR:Interface", 0.98f);
SettingT<INISettingCollection> fUIRaceSexLight2DiffuseColorG("fUIRaceSexLight2DiffuseColorG:Interface", 0.95f);
SettingT<INISettingCollection> fUIRaceSexLight2DiffuseColorB("fUIRaceSexLight2DiffuseColorB:Interface", 0.83f);
SettingT<INISettingCollection> fUIRaceSexLight2Radius("fUIRaceSexLight2Radius:Interface", 1400.0f);
SettingT<INISettingCollection> fUIRaceSexLight2DimmerValue("fUIRaceSexLight2DimmerValue:Interface", 1.75f);
SettingT<INISettingCollection> fLockpickLightX("fLockpickLightX:Interface", 100.0f);
SettingT<INISettingCollection> fLockpickLightY("fLockpickLightY:Interface", 1000.0f);
SettingT<INISettingCollection> fLockpickLightZ("fLockpickLightZ:Interface", 100.0f);
SettingT<INISettingCollection> fLockpickLightDiffuseColorR("fLockpickLightDiffuseColorR:Interface", 0.98f);
SettingT<INISettingCollection> fLockpickLightDiffuseColorG("fLockpickLightDiffuseColorG:Interface", 0.95f);
SettingT<INISettingCollection> fLockpickLightDiffuseColorB("fLockpickLightDiffuseColorB:Interface", 0.83f);
SettingT<INISettingCollection> fLockpickLightRadius("fLockpickLightRadius:Interface", 400.0f);
SettingT<INISettingCollection> fLockpickLightDimmerValue("fLockpickLightDimmerValue:Interface", 1.75f);

void UI3DSceneManager::GetRayFromScreenPoint(NiPoint3 &arDir, NiPoint3 &arOrig, NiPoint2 &arPoint) {
    spUICamera->WindowPointToRay(static_cast<int>(arPoint.x), static_cast<int>(arPoint.y), arOrig, arDir,
        static_cast<float>(BSGraphics::gState.uiBackBufferWidth), static_cast<float>(BSGraphics::gState.uiBackBufferHeight));
}

void UI3DSceneManager::GetScreenPointFromWorldPoint(NiPoint3 &arOutPoint, NiPoint3 &arWorldLocation) {
    spUICamera->WorldPtToScreenPt3(arWorldLocation, arOutPoint.x, arOutPoint.y, arOutPoint.z, 1e-05f);
}

void UI3DSceneManager::RefreshSchemeLights(INTERFACE_LIGHT_SCHEME aeScheme) {
    if (eLightScheme != ILS_NONE && LightingSchemes[eLightScheme])
        LightingSchemes[eLightScheme]->ClearLights();
    pShadowNode->ProcessQueuedLights(p3dInterfaceCullingProcess);
}

void UI3DSceneManager::AttachChild(NiAVObject *apNewChild, INTERFACE_LIGHT_SCHEME aeLightScheme) {
    BSAutoLock<BSSpinLock> autoLock(ScenegraphLock);
    if (aeLightScheme >= ILS_INV_ITEMS && aeLightScheme <= ILS_LOCKPICK_MENU)
        pSchemeParentNodesA[aeLightScheme]->AttachChild(apNewChild, true);
}

void UI3DSceneManager::Update(NiUpdateData &arUpdateData) {
    pSchemeParentNodesA[eLightScheme]->Update(arUpdateData);
}

void UI3DSceneManager::DetachChild(NiAVObject *apDetachChild) {
    DetachChild(apDetachChild, eLightScheme);
}

void UI3DSceneManager::DetachChild(NiAVObject *apDetachChild, INTERFACE_LIGHT_SCHEME aeLightScheme) {
    BSAutoLock<BSSpinLock> autoLock(ScenegraphLock);
    BSShaderUtil::ClearRenderPasses(apDetachChild);
    if (aeLightScheme >= ILS_INV_ITEMS && aeLightScheme <= ILS_LOCKPICK_MENU)
        pSchemeParentNodesA[aeLightScheme]->DetachChild(apDetachChild);
}

void UI3DSceneManager::AttachLightingToNode(NiNode *apNode) {
    if (eLightScheme != ILS_NONE && LightingSchemes[eLightScheme])
        LightingSchemes[eLightScheme]->AttachLightsToNode(apNode);
}

MenuLight::MenuLight(const NiColor &arColor, const NiPoint3 &arPosition, float afRadius, float afDimmer) : Color(arColor),
                     Location(arPosition), fRadius(afRadius), fDimmerValue(afDimmer) {
    spLight = 0;
    pNext = 0;
    pNode = 0;
    bAttachedToNode = false;
}

void MenuLight::UpdateLights() {
    for (MenuLight *pNext2 = pNext; pNext2; pNext2 = pNext2->pNext)
        ;
}

void MenuLight::AddLights() {}

void MenuLight::SetLast(MenuLight *apNext) {
    if (pNext)
        pNext->SetLast(apNext);
    pNext = apNext;
}

void UI3DSceneManager::QCameraPosition(NiPoint3 &akPos) const {
    if (spUICamera)
        akPos = spUICamera->GetWorldTransform().m_Translate;
}
