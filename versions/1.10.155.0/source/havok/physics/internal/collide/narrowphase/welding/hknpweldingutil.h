#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/geometry/internal/algorithms/welding/hkcdweldingutil.h"

class hkSimdFloat32;
class hkcdVertex;
struct hknpCdBody;
struct hknpCdBodyBase;
struct hknpManifold;
struct hknpShapeCollector;

struct hknpWeldingUtil : public hkcdWeldingUtil {
    struct ManifoldData {
        bool operator<(const ManifoldData &b) const;
        hkVector4f m_triangleNormal;
        hkVector4f m_normal;
        hkVector4f m_gskPosition;
        union {
            unsigned int m_asInt;
            float m_asFloat;
        } m_distance;
        unsigned char m_dimB;
        hkBool m_isTriangleOrQuad;
        hknpManifold *m_manifold;
        unsigned short m_weldedBy;
    };
    enum motionWeldSetupResult {
        SUCCESS,
        PENETRATING,
        VELOCITY_TOO_LOW,
        FURTHER_THAN_CAST_DISTANCE,
    };
    static void neighborWeldConvex(const hkcdWeldingUtil::Config &config, const hknpCdBodyBase &cdBodyB, hknpManifold *manifolds, ManifoldData *extraDatas, int manifoldStriding, int numManifolds, hknpShapeCollector *leafShapeCollector);
    static void neighborWeld(hknpManifold *manifolds, ManifoldData *extraDatas, int manifoldStriding, int numManifolds, const hknpCdBody &cdBodyA, const hknpCdBodyBase &cdBodyB, hknpShapeCollector *leafShapeCollector, const hkcdWeldingUtil::Config &config, hkcdWeldingUtil::MotionWeldConfig *motionConfig);
    static motionWeldSetupResult setupMotionWeldConfigBodyB(const hknpCdBody &cdBodyA, const hknpCdBodyBase &cdBodyB, const hknpManifold &manifold, const hkSimdFloat32 &accuracy, hkcdWeldingUtil::MotionWeldConfig *config, hkcdVertex *vertexBufferB, hknpShapeCollector *leafShapeCollector);
};
