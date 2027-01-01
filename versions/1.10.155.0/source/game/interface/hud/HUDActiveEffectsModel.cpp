#include "bsdevices/xprefsettings.h"
#include "game/interface/hud/hudactiveeffectsmodel.h"
#include "game/interface/pipboyinventorydata.h"

namespace nsHUDActiveEffects {

SettingT<INIPrefSettingCollection> uHUDActiveEffectWidget("uHUDActiveEffectWidget:Interface", 2u);

unsigned int ClampSetting(unsigned int aSetting) {
    return aSetting > 2 ? 2 : aSetting;
}

}  // namespace nsHUDActiveEffects

bool PlayerActiveEffectData::operator==(const PlayerActiveEffectData &arRHS) const {
    return spEffect == arRHS.spEffect;
}

PipboyInventoryData::ITEM_ICON_ID PlayerActiveEffectData::QItemIconID() const {
    return eEffectID;
}

PlayerActiveEffectIcons::PlayerActiveEffectIcons() {
    pEffectIconA[0] = 0;
    pEffectIconA[1] = 0;
    pEffectIconA[2] = 0;
    pEffectIconA[3] = 0;
}
