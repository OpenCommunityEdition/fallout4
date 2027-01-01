#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/geometryutilities/misc/hkgeometryutils.h"
#include "havok/common/visualize/shape/hkdisplaycylinder.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"

void hkDisplayCylinder::buildGeometry() {
    hkGeometry *pGeometry = new hkGeometry;
    m_geometry = pGeometry;
    hkGeometryUtils::createCylinderGeometry(m_top, m_bottom, m_radius, m_numSides, m_numHeightSegments, *pGeometry);
}

void hkDisplayCylinder::getWireframeGeometry(hkArrayBase<hkVector4f> &arArrayBase, hkMemoryAllocator &arMemoryAllocator) {}
