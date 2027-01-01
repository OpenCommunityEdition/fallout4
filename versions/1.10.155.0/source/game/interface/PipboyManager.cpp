#include <math.h>
#include "bsanimation/bsanimationgraphevent.h"
#include "bscore/bsautolock.h"
#include "bscore/bsrandom.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bstimer.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bscore/bstvalueevent.h"
#include "bscore/memorymanager.h"
#include "bsdevices/bsgamepaddevice.h"
#include "bsdevices/bsinputdevicemanager.h"
#include "bsdevices/bsinputevent.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsuimessagedata.h"
#include "bsmenu/menucursor.h"
#include "bsmenu/ui.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/movement/playercontrols.h"
#include "game/ai/playercharacter.h"
#include "game/interface/interface3drenderer.h"
#include "game/interface/inventory3dmanager.h"
#include "game/interface/menus/holotapemenu.h"
#include "game/interface/menus/holotapemenu.local.h"
#include "game/interface/menus/workbenchmenubase.h"
#include "game/interface/pipboymanager.h"
#include "game/interface/pipboymanager.local.h"
#include "game/misc/taskqueueinterface.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/misc/bgsactiondata.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/oldscreeneffectcontrol.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsnote.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/gameplay/genericstack.h"
#include "shared/tesforms/objects/bgsterminal.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace InterfaceStrings { const BSFixedString &QOnPipboyOpening(); }
namespace InterfaceStrings { const BSFixedString &QPipboyHolotapeMenu(); }
namespace InterfaceStrings { const BSFixedString &QPipboyMenu(); }
namespace InterfaceStrings { const BSFixedString &QVoiceHolotape(); }
namespace InterfaceStrings { const BSFixedString &QExamineMenu(); }
extern SettingT<INISettingCollection> uPipboyConstraintHeight;
extern SettingT<INISettingCollection> uPipboyConstraintHeight_PowerArmor;
extern SettingT<INISettingCollection> uPipboyConstraintTLX;
extern SettingT<INISettingCollection> uPipboyConstraintTLX_PowerArmor;
extern SettingT<INISettingCollection> uPipboyConstraintTLY;
extern SettingT<INISettingCollection> uPipboyConstraintTLY_PowerArmor;
extern SettingT<INISettingCollection> uPipboyConstraintWidth;
extern SettingT<INISettingCollection> uPipboyConstraintWidth_PowerArmor;
extern SettingT<GameSettingCollection> iPipboyCategoryVariationChance;
extern SettingT<GameSettingCollection> iPipboyTabVariationChance;
namespace UIUtils { void PlayPipboySound(const char *apSoundNameA); }
static BSFixedString strLowerPipboy_S;
extern SettingT<INISettingCollection> fPipboyRotateFollowSpeed;
extern SettingT<INISettingCollection> fPipboyRotateSpeed;
namespace InterfaceStrings { const BSFixedString &QTerminalMenu(); }
extern NiPointer<PlayerCharacter> pPlayer;
namespace PowerArmor { bool QActorInPowerArmor(const Actor &); }
extern SettingT<INISettingCollection> fPipboyLargeBurstIntensity;
extern SettingT<INISettingCollection> fPipboyLargeBurstFadeRate;
extern SettingT<INISettingCollection> fPipboySmallBurstIntensity;
extern SettingT<INISettingCollection> fPipboySmallBurstFadeRate;
extern SettingT<INISettingCollection> fPipboyShudderIntensity;
extern SettingT<INISettingCollection> fPipboyShudderDuration;
extern SettingT<INISettingCollection> fPipboyVerticalHoldCount;
extern SettingT<INISettingCollection> fPipboyVerticalHoldRate;

