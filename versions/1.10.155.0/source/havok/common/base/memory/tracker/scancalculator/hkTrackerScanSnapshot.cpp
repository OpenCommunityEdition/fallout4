#include "havok/common/base/memory/tracker/scancalculator/hktrackerscansnapshot.h"
#include "havok/source/common/base/container/array/hkarray.h"

unsigned __int64 hkTrackerScanSnapshot::calcTotalUsed() const {
    return calcOrderedTotalUsed(reinterpret_cast<hkTrackerScanSnapshot::Block const *const *>(&m_blocks[0]), m_blocks.getSize());
}
