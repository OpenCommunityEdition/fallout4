#include "havok/common/base/memory/tracker/scancalculator/hktrackerscansnapshot.h"
#include "havok/common/base/memory/tracker/scancalculator/hktrackersnapshot.h"
#include "havok/common/base/memory/tracker/scancalculator/hktrackersnapshotutil.h"

hkTrackerScanSnapshot *makeSnapshot(hkTrackerSnapshot &);

hkTrackerScanSnapshot *hkTrackerSnapshotUtil::createSnapshot() {
    hkTrackerSnapshot buffer;
    return makeSnapshot(buffer);
}
