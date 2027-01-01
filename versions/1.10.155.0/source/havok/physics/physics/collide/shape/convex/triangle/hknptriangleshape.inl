#pragma once

inline bool hknpTriangleShape::isQuad() const {
    return m_vertices[3].getInt16W() == 3;
}

inline void hknpTriangleShape::convertToSingleTriangle() {
    m_vertices[3] = m_vertices[0];
}

inline hknpTriangleShape *hknpInplaceTriangleShape::getTriangleShape() const {
    return reinterpret_cast<hknpTriangleShape *>(const_cast<hknpInplaceTriangleShape *>(this));
}
