#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/geometry/internal/algorithms/gsk/hkcdgskdata.h"

class hkcdVertex;
struct hkResult;
struct hkcdManifold4;
namespace hkcdGsk { struct Cache; struct GetClosestPointInput; struct GetClosestPointOutput; }

struct hkcdWeldingUtil {
    struct Config {
        Config(float);
        float m_radiusA;  // 0x0
        float m_tolerance;  // 0x4
    };
    struct MotionWeldConfig {
        hkTransformf m_transformA;  // 0x0
        const hkcdVertex * m_verticesA;  // 0x40
        int m_numVerticesA;  // 0x48
        const void * m_shapeA;  // 0x50
        hkVector4f m_velocityDirection;  // 0x60
        hkVector4f m_velocityDirectionA;  // 0x70
        hkSimdFloat32 m_relLinearVelocity;  // 0x80
        hkSimdFloat32 m_maxAllowedTotalCastDistance;  // 0x90
        hkSimdFloat32 m_gskDistance;  // 0xa0
        hkSimdFloat32 m_extraConvexRadius;  // 0xb0
        hkSimdFloat32 m_allowedApproachingVelocity;  // 0xc0
        hkTransformf m_aTb;  // 0xd0
        const hkcdVertex * m_verticesB;  // 0x110
        int m_numVerticesB;  // 0x118
        const void * m_shapeB;  // 0x120
        hkSimdFloat32 m_allowedPenetration;  // 0x130
    };
    typedef hkcdGsk::GetClosestPointStatus (*getClosestPountsFunc)(const void *, const hkcdVertex *, int, const void *, const hkcdVertex *, int, const hkcdGsk::GetClosestPointInput &, hkcdGsk::Cache *, hkcdGsk::GetClosestPointOutput &);
    static hkResult motionWeldCvxVsCvx(hkcdGsk::GetClosestPointStatus (*func)(const void *, const hkcdVertex *, int, const void *, const hkcdVertex *, int, const hkcdGsk::GetClosestPointInput &, hkcdGsk::Cache *, hkcdGsk::GetClosestPointOutput &), const hkcdWeldingUtil::MotionWeldConfig & config, const hkcdGsk::Cache & gskCacheBlueprint, hkVector4f * weldedNormalInOut);
    static hkResult motionWeldCvxVsCvx(const hkcdWeldingUtil::MotionWeldConfig & config, const hkcdGsk::Cache & gskCacheBlueprint, hkVector4f * weldedNormalInOut);
    static void applyModifiedNormal(const hkVector4f & newNormal, const hkSimdFloat32 & radiusA, hkcdManifold4 * manifoldBInOut);
    static void _applyModifiedNormal(const hkVector4f &, const hkSimdFloat32 &, hkcdManifold4 *);
};
