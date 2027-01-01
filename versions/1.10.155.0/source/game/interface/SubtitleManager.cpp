#include "bscore/bsreadwritelock.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/interface/subtitlemanager.h"

extern SettingT<INIPrefSettingCollection> bGeneralSubtitles_G;
extern SettingT<INIPrefSettingCollection> bDialogueSubtitles_G;

SettingT<INIPrefSettingCollection> bGeneralSubtitles_G("bGeneralSubtitles:Interface", false);
SettingT<INIPrefSettingCollection> bDialogueSubtitles_G("bDialogueSubtitles:Interface", false);
SettingT<INISettingCollection> fMaxSubtitleDistance_G("fMaxSubtitleDistance:Interface", 1500.0f);

namespace nsSubtitleMgr {

BSReadWriteLock SubtitleLock;

}  // namespace nsSubtitleMgr

bool SubtitleManager::GetGeneralSubtitlesEnabled() const {
    return bGeneralSubtitles_G.Bool();
}

bool SubtitleManager::GetDialogueSubtitlesEnabled() const {
    return bDialogueSubtitles_G.Bool();
}

void SubtitleManager::SetGeneralSubtitlesEnabled(bool abFlag) {
    bGeneralSubtitles_G = abFlag;
}

void SubtitleManager::SetDialogueSubtitlesEnabled(bool abFlag) {
    bDialogueSubtitles_G = abFlag;
}
