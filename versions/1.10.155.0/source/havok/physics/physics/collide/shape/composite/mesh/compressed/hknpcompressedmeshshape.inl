#pragma once

inline unsigned int hknpCompressedMeshShape::getPrimitiveKey(unsigned int shapeKey) const {
    return shapeKey >> static_cast<unsigned char>(32 - m_numShapeKeyBits);
}