SettingT<INISettingCollection> fPipboyLoopFadeTimeSeconds("fPipboyLoopFadeTimeSeconds:Pipboy", 0.5f);
SettingT<INISettingCollection> fPipboyScanlineFrequency("fScanlineFrequency:Pipboy", 200.0f);
SettingT<INISettingCollection> fPipboyRotateFollowSpeed("fPipboyRotateFollowSpeed:Pipboy", 1.1f);
SettingT<INISettingCollection> fPipboyRotateSpeed("fPipboyRotateSpeed:Pipboy", 0.5f);
SettingT<INISettingCollection> bPipboyDisableFX("bPipboyDisableFX:Pipboy", false);
SettingT<INISettingCollection> fPipboyScreenDiffuseIntensity("fPipboyScreenDiffuseIntensity:Display", 0.15f);
SettingT<INISettingCollection> fPipboyScreenDiffuseIntensityPA("fPipboyScreenDiffuseIntensityPA:Display", 1.0f);
SettingT<INISettingCollection> fPipboyScreenEmitIntensity("fPipboyScreenEmitIntensity:Display", 1.25f);
SettingT<INISettingCollection> fPipboyScreenEmitIntensityPA("fPipboyScreenEmitIntensityPA:Display", 3.0f);
SettingT<INISettingCollection> fPipboyLargeBurstIntensity("fPipboyLargeBurstIntensity:Pipboy", 1.0f);
SettingT<INISettingCollection> fPipboyLargeBurstFadeRate("fPipboyLargeBurstFadeRate:Pipboy", 4.0f);
SettingT<INISettingCollection> fPipboySmallBurstIntensity("fPipboySmallBurstIntensity:Pipboy", 0.25f);
SettingT<INISettingCollection> fPipboySmallBurstFadeRate("fPipboySmallBurstFadeRate:Pipboy", 2.0f);
SettingT<INISettingCollection> fPipboyPulseIntensity("fPipboyPulseIntensity:Pipboy", 0.5f);
SettingT<INISettingCollection> fPipboyPulseRate("fPipboyPulseRate:Pipboy", 0.5f);
SettingT<INISettingCollection> fPipboyFlickerFrequency("fPipboyFlickerFrequency:Pipboy", 22.0f);
SettingT<INISettingCollection> fPipboyFlickerBrightness("fPipboyFlickerBrightness:Pipboy", -0.1f);
SettingT<INISettingCollection> fPipboyFlickerDelayMin("fPipboyFlickerDelayMin:Pipboy", 15.0f);
SettingT<INISettingCollection> fPipboyFlickerDelayMax("fPipboyFlickerDelayMax:Pipboy", 25.0f);
SettingT<INISettingCollection> fPipboyFlickerDurationMin("fPipboyFlickerDurationMin:Pipboy", 0.1f);
SettingT<INISettingCollection> fPipboyFlickerDurationMax("fPipboyFlickerDurationMax:Pipboy", 0.6f);
SettingT<INISettingCollection> fPipboyVerticalScanRate("fPipboyVerticalScanRate:Pipboy", 0.5f);
SettingT<INISettingCollection> fPipboyVerticalScanDelayMin("fPipboyVerticalScanDelayMin:Pipboy", 3.0f);
SettingT<INISettingCollection> fPipboyVerticalScanDelayMax("fPipboyVerticalScanDelayMax:Pipboy", 10.0f);
SettingT<INISettingCollection> fPipboyShudderIntensity("fPipboyShudderIntensity:Pipboy", 0.2f);
SettingT<INISettingCollection> fPipboyShudderDuration("fPipboyShudderDuration:Pipboy", 16.0f);
SettingT<INISettingCollection> fPipboyVerticalHoldRate("fPipboyVerticalHoldRate:Pipboy", 8.0f);
SettingT<INISettingCollection> fPipboyVerticalHoldCount("fPipboyVerticalHoldCount:Pipboy", 3.0f);
SettingT<INISettingCollection> fPipboy3DItemScreenPosX("fPipboy3DItemScreenPosX:Interface", 0.72f);
SettingT<INISettingCollection> fPipboy3DItemScreenPosY("fPipboy3DItemScreenPosY:Interface", 0.35f);
SettingT<INISettingCollection> fPipboy3DItemScale("fPipboy3DItemScreenScale:Interface", 0.6f);
SettingT<INISettingCollection> fPipboy3DItemPAScreenPosX("fPipboy3DItemScreenPosX:Interface", 0.7f);
SettingT<INISettingCollection> fPipboy3DItemPAScreenPosY("fPipboy3DItemScreenPosY:Interface", 0.4f);
SettingT<INISettingCollection> fPipboy3DItemPAScale("fPipboy3DItemScreenScale:Interface", 0.5f);
SettingT<INISettingCollection> uPipboyConstraintTLX("uPipboyConstraintTLX:Pipboy", 75u);
SettingT<INISettingCollection> uPipboyConstraintTLY("uPipboyConstraintTLY:Pipboy", 95u);
SettingT<INISettingCollection> uPipboyConstraintWidth("uPipboyConstraintWidth:Pipboy", 725u);
SettingT<INISettingCollection> uPipboyConstraintHeight("uPipboyConstraintHeight:Pipboy", 510u);
SettingT<INISettingCollection> uPipboyConstraintTLX_PowerArmor("uPipboyConstraintTLX_PowerArmor:Pipboy", 160u);
SettingT<INISettingCollection> uPipboyConstraintTLY_PowerArmor("uPipboyConstraintTLY_PowerArmor:Pipboy", 160u);
SettingT<INISettingCollection> uPipboyConstraintWidth_PowerArmor("uPipboyConstraintWidth_PowerArmor:Pipboy", 555u);
SettingT<INISettingCollection> uPipboyConstraintHeight_PowerArmor("uPipboyConstraintHeight_PowerArmor:Pipboy", 380u);
SettingT<INISettingCollection> fPipboyMouseRotateSpeed("fPipboyMouseRotateSpeed:Pipboy", 0.000125f);
SettingT<INISettingCollection> fPipboyMouseAdjust("fPipboyMouseAdjust:Pipboy", 0.1f);

