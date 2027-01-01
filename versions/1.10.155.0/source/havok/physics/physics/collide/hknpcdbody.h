#pragma once

class hkTransformf;
class hknpBody;
class hknpBodyQuality;
class hknpMaterial;
class hknpMotion;
class hknpShape;

struct hknpCdBodyBase {
    const hknpBody *m_body;
    const hknpBodyQuality *m_quality;
    const hknpMotion *m_motion;
    const hknpShape *m_rootShape;
    const hknpMaterial *m_material;
    unsigned int m_shapeKey;
};

struct hknpCdBody : public hknpCdBodyBase {
    const hknpShape *m_leafShape;
    const hkTransformf *m_transform;
};
