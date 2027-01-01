#pragma once
#include "havok/physics/physics/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapecinfo.h"

inline int hknpCompressedMeshShapeInternals::GeometryProvider::getNumVertices() const {
    return m_cInfo.getNumVertices();
}

inline int hknpCompressedMeshShapeInternals::GeometryProvider::getNumTriangles() const {
    return m_cInfo.getNumTriangles();
}

inline void hknpCompressedMeshShapeInternals::GeometryProvider::getVertex(int vi, hkVector4f &vertexOut) const {
    m_cInfo.getVertex(vi, vertexOut);
}

inline void hknpCompressedMeshShapeInternals::GeometryProvider::getIndices(int ti, int *indices) const {
    m_cInfo.getIndices(ti, indices);
}

inline int hknpCompressedMeshShapeInternals::GeometryProvider::getNumCustomPrimitives() const {
    return m_cInfo.getNumConvexShapes();
}

inline void hknpCompressedMeshShapeInternals::GeometryProvider::getCustomPrimitiveVertex(int cpi, int vi, hkVector4f &vertexOut) const {
    vertexOut = m_primitiveCaches[cpi]->m_vertices[vi];
}

// A float without its lower half, rounded.
inline short hknpCompressedMeshShapeInternals::encode16(const float &valueReal) {
    F32I32 value;
    value.m_i32 = 0x3F808000;
    value.m_f32 *= valueReal;
    return static_cast<short>(value.m_i32 >> 16);
}

inline const hkcdSimdTree &hknpCompressedMeshShapeInternals::getSimdTree(const hknpCompressedMeshShape &shape) {
    return static_cast<const hknpCompressedMeshShapeInternals &>(shape).m_data->m_simdTree;
}

inline hknpShapeType::Enum hknpCompressedMeshShapeInternals::getShapeTypeForCustomPrimitive(CustomPrimitiveType customPrimitiveType) {
    return s_customPrimitiveToShapeType[customPrimitiveType];
}
