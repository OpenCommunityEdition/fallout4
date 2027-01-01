#include "havok/common/base/memory/tracker/scancalculator/hktrackerscansnapshot.h"
#include "havok/source/common/base/container/array/hkarray.h"

const char *hkTrackerScanSnapshot::getMemorySystemStatistics() const {
    if (m_memSysStatistics.getSize() == 0)
        return 0;
    return &m_memSysStatistics[0];
}

unsigned __int64 hkTrackerScanSnapshot::calcTotalUsed() const {
    return calcOrderedTotalUsed(reinterpret_cast<hkTrackerScanSnapshot::Block const *const *>(&m_blocks[0]), m_blocks.getSize());
}
