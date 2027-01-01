#include "bsmain/xinisetting.h"
#include "bssystemutilities/bssysinfosystemutility.h"
#include "game/interface/menus/playbinkmenu.h"

namespace {

unsigned int GetAudioTrackForLanguage(BSSysInfoSystemUtility::LANGUAGE aLanguage) {
    return aLanguage;
}

}  // namespace

SettingT<INISettingCollection> uPlayBinkMenuSkipWindow("uPlayBinkMenuSkipWindow:Interface", 3000u);

PlayBinkMenu::~PlayBinkMenu() {}
