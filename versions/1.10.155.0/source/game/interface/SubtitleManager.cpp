#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"

SettingT<INIPrefSettingCollection> bGeneralSubtitles_G("bGeneralSubtitles:Interface", false);
SettingT<INIPrefSettingCollection> bDialogueSubtitles_G("bDialogueSubtitles:Interface", false);
SettingT<INISettingCollection> fMaxSubtitleDistance_G("fMaxSubtitleDistance:Interface", 1500.0f);
