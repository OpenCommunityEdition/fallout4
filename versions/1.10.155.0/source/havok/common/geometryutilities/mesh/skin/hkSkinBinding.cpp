#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/common/geometryutilities/mesh/skin/hkskinbinding.h"
#include "havok/source/common/base/container/array/hkarray.h"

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

int hkSkinBinding::findBone(const char *name) const {
    for (int i = m_boneNames.getSize() - 1; i >= 0; --i) {
        const char *boneName = m_boneNames[i].cString();
        if (boneName && name && !hkString::strCmp(boneName, name))
            return i;
    }
    return -1;
}
