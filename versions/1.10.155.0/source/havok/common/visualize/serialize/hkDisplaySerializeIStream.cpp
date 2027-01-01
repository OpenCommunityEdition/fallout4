#include <xmmintrin.h>
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/system/io/iarchive/hkiarchive.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/visualize/serialize/hkdisplayserializeistream.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"

void hkDisplaySerializeIStream::readQuadVector4(hkVector4f &arVector4f) {
    readArrayGeneric(&arVector4f, 4, 3);
    arVector4f.m_quad.m128_f32[3] = 0.0f;
}

void hkDisplaySerializeIStream::readTriangle(hkGeometry::Triangle &arTriangle) {
    int iValue;
    readArrayGeneric(&iValue, 4, 1);
    arTriangle.m_a = iValue;
    readArrayGeneric(&iValue, 4, 1);
    arTriangle.m_b = iValue;
    readArrayGeneric(&iValue, 4, 1);
    arTriangle.m_c = iValue;
}

void hkDisplaySerializeIStream::readGeometry(hkGeometry &g) {
    readVectorArray(g.m_vertices);
    int numTriangles = read32();
    for (int i = 0; i < numTriangles; ++i)
        readTriangle(*g.m_triangles.expandBy(1));
}

void hkDisplaySerializeIStream::readHash(unsigned __int64 &dest) {
    unsigned __int64 uiValue;
    readArrayGeneric(&uiValue, 8, 1);
    dest = uiValue;
}

void hkDisplaySerializeIStream::readAabb(hkAabb &arAabb) {
    readQuadVector4(arAabb.m_min);
    readQuadVector4(arAabb.m_max);
}
