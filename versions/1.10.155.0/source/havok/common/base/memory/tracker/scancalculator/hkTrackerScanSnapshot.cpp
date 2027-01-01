#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/memory/tracker/layoutcalculator/hktrackerlayoutcalculator.h"
#include "havok/common/base/memory/tracker/scancalculator/hktrackerscansnapshot.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

hkBool _orderBlocks(const hkTrackerScanSnapshot::Block *, const hkTrackerScanSnapshot::Block *);

hkTrackerScanSnapshot::hkTrackerScanSnapshot() : m_rawSnapshot(0), m_blockFreeList(40, 8, 4096, 0, 0) {
}

const char *hkTrackerScanSnapshot::getMemorySystemStatistics() const {
    if (m_memSysStatistics.getSize() == 0)
        return 0;
    return &m_memSysStatistics[0];
}

unsigned __int64 hkTrackerScanSnapshot::calcTotalUsed() const {
    return calcOrderedTotalUsed(reinterpret_cast<hkTrackerScanSnapshot::Block const *const *>(&m_blocks[0]), m_blocks.getSize());
}

void hkTrackerScanSnapshot::orderBlocks(const hkTrackerScanSnapshot::Block **object, int count) {
    if (count > 1)
        hkAlgorithm::quickSortRecursive<Block const *, hkBool (__cdecl *)(Block const *, Block const *)>(object, 0, count - 1,
            _orderBlocks);
}
