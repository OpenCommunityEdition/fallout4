#include "havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h"
#include "havok/source/common/base/container/array/hkarray.h"

int hkcdStaticMeshTreeBase::Connectivity::getMemoryFootPrint() const {
    return m_localLinks.getSize() + (m_globalLinks.getSize() + 12 + m_headers.getSize() * 2) * 4;
}
