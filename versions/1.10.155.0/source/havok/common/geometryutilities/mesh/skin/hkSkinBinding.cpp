#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/common/geometryutilities/mesh/skin/hkskinbinding.h"

extern hkClass hkSkinBindingClass;

int hkSkinBinding::getNumSections() const {
    return m_skin->getNumSections();
}

void hkSkinBinding::lockSection(int aiValue, unsigned char aucValue, hkMeshSection &arMeshSection) const {
    m_skin->lockSection(aiValue, aucValue, arMeshSection);
}

void hkSkinBinding::unlockSection(const hkMeshSection &arMeshSection) const {
    m_skin->unlockSection(arMeshSection);
}

const char *hkSkinBinding::getName() const {
    return m_skin->getName();
}

void hkSkinBinding::setName(const char *apString) {
    m_skin->setName(apString);
}

const hkClass *hkSkinBinding::getClassType() const {
    return &hkSkinBindingClass;
}
