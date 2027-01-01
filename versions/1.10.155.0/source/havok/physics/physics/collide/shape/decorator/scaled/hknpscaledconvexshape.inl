#pragma once

inline const hkVector4f &hknpScaledConvexShapeBase::getTranslation() const {
    return m_translation;
}

inline void hknpScaledConvexShapeBase::scaleVertex(const hkVector4f &vertex, hkVector4f &scaledVertexOut) const {
    scaledVertexOut.setAddMul(m_translation, m_scale, vertex);
}

inline unsigned int hknpScaledConvexShapeBase::isScaleUniform() const {
    return m_scale.getInt24W();
}
