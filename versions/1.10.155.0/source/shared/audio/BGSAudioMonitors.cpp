#include <math.h>
#include "bsaudio/bsaudio.h"
#include "bsaudio/bsaudiomanager.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"

namespace { extern BSAudioMonitor::Receiver smallAmp; }
namespace { extern BSAudioMonitor::Receiver bigAmp; }
namespace { extern BSAudioMonitor::Receiver SidechainMR; }
namespace BGSAudio { void UpdateSidechainCompression(float afLevel); }
namespace Rumble { void ModifyContinuous(unsigned int auiKey, float afIntensity); }
namespace { extern SettingT<INISettingCollection> bAudioRumbleEnabled; }
namespace { extern SettingT<INISettingCollection> fAudioRumbleBigExponent; }
namespace { extern SettingT<INISettingCollection> fAudioRumbleSmallExponent; }
namespace { extern bool bInitialized; }
namespace { extern unsigned int uiBigRumbleID; }
namespace { extern unsigned int uiSmallRumbleID; }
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

void Update(float afExponentAdjustment) {
    if (bInitialized) {
        if (bAudioRumbleEnabled.uValue.b) {
            float fsmallAdjust = fAudioRumbleSmallExponent.uValue.f + afExponentAdjustment;
            if (fsmallAdjust <= 0.01f)
                fsmallAdjust = 0.01f;
            float fbigAdjust = fAudioRumbleBigExponent.uValue.f + afExponentAdjustment;
            if (fbigAdjust <= 0.01f)
                fbigAdjust = 0.01f;
            Rumble::ModifyContinuous(uiSmallRumbleID, powf(smallAmp.QAmplitude(), fsmallAdjust));
            Rumble::ModifyContinuous(uiBigRumbleID, powf(bigAmp.QAmplitude(), fbigAdjust));
        }
        BGSAudio::UpdateSidechainCompression(SidechainMR.QAmplitude());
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

float QSidechainLevel() {
    return SidechainMR.QAmplitude();
}

float QSmallRumbleLevel() {
    return smallAmp.QAmplitude();
}

float QBigRumbleLevel() {
    return bigAmp.QAmplitude();
}

}  // namespace BGSAudioMonitors
