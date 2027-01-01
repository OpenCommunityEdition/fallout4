#include "havok/common/base/system/stopwatch/hkstopwatch.h"

namespace hkSystemClock { unsigned __int64 getTickCounter(); }
namespace hkSystemClock { unsigned __int64 getTicksPerSecond(); }

unsigned __int64 hkStopwatch::getTickCounter() {
    return hkSystemClock::getTickCounter();
}

unsigned __int64 hkStopwatch::getTicksPerSecond() {
    return hkSystemClock::getTicksPerSecond();
}

float hkStopwatch::secondsFromTicks(unsigned __int64 aiValue) {
    return divide64(aiValue, hkSystemClock::getTicksPerSecond());
}
