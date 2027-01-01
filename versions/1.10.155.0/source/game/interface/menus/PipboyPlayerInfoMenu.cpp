#include "bssystem/bsfixedstring.h"
#include "game/interface/menus/pipboyplayerinfomenu.h"
#include "game/interface/menus/pipboysubmenu.h"
#include "scaleform/gfx/gfx_player.h"

const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformCurrentHealthKeySC("CurrHP");
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformMaxHealthKeySC("MaxHP");
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformInventoryEncumbranceKeySC("CurrWeight");
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformMaxInventoryEncumbranceKeySC("MaxWeight");
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformGoldKeySC("Caps");
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformPerkPointsKeySC("PerkPoints");
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformStaminaKeySC("stamina");
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformMaxStaminaKeySC("maxStamina");
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformActionPointKeySC("CurrAP");
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformMaxActionPointKeySC("MaxAP");
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformLevelKeySC("XPLevel");
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformExperienceKeySC("experience");
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformExperiencePercentKeySC("XPProgressPct");
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformPlayerNameKeySC("PlayerName");
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformDateMonthKeySC("DateMonth");
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformDateDayKeySC("DateDay");
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformDateYearKeySC("DateYear");
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformTimeHourKeySC("TimeHour");
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformTotalDamageKeySC("TotalDamages");
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformTotalResistKeySC("TotalResists");
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformSlotResistKeySC("SlotResists");
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformTypeKeySC("type");
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformValueKeySC("value");
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformCurrentHPGainKeySC("CurrentHPGain");

PipboyPlayerInfoMenu::PipboyPlayerInfoMenu(Scaleform::GFx::Value &arDataObj, Scaleform::GFx::Value &arMenuObj) : PipboySubMenu(arDataObj,
                                           arMenuObj) {}
