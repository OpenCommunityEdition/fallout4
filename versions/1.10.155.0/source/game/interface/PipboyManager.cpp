#include "bsanimation/bsanimationgraphevent.h"
#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bstvalueevent.h"
#include "bsdevices/bsinputdevicemanager.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/menucursor.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/camera/playercamera.h"
#include "game/ai/playercharacter.h"
#include "game/interface/interface3drenderer.h"
#include "game/interface/pipboymanager.h"
#include "game/interface/pipboymanager.local.h"
#include "game/misc/taskqueueinterface.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/oldscreeneffectcontrol.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/objects/bgsterminal.h"

namespace InterfaceStrings { const BSFixedString &QPipboyMenu(); }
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
extern SettingT<INISettingCollection> uPipboyConstraintHeight_PowerArmor;
extern SettingT<INISettingCollection> uPipboyConstraintWidth_PowerArmor;
extern SettingT<INISettingCollection> uPipboyConstraintTLY_PowerArmor;
extern SettingT<INISettingCollection> uPipboyConstraintTLX_PowerArmor;
extern SettingT<INISettingCollection> uPipboyConstraintHeight;
extern SettingT<INISettingCollection> uPipboyConstraintWidth;
extern SettingT<INISettingCollection> uPipboyConstraintTLY;
extern SettingT<INISettingCollection> uPipboyConstraintTLX;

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

bool PipboyManager::GetLoadMenuImmediate(const BSFixedString &arMenuName) const {
    return arMenuName == InterfaceStrings::QPipboyMenu();
}

bool PipboyManager::GetAnimationsAllowed() const {
    return !PowerArmor::QActorInPowerArmor(*pPlayer);
}

bool PipboyManager::QPipboyActive() const {
    BSAutoLock<BSSpinLock> autoLock(bPipboyActive.QDataLock());
    return bPipboyActive.QValue();
}

void PipboyManager::ProcessRaise() {
    eLoweringReason = LR_NONE;
    _PipboyRaising = false;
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