namespace {

BSFixedString standardScreenGeomName("Screen:0");
BSFixedString stealthScreenGeomName("ScreenStealthBoy:0");
BSFixedString screenDustGeomName("ScreenDust:0");
BSFixedString strPipboyArm("PipboyArm");
BSFixedString strPipboyInputMagnitude("fPipboyInputMagnitude");
BSFixedString strPipboyInputX("fPipboyInputX");
BSFixedString strPipboyInputY("fPipboyInputY");
BSFixedString strPipboyInputXScaled("fPipboyInputXScaled");
BSFixedString strPipboyInputYScaled("fPipboyInputYScaled");
BSFixedString strZeroToOneAngle("fZeroToOneAngle");
BSFixedString strPipboyIMod("PipboyMenuImod");
BSFixedString strForceClose("ForceClose");
BSFixedString strPowerArmorClose("PowerArmorClose");

PipboyListeningFunctor::PipboyListeningFunctor(BSTEventSink<BSAnimationGraphEvent> &arPipboySink, bool abListen) :
                                               rPipboySink(arPipboySink), bListen(abListen), bThird(true) {}

}  // namespace

const BSFixedString &PipboyManager::Get3DRendererName() const {
    return InterfaceStrings::QPipboyMenu();
}

void PipboyManager::PlayPipboyOpenAnim(const BSFixedString &arMenuToOpen) {
    static BSFixedString strpipboyOpened("pipboyOpened");
    if (!bPipboyOpening) {
        bPipboyOpening = true;
        strMenuToOpen = arMenuToOpen;
        PlayerCamera::QInstance().StartPipboyMode(false);
        strOpenAnimEvent = strpipboyOpened;
        StartAnimationGraphListening();
        TaskQueueInterface::GetInstance()->QueueShowPipboy(DO_ACTION_PIPBOY);
    }
}

void PipboyManager::PlayPipboyOpenTerminalAnim(BGSTerminal *apTerminalRef) {
    pTerminalToLoad = apTerminalRef;
    PlayPipboyOpenAnim(InterfaceStrings::QTerminalMenu());
}

void PipboyManager::PlayPipboyGenericOpenAnim(const BSFixedString &astrMenuToOpen, const BSFixedString &astrAnimType, bool abNoAnim) {
    bool bnoAnim = abNoAnim || PowerArmor::QActorInPowerArmor(*pPlayer);
    if (!bPipboyOpening) {
        bPipboyOpening = !bnoAnim;
        strMenuToOpen = astrMenuToOpen;
        strOpenAnimEvent = BSFixedString::QEmptyString();
        PlayerCamera::QInstance().StartPipboyMode(false);
        StartAnimationGraphListening();
        if (!bnoAnim)
            pPlayer->NotifyAnimationGraph(astrAnimType);
        OnPipboyOpenAnim();
    }
}

