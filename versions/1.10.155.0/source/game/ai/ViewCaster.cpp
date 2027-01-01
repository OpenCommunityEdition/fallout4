#include "bscore/bstoptional.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "game/ai/viewcaster.h"
#include "game/dialogue/menutopic.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/world/tesobjectrefr.h"

SettingT<INISettingCollection> bUseFuzzyPicking("bUseFuzzyPicking:Interface", true);
SettingT<INISettingCollection> fActivatePickRadius_G("fActivatePickRadius:Interface", 16.0f);
SettingT<INISettingCollection> fActivatePickLength_G("fActivatePickLength:Interface", 180.0f);
SettingT<INISettingCollection> fLargeActivatePickLength_G("fLargeActivatePickLength_G:Interface", 500.0f);
SettingT<INISettingCollection> f3rdPersonCameraPickBoost_G("f3rdPersonCameraPickBoost:Interface", 20.0f);
SettingT<INISettingCollection> f3rdPersonCameraBoneHeightMult_G("f3rdPersonCameraBoneHeightMult:Interface", 3.0f);
SettingT<INISettingCollection> iMaxViewCasterPicksFuzzy("iMaxViewCasterPicksFuzzy:Interface", 5);
SettingT<INISettingCollection> iMaxViewCasterPicksHavok("iMaxViewCasterPicksHavok:Interface", 10);
SettingT<INISettingCollection> iMaxViewCasterPicksGamebryo("iMaxViewCasterPicksGamebryo:Interface", 10);
SettingT<INISettingCollection> fMaxActivateHeadingDiff_G("fMaxActivateHeadingDiff:Interface", 0.0f);
SettingT<INISettingCollection> fCommandActivatePickRadius_G("fCommandActivatePickRadius:Interface", 32.0f);
SettingT<INISettingCollection> fMinTerminalActivateDotProduct("fMinTerminalActivateDotProduct:Gameplay", 0.0f);

ViewCasterData::ViewCasterData() : hActivatePickRef(BSUntypedPointerHandle<21, 5>::hNull),
                               hMagnetismRef(BSUntypedPointerHandle<21, 5>::hNull),
                               hTelekinesisPickRef(BSUntypedPointerHandle<21, 5>::hNull),
                               hDialoguePickRef(BSUntypedPointerHandle<21, 5>::hNull), pAVObject(0), pShapeCastAVObject(0),
                               uiCollisionGroup(0) {}

bool ViewCasterData::operator==(const ViewCasterData &arRHS) const {
    return hActivatePickRef == arRHS.hActivatePickRef && hMagnetismRef == arRHS.hMagnetismRef &&
        hTelekinesisPickRef == arRHS.hTelekinesisPickRef && hDialoguePickRef == arRHS.hDialoguePickRef && pAVObject == arRHS.pAVObject &&
        pShapeCastAVObject == arRHS.pShapeCastAVObject && uiCollisionGroup == arRHS.uiCollisionGroup;
}

bool ViewCasterUpdateData::operator==(const ViewCasterUpdateData &arRHS) const {
    if (PlayerShouldActivate == arRHS.PlayerShouldActivate && eActorLifeState.QHasValue() == arRHS.eActorLifeState.QHasValue()) {
        if (eActorLifeState.QHasValue()) {
            if (eActorLifeState.QValue() == arRHS.eActorLifeState.QValue() &&
                CurrentVCData.hActivatePickRef == arRHS.CurrentVCData.hActivatePickRef &&
                CurrentVCData.hMagnetismRef == arRHS.CurrentVCData.hMagnetismRef &&
                CurrentVCData.hTelekinesisPickRef == arRHS.CurrentVCData.hTelekinesisPickRef &&
                CurrentVCData.hDialoguePickRef == arRHS.CurrentVCData.hDialoguePickRef &&
                CurrentVCData.pAVObject == arRHS.CurrentVCData.pAVObject &&
                CurrentVCData.pShapeCastAVObject == arRHS.CurrentVCData.pShapeCastAVObject &&
                CurrentVCData.uiCollisionGroup == arRHS.CurrentVCData.uiCollisionGroup)
                return true;
            return false;
        }
        if (CurrentVCData.hActivatePickRef == arRHS.CurrentVCData.hActivatePickRef &&
            CurrentVCData.hMagnetismRef == arRHS.CurrentVCData.hMagnetismRef &&
            CurrentVCData.hTelekinesisPickRef == arRHS.CurrentVCData.hTelekinesisPickRef &&
            CurrentVCData.hDialoguePickRef == arRHS.CurrentVCData.hDialoguePickRef &&
            CurrentVCData.pAVObject == arRHS.CurrentVCData.pAVObject &&
            CurrentVCData.pShapeCastAVObject == arRHS.CurrentVCData.pShapeCastAVObject &&
            CurrentVCData.uiCollisionGroup == arRHS.CurrentVCData.uiCollisionGroup)
            return true;
        return false;
    }
    return false;
}

ViewCasterBase::~ViewCasterBase() {}

namespace {

bool IsPreferrablePickTarget(const TESObjectREFR *apRef1, const TESObjectREFR *apRef2) {
    return TESContainer::ContainerCanHoldForm(apRef1) && !TESContainer::ContainerCanHoldForm(apRef2);
}

}  // namespace

bool ViewCaster::IsValidDialoguePickRef(const BSPointerHandle<TESObjectREFR> &ahRef) const {
    return MenuTopicManager::QInstance().QDialogueMenuOpen() && MenuTopicManager::QInstance().QSpeaker() == ahRef;
}

SettingT<INISettingCollection> fTeammateCommandMenuDegrees("fTeammateCommandMenuDegrees:Combat", 16.0f);
