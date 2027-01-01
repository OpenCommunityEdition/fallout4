#include <xmmintrin.h>
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics2012/collide/shape/compound/collection/mesh/hkpmeshmaterial.h"
#include "havok/physics2012/collide/shape/hkpshape.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics2012/collide/shape/deprecated/compressedmesh/hkpcompressedmeshshape.h"

unsigned int hkpCompressedMeshShape::getFirstKey() const {
    return getNextKey(0xFFFFFFFF);
}

int hkpCompressedMeshShape::calcSizeForSpu(const hkpShape::CalcSizeForSpuInput &arCalcSizeForSpuInput, int aiValue) const {
    return 304;
}

void hkpCompressedMeshShape::setShapeKeyBitsPerIndex(int aiValue) {
    if (aiValue != m_bitsPerWIndex) {
        m_bitsPerIndex = aiValue;
        m_bitsPerWIndex = aiValue + 1;
        m_wIndexMask = (1 << m_bitsPerWIndex) - 1;
        m_indexMask = (1 << aiValue) - 1;
    }
}

void hkpCompressedMeshShape::Chunk::getTriangle(int aiValue, float afValue, hkVector4f &arVector4f, hkVector4f &arVector4f2,
                                                hkVector4f &arVector4f3) const {
    getTriangle(m_indices[aiValue] * 3, m_indices[aiValue + 1] * 3, m_indices[aiValue + 2] * 3, afValue, arVector4f, arVector4f2,
        arVector4f3);
}

void hkpCompressedMeshShape::setScaling(const hkVector4f &arVector4f) {
    m_scaling = arVector4f;
}

unsigned int hkpCompressedMeshShape::getCollisionFilterInfo(unsigned int auiValue) const {
    const hkpMeshMaterial *pMaterial = getMaterial(auiValue);
    if (pMaterial)
        return pMaterial->m_filterInfo;
    return m_defaultCollisionFilterInfo;
}