bool PipboyManager::GetLoadMenuImmediate(const BSFixedString &arMenuName) const {
    return arMenuName == InterfaceStrings::QPipboyMenu();
}

bool PipboyManager::GetAnimationsAllowed() const {
    return !PowerArmor::QActorInPowerArmor(*pPlayer);
}

void PipboyManager::OnPipboyOpened() {
    bPipboyOpening = false;
    if (operator==(strMenuToOpen, InterfaceStrings::QVoiceHolotape())) {
        UI *ui = &UI::QInstance();
        if (!ui->GetMenuOpen(InterfaceStrings::QPipboyMenu())) {
            PlayPipboyCloseAnim(false);
        } else if (operator==(strOpenAnimEvent, BSFixedString::QEmptyString()))
            pPlayer->PlayHolotape(pHolotapeToLoad);
    } else if (operator==(strMenuToOpen, InterfaceStrings::QPipboyHolotapeMenu())) {
        HolotapeMenu::ShowHolotapeInPipboy(pHolotapeToLoad->GetNoteProgram());
    } else if (operator==(strMenuToOpen, InterfaceStrings::QTerminalMenu()) && pTerminalToLoad) {
        pTerminalToLoad->Show(0);
    } else if (operator!=(strMenuToOpen, InterfaceStrings::QPipboyMenu()))
        UIMessageQueue::QInstance().AddMessage(strMenuToOpen, UIMT_SHOW);
    else
        BSUIMessageData::SendUIStringMessage(strMenuToOpen, UIMT_UPDATE, InterfaceStrings::QOnPipboyOpening());
    if (BSInputDeviceManager::QInstance().QGamepad() && BSInputDeviceManager::QInstance().QGamepad()->IsRemoteController()
        && !bPipboyZoomedIn)
        bPipboyZoomedIn = PlayerControls::QInstance().DoAction(DO_ACTION_PIPBOY_ZOOM, ActionInput::AP_QUEUE) && !bPipboyZoomedIn;
}

BSEventNotifyControl PipboyManager::ProcessEvent(const BSAnimationGraphEvent &arEventC, BSTEventSource<BSAnimationGraphEvent> *) {
    static BSFixedString strLowerPipboy_S("pipboyLowered");
    if (bPipboyOpening && operator==(arEventC.TagC, strOpenAnimEvent)) {
        OnPipboyOpened();
        return Continue;
    }
    if (operator==(arEventC.TagC, strCloseAnimEvent)) {
        OnPipboyClosed();
        return Continue;
    }
    if (eLoweringReason && operator==(arEventC.TagC, strLowerPipboy_S)) {
        ProcessLoweringReason();
        return Continue;
    }
    if (_PipboyRaising) {
        if (arEventC.TagC == "pipboyExamineStop") {
            eLoweringReason = LR_NONE;
            _PipboyRaising = false;
        }
    }
    return Continue;
}

void PipboyManager::OnPipboyCloseAnimFailed() {
    pHolotapeToLoad = 0;
    pTerminalToLoad = 0;
    strMenuToOpen = BSFixedString::QEmptyString();
    strOpenAnimEvent = BSFixedString::QEmptyString();
    strCloseAnimEvent = BSFixedString::QEmptyString();
    bPipboyOpening = false;
    bPipboyClosing = false;
}

bool PipboyManager::QPipboyActive() const {
    BSAutoLock<BSSpinLock> autoLock(bPipboyActive.QDataLock());
    return bPipboyActive.QValue();
}

void PipboyManager::LowerPipboy(PipboyManager::LOWER_REASON aeReason) {
    if (!eLoweringReason) {
        eLoweringReason = aeReason;
        MenuCursor::QInstance().ClearConstraints();
        bool ableToLower = true;
        if (eLoweringReason != LR_PERK_GRID && !PowerArmor::QActorInPowerArmor(*pPlayer))
            ableToLower = PlayerControls::QInstance().DoAction(DO_ACTION_PIPBOY_INSPECT, ActionInput::AP_TRY);
        else
            ProcessLoweringReason();
        if (aeReason == LR_INSPECT) {
            if (ableToLower) {
                WorkbenchMenuBase::InitParams *pparams;
                pparams = new WorkbenchMenuBase::InitParams;
                pparams->hItem = hInspectRequestItem;
                unsigned int uiValue = InspectRequestStack;
                pparams->InspectMode = true;
                pparams->Stack = uiValue;
                BSUIMessageData::SendUIPtrMessage(InterfaceStrings::QExamineMenu(), UIMT_SHOW, pparams);
            } else {
                eLoweringReason = LR_NONE;
                UpdateCursorConstraint(true);
            }
        }
    }
}

