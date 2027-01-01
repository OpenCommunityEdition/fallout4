#include "havok/common/scenedata/mesh/hkxmeshsectionutil.h"

unsigned short hkxBoneIndicesInt8Data::getVertexBoneIndex(unsigned int auiValue, unsigned int auiValue2) {
    return m_data.m_boneIndicesPtr[static_cast<unsigned __int64>(auiValue * m_boneIndexStride) + auiValue2];
}

void hkxBoneIndicesInt8Data::setVertexBoneIndex(unsigned int auiValue, unsigned int auiValue2, unsigned short ausValue) {
    m_data.m_boneIndicesPtr[static_cast<unsigned __int64>(auiValue * m_boneIndexStride) + auiValue2] = static_cast<unsigned char>(ausValue);
}

unsigned short hkxBoneIndicesInt16Data::getVertexBoneIndex(unsigned int auiValue, unsigned int auiValue2) {
    return m_data.m_boneIndicesPtr[static_cast<unsigned __int64>(m_boneIndexStride * auiValue) + auiValue2];
}

void hkxBoneIndicesInt16Data::setVertexBoneIndex(unsigned int auiValue, unsigned int auiValue2, unsigned short ausValue) {
    m_data.m_boneIndicesPtr[static_cast<unsigned __int64>(auiValue * m_boneIndexStride) + auiValue2] = ausValue;
}
