#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/common/geometryutilities/mesh/skin/hkskinnedrefmeshshape.h"

extern hkClass hkSkinnedRefMeshShapeClass;

int hkSkinnedRefMeshShape::getNumSections() const {
    return 0;
}

void hkSkinnedRefMeshShape::lockSection(int aiValue, unsigned char aucValue, hkMeshSection &arMeshSection) const {}

void hkSkinnedRefMeshShape::unlockSection(const hkMeshSection &arMeshSection) const {}

void hkSkinnedRefMeshShape::setName(const char *apString) {
    m_name = apString;
}

const hkClass *hkSkinnedRefMeshShape::getClassType() const {
    return &hkSkinnedRefMeshShapeClass;
}
