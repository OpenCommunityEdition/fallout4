#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshshape.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkMemoryMeshShape::hkMemoryMeshShape(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) : hkMeshShape(aFinishLoadedObjectFlag),
                                     m_sections(aFinishLoadedObjectFlag), m_indices16(aFinishLoadedObjectFlag),
                                     m_indices32(aFinishLoadedObjectFlag), m_name(aFinishLoadedObjectFlag) {}

hkMemoryMeshShape::~hkMemoryMeshShape() {
}

int hkMemoryMeshShape::getNumSections() const {
    return m_sections.getSize();
}
