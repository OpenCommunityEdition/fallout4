#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/visualize/shape/hkdisplayconvex.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"

void hkDisplayConvex::buildGeometry() {}

void hkDisplayConvex::getWireframeGeometry(hkArrayBase<hkVector4f> &lines, hkMemoryAllocator &a) {
    if (!m_geometry)
        return;
    for (int i = m_geometry->m_triangles.getSize() - 1; i >= 0; --i) {
        int va = m_geometry->m_triangles[i].m_a;
        int vb = m_geometry->m_triangles[i].m_b;
        int vc = m_geometry->m_triangles[i].m_c;
        lines._pushBack(a, m_geometry->m_vertices[va]);
        lines._pushBack(a, m_geometry->m_vertices[vb]);
        lines._pushBack(a, m_geometry->m_vertices[va]);
        lines._pushBack(a, m_geometry->m_vertices[vc]);
        lines._pushBack(a, m_geometry->m_vertices[vb]);
        lines._pushBack(a, m_geometry->m_vertices[vc]);
    }
}
