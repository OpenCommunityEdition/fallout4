#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"

hkDisplayGeometry::~hkDisplayGeometry() {
    if (m_geometry) {
        delete m_geometry;
        m_geometry = 0;
    }
}
