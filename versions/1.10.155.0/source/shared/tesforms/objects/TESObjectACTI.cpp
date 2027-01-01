#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/tesobjectacti.h"

SettingT<GameSettingCollection> sWaterName("sWaterName", "Water");

void TESObjectACTI::InitializeData() {
    pSoundLoop = 0;
    pSoundActivate = 0;
    pWaterForm = 0;
    uiFlags = 0;
}
