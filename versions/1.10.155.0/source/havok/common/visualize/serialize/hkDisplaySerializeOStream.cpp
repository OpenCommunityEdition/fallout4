#include <xmmintrin.h>
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/visualize/serialize/hkdisplayserializeostream.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"

void hkDisplaySerializeOStream::writeQuadVector4(const hkVector4f &arVector4f) {
    writeArrayFloat32(arVector4f.m_quad.m128_f32, 3);
}

void hkDisplaySerializeOStream::writeTriangle(const hkGeometry::Triangle &arTriangle) {
    write32(arTriangle.m_a);
    write32(arTriangle.m_b);
    write32(arTriangle.m_c);
}

unsigned int hkDisplaySerializeOStream::computeBytesRequired(const hkGeometry &arGeometry) {
    return computeBytesRequired(arGeometry.m_vertices) + arGeometry.m_triangles.getSize() * 3 * 4 + 4;
}

unsigned int hkDisplaySerializeOStream::computeBytesRequired(const hkArrayBase<hkVector4f> &arArrayBase) {
    return arArrayBase.getSize() * 3 * 4 + 4;
}

void hkDisplaySerializeOStream::writeHash(const unsigned __int64 &arValue) {
    write64u(arValue);
}

void hkDisplaySerializeOStream::writeAabb(const hkAabb &arAabb) {
    writeQuadVector4(arAabb.m_min);
    writeQuadVector4(arAabb.m_max);
}
