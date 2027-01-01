#include <xmmintrin.h>
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics2012/collide/shape/deprecated/mesh/hkpmeshshape.h"

void hkpMeshShape::setScaling(const hkVector4f &arVector4f) {
    m_scaling = arVector4f;
}

void hkpMeshShape::assertSubpartValidity(const hkpMeshShape::Subpart &arSubpart) {}
