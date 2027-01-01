#include <float.h>
#include "bscore/bstarray.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/combat/vats.h"
#include "game/gameenums.h"
#include "game/interface/menus/vatsmenu.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/vatseffectcontrol.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsbodypart.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern BGSDefaultObject VATSRestrictedTarget_DO;
extern const VATSMenuPrivate::MenuState MenuStates[9];

SettingT<INISettingCollection> fVATSWaitWeaponSightedRelease("fVATSWaitWeaponSightedRelease:VATS", 0.5f);
SettingT<INISettingCollection> fVATSWaitIntroDelay("fVATSWaitIntroDelay:VATS", 0.1f);
SettingT<INISettingCollection> fVATSEnterSec("fVATSEnterSec:VATS", 0.0f);
SettingT<INISettingCollection> fVATSExitSec("fVATSExitSec:VATS", 0.0f);
SettingT<INISettingCollection> fVATSTargetSelectSec("fVATSTargetSelectSec:VATS", 0.5f);
SettingT<INISettingCollection> uVATSNumAutoShots("uVATSNumAutoShots:VATS", 3u);
SettingT<INISettingCollection> uVATSNumLongBurstShots("uVATSNumLongBurstShots:VATS", 10u);
SettingT<INISettingCollection> uVATSNumAutoMeleeHits("uVATSNumAutoMeleeHits:VATS", 7u);
SettingT<INISettingCollection> fVATSLongBurstFakeShotFreq("fVATSLongBurstFakeShotFreq:VATS", 0.5f);
SettingT<INISettingCollection> fVATSPartChanceUpdateSec("fVATSPartChanceUpdateSec:VATS", 2.0f);
SettingT<INISettingCollection> fVATSOcclusionQueryIssueSec("fVATSOcclusionQueryIssueSec:VATS", 0.5f);
SettingT<INISettingCollection> bVATSMovementEvents("bVATSMovementEvents:VATS", false);
SettingT<INISettingCollection> fVATSOffscreenPartFocusDelay("fVATSOffscreenPartFocusDelay:VATS", 1.5f);
SettingT<INISettingCollection> fVATSTargetUpdateSec("fVATSTargetUpdateSec:VATS", 1.0f);
SettingT<INISettingCollection> fVATSFreeLookFOVPercent("fVATSFreeLookFOVPercent:VATS", 0.6f);
SettingT<INISettingCollection> fVATSInputFreeLookDelay("fVATSInputFreeLookDelay:VATS", 0.5f);
SettingT<INISettingCollection> fVATSThumbstickSelectionAngle("fVATSThumbstickSelectionAngle:VATS", 80.0f);
SettingT<INISettingCollection> fVATSThumbstickSelectionAnglePower("fVATSThumbstickSelectionAnglePower:VATS", 1.8f);
SettingT<INISettingCollection> fVATSPartSelectDistanceWeight("fVATSPartSelectDistanceWeight:VATS", 0.3f);
SettingT<INISettingCollection> fVATSInitialTargetAngleWeight("fVATSInitialTargetAngleWeight:VATS", 10.0f);
SettingT<INISettingCollection> fVATSPlayerCachedNavmeshLocationMaxDistance("fVATSPlayerCachedNavmeshLocationMaxDistance:VATS", 100.0f);
SettingT<INISettingCollection> fVATSPotentialTargetRaycastDist("fVATSPotentialTargetRaycastDist:VATS", 3500.0f);
SettingT<GameSettingCollection> fVATSAPCostStimpak("fVATSAPCostStimpak", 20.0f);
SettingT<GameSettingCollection> fVATSAPCostWeaponThrown("fVATSAPCostWeaponThrown", 30.0f);
SettingT<INISettingCollection> fVATSBackgroundRectScale("fVATSBackgroundRectScale:Interface", 1.0f);
SettingT<INISettingCollection> fVATSMouseLimbPickMinimumPrecision("fVATSMouseLimbPickMinimumPrecision:Interface", 0.9985f);
SettingT<INISettingCollection> uVATSMouseLimbPickEdgeSwitch("uVATSMouseLimbPickEdgeSwitch:Interface", 20u);

namespace VATSMenuPrivate {

bool ShouldRestrictTargeting(const NiPointer<TESObjectREFR> &aspTarget) {
    return aspTarget->HasKeyword(static_cast<const BGSKeyword *>(VATSRestrictedTarget_DO.QForm()), 0);
}

TargetHeading::TargetHeading() : uiTargetIndex(0xFFFFFFFF), fHeadingOffset(FLT_MAX) {}

const BGSBodyPart *PartInfo::QPart() const {
    return pPart;
}

const NiPointer<NiAVObject> &PartInfo::QPartObj() const {
    return spPartObj;
}

float PartInfo::QPercentVisible() const {
    return fPercentVisible;
}

void PartInfo::SetChanceToHit(float afChance) {
    fChanceToHit = afChance;
}

float PartInfo::QChanceToHit() const {
    return fChanceToHit;
}

void PartInfo::SetChanceToHitMod(float afChance) {
    fChanceToHitMod = afChance;
}

float PartInfo::QChanceToHitMod() const {
    return fChanceToHitMod;
}

bool PartInfo::QChanceUIDirty() const {
    return bChanceUIDirty;
}

void PartInfo::SetChanceUIDirty(bool abDirty) {
    bChanceUIDirty = abDirty;
}

void PartInfo::SetVATSEffect(const BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> &aspEffect) {
    spVatsEffectTarget = aspEffect;
}

const BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> &PartInfo::QVATSEffect() const {
    return spVatsEffectTarget;
}

bool PartInfo::QRaycastSuccess() const {
    return bRaycastSuccess;
}

void PartInfo::ResetOcclusionResults() {
    OcclusionResults[0] = 0xFFFFFFFF;
    OcclusionResults[1] = 0xFFFFFFFF;
}

const NiPoint2 &ThumbstickInputHandler::QInput() {
    return Input;
}

float ThumbstickInputHandler::QHeldTime() {
    return fHeldTimeSec;
}

bool VatsMenuObj::QTransitioning() const {
    return MenuStates[eStateIndex].eType == MenuState::TRANSITION;
}

bool VatsMenuObj::QTransitioningTo(MenuStateIndex aeState) {
    return MenuStates[eStateIndex].eTargetState == aeState;
}

MenuStateIndex VatsMenuObj::QMenuState() const {
    return eStateIndex;
}

bool VatsMenuObj::QHasTargets() {
    return TargetsA.QSize() != 0;
}

void VatsMenuObj::SetWantFreeLook(bool abWantFreeLook) {
    bWantFreeLook = abWantFreeLook;
}

VatsMenuObj *VatsMenuObj::QThis() {
    return this;
}

void VatsMenuObj::CancelPlayback() {
    if (eStateIndex == STATE_PLAYBACK)
        VATS::QInstance().QuitVATSPlayback(true, false, false);
}

}  // namespace VATSMenuPrivate
