#include "bsdevices/bsrumble.h"
#include "bsdevices/bsrumble.local.h"
#include "bsmain/xinisetting.h"

namespace Rumble { void ModifyContinuous(unsigned int, float); }
namespace { extern unsigned int uiCurrentContinuous; }
namespace { extern bool bRumble; }
namespace { extern unsigned int AutoRumblePauseObjCount; }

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

void InitSDM() {
    uiCurrentContinuous = 0;
}

void SetRumble(bool abRumble) {
    bRumble = abRumble;
}

void StopContinuousRumble(unsigned int auiKey) {
    ModifyContinuous(auiKey, 0.0f);
}

AutoRumblePause::~AutoRumblePause() {
    if (AutoRumblePauseObjCount != 0)
        --AutoRumblePauseObjCount;
}

}  // namespace Rumble
