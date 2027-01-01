#include "bsanimation/bsanimationgraphevent.h"
#include "bscore/bstevent.h"
#include "bsmain/xinisetting.h"
#include "game/interface/pipboymanager.h"
#include "game/interface/pipboymanager.local.h"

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

void PipboyManager::ProcessRaise() {
    eLoweringReason = LR_NONE;
    _PipboyRaising = false;
}
