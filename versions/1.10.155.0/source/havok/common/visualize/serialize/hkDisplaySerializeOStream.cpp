#include <xmmintrin.h>
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/visualize/serialize/hkdisplayserializeostream.h"
#include "havok/common/visualize/shape/hkdisplaymesh.h"
#include "havok/common/visualize/shape/hkdisplaywireframe.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"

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

unsigned int hkDisplaySerializeOStream::computeBytesRequired(hkDisplayGeometry *dg) {
    unsigned int bytesRequired = 1;
    switch (dg->getType()) {
    case HK_DISPLAY_CONVEX:
        bytesRequired = computeBytesRequired(*dg->getGeometry()) + 29;
        break;
    case HK_DISPLAY_SPHERE:
        bytesRequired = 53;
        break;
    case HK_DISPLAY_CAPSULE:
    case HK_DISPLAY_CYLINDER:
        bytesRequired = 65;
        break;
    case HK_DISPLAY_TAPERED_CAPSULE:
        bytesRequired = 69;
        break;
    case HK_DISPLAY_BOX:
    case HK_DISPLAY_PLANE:
        bytesRequired = 41;
        break;
    case HK_DISPLAY_AABB:
        bytesRequired = 25;
        break;
    case HK_DISPLAY_CONE:
        bytesRequired = 37;
        break;
    case HK_DISPLAY_SEMICIRCLE:
        bytesRequired = 53;
        break;
    case HK_DISPLAY_MESH:
        static_cast<hkDisplayMesh *>(dg)->serializeMeshData();
        bytesRequired = static_cast<hkDisplayMesh *>(dg)->getSeriaizedMeshDataSize() + 5;
        break;
    case HK_DISPLAY_WIREFRAME:
        bytesRequired = computeBytesRequired(static_cast<hkDisplayWireframe *>(dg)->m_lines) + 29;
        break;
    }
    return bytesRequired;
}

void hkDisplaySerializeOStream::writeHash(const unsigned __int64 &arValue) {
    write64u(arValue);
}

void hkDisplaySerializeOStream::writeAabb(const hkAabb &arAabb) {
    writeQuadVector4(arAabb.m_min);
    writeQuadVector4(arAabb.m_max);
}
