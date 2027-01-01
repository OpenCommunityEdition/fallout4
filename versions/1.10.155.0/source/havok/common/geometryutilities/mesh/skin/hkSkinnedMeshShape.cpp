#include "havok/common/geometryutilities/mesh/skin/hkskinnedmeshshape.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkSkinnedMeshShape::~hkSkinnedMeshShape() {}

int hkStorageSkinnedMeshShape::getNumBoneSections() const {
    return m_boneSections.getSize();
}

int hkStorageSkinnedMeshShape::getNumParts() const {
    return m_parts.getSize();
}

void hkStorageSkinnedMeshShape::setName(const char *apString) {
    m_name = apString;
}
