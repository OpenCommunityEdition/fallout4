#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstobjectarena.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsdevices/usereventdefines.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/components/bsgfxdisplayobject.h"
#include "bsmenu/imenu.h"
#include "bsmenu/uidefs.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/playercharacter.h"
#include "game/interface/countdowntimer.h"
#include "game/interface/hud/hudcomponentbase.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/interface3drenderer.h"
#include "game/interface/menus/gamemenubase.h"
#include "game/interface/menus/hudmenu.h"
#include "game/interface/menus/hudmenu.local.h"
#include "game/misc/mainstatus.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalueowner.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/tesrace.h"
#ifdef BETAVERSION
#include "scaleform/gfx/gfx_player.h"
#endif

extern SettingT<INISettingCollection> fPowerArmorCriticalDamagePercent;
namespace PowerArmorHUDUtils { extern PowerArmorHUDUtils::PowerAmorHUDStatus powerArmorHUDStatusA[6]; }
extern SettingT<INIPrefSettingCollection> iHUDColorR;
extern SettingT<INIPrefSettingCollection> iHUDColorG;
extern SettingT<INIPrefSettingCollection> iHUDColorB;
extern SettingT<INISettingCollection> fPAEffectColorR;
extern SettingT<INISettingCollection> fPAEffectColorG;
extern SettingT<INISettingCollection> fPAEffectColorB;
extern SettingT<INISettingCollection> iHUDColorWarningR;
extern SettingT<INISettingCollection> iHUDColorWarningG;
extern SettingT<INISettingCollection> iHUDColorWarningB;
extern SettingT<INISettingCollection> iHUDColorAltWarningR;
extern SettingT<INISettingCollection> iHUDColorAltWarningG;
extern SettingT<INISettingCollection> iHUDColorAltWarningB;
namespace MainStatus { void RegisterForStageEvents(BSTEventSink<StageEvent> *); }
namespace MainStatus { void UnregisterForStageEvents(BSTEventSink<StageEvent> *); }
namespace PowerArmorHUDUtils { void InitPAHUDActorValuePointers(); }
namespace PreloadPowerArmor { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace ExitPowerArmor { namespace { BSTEventSource<Event> &QEventSource(); } }
extern NiPointer<PlayerCharacter> pPlayer;
namespace PowerArmor { TESRace *GetPowerArmorRace(); }
#undef BS_FILE
#define BS_FILE "Interface\\Menus\\HUDMenu.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;
namespace HUDMode { const HUDModeType &QMovementDisabled(); }
namespace SendHUDMessage { void PushHudMode(const HUDModeType &); }
namespace SendHUDMessage { void PopHudMode(const HUDModeType &); }
extern SettingT<INIPrefSettingCollection> fHUDOpacity;
extern SettingT<GameSettingCollection> sPANoPowerExitPrompt;

#ifdef BETAVERSION
namespace nsHUDModes { const HUDModeInitParams &QDefaultModesA(); }
extern SettingT<INISettingCollection> bShowAAAAPattern;
#endif

SettingT<INISettingCollection> sPowerArmorGeometryNif("sPowerArmorGeometryNif:Interface", "Interface/Objects/PADashDials01.nif");
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateX("fUIPowerArmorGeometry_TranslateX:Interface", 0.0f);
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateY("fUIPowerArmorGeometry_TranslateY:Interface", 350.0f);
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateZ("fUIPowerArmorGeometry_TranslateZ:Interface", 0.0f);
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateX16x10("fUIPowerArmorGeometry_TranslateX:Interface", 0.0f);
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateY16x10("fUIPowerArmorGeometry_TranslateY:Interface", 385.0f);
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateZ16x10("fUIPowerArmorGeometry_TranslateZ:Interface", -6.5f);
SettingT<INIPrefSettingCollection> iHUDColorR("iHUDColorR:Interface", 0);
SettingT<INIPrefSettingCollection> iHUDColorG("iHUDColorG:Interface", 0);
SettingT<INIPrefSettingCollection> iHUDColorB("iHUDColorB:Interface", 0);
SettingT<INISettingCollection> iHUDColorWarningR("iHUDColorWarningR:Interface", 238);
SettingT<INISettingCollection> iHUDColorWarningG("iHUDColorWarningG:Interface", 86);
SettingT<INISettingCollection> iHUDColorWarningB("iHUDColorWarningB:Interface", 55);
SettingT<INISettingCollection> iHUDColorAltWarningR("iHUDColorAltWarningR:Interface", 255);
SettingT<INISettingCollection> iHUDColorAltWarningG("iHUDColorAltWarningG:Interface", 242);
SettingT<INISettingCollection> iHUDColorAltWarningB("iHUDColorAltWarningB:Interface", 0);
SettingT<INISettingCollection> bShowAAAAPattern("bShowAAAAPattern:Interface", false);
SettingT<INISettingCollection> fPAEmergencyLightBlinkPercent("fPAEmergencyLightBlinkPercent:Interface", 0.15f);
SettingT<INISettingCollection> uPAEmergencyLIghtBlinkTimer("uPAEmergencyLIghtBlinkTimer", 1000u);
SettingT<GameSettingCollection> iFavoritesDisplayTime("iFavoritesDisplayTime:Interface", 3000);
SettingT<GameSettingCollection> iHUDElementDisplayTime("iHUDElementDisplayTime", 5000);
SettingT<GameSettingCollection> iHUDElementDisplayTimeShort("iHUDElementDisplayTimeShort", 2500);
SettingT<INISettingCollection> uLocationTextThrottleTimeMS("uLocationTextThrottleTimeMS:Interface", 30000u);
SettingT<INISettingCollection> fShadedBackgroundDimFactor("fShadedBackgroundDimFactor:Interface", 4.5f);

namespace HUDMenuUtils {

NiColor GetPowerArmorHUDColor() {
    return NiColor(static_cast<float>(static_cast<unsigned char>(static_cast<__int64>(fPAEffectColorR.Float() * 255.0f))) * 0.003921569f,
        static_cast<float>(static_cast<unsigned char>(static_cast<__int64>(fPAEffectColorG.Float() * 255.0f))) * 0.003921569f,
        static_cast<float>(static_cast<unsigned char>(static_cast<__int64>(fPAEffectColorB.Float() * 255.0f))) * 0.003921569f);
}

NiColor GetPlayerSetColor() {
    return NiColor(static_cast<float>(iHUDColorR.Bool()) * 0.003921569f, static_cast<float>(iHUDColorG.Bool()) * 0.003921569f,
        static_cast<float>(iHUDColorB.Bool()) * 0.003921569f);
}

NiColor GetHUDWarningColor() {
    return NiColor(static_cast<float>(iHUDColorWarningR.Bool()) * 0.003921569f,
        static_cast<float>(iHUDColorWarningG.Bool()) * 0.003921569f, static_cast<float>(iHUDColorWarningB.Bool()) * 0.003921569f);
}

NiColor GetHUDAltWarningColor() {
    return NiColor(static_cast<float>(iHUDColorAltWarningR.Bool()) * 0.003921569f,
        static_cast<float>(iHUDColorAltWarningG.Bool()) * 0.003921569f, static_cast<float>(iHUDColorAltWarningB.Bool()) * 0.003921569f);
}

}  // namespace HUDMenuUtils

namespace {

BSFixedString HealthMeterFunc("SetHealthMeterPercent");
BSFixedString MagickaMeterFunc("SetMagickaMeterPercent");
BSFixedString StaminaMeterFunc("SetStaminaMeterPercent");
BSFixedString MagickaFlashFunc("StartMagickaBlinking");
BSFixedString StaminaFlashFunc("StartStaminaBlinking");
BSFixedString StaminaHideFunc("FadeOutStamina");

const BSFixedString &QfHUD_HPDial() {
    static BSFixedString fHUD_HPDialStr("fHUD_HPDial");
    return fHUD_HPDialStr;
}

const BSFixedString &QfHUD_PowerDial() {
    static BSFixedString fHUD_PowerDialStr("fHUD_PowerDial");
    return fHUD_PowerDialStr;
}

const BSFixedString &QfHUD_RadioDial() {
    static BSFixedString fHUD_RadioDialStr("fHUD_RadioDial");
    return fHUD_RadioDialStr;
}

const BSFixedString &QfHUD_RadsDial() {
    static BSFixedString fHUD_RadsDialStr("fHUD_RadsDial");
    return fHUD_RadsDialStr;
}

const BSFixedString &QfHUD_CompassDial() {
    static BSFixedString fHUD_CompassDialStr("fHUD_CompassDial");
    return fHUD_CompassDialStr;
}

const BSFixedString &QfHUD_MaxPowerDial() {
    static BSFixedString fHUD_MaxPowerDialStr("fHUD_MaxPowerDial");
    return fHUD_MaxPowerDialStr;
}

const BSFixedString &QfHUD_FatigueDial() {
    static BSFixedString fHUD_FatigueDialStr("fHUD_FatigueDial");
    return fHUD_FatigueDialStr;
}

const BSFixedString &QfHUD_ClipCounterHunds() {
    static BSFixedString fHUD_ClipCounterHundsStr("fHUD_ClipCounterHunds");
    return fHUD_ClipCounterHundsStr;
}

const BSFixedString &QfHUD_ClipCounterTens() {
    static BSFixedString fHUD_ClipCounterTensStr("fHUD_ClipCounterTens");
    return fHUD_ClipCounterTensStr;
}

const BSFixedString &QfHUD_ClipCounterOnes() {
    static BSFixedString fHUD_ClipCounterOnesStr("fHUD_ClipCounterOnes");
    return fHUD_ClipCounterOnesStr;
}

const BSFixedString &QfHUD_AmmoCounterHunds() {
    static BSFixedString fHUD_AmmoCounterHundsStr("fHUD_AmmoCounterHunds");
    return fHUD_AmmoCounterHundsStr;
}

const BSFixedString &QfHUD_AmmoCounterTens() {
    static BSFixedString fHUD_AmmoCounterTensStr("fHUD_AmmoCounterTens");
    return fHUD_AmmoCounterTensStr;
}

const BSFixedString &QfHUD_AmmoCounterOnes() {
    static BSFixedString fHUD_AmmoCounterOnesStr("fHUD_AmmoCounterOnes");
    return fHUD_AmmoCounterOnesStr;
}

const BSFixedString &QfHUD_RadsCounterTens() {
    static BSFixedString fHUD_RadsCounterTensStr("fHUD_RadsCounterTens");
    return fHUD_RadsCounterTensStr;
}

const BSFixedString &QfHUD_RadsCounterOnes() {
    static BSFixedString fHUD_RadsCounterOnesStr("fHUD_RadsCounterOnes");
    return fHUD_RadsCounterOnesStr;
}

const BSFixedString &QfHUD_cArmLColor() {
    static BSFixedString fHUD_cArmLColorStr("fHUD_cArmLColor");
    return fHUD_cArmLColorStr;
}

const BSFixedString &QfHUD_cArmLLamp() {
    static BSFixedString fHUD_cArmLLampStr("fHUD_cArmLLamp");
    return fHUD_cArmLLampStr;
}

const BSFixedString &QfHUD_cArmRColor() {
    static BSFixedString fHUD_cArmRColorStr("fHUD_cArmRColor");
    return fHUD_cArmRColorStr;
}

const BSFixedString &QfHUD_cArmRLamp() {
    static BSFixedString fHUD_cArmRLampStr("fHUD_cArmRLamp");
    return fHUD_cArmRLampStr;
}

const BSFixedString &QfHUD_cHeadColor() {
    static BSFixedString fHUD_cHeadColorStr("fHUD_cHeadColor");
    return fHUD_cHeadColorStr;
}

const BSFixedString &QfHUD_cHeadLamp() {
    static BSFixedString fHUD_cHeadLampStr("fHUD_cHeadLamp");
    return fHUD_cHeadLampStr;
}

const BSFixedString &QfHUD_cLegLColor() {
    static BSFixedString fHUD_cLegLColorStr("fHUD_cLegLColor");
    return fHUD_cLegLColorStr;
}

const BSFixedString &QfHUD_cLegLLamp() {
    static BSFixedString fHUD_cLegLLampStr("fHUD_cLegLLamp");
    return fHUD_cLegLLampStr;
}

const BSFixedString &QfHUD_cLegRColor() {
    static BSFixedString fHUD_cLegRColorStr("fHUD_cLegRColor");
    return fHUD_cLegRColorStr;
}

const BSFixedString &QfHUD_cLegRLamp() {
    static BSFixedString fHUD_cLegRLampStr("fHUD_cLegRLamp");
    return fHUD_cLegRLampStr;
}

const BSFixedString &QfHUD_cTorsoColor() {
    static BSFixedString fHUD_cTorsoColorStr("fHUD_cTorsoColor");
    return fHUD_cTorsoColorStr;
}

const BSFixedString &QfHUD_cTorsoLamp() {
    static BSFixedString fHUD_cTorsoLampStr("fHUD_cTorsoLamp");
    return fHUD_cTorsoLampStr;
}

const BSFixedString &QPowerArmorRenderer() {
    static BSFixedString PowerArmorRendererStr("PowerArmorRenderer");
    return PowerArmorRendererStr;
}

const BSFixedString &QHUDRainRenderer() {
    static BSFixedString HUDRainRendererStr("HUDRainRenderer");
    return HUDRainRendererStr;
}

}  // namespace

SettingT<INISettingCollection> fPowerArmorCriticalDamagePercent("fPowerArmorCriticalDamagePercent:Interface", 25.0f);

namespace PowerArmorHUDUtils {

MainStatusHandler::MainStatusHandler() {
    MainStatus::RegisterForStageEvents(this);
}

MainStatusHandler::~MainStatusHandler() {
    MainStatus::UnregisterForStageEvents(this);
}

BSEventNotifyControl MainStatusHandler::ProcessEvent(const MainStatus::StageEvent &arEvt, BSTEventSource<MainStatus::StageEvent> *apSrc) {
    if (arEvt.QStage() == MainStatus::StageEvent::InitialLoad)
        InitPAHUDActorValuePointers();
    return Continue;
}

PowerArmorHUDUtils::MainStatusHandler StatusHandler;

void UpdateModStatusIndicator() {
    for (unsigned int i = 0; i < 6; ++i) {
        float flampOld = pPlayer->GetActorValue(*powerArmorHUDStatusA[i].pActorValue);
        bool bvalidHealth = flampOld >= 0.0f && flampOld <= 100.0f;
        float flamp = 0.0f;
        float fcolor = 0.0f;
        float fcolorOld = 0.0f;
        float flimbHealthValue = 0.0f;
        if (bvalidHealth) {
            if (flampOld > 0.0f) {
                flamp = 1.0f;
                if (flampOld < fPowerArmorCriticalDamagePercent.uValue.f)
                    fcolorOld = 1.0f;
            }
        }
        PowerArmorGeometry::QInstance().GetGraphVariable(*powerArmorHUDStatusA[i].pLamp, fcolor);
        PowerArmorGeometry::QInstance().GetGraphVariable(*powerArmorHUDStatusA[i].pColor, flimbHealthValue);
        PowerArmorGeometry::QInstance().SetGraphVariable(*powerArmorHUDStatusA[i].pLamp, flamp);
        PowerArmorGeometry::QInstance().SetGraphVariable(*powerArmorHUDStatusA[i].pColor, fcolorOld);
    }
}

void ResetModEquippedState() {}

}  // namespace PowerArmorHUDUtils

void HUDMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("GetButtonFromUserEvent", 0);
    MapCodeMethodToASFunction("PlaySound", 1);
}

