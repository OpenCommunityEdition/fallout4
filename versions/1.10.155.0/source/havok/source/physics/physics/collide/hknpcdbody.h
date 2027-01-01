#pragma once

class hkTransformf;
class hknpBody;
class hknpBodyQuality;
class hknpMaterial;
class hknpMotion;
class hknpShape;

struct hknpCdBodyBase {
    const hknpBody * m_body;  // 0x0
    const hknpBodyQuality * m_quality;  // 0x8
    const hknpMotion * m_motion;  // 0x10
    const hknpShape * m_rootShape;  // 0x18
    const hknpMaterial * m_material;  // 0x20
    unsigned int m_shapeKey;  // 0x28
};

struct hknpCdBody : public hknpCdBodyBase {
    const hknpShape * m_leafShape;  // 0x30
    const hkTransformf * m_transform;  // 0x38
};