void PipboyManager::RaisePipboy() {
    if (!eLoweringReason)
        return;
    _PipboyRaising = true;
    Interface3D::Renderer *prenderer = Interface3D::Renderer::GetByName(InterfaceStrings::QPipboyMenu());
    if (prenderer)
        prenderer->Enable(false);
    if (BSInputDeviceManager::QInstance().QUsingGamepad()) {
        if (PowerArmor::QActorInPowerArmor(*pPlayer))
            MenuCursor::QInstance().SetCursorConstraintsRaw(uPipboyConstraintTLX_PowerArmor.uValue.i,
                uPipboyConstraintTLY_PowerArmor.uValue.i, uPipboyConstraintWidth_PowerArmor.uValue.i,
                uPipboyConstraintHeight_PowerArmor.uValue.i);
        else
            MenuCursor::QInstance().SetCursorConstraintsRaw(uPipboyConstraintTLX.uValue.i, uPipboyConstraintTLY.uValue.i,
                uPipboyConstraintWidth.uValue.i, uPipboyConstraintHeight.uValue.i);
    } else {
        MenuCursor::QInstance().ClearConstraints();
    }
    if (eLoweringReason != LR_PERK_GRID && !PowerArmor::QActorInPowerArmor(*pPlayer)) {
        PlayerControls::QInstance().DoAction(DO_ACTION_PIPBOY, ActionInput::AP_TRY);
        return;
    }
    eLoweringReason = LR_NONE;
    _PipboyRaising = false;
}

void PipboyManager::ProcessRaise() {
    eLoweringReason = LR_NONE;
    _PipboyRaising = false;
}

void PipboyManager::SetPipboyActive(bool aActive) {
    bPipboyActive.SetValueIfDifferent(aActive);
}

void PipboyManager::EnableRenderer(bool abEnable) {
    Interface3D::Renderer *pByName = Interface3D::Renderer::GetByName(InterfaceStrings::QPipboyMenu());
    if (pByName) {
        if (abEnable)
            pByName->Enable(false);
        else
            pByName->Disable();
    }
}

void PipboyManager::TriggerScreenEffect(PipboyManager::PipboyScreenEffectTriggerType aeType) {
    int rand = RandomInt(0, 100);
    switch (aeType) {
    case PSETT_PIPBOY_OPEN:
        TriggerVHold();
        break;
    case PSETT_TAB_CHANGE:
        if (rand < iPipboyTabVariationChance.uValue.i)
            TriggerShudder();
        else
            TriggerSmallBurst();
        UIUtils::PlayPipboySound("UIPipBoyScreenBurstStatic");
        break;
    case PSETT_CATEGORY_CHANGE:
        if (rand < iPipboyCategoryVariationChance.uValue.i)
            TriggerVHold();
        else
            TriggerLargeBurst();
        UIUtils::PlayPipboySound("UIPipBoyScreenBurstStatic");
        break;
    case PSETT_SMALL_TRANSITION:
        if (rand < iPipboyTabVariationChance.uValue.i)
            TriggerShudder();
        break;
    case PSETT_MAP_CHANGE:
        TriggerVHold();
        UIUtils::PlayPipboySound("UIPipBoyScreenBurstStatic");
        break;
    }
}

void PipboyManager::TriggerLargeBurst() {
    Interface3D::Renderer *pByName = Interface3D::Renderer::GetByName(InterfaceStrings::QPipboyMenu());
    if (pByName) {
        float fFloat = fPipboyLargeBurstIntensity.Float();
        float fFloat2 = fPipboyLargeBurstFadeRate.Float();
        OldScreenEffectControl &kOffscreen_QPipboyEffectControl = pByName->Offscreen_QPipboyEffectControl();
        kOffscreen_QPipboyEffectControl.TriggerBurst(fFloat, fFloat2);
    }
}

