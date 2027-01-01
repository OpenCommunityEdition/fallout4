#include "havok/common/base/memory/tracker/hkmemorytracker.h"
#include "havok/common/base/memory/tracker/hktrackerclassdefinition.h"
#include "havok/common/base/memory/tracker/layoutcalculator/hktrackerlayoutcalculator.h"
#include "havok/common/base/memory/tracker/scancalculator/hktrackerscancalculator.h"
#include "havok/common/base/memory/tracker/scancalculator/hktrackerscansnapshot.h"
#include "havok/common/base/memory/tracker/scancalculator/hktrackersnapshot.h"

hkTrackerScanSnapshot *hkTrackerScanCalculator::createSnapshot(const hkTrackerSnapshot *apTrackerSnapshot,
                                                               hkTrackerLayoutCalculator *apTrackerLayoutCalculator) {
    hkTrackerTypeInit::registerTypes(hkMemoryTracker::getInstancePtr());
    hkTrackerScanSnapshot *p_createSnapshot = _createSnapshot(apTrackerSnapshot, apTrackerLayoutCalculator);
    if (hkMemoryTracker::getInstancePtr())
        hkMemoryTracker::getInstancePtr()->clearTypeDefinitions();
    return p_createSnapshot;
}
