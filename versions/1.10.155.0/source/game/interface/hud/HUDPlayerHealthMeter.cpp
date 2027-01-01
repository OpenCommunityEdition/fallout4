#include "game/interface/hud/hudmeterbase.h"
#include "game/interface/hud/hudplayerhealthmeter.h"

void HUDPlayerHealthMeter::UpdateDisplayObject() {
    UpdateRadsBar();
    HUDMeter::UpdateDisplayObject();
}
