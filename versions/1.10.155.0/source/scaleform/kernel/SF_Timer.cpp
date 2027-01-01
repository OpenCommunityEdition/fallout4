#include "scaleform/kernel/sf_timer.h"

extern Scaleform::Timer::TimerOverride *TimerOverrideInstance;

namespace Scaleform {

void Timer::initializeTimerSystem() {}

void Timer::shutdownTimerSystem() {}

void Timer::SetTimerOverride(Timer::TimerOverride *apTimerOverride) {
    TimerOverrideInstance = apTimerOverride;
}

Timer::TimerOverride *Timer::GetTimerOverride() {
    return TimerOverrideInstance;
}

}  // namespace Scaleform
