#include "bsdevices/bsrumble.h"
#include "bsdevices/bsrumble.local.h"
#include "bsmain/xinisetting.h"

namespace Rumble { void ModifyContinuous(unsigned int, float); }
namespace { extern unsigned int uiCurrentContinuous; }

namespace {

Discrete::Discrete() {
    fIntensity = 0.0f;
    fTime = 0.0f;
}

Continuous::Continuous() {
    fIntensity = 0.0f;
    uiID = uiCurrentContinuous;
}

Pattern::Pattern() {
    fIntensity = 0.0f;
    uiDuration = 0.0f;
    ePattern = Rumble::RP_CONSTANT;
    uiPeriod = 0;
    uiRumbleCounter = 0;
}

SettingT<INISettingCollection> fSmallVibrationFactor("fSmallVibrationFactor:Controls", 1.0f);
SettingT<INISettingCollection> fBigVibrationFactor("fBigVibrationFactor:Controls", 1.0f);

}  // namespace

namespace Rumble {

void StopContinuousRumble(unsigned int auiKey) {
    ModifyContinuous(auiKey, 0.0f);
}

}  // namespace Rumble
