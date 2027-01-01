#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/geometryutilities/mesh/indexedtransformset/hkindexedtransformset.h"

hkIndexedTransformSetCinfo::hkIndexedTransformSetCinfo() : m_inverseMatrices(0), m_matrices(0), m_matricesOrder(0), m_matricesNames(0),
                                                       m_numMatrices(0) {
    m_allTransformsAreAffine = true;
    m_indexMappings = 0;
    m_numIndexMappings = 0;
}
