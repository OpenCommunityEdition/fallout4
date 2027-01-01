#include "bsaudio/bsaudio.h"
#include "bsaudio/bsaudiomanager.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"

namespace { extern bool bInitialized; }
namespace { extern SettingT<INISettingCollection> bAudioRumbleEnabled; }
namespace { extern unsigned int uiSmallRumbleMonitorID; }
namespace { extern unsigned int uiBigRumbleMonitorID; }
namespace { extern unsigned int uiSidechainMonitorID; }

namespace {

SettingT<INISettingCollection> fAudioRumbleSmallExponent("fAudioRumbleSmallExponent:Audio", 0.4f);
SettingT<INISettingCollection> fAudioRumbleBigExponent("fAudioRumbleBigExponent:Audio", 0.5f);
SettingT<INISettingCollection> bAudioRumbleEnabled("bAudioRumbleEnabled:Audio", true);
SettingT<INISettingCollection> fSidechainDecayHalflife("fSidechainDecayHalflife:Audio", 0.75f);
SettingT<INISettingCollection> fSmallRumbleDecayHalflife("fSmallRumbleDecayHalflife:Audio", 0.01f);
SettingT<INISettingCollection> fBigRumbleDecayHalflife("fBigRumbleDecayHalflife:Audio", 0.01f);

}  // namespace

namespace BGSAudioMonitors {

void KillSDM() {
    if (bInitialized) {
        BSAudioManager::QInstance();
        BSAudio &kPlatformInstance = BSAudioManager::QPlatformInstance();
        if (bAudioRumbleEnabled.Bool()) {
            kPlatformInstance.ReleaseMonitor(uiSmallRumbleMonitorID);
            kPlatformInstance.ReleaseMonitor(uiBigRumbleMonitorID);
        }
        kPlatformInstance.ReleaseMonitor(uiSidechainMonitorID);
        bInitialized = false;
    }
}

bool QAudioRumbleEnabled() {
    return bAudioRumbleEnabled.Bool();
}

unsigned int QSmallRumbleMonitor() {
    return uiSmallRumbleMonitorID;
}

unsigned int QBigRumbleMonitor() {
    return uiBigRumbleMonitorID;
}

unsigned int QSidechainMonitor() {
    return uiSidechainMonitorID;
}

}  // namespace BGSAudioMonitors
