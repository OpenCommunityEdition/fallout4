#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/geometryutilities/mesh/default/hkdefaultcompoundmeshshape.h"
#include "havok/common/geometryutilities/mesh/hkmeshbody.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h"
#include "havok/common/geometryutilities/mesh/indexedtransformset/hkindexedtransformset.h"
#include "havok/source/common/base/container/array/hkarray.h"

int hkDefaultCompoundMeshShape::getNumSections() const {
    return m_sections.getSize();
}

const hkMeshShape *hkDefaultCompoundMeshBody::getMeshShape() const {
    return m_shape;
}

hkMeshVertexBuffer *hkDefaultCompoundMeshBody::getVertexBuffer(int aiValue) {
    return m_bodies[m_shape->m_sections[aiValue].m_shapeIndex]->getVertexBuffer(m_shape->m_sections[aiValue].m_sectionIndex);
}

void hkDefaultCompoundMeshBody::setIndexedTransforms(int aiValue, const hkMatrix4f *apMatrix4f, int aiValue2) {
    if (m_transformSet) {
        m_transformSet->setMatrices(aiValue, apMatrix4f, aiValue2);
        m_transformSetUpdated = true;
    }
}

void hkDefaultCompoundMeshBody::setIndexedInverseTransforms(int aiValue, const hkMatrix4f *apMatrix4f, int aiValue2) {
    if (m_transformSet) {
        m_transformSet->setInverseMatrices(aiValue, apMatrix4f, aiValue2);
        m_transformSetUpdated = true;
    }
}
