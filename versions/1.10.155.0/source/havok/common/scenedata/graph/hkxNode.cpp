#include "havok/common/scenedata/graph/hkxnode.h"
#include "havok/source/common/base/container/array/hkarray.h"

int hkxNode::getNumDescendants() const {
    int iSize = m_children.getSize();
    for (int i = 0; i < m_children.getSize(); ++i) {
        int iNumDescendants = m_children[i]->getNumDescendants();
        iSize += iNumDescendants;
    }
    return iSize;
}
