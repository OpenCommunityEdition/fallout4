#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/scenedata/mesh/hkxindexbuffer.h"
#include "havok/source/common/scenedata/mesh/hkxmeshsection.h"

unsigned int hkxMeshSection::getNumTriangles() const {
    unsigned int uiValue = 0;
    for (int i = 0; i < m_indexBuffers.getSize(); ++i) {
        int iNumTriangles = m_indexBuffers[i]->getNumTriangles();
        uiValue += iNumTriangles;
    }
    return uiValue;
}
