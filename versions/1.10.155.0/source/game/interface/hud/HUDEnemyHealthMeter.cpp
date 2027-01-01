#include "bsmain/xinisetting.h"
#include "game/interface/hud/hudenemyhealthmeter.h"
#include "game/interface/hud/hudmodes.h"

SettingT<INISettingCollection> fSpacingBetweenStarAndSkull("fSpacingBetweenStarAndSkull:Interface", 4.0f);

HUDEnemyHealthMeter::HUDEnemyHealthMeter(const Scaleform::GFx::Value &arFlashObject, const char *apMemberName)
    : HUDMeter(arFlashObject, apMemberName, nsHUDModes::QEnemyHealthMeterModesA()), LegendaryIcon_mc(GetMember("LegendaryIcon_mc")),
      SkullIcon_mc(GetMember("SkullIcon_mc")), LegendaryWidth(LegendaryIcon_mc.GetMemberFloat("width")),
      SkullWidth(SkullIcon_mc.GetMemberFloat("width")) {
    DisableWidgetDisplay();
    DisplayText.SetMemberString("autoSize", "center");
    eHUDMeterType = ENEMY_HEALTH;
    SetLabel(" ", false);
    SetBackgroundPercent(0.0f);

    ShaderFXObjectsA.Add(&LegendaryIcon_mc);
    ShaderFXObjectsA.Add(&SkullIcon_mc);
}
