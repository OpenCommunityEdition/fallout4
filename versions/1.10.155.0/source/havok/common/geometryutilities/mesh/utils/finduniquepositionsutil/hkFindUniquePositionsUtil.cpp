#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/geometryutilities/mesh/utils/finduniquepositionsutil/hkfinduniquepositionsutil.h"

int hkFindUniquePositionsUtil::getSizeInBytesFor(int aiValue) {
    return (hkMapBase<unsigned __int64, unsigned __int64,
        hkMapOperations<unsigned __int64> >::getSizeInBytesFor(aiValue) + 15 & ~0xF) + (static_cast<__int64>(aiValue) * 8 + 15 & ~0xF) + (static_cast<__int64>(aiValue) << 4);
}
