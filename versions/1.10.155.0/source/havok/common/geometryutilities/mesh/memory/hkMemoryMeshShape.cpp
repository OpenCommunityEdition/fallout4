#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshshape.h"
#include "havok/source/common/base/container/array/hkarray.h"

int hkMemoryMeshShape::getNumSections() const {
    return m_sections.getSize();
}
