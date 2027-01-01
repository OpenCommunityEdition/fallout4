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
        bool operator<(const hknpWeldingUtil::ManifoldData & b) const;
        hkVector4f m_triangleNormal;  // 0x0
        hkVector4f m_normal;  // 0x10
        hkVector4f m_gskPosition;  // 0x20
        union {
            unsigned int m_asInt;
            float m_asFloat;
        } m_distance;
        unsigned char m_dimB;  // 0x34
        hkBool m_isTriangleOrQuad;  // 0x35
        hknpManifold * m_manifold;  // 0x38
        unsigned short m_weldedBy;  // 0x40
    };
    enum motionWeldSetupResult {
        SUCCESS,
        PENETRATING,
        VELOCITY_TOO_LOW,
        FURTHER_THAN_CAST_DISTANCE,
    };
    static void neighborWeldConvex(const hkcdWeldingUtil::Config & config, const hknpCdBodyBase & cdBodyB, hknpManifold * manifolds, hknpWeldingUtil::ManifoldData * extraDatas, int manifoldStriding, int numManifolds, hknpShapeCollector * leafShapeCollector);
    static void neighborWeld(hknpManifold * manifolds, hknpWeldingUtil::ManifoldData * extraDatas, int manifoldStriding, int numManifolds, const hknpCdBody & cdBodyA, const hknpCdBodyBase & cdBodyB, hknpShapeCollector * leafShapeCollector, const hkcdWeldingUtil::Config & config, hkcdWeldingUtil::MotionWeldConfig * motionConfig);
    static hknpWeldingUtil::motionWeldSetupResult setupMotionWeldConfigBodyB(const hknpCdBody & cdBodyA, const hknpCdBodyBase & cdBodyB, const hknpManifold & manifold, const hkSimdFloat32 & accuracy, hkcdWeldingUtil::MotionWeldConfig * config, hkcdVertex * vertexBufferB, hknpShapeCollector * leafShapeCollector);
};
