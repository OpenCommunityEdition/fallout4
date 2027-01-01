#include "havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtree.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkcdStaticMeshTreeBase::hkcdStaticMeshTreeBase(hkFinishLoadedObjectFlag f) : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>(f),
                                               m_sections(f), m_primitives(f), m_sharedVerticesIndex(f) {}

int hkcdStaticMeshTreeBase::Connectivity::getMemoryFootPrint() const {
    return m_localLinks.getSize() + (m_globalLinks.getSize() + 12 + m_headers.getSize() * 2) * 4;
}
