#include <float.h>
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsdevices/bsinputevent.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bsscenegraph.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsuimessagedata.h"
#include "bsmenu/components/bsgfxobject.h"
#include "bsmenu/imenu.h"
#include "bsmenu/iuimessagedata.h"
#include "bsmenu/menucursor.h"
#include "bsmenu/swftocodefunctionhandler.h"
#include "bsmenu/uimessage.h"
#include "bspathfinding/imovementstate.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actorstate.h"
#include "game/ai/combat/projectile.h"
#include "game/ai/combat/vats.h"
#include "game/ai/playercharacter.h"
#include "game/gameenums.h"
#include "game/interface/menus/vatsmenu.h"
#include "game/interface/menus/vatsmenu.local.h"
#include "game/misc/main.h"
#include "game/misc/scenegraph.h"
#include "game/misc/taskqueueinterface.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "scaleform/gfx/gfx_event.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/oldscreeneffectcontrol.h"
#include "shared/misc/vatseffectcontrol.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsbodypart.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"
#ifdef BETAVERSION
#include "bsmenu/idebugtext.h"
#endif

extern SettingT<INISettingCollection> fVatsEffectBurstFadeRate;
extern SettingT<INISettingCollection> fVatsEffectBurstIntensity;
extern BGSDefaultObject VATSRestrictedTarget_DO;
extern const VATSMenuPrivate::MenuState MenuStates[9];
extern NiPointer<PlayerCharacter> pPlayer;
extern BGSDefaultObject KeywordStimpakObject;
extern SettingT<GameSettingCollection> fVATSAPCostStimpak;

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

#ifdef BETAVERSION
SettingT<INISettingCollection> bVATSAlwaysHit("bVATSAlwaysHit:VATS", false);
#endif

SettingT<GameSettingCollection> fVATSAPCostStimpak("fVATSAPCostStimpak", 20.0f);
SettingT<GameSettingCollection> fVATSAPCostWeaponThrown("fVATSAPCostWeaponThrown", 30.0f);
SettingT<INISettingCollection> fVATSBackgroundRectScale("fVATSBackgroundRectScale:Interface", 1.0f);
SettingT<INISettingCollection> fVATSMouseLimbPickMinimumPrecision("fVATSMouseLimbPickMinimumPrecision:Interface", 0.9985f);
SettingT<INISettingCollection> uVATSMouseLimbPickEdgeSwitch("uVATSMouseLimbPickEdgeSwitch:Interface", 20u);

namespace VATSMenuPrivate {

bool ShouldRestrictTargeting(const NiPointer<TESObjectREFR> &aspTarget) {
    return aspTarget->HasKeyword(static_cast<const BGSKeyword *>(VATSRestrictedTarget_DO.QForm()), 0);
}

PotentialVATSTarget::PotentialVATSTarget(BSPointerHandle<TESObjectREFR> ahTarget, float afDistance) :
    hTarget(ahTarget), fDistance(afDistance), bVisible(false) {}

BSTArray<VATSMenuPrivate::PotentialVATSTarget, BSTArrayHeapAllocator> PotentialTargets;

bool CanShowMenu() {
    return pPlayer && !pPlayer->GetCharacterState() && !pPlayer->IsOnMount() && !pPlayer->GetSwimming()
        && BSInputEnableManager::QInstance().UserEventEnabled(2048) && BSInputEnableManager::QInstance().OtherEventEnabled(16);
}

GameState::GameState() : fWorldFOV(0.0f), fActionPointRestoreMult(100.0f), bCullFirstPerson(false), bCullBloodSplatter(false) {}

TargetHeading::TargetHeading() : uiTargetIndex(0xFFFFFFFF), fHeadingOffset(FLT_MAX) {}

PartInfo::PartInfo(const BGSBodyPart *apPart, const NiPointer<NiAVObject> &aspPartObj) :
    pPart(apPart), spPartObj(aspPartObj), fPercentVisible(-1.0f), fChanceToHit(-1.0f), fChanceToHitMod(0.0f), bChanceUIDirty(false), bRaycastSuccess(false) {
    ResetOcclusionResults();
}

PartInfo::~PartInfo() {}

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

#ifdef BETAVERSION
const unsigned int PartInfo::QOcclusionResult(VatsEffectTarget::QueryIndex aeIndex) const {
    if (aeIndex < VatsEffectTarget::OCC_COUNT)
        return OcclusionResults[aeIndex];
    return 0;
}
#endif

bool PartInfo::QRaycastSuccess() const {
    return bRaycastSuccess;
}

}  // namespace VATSMenuPrivate

