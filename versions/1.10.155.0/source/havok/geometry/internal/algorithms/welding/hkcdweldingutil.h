#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/geometry/internal/algorithms/gsk/hkcdgskdata.h"

class hkcdVertex;
struct hkResult;
struct hkcdManifold4;
namespace hkcdGsk { struct Cache; struct GetClosestPointInput; struct GetClosestPointOutput; }

struct hkcdWeldingUtil {
    struct Config {
        Config(float radiusA) : m_radiusA(radiusA), m_tolerance(0.05f) {}
        float m_radiusA;
        float m_tolerance;
    };
    struct MotionWeldConfig {
        hkTransformf m_transformA;
        const hkcdVertex *m_verticesA;
        int m_numVerticesA;
        const void *m_shapeA;
        hkVector4f m_velocityDirection;
        hkVector4f m_velocityDirectionA;
        hkSimdFloat32 m_relLinearVelocity;
        hkSimdFloat32 m_maxAllowedTotalCastDistance;
        hkSimdFloat32 m_gskDistance;
        hkSimdFloat32 m_extraConvexRadius;
        hkSimdFloat32 m_allowedApproachingVelocity;
        hkTransformf m_aTb;
        const hkcdVertex *m_verticesB;
        int m_numVerticesB;
        const void *m_shapeB;
        hkSimdFloat32 m_allowedPenetration;
    };
    typedef hkcdGsk::GetClosestPointStatus (*getClosestPountsFunc)(const void *, const hkcdVertex *, int, const void *, const hkcdVertex *, int, const hkcdGsk::GetClosestPointInput &, hkcdGsk::Cache *, hkcdGsk::GetClosestPointOutput &);
    static hkResult motionWeldCvxVsCvx(hkcdGsk::GetClosestPointStatus (*func)(const void *, const hkcdVertex *, int, const void *, const hkcdVertex *, int, const hkcdGsk::GetClosestPointInput &, hkcdGsk::Cache *, hkcdGsk::GetClosestPointOutput &), const MotionWeldConfig &config, const hkcdGsk::Cache &gskCacheBlueprint, hkVector4f *weldedNormalInOut);
    static hkResult motionWeldCvxVsCvx(const MotionWeldConfig &config, const hkcdGsk::Cache &gskCacheBlueprint, hkVector4f *weldedNormalInOut);
    static void applyModifiedNormal(const hkVector4f &newNormal, const hkSimdFloat32 &radiusA, hkcdManifold4 *manifoldBInOut);
    static void _applyModifiedNormal(const hkVector4f &, const hkSimdFloat32 &, hkcdManifold4 *);
};
