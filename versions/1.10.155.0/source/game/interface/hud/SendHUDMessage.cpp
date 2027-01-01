#include "bscore/bsspinlock.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/setting.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/playercharacter.h"
#include "game/interface/hud/hudmarkerdata.h"
#include "game/interface/hud/hudmodes.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalue.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"

extern MEM_CONTEXT etMemContextS;
namespace InterfaceStrings { const BSFixedString &QHUDMenu(); }
namespace HUDMode { const HUDModeType &QInvalid(); }
namespace HUDCRC32 { extern BSFixedString HDT_SET_MODE; }
namespace { void GenerateHUDMessage(const BSFixedString &, bool, const BSFixedString &); }
namespace HUDMode { const HUDModeType &QAutoVanity(); }
namespace HUDCRC32 { extern BSFixedString HDT_FLASH_METER; }
namespace { void GenerateHUDMessage(const BSFixedString &, bool, const char *, unsigned int); }
namespace HUDMode { const HUDModeType &QPowerArmor(); }
namespace HUDCRC32 { extern BSFixedString HDT_QUEST_ADDED; }
namespace HUDCRC32 { extern BSFixedString HDT_QUEST_COMPLETED; }
namespace HUDCRC32 { extern BSFixedString HDT_QUEST_FAILED; }
namespace HUDCRC32 { extern BSFixedString HDT_OBJECTIVE_ADDED; }
namespace HUDCRC32 { extern BSFixedString HDT_OBJECTIVE_COMPLETED; }
namespace HUDCRC32 { extern BSFixedString HDT_OBJECTIVE_FAILED; }
namespace HUDCRC32 { extern BSFixedString HDT_LOCATION_DISCOVERED; }
namespace HUDCRC32 { extern BSFixedString HDT_SHOW_STEALTH_METER; }
namespace { void GenerateHUDMessage(const BSFixedString &, bool, const char *, float); }
extern SettingT<GameSettingCollection> iMapMarkerFadeStartDistance;
extern SettingT<GameSettingCollection> iMapMarkerFullAlphaDistance;
extern NiPointer<PlayerCharacter> pPlayer;
namespace nsHUDModes { const HUDModeType &GetCharGenHUDMode(unsigned int); }

namespace HUDMenuUtils {

BSSpinLock slHUDCameraLock;

}  // namespace HUDMenuUtils

namespace SendHUDMessage {

void CloseHUD() {
    AutoMemContext memContext(MC_UI_SYSTEM, true, __FILE__, __LINE__);
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QHUDMenu(), UIMT_HIDE);
}

void ShowHUD() {
    AutoMemContext memContext(MC_UI_SYSTEM, true, __FILE__, __LINE__);
    UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QHUDMenu(), UIMT_SHOW);
}

void AutoVanityMode(bool abStart) {
    const HUDModeType &kAutoVanity = HUDMode::QAutoVanity();
    if (kAutoVanity.QModeString() != HUDMode::QInvalid().QModeString())
        GenerateHUDMessage(HUDCRC32::HDT_SET_MODE, abStart, kAutoVanity.QModeString());
}

void PushHudMode(const HUDModeType &arHUDMode) {
    if (arHUDMode.QModeString() != HUDMode::QInvalid().QModeString())
        GenerateHUDMessage(HUDCRC32::HDT_SET_MODE, true, arHUDMode.QModeString());
}

void PopHudMode(const HUDModeType &arHUDMode) {
    if (arHUDMode.QModeString() != HUDMode::QInvalid().QModeString())
        GenerateHUDMessage(HUDCRC32::HDT_SET_MODE, false, arHUDMode.QModeString());
}

void SetHUDMode(const HUDModeType &arHUDMode, bool aPush) {
    if (arHUDMode.QModeString() != HUDMode::QInvalid().QModeString())
        GenerateHUDMessage(HUDCRC32::HDT_SET_MODE, aPush, arHUDMode.QModeString());
}

}  // namespace SendHUDMessage

namespace HUDMenuUtils {

void InitializeMarkerDistances() {
    HUDMarkerData::fMarkerRevealDistSqr = static_cast<float>(iMapMarkerFadeStartDistance.Int() * iMapMarkerFadeStartDistance.Int());
    HUDMarkerData::fMarkerFullAlphaDistanceSqr = static_cast<float>(iMapMarkerFullAlphaDistance.Int() * iMapMarkerFullAlphaDistance.Int());
}

}  // namespace HUDMenuUtils

namespace SendHUDMessage {

void SetPowerArmorMode(bool abInPowerArmor) {
    const HUDModeType &kPowerArmor = HUDMode::QPowerArmor();
    if (kPowerArmor.QModeString() != HUDMode::QInvalid().QModeString())
        GenerateHUDMessage(HUDCRC32::HDT_SET_MODE, abInPowerArmor, kPowerArmor.QModeString());
}

void SetCharGenHUDMode(unsigned int aCharGenMode) {
    pPlayer->SetCharGenHUDMode(aCharGenMode);
    const HUDModeType &kCharGenHUDMode = nsHUDModes::GetCharGenHUDMode(1);
    if (kCharGenHUDMode.QModeString() != HUDMode::QInvalid().QModeString())
        GenerateHUDMessage(HUDCRC32::HDT_SET_MODE, aCharGenMode == 1, kCharGenHUDMode.QModeString());
    const HUDModeType &kCharGenHUDMode2 = nsHUDModes::GetCharGenHUDMode(2);
    if (kCharGenHUDMode2.QModeString() != HUDMode::QInvalid().QModeString())
        GenerateHUDMessage(HUDCRC32::HDT_SET_MODE, aCharGenMode == 2, kCharGenHUDMode2.QModeString());
    const HUDModeType &kCharGenHUDMode3 = nsHUDModes::GetCharGenHUDMode(3);
    if (kCharGenHUDMode3.QModeString() != HUDMode::QInvalid().QModeString())
        GenerateHUDMessage(HUDCRC32::HDT_SET_MODE, aCharGenMode == 3, kCharGenHUDMode3.QModeString());
}

void SendFlashMeterMessage(const ActorValueInfo &arActorValue) {
    GenerateHUDMessage(HUDCRC32::HDT_FLASH_METER, true, 0, arActorValue.GetFormID());
}

void ShowStealthMeter(const char *apText, float afPercent, bool abWarning) {
    GenerateHUDMessage(HUDCRC32::HDT_SHOW_STEALTH_METER, abWarning, apText, afPercent);
}

}  // namespace SendHUDMessage

namespace nsHUDNotifications {

bool IsQuestNotification(const BSFixedString &arType) {
    return arType == HUDCRC32::HDT_QUEST_ADDED || arType == HUDCRC32::HDT_QUEST_COMPLETED || arType == HUDCRC32::HDT_QUEST_FAILED;
}

bool IsObjectiveNotification(const BSFixedString &arType) {
    return arType == HUDCRC32::HDT_OBJECTIVE_ADDED || arType == HUDCRC32::HDT_OBJECTIVE_COMPLETED ||
        arType == HUDCRC32::HDT_OBJECTIVE_FAILED;
}

bool IsLocationDiscoveredNotification(const BSFixedString &arType) {
    return arType == HUDCRC32::HDT_LOCATION_DISCOVERED;
}

}  // namespace nsHUDNotifications
