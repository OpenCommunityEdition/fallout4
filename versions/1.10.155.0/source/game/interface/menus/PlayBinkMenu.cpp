#include "bsmain/xinisetting.h"
#include "bssystemutilities/bssysinfosystemutility.h"

namespace {

unsigned int GetAudioTrackForLanguage(BSSysInfoSystemUtility::LANGUAGE aLanguage) {
    return aLanguage;
}

}  // namespace

SettingT<INISettingCollection> uPlayBinkMenuSkipWindow("uPlayBinkMenuSkipWindow:Interface", 3000u);
