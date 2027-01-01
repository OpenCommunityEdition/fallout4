#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/geometryutilities/mesh/utils/finduniquepositionsutil/hkfinduniquepositionsutil.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

void hkFindUniquePositionsUtil::reset(int sizeEstimate) {
    m_positions.clear();
    m_positions.reserve(sizeEstimate);
    m_hashMap.clear();
    m_hashMap.reserve(sizeEstimate);
    m_entries.clear();
    m_entries.reserve(sizeEstimate);
}

int hkFindUniquePositionsUtil::getSizeInBytesFor(int aiValue) {
    return (hkMapBase<unsigned __int64, unsigned __int64,
        hkMapOperations<unsigned __int64> >::getSizeInBytesFor(aiValue) + 15 & ~0xF) + (static_cast<__int64>(aiValue) * 8 + 15 & ~0xF) + (static_cast<__int64>(aiValue) << 4);
}
