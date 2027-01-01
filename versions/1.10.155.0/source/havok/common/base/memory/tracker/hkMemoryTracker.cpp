#include "havok/common/base/memory/tracker/hkmemorytracker.h"

void hkMemoryTracker::setInstance(hkMemoryTracker *apMemoryTracker) {
    s_singleton = apMemoryTracker;
}