void PipboyManager::TriggerSmallBurst() {
    Interface3D::Renderer *pByName = Interface3D::Renderer::GetByName(InterfaceStrings::QPipboyMenu());
    if (pByName) {
        float fFloat = fPipboySmallBurstIntensity.Float();
        float fFloat2 = fPipboySmallBurstFadeRate.Float();
        OldScreenEffectControl &kOffscreen_QPipboyEffectControl = pByName->Offscreen_QPipboyEffectControl();
        kOffscreen_QPipboyEffectControl.TriggerBurst(fFloat, fFloat2);
    }
}

void PipboyManager::TriggerShudder() {
    Interface3D::Renderer *pByName = Interface3D::Renderer::GetByName(InterfaceStrings::QPipboyMenu());
    if (pByName) {
        float fFloat = fPipboyShudderIntensity.Float();
        float fFloat2 = fPipboyShudderDuration.Float();
        OldScreenEffectControl &kOffscreen_QPipboyEffectControl = pByName->Offscreen_QPipboyEffectControl();
        kOffscreen_QPipboyEffectControl.TriggerShudder(fFloat, fFloat2);
    }
}

void PipboyManager::TriggerVHold() {
    Interface3D::Renderer *pByName = Interface3D::Renderer::GetByName(InterfaceStrings::QPipboyMenu());
    if (pByName) {
        float fFloat = fPipboyVerticalHoldCount.Float();
        float fFloat2 = fPipboyVerticalHoldRate.Float();
        OldScreenEffectControl &kOffscreen_QPipboyEffectControl = pByName->Offscreen_QPipboyEffectControl();
        kOffscreen_QPipboyEffectControl.TriggerVerticalHold(fFloat2, fFloat);
    }
}

void PipboyManager::SmoothInput() {
    float fsmoothingMultRemainder = fPipboyRotateSpeed.uValue.f * appTimer.QRealTimeDeltaSeconds();
    float fsmoothingMult = fPipboyRotateFollowSpeed.uValue.f;
    float fsmoothingMultFloor = floorf(fsmoothingMult);
    float fspeedMult = fsmoothingMultFloor * fsmoothingMultRemainder;
    float newWeight = (fsmoothingMult - fsmoothingMultFloor) * fsmoothingMultRemainder;
    float totalWeight = fsmoothingMult * fsmoothingMultRemainder;
    BSTPoint2<float, BSTPointDefaultOps<float> > weighted(InputVector.x * fspeedMult, InputVector.y * fspeedMult);
    weighted.x += BSTPoint2<float, BSTPointDefaultOps<float> >(NewInput.x * newWeight, NewInput.y * newWeight).x;
    weighted.y += BSTPoint2<float, BSTPointDefaultOps<float> >(NewInput.x * newWeight, NewInput.y * newWeight).y;
    float scale = 1.0f / totalWeight;
    InputVector = BSTPoint2<float, BSTPointDefaultOps<float> >(weighted.x * scale, weighted.y * scale);
}

bool PipboyManager::ShouldHandleEvent(const InputEvent *apEvent) {
    bool bShouldHandleEvent = _3DModelManager.ShouldHandleEvent(apEvent);
    return bShouldHandleEvent || bPipboyExamineMode != bShouldHandleEvent;
}

void PipboyManager::UpdateCursorConstraint(bool abEnable) {
    if (abEnable && BSInputDeviceManager::QInstance().QUsingGamepad()) {
        if (PowerArmor::QActorInPowerArmor(*pPlayer))
            MenuCursor::QInstance().SetCursorConstraintsRaw(uPipboyConstraintTLX_PowerArmor.UInt(), uPipboyConstraintTLY_PowerArmor.UInt(),
                uPipboyConstraintWidth_PowerArmor.UInt(), uPipboyConstraintHeight_PowerArmor.UInt());
        else
            MenuCursor::QInstance().SetCursorConstraintsRaw(uPipboyConstraintTLX.UInt(), uPipboyConstraintTLY.UInt(),
                uPipboyConstraintWidth.UInt(), uPipboyConstraintHeight.UInt());
    } else {
        MenuCursor::QInstance().ClearConstraints();
    }
}

bool PipboyManager::ShouldAnimateLowering() const {
    return eLoweringReason != LR_PERK_GRID && !PowerArmor::QActorInPowerArmor(*pPlayer);
}
