#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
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

void hkxMeshSection::getTriangleIndices(unsigned int triIndex, unsigned int &indexAOut, unsigned int &indexBOut,
    unsigned int &indexCOut) const {
    unsigned int curBase = 0;
    for (int i = 0; i < m_indexBuffers.getSize(); ++i) {
        hkxIndexBuffer *indexBuffer = m_indexBuffers[i].val();
        int numTriangles = indexBuffer->getNumTriangles();
        if (triIndex < curBase + numTriangles) {
            indexBuffer->getTriangleIndices(triIndex - curBase, indexAOut, indexBOut, indexCOut);
            return;
        }
        curBase += numTriangles;
    }
}
