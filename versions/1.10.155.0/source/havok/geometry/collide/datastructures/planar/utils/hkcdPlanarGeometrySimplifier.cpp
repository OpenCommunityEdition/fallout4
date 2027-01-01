#include "havok/geometry/collide/datastructures/planar/geometry/hkcdplanargeometry.h"
#include "havok/geometry/collide/datastructures/planar/geometry/hkcdvertexgeometry.h"
#include "havok/geometry/collide/datastructures/planar/utils/hkcdplanargeometrysimplifier.h"
#include "havok/geometry/collide/datastructures/planar/utils/hkcdplanargeometrysimplifier.local.h"
#include "havok/source/common/base/types/hkhandle.h"

namespace hkndPlanarSimplificationImpl {

bool PolyMtlPair::less(const PolyMtlPair &arPolyMtlPair, const PolyMtlPair &arPolyMtlPair2) {
    return arPolyMtlPair.m_materialId < arPolyMtlPair2.m_materialId ||
        (arPolyMtlPair.m_materialId == arPolyMtlPair2.m_materialId && arPolyMtlPair.m_vPolyId.value() < arPolyMtlPair2.m_vPolyId.value());
}

bool EdgePolyPair::polyLess(const EdgePolyPair &arEdgePolyPair, const EdgePolyPair &arEdgePolyPair2) {
    return arEdgePolyPair.m_vPolyIdx < arEdgePolyPair2.m_vPolyIdx;
}

}  // namespace hkndPlanarSimplificationImpl

bool hkndPlanarSimplificationImpl::EdgePolyPair::edgeLess(const hkndPlanarSimplificationImpl::EdgePolyPair &left,
    const hkndPlanarSimplificationImpl::EdgePolyPair &right) {
    return (left.m_edgeId.value() & 0xEFFFFFFF) < (right.m_edgeId.value() & 0xEFFFFFFF);
}

namespace hkndPlanarSimplificationImpl {

bool EdgePolyPair::edgeEqual(const EdgePolyPair &arEdgePolyPair, const EdgePolyPair &arEdgePolyPair2) {
    return ((arEdgePolyPair.m_edgeId.value() ^ arEdgePolyPair2.m_edgeId.value()) & ~0x10000000) == 0;
}

}  // namespace hkndPlanarSimplificationImpl

void hkcdPlanarGeometrySimplifier::execute(hkcdPlanarGeometry *apHkcdPlanarGeometry, const hkcdVertexGeometry *apHkcdVertexGeometry) {
    hkndPlanarSimplificationImpl::Simplifier kSimplifier(apHkcdPlanarGeometry, apHkcdVertexGeometry);
    kSimplifier.execute();
}
