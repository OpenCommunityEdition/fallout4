#include <intrin.h>
#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bsdevices/bsgamepaddevice.h"
#include "bsdevices/bsinputdevicemanager.h"
#include "bsdevices/bsrumble.h"
#include "bsdevices/bsrumble.local.h"
#include "bsmain/xinisetting.h"

namespace { extern BSSpinLock RumbleLock; }
namespace { extern BSTArray<Continuous> BigMotorContinuousA; }
namespace { extern BSTArray<Continuous> SmallMotorContinuousA; }
namespace { extern BSTArray<Discrete> BigMotorDiscreteA; }
namespace { extern BSTArray<Discrete> SmallMotorDiscreteA; }
namespace { extern BSTArray<Pattern> BigMotorPatternA; }
namespace { extern BSTArray<Pattern> SmallMotorPatternA; }
namespace { extern unsigned int uiLeftMotorMax; }
namespace { extern unsigned int uiRightMotorMax; }
namespace Rumble { void ModifyContinuous(unsigned int, float); }
namespace { extern unsigned int uiCurrentContinuous; }
namespace { extern bool bRumble; }
namespace { extern unsigned int AutoRumblePauseObjCount; }

namespace {

void PlatformRumble(float afBig, float afSmall) {
    unsigned short a = static_cast<unsigned short>(uiLeftMotorMax * afBig);
    unsigned short b = static_cast<unsigned short>(uiRightMotorMax * afSmall);
    BSGamepadDevice *pgamepad = BSInputDeviceManager::QInstance().QGamepad();
    if (pgamepad)
        pgamepad->SetVibration(a, b);
}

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

BSTArray<Discrete, BSTArrayHeapAllocator> BigMotorDiscreteA;
BSTArray<Discrete, BSTArrayHeapAllocator> SmallMotorDiscreteA;
BSTArray<Continuous, BSTArrayHeapAllocator> BigMotorContinuousA;
BSTArray<Continuous, BSTArrayHeapAllocator> SmallMotorContinuousA;
BSTArray<Pattern, BSTArrayHeapAllocator> BigMotorPatternA;
BSTArray<Pattern, BSTArrayHeapAllocator> SmallMotorPatternA;
BSSpinLock RumbleLock;
SettingT<INISettingCollection> fSmallVibrationFactor("fSmallVibrationFactor:Controls", 1.0f);
SettingT<INISettingCollection> fBigVibrationFactor("fBigVibrationFactor:Controls", 1.0f);

}  // namespace

namespace Rumble {

void InitSDM() {
    uiCurrentContinuous = 0;
}

void KillSDM() {
    BSAutoLock<BSSpinLock> rumbleLock(RumbleLock);
    BigMotorDiscreteA.Clear(true);
    SmallMotorDiscreteA.Clear(true);
    BigMotorContinuousA.Clear(true);
    SmallMotorContinuousA.Clear(true);
    BigMotorPatternA.Clear(true);
    SmallMotorPatternA.Clear(true);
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
