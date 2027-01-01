#include <xmmintrin.h>
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/geometryutilities/misc/hkgeometryutils.h"
#include "havok/common/visualize/shape/hkdisplayplane.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"

hkVector4f &hkDisplayPlane::getNormal() {
    return m_normal;
}

hkVector4f &hkDisplayPlane::getCenter() {
    return m_center;
}

hkVector4f &hkDisplayPlane::getPerpToNormal() {
    return m_perpToNormal;
}

hkVector4f &hkDisplayPlane::getExtents() {
    return m_extent;
}

void hkDisplayPlane::setParameters(const hkVector4f &arVector4f, const hkVector4f &arVector4f2, const hkVector4f &arVector4f3,
                                   const hkVector4f &arVector4f4) {
    m_normal = arVector4f;
    m_center = arVector4f3;
    m_perpToNormal = arVector4f2;
    m_extent = arVector4f4;
}

void hkDisplayPlane::buildGeometry() {
    hkGeometry *pGeometry = new hkGeometry;
    m_geometry = pGeometry;
    hkGeometryUtils::createPlaneGeometry(m_normal, m_perpToNormal, m_center, m_extent, *pGeometry);
}

void hkDisplayPlane::getWireframeGeometry(hkArrayBase<hkVector4f> &lines, hkMemoryAllocator &a) {
    lines._setSize(a, 12);
    hkGeometry geom;
    hkGeometryUtils::createPlaneGeometry(m_normal, m_perpToNormal, m_center, m_extent, geom);
    lines[0] = geom.m_vertices[0];
    lines[1] = geom.m_vertices[1];
    lines[2] = geom.m_vertices[1];
    lines[3] = geom.m_vertices[2];
    lines[4] = geom.m_vertices[2];
    lines[5] = geom.m_vertices[3];
    lines[6] = geom.m_vertices[3];
    lines[7] = geom.m_vertices[0];
    lines[8] = geom.m_vertices[0];
    lines[9] = geom.m_vertices[2];
    lines[10] = geom.m_vertices[1];
    lines[11] = geom.m_vertices[3];
}