bool PowerArmorGeometry::GetPowerArmorShouldBeVisible() const {
    return pPlayer->GetVisualsRace() == PowerArmor::GetPowerArmorRace() && ValidHUDModes.QCanBeVisible();
}

void HUDMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime) {
    AutoMemContext memContext(MC_UI_SCALEFORM, true, BS_FILE, 869);
    UpdateHUD();
    IMenu::AdvanceMovie(afTimeDelta, auiTime);
}

BSEventNotifyControl HUDMenu::ProcessEvent(const UserEventEnabledEvent &arUserEventEnabledEvent,
                                           BSTEventSource<UserEventEnabledEvent> *apTEventSource) {
    if (arUserEventEnabledEvent.QSenderID() != UserEvents::SENDER_MENU) {
        if ((arUserEventEnabledEvent.QUserEventFlag() & 1) == 0 && (arUserEventEnabledEvent.QOldUserEventFlag() & 1) != 0)
            SendHUDMessage::PushHudMode(HUDMode::QMovementDisabled());
        else if ((arUserEventEnabledEvent.QUserEventFlag() & 1) != 0)
            SendHUDMessage::PopHudMode(HUDMode::QMovementDisabled());
    }
    return Continue;
}

void HUDMenu::UpdateHUDOpacity() {
    Interface3D::Renderer *pByName = Interface3D::Renderer::GetByName(Get3DRendererName());
    if (pByName)
        pByName->MainScreen_SetOpacityAlpha(fHUDOpacity.Float());
}