void VATSMenuPrivate::PartInfo::IssueOcclusionQueries() {
    VatsEffectTarget *pVatsEffectTarget = spVatsEffectTarget.GetPtr();
    if (!pVatsEffectTarget->QOcclusionQuery(VatsEffectTarget::OCC_QUERY_TOTAL)) {
        if (!pVatsEffectTarget->QOcclusionQuery(VatsEffectTarget::OCC_QUERY_VISIBLE)) {
            pVatsEffectTarget->CreateOcclusionQueries();
            TaskQueueInterface::GetInstance()->QueueVATSOcclusionQuery(spVatsEffectTarget);
        }
    }
    IssueRaycast();
}

namespace VATSMenuPrivate {

void PartInfo::ResetOcclusionResults() {
    OcclusionResults[0] = 0xFFFFFFFF;
    OcclusionResults[1] = 0xFFFFFFFF;
}

ActionInfo::ActionInfo(ActionPoints::Action aeAction, float afCost, const NiPointer<TESObjectREFR> &aspTarget) :
    spTarget(aspTarget), pPart(nullptr), eAction(aeAction), uiNumRoundsToFire(0), uiLoadedAmmoCount(0), fActionPointCost(afCost), fChanceToHit(-1.0f),
    fDamageMult(1.0f), bAttackSuccess(false), bCritical(false) {}

ASFunctionHandler::ASFunctionHandler(VatsMenuObj &arImpl) : refVatsMenuObj(arImpl) {}

ThumbstickInputHandler::ThumbstickInputHandler() {
    NiPoint2 kZERO = NiPoint2::ZERO;
    fHeldTimeSec = 0.0f;
    bInputAllowed = true;
    Input = kZERO;
}

const NiPoint2 &ThumbstickInputHandler::QInput() {
    return Input;
}

float ThumbstickInputHandler::QHeldTime() {
    return fHeldTimeSec;
}

void ThumbstickInputHandler::SetInputAllowed(bool abAllowed) {
    bInputAllowed = abAllowed;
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

VatsMenuObj::FXPartInfo::PartInfoInit::PartInfoInit() : fHealth(0.0f), bOffsetPosition(false) {}

}  // namespace VATSMenuPrivate

void VATSMenuPrivate::VatsMenuObj::FXPartInfo::SetSelected(bool abSelected) {
    if (bSelected != abSelected) {
        bSelected = abSelected;
        Scaleform::GFx::Value gfxselected(abSelected);
        Invoke("SetSelected", 0, &gfxselected, 1);
    }
}

namespace VATSMenuPrivate {

VatsMenuObj *VatsMenuObj::QThis() {
    return this;
}

}  // namespace VATSMenuPrivate

void VATSMenuPrivate::VatsMenuObj::CycleBodyPart(bool aDirection) {
    unsigned int uinewIndex = FindNewPartSelection(static_cast<ArrayIterDirection>(!aDirection));
    if (uinewIndex == -1)
        return;
    SelectPart(uinewIndex);
    SetMenuState(STATE_TARGET_SELECT);
    VatsEffectControl::QScreenEffects().TriggerBurst(fVatsEffectBurstIntensity.uValue.f, fVatsEffectBurstFadeRate.uValue.f);
}

namespace VATSMenuPrivate {

void VatsMenuObj::CancelPlayback() {
    if (eStateIndex == STATE_PLAYBACK)
        VATS::QInstance().QuitVATSPlayback(true, false, false);
}

bool VatsMenuObj::GetCurrentTarget(NiPointer<TESObjectREFR> &aspTarget) {
    if (uiHeadingTargetIndex < TargetsByHeadingA.QSize())
        aspTarget = TargetsA[TargetsByHeadingA[uiHeadingTargetIndex].uiTargetIndex];
    else
        aspTarget = 0;
    return aspTarget != 0;
}

const BGSBodyPart *VatsMenuObj::GetCurrentBodyPart() const {
    return uiSelectedPartIndex < TargetBodyPartsA.QSize() ? TargetBodyPartsA[uiSelectedPartIndex].QPart() : nullptr;
}

}  // namespace VATSMenuPrivate

bool VATSMenuPrivate::VatsMenuObj::MousePickTarget() {
    NiCamera *pCamera = Main::GetWorldSceneGraph()->GetCamera();
    NiPoint3 dir;
    NiPoint3 origin;
    pCamera->WindowPointToRay(MenuCursor::QInstance().QCursorX(), MenuCursor::QInstance().QCursorY(), origin, dir,
        BSGraphics::gState.uiBackBufferWidth, BSGraphics::gState.uiBackBufferHeight);
    dir.Unitize();
    float currentClosestZ = FLT_MAX;
    unsigned int uinewTargetHeadingIndex = 0xFFFFFFFF;
    for (unsigned int i = 0; i < TargetsA.QSize(); ++i) {
        NiAVObject *pRagDoll = TargetsA[TargetsByHeadingA[i].uiTargetIndex]->GetCurrent3D();
        float pickLength = 10000.0f;
        if (Projectile::PickSceneGraph(pRagDoll, origin, dir, pickLength, false)) {
            float screenZ;
            float screenX;
            float screenY;
            pCamera->WorldPtToScreenPt3(pRagDoll->GetWorldTranslate(), screenX, screenY, screenZ, 1e-05f);
            if (screenZ < currentClosestZ) {
                currentClosestZ = screenZ;
                uinewTargetHeadingIndex = i;
            }
        }
    }
    if (uinewTargetHeadingIndex != 0xFFFFFFFF && uinewTargetHeadingIndex != uiHeadingTargetIndex) {
        SelectTarget(uinewTargetHeadingIndex);
        return true;
    }
    return false;
}

void VATSMenuPrivate::VatsMenuObj::HandleMessage(UIMessage &arMessage) {
    if (arMessage.QData() && arMessage.QType() == UIMT_SCALEFORM_EVENT) {
        BSUIScaleformData *pdata = static_cast<BSUIScaleformData *>(arMessage.QData());
        if (eStateIndex == STATE_TARGET_SELECT || eStateIndex == STATE_FREE_LOOK) {
            Scaleform::GFx::Event *key = pdata->pScaleformEvent;
            if (key && key->Type == Scaleform::GFx::Event::KeyDown) {
                ArrayIterDirection forward;
                switch (key[1].Type) {
                case static_cast<Scaleform::GFx::Event::EventType>(37):
                case static_cast<Scaleform::GFx::Event::EventType>(40):
                    forward = ITER_PREV_ITEM;
                    break;
                case static_cast<Scaleform::GFx::Event::EventType>(38):
                case static_cast<Scaleform::GFx::Event::EventType>(39):
                    forward = ITER_NEXT_ITEM;
                    break;
                default:
                    return;
                }
                unsigned int uinewIndex = FindNewPartSelection(forward);
                if (uinewIndex != -1) {
                    SelectPart(uinewIndex);
                    SetMenuState(STATE_TARGET_SELECT);
                    VatsEffectControl::QScreenEffects().TriggerBurst(fVatsEffectBurstIntensity.uValue.f, fVatsEffectBurstFadeRate.uValue.f);
                }
            }
        }
    }
}

void VATSMenuPrivate::VatsMenuObj::HandleEvent(const CursorMoveEvent *apEvent) {
    if (eStateIndex != STATE_PLAYBACK) {
        MousePickLimb(apEvent);
        apEvent->SetHandled_Stop();
        return;
    }
    apEvent->SetHandled_Stop();
}

namespace VATSMenuPrivate {

BSEventNotifyControl VatsMenuObj::ProcessEvent(const TESContainerChangedEvent &arContainerChangedEvent,
                                               BSTEventSource<TESContainerChangedEvent> *apTEventSource) {
    if (arContainerChangedEvent.uiOldContainerFormID == pPlayer->GetFormID() && arContainerChangedEvent.uiNewContainerFormID == 0) {
        BGSKeywordForm *pFormAsKeywordForm =
            BGSKeywordForm::GetFormAsKeywordForm(TESForm::GetFormByNumericID(arContainerChangedEvent.uiBaseObjFormID));
        if (pFormAsKeywordForm && pFormAsKeywordForm->HasKeyword(static_cast<const BGSKeyword *>(KeywordStimpakObject.QForm()), 0))
            pPlayer->ModActorValue(AVM_DAMAGE, pPlayer->GetActionCostActorValue(), -fVATSAPCostStimpak.Float());
    }
    return Continue;
}

void ASFunctionHandler::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("SelectPart", 0);
    MapCodeMethodToASFunction("QueueAction", 2);
    MapCodeMethodToASFunction("StartPlayback", 3);
    MapCodeMethodToASFunction("CycleTarget", 5);
    MapCodeMethodToASFunction("ExecuteCritical", 6);
    MapCodeMethodToASFunction("CancelPlayback", 7);
    MapCodeMethodToASFunction("onCancel", 1);
    MapCodeMethodToASFunction("CycleBodyPart", 4);
}

}  // namespace VATSMenuPrivate

void VATSMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime) {
    IMenu::AdvanceMovie(afTimeDelta, auiTime);
    pVatsMenuObj->Update(afTimeDelta);
}

bool VATSMenu::ShouldHandleEvent(const InputEvent *apEvent) {
    return pVatsMenuObj->ShouldHandleEvent(apEvent);
}

void VATSMenu::HandleEvent(const CursorMoveEvent *apEvent) {
    pVatsMenuObj->HandleEvent(apEvent);
}

void VATSMenu::HandleEvent(const ThumbstickEvent *apEvent) {
    pVatsMenuObj->HandleEvent(apEvent);
}

void VATSMenu::PreDisplay() {
    pVatsMenuObj->PreDisplay();
}

#ifdef BETAVERSION
void VATSMenu::DisplayDebugText(IDebugText &arDebugText) {
    pVatsMenuObj->DisplayDebugText(arDebugText);
}
#endif
