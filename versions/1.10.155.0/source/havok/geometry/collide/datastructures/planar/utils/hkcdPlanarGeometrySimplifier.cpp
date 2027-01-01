#include "havok/geometry/collide/datastructures/planar/utils/hkcdplanargeometrysimplifier.local.h"
#include "havok/source/common/base/types/hkhandle.h"

namespace hkndPlanarSimplificationImpl {

bool EdgePolyPair::edgeEqual(const EdgePolyPair &arEdgePolyPair, const EdgePolyPair &arEdgePolyPair2) {
    return ((arEdgePolyPair.m_edgeId.value() ^ arEdgePolyPair2.m_edgeId.value()) & ~0x10000000) == 0;
}

}  // namespace hkndPlanarSimplificationImpl
