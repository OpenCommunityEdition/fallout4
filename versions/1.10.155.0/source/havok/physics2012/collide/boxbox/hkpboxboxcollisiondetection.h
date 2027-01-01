#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkBool;
class hkContactPoint;
class hkpBoxBoxManifold;
class hkpCdBody;
class hkpContactMgr;
class hkpFeatureContactPoint;
struct hkResult;
struct hkpProcessCdPoint;
struct hkpProcessCollisionInput;
struct hkpProcessCollisionOutput;

class hkpBoxBoxCollisionDetection {
public:
    enum hkpBoxBoxFeature {
        HK_BOXBOX_FACE_A_X,
        HK_BOXBOX_FACE_A_Y,
        HK_BOXBOX_FACE_A_Z,
        HK_BOXBOX_FACE_B_X = 4,
        HK_BOXBOX_FACE_B_Y,
        HK_BOXBOX_FACE_B_Z,
        HK_BOXBOX_EDGE_0_0 = 8,
        HK_BOXBOX_EDGE_0_1,
        HK_BOXBOX_EDGE_0_2,
        HK_BOXBOX_EDGE_1_0 = 12,
        HK_BOXBOX_EDGE_1_1,
        HK_BOXBOX_EDGE_1_2,
        HK_BOXBOX_EDGE_2_0 = 16,
        HK_BOXBOX_EDGE_2_1,
        HK_BOXBOX_EDGE_2_2,
        HK_BOXBOX_FEATURE_COUNT,
    };
    class hkpFeaturePointCache {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpFeaturePointCache);
        hkVector4f m_vA;
        hkVector4f m_vB;
        hkVector4f m_nA;
        hkVector4fComparison m_normalIsFlipped;
        hkSimdFloat32 m_distance;
        int m_featureIndexA;
        int m_featureIndexB;
    };
    typedef void (hkpBoxBoxCollisionDetection::*tFcnValidationDataFromFeatureId)(hkpFeaturePointCache &, const hkpFeatureContactPoint &) const;
    typedef hkBool (hkpBoxBoxCollisionDetection::*tFcnIsValid)(hkpFeaturePointCache &) const;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpBoxBoxCollisionDetection);
    hkpBoxBoxCollisionDetection(const hkpCdBody &, const hkpCdBody &, const hkpProcessCollisionInput *, hkpContactMgr *, hkpProcessCollisionOutput *, const hkTransformf &, const hkTransformf &, const hkVector4f &, const hkTransformf &, const hkVector4f &, const hkSimdFloat32 &);
    // The distances along the cross product of axis I of one box and the axes of the other.
    template <int I, int J>
    void setvdProj(const hkRotationf &rotation, hkVector4f &vdproj) const {
        hkVector4f a;
        a.setMul(rotation.getColumn(I), m_dinA.getComponent<J>());
        hkVector4f b;
        b.setMul(rotation.getColumn(J), m_dinA.getComponent<I>());
        vdproj.setSub(a, b);
        vdproj.setAbs(vdproj);
    }
    void calcManifold(hkpBoxBoxManifold &) const;
    hkResult checkIntersection(const hkVector4f &) const;
    hkBool calculateClosestPoint(hkContactPoint &) const;
    hkBool getPenetrations();
protected:
    void initWorkVariables() const;
    int findClosestPoint(hkpBoxBoxManifold &, hkpFeatureContactPoint &, hkpFeaturePointCache &) const;
    void refreshManifold(hkpBoxBoxManifold &, hkSimdFloat32 &) const;
    void tryToAddPointFaceA(hkpBoxBoxManifold &, const hkpFeatureContactPoint, unsigned short, const hkSimdFloat32 &) const;
    void tryToAddPointFaceB(hkpBoxBoxManifold &, const hkpFeatureContactPoint, unsigned short, const hkSimdFloat32 &) const;
    void tryToAddPointOnEdge(hkpBoxBoxManifold &, int, int, int, int, const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &) const;
    void addAdditionalEdgeHelper(hkpBoxBoxManifold &, hkpFeatureContactPoint &, const hkSimdFloat32 &) const;
    void findAdditionalManifoldPoints(hkpBoxBoxManifold &, hkpFeatureContactPoint) const;
    void faceAVertexBValidationDataFromFeatureId(hkpFeaturePointCache &, const hkpFeatureContactPoint &) const;
    void faceBVertexAValidationDataFromFeatureId(hkpFeaturePointCache &, const hkpFeatureContactPoint &) const;
    void edgeEdgeValidationDataFromFeatureId(hkpFeaturePointCache &, const hkpFeatureContactPoint &) const;
    void faceAVertexBContactPointFromFeaturePointCache(hkpProcessCdPoint &, const hkpFeatureContactPoint &, const hkpFeaturePointCache &) const;
    void faceBVertexAContactPointFromFeaturePointCache(hkpProcessCdPoint &, const hkpFeatureContactPoint &, const hkpFeaturePointCache &) const;
    void edgeEdgeContactPointFromFeaturePointCache(hkpProcessCdPoint &, const hkpFeatureContactPoint &, const hkpFeaturePointCache &) const;
    void contactPointFromFeaturePointCache(hkpProcessCdPoint &, const hkpFeatureContactPoint &, const hkpFeaturePointCache &) const;
    void faceAVertexBValidationDataFromFeatureIndex(hkpFeaturePointCache &, int) const;
    void faceBVertexAValidationDataFromFeatureIndex(hkpFeaturePointCache &, int) const;
    void edgeEdgeValidationDataFromFeatureIndex(hkpFeaturePointCache &) const;
    unsigned int isValidFaceAVertexB(const hkpFeaturePointCache &) const;
    unsigned int isValidFaceBVertexA(const hkpFeaturePointCache &) const;
    void calcDistanceFaceAVertexB(hkpFeaturePointCache &) const;
    void calcDistanceFaceBVertexA(hkpFeaturePointCache &) const;
    bool isValidEdgeEdge(hkpFeaturePointCache &) const;
    void calcManifoldNormal(hkVector4f &, const hkpFeatureContactPoint &, hkpFeaturePointCache &, bool) const;
    unsigned int queryManifoldNormalConsistency(hkpBoxBoxManifold &) const;
    void checkManifoldNormalConsistency(hkpBoxBoxManifold &) const;
    void checkCompleteness(hkpBoxBoxManifold &, int, int) const;
    hkResult addPoint(hkpBoxBoxManifold &, const hkpFeaturePointCache &, hkpFeatureContactPoint &) const;
    void removePoint(hkpBoxBoxManifold &, int) const;
    static hkBool m_attemptToFindAllEdges;
    static const float m_manifoldConsistencyCheckAngularCosTolerance;
    static const float m_coplanerAngularCosTolerance;
    static const float m_contactNormalAngularCosTolerance;
    static const float m_edgeEndpointTolerance;
    static const int m_maxFeaturesToReject;
    const hkpCdBody &m_bodyA;
    const hkpCdBody &m_bodyB;
    const hkpProcessCollisionInput *m_env;
    hkpContactMgr *m_contactMgr;
    hkpProcessCollisionOutput *m_result;
    const hkTransformf &m_wTa;
    const hkTransformf &m_wTb;
    hkTransformf m_aTb;
    hkVector4f m_radiusA;
    hkVector4f m_radiusB;
    hkVector4f m_tolerance4;
    hkVector4f m_keepRadiusA;
    hkVector4f m_keepRadiusB;
    hkSimdFloat32 m_boundaryTolerance;
    hkVector4f m_dinA;
    hkVector4f m_dinB;
    hkVector4f m_sepDist[5];
};
