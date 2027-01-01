#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/scenedata/mesh/hkxindexbuffer.h"

int hkxIndexBuffer::getNumTriangles() const {
    int count = m_indices16.getSize();
    if (!count)
        count = m_indices32.getSize();
    switch (m_indexType.val()) {
    case 1:
        return count / 3;
    case 2:
        if (count > 2)
            return count - 2;
        return 0;
    default:
        return 0;
    }
}

bool hkxIndexBuffer::getTriangleIndices(unsigned int triIndex, unsigned int &indexAOut, unsigned int &indexBOut, unsigned int &indexCOut) {
    if (m_indices16.getSize()) {
        switch (m_indexType.val()) {
        case 1: {
            unsigned int base = triIndex * 3;
            indexAOut = m_indices16[base];
            indexBOut = m_indices16[base + 1];
            indexCOut = m_indices16[base + 2];
            return true;
        }
        case 2:
            indexAOut = m_indices16[triIndex];
            indexBOut = m_indices16[triIndex + 1];
            indexCOut = m_indices16[triIndex + 2];
            return true;
        default:
            break;
        }
    } else if (m_indices32.getSize()) {
        switch (m_indexType.val()) {
        case 1: {
            unsigned int uiValue = triIndex * 3;
            indexAOut = m_indices32[uiValue];
            indexBOut = m_indices32[uiValue + 1];
            indexCOut = m_indices32[uiValue + 2];
            return true;
        }
        case 2:
            indexAOut = m_indices32[triIndex];
            indexBOut = m_indices32[triIndex + 1];
            indexCOut = m_indices32[triIndex + 2];
            return true;
        default:
            break;
        }
    }
    indexAOut = 0xFFFFFFFF;
    indexBOut = 0xFFFFFFFF;
    indexCOut = 0xFFFFFFFF;
    return false;
}