void HUDLocationText::UpdateDisplayObject() {
    if (CanBeVisible()) {
        auto tickTimersFunc = [](ThrottleMessageData &arData) -> BSContainer::ForEachResult {
            arData.ThrottleTimer.TickTimerRealTime();
            return BSContainer::Continue;
        };
        ThrottleA.ForEach(tickTimersFunc);

        while (!ThrottleA.QEmpty() && ThrottleA.QFront().ThrottleTimer.QIsActiveAndCountdownComplete())
            ThrottleA.ClearFront();
    }

    FlashLocationText::UpdateDisplayObject();
}

bool HUDLocationText::IsThrottled(const BSFixedString &arLocationText) const {
    bool isThrottled = MostRecentLocationText == arLocationText;
    if (!isThrottled) {
        auto testFunc = [&](const ThrottleMessageData &arThrottleData) -> BSContainer::ForEachResult {
            isThrottled = arThrottleData.MessageText == arLocationText;
            return isThrottled ? BSContainer::Stop : BSContainer::Continue;
        };
        ThrottleA.ForEach(testFunc);
    }
    return isThrottled;
}

void PowerArmorHUDMenu::UpdateHUDMode(const BSTArray<HUDModeType, BSTArrayHeapAllocator> &arHUDModesA) {
    spPowerArmorCompass->UpdateHUDMode(arHUDModesA);
}

void PowerArmorHUDMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime) {
    spPowerArmorCompass->UpdateDisplayObject();
    IMenu::AdvanceMovie(afTimeDelta, auiTime);
}

BSEventNotifyControl PowerArmorHUDMenu::ProcessEvent(const HUDModeEvent &arHUDModeEvent, BSTEventSource<HUDModeEvent> *apTEventSource) {
    spPowerArmorCompass->UpdateHUDMode(*arHUDModeEvent.pCurrentHUDModes);
    return Continue;
}

namespace PreloadPowerArmor {

void NotifyOfPreloadPowerArmor() {
    BSTEventSource<Event> &kEventSource = QEventSource();
    Event kEvent;
    kEventSource.Notify(kEvent);
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace PreloadPowerArmor

namespace ExitPowerArmor {

void NotifyOfExitPowerArmor() {
    BSTEventSource<Event> &kEventSource = QEventSource();
    Event kEvent;
    kEventSource.Notify(kEvent);
}

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace ExitPowerArmor

void PowerArmorGeometry::BackgroundTaskFinishedLoading() {
    if (spPADashDials)
        SetAnimationGraphTargets(*spPADashDials, true);
}

void PowerArmorGeometry::UpdateHUDMode(const BSTArray<HUDModeType, BSTArrayHeapAllocator> &arModesA) {
    ValidHUDModes.OnHUDModesChanged(arModesA);
}

void PowerArmorGeometry::SetSpotLightIndicator(bool abOn) {
    if (pPADashLightSpot)
        pPADashLightSpot->SetAppCulled(!abOn);
}

NiPointer<NiNode> &PowerArmorGeometry::GetPipboyPAGeometry() {
    return spPipboyPAGlass;
}

BSEventNotifyControl PowerArmorGeometry::ProcessEvent(const PreloadPowerArmor::Event &arEvent,
                                                      BSTEventSource<PreloadPowerArmor::Event> *apTEventSource) {
    RequestPowerArmorGeometry();
    return Continue;
}

Interface3D::Renderer *PowerArmorGeometry::GetRenderer(const BSFixedString &astrName) {
    Interface3D::Renderer *retVal = Interface3D::Renderer::GetByName(astrName);
    if (!retVal)
        return Interface3D::Renderer::Create(astrName,
            static_cast<UI_DEPTH_PRIORITY>(static_cast<unsigned int>(reinterpret_cast<unsigned __int64>(retVal)) + 6), 0.0f, false);
}

HUDPowerArmorLowBatterWarningText::~HUDPowerArmorLowBatterWarningText() {
    if (&BSTGlobalEvent::EventSource<PowerArmorLightData>::QInstance())
        BSTGlobalEvent::EventSource<PowerArmorLightData>::QInstance().UnregisterSink(this);
}

void HUDPowerArmorLowBatterWarningText::UpdateDisplayObject() {
    bool bShown2 = bShown;
    if (bShown2 != IsWidgetDisplayEnabled()) {
        if (bShown2) {
            WarningText_mc.SetMemberString("warningText", sPANoPowerExitPrompt.String());
            EnableWidgetDisplay();
        } else {
            DisableWidgetDisplay();
        }
    }
    HUDComponentBase::UpdateDisplayObject();
}

BSEventNotifyControl HUDPowerArmorLowBatterWarningText::ProcessEvent(const PowerArmorLightData &arPowerArmorLightData,
                                                                     BSTEventSource<PowerArmorLightData> *apTEventSource) {
    bShown = arPowerArmorLightData.LightOn;
    return Continue;
}

#ifdef BETAVERSION
HUDDebugWidget::HUDDebugWidget(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName) : HUDComponentBase(arFlashObject,
                               apMemberName, nsHUDModes::QDefaultModesA()) {}

bool HUDDebugWidget::CanBeVisible() const {
    return bShowAAAAPattern.Bool();
}
#endif
