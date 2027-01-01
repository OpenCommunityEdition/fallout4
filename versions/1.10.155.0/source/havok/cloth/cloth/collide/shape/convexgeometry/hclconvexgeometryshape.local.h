#pragma once

class hclConvexGeometryShape;
class hkMatrix4f;
class hkVector4f;

struct ConvexGridSizeN {
    ConvexGridSizeN(const hclConvexGeometryShape *, const hkVector4f &);
    unsigned short getNumTetrahedras() { return m_numTetrahedra; }
    void getNextTetrahedraEquation(hkMatrix4f &);
private:
    const hclConvexGeometryShape * m_shape;  // 0x0
    unsigned short m_currentGridCell;  // 0x8
    unsigned short m_numTetrahedra;  // 0xa
};

struct ConvexGridSizeOne {
    ConvexGridSizeOne(const hclConvexGeometryShape *, const hkVector4f &);
    unsigned short getNumTetrahedras() { return m_numTetrahedra; }
    void getNextTetrahedraEquation(hkMatrix4f &);
private:
    const hclConvexGeometryShape * m_shape;  // 0x0
    const hkMatrix4f * m_currentTetrahedra;  // 0x8
    unsigned short m_numTetrahedra;  // 0x10
};
