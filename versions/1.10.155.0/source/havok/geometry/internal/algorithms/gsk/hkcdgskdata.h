#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkSimdFloat32;
class hkcdVertex;

namespace hkcdGsk {

struct Cache {
    typedef unsigned char VertexId;
    void setDims(int dimA, int dimB, int userData) { m_dimAb = static_cast<unsigned char>((((dimA << 4) | userData) << 2) | dimB); }
    int getDimA() const { return m_dimAb >> 6; }
    int getDimB() const { return m_dimAb & 3; }
    unsigned char dimBisNot3_orPenetrating();
    void init() {
        *reinterpret_cast<unsigned int *>(m_vertexIds) = 0;
        setDims(1, 1, 0);
    }
    void pack(int dimA, int dimB, int status, const hkcdVertex *verticesOfAinA, const hkcdVertex *verticesOfBinA);
    const unsigned char *getVertexIdsA() const { return m_vertexIds; }
    const unsigned char *getVertexIdsB() const;
protected:
    unsigned char m_vertexIds[4];
    unsigned char m_dimAb;
};

struct GetClosestPointInput {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GetClosestPointInput);
    GetClosestPointInput() : m_handlePenetration(1), m_terminationGrowthRate(1.4f) {
        m_coreCollisionTolerance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    }
    hkTransformf m_aTb;
    hkPadSpu<unsigned int> m_handlePenetration;
    hkSimdFloat32 m_coreCollisionTolerance;
    hkPadSpu<float> m_terminationGrowthRate;
};

struct GetClosestPointOutput {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GetClosestPointOutput);
    hkSimdFloat32 getDistance() { return m_distance; }
    hkSimdFloat32 m_distance;
    hkVector4f m_normalInA;
    hkVector4f m_pointAinA;
};

enum GetClosestPointStatus {
    STATUS_OK_NOT_PENTRATING,
    STATUS_OK_PENETRATING,
    STATUS_PD_HEURISTIC_SAMPLING,
    STATUS_PD_OUT_OF_MEMORY,
    STATUS_OK_FLAG,
    STATUS_PD_DISTANCE_TOO_BIG,
    STATUS_PENETRATING,
    STATUS_PD_UNSOLVABLE,
};

struct LinearCastInput {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(LinearCastInput);
    LinearCastInput(float convexRadiusA, float convexRadiusB, float eps);
    const hkSimdFloat32 getRadiusAB() const;
    const hkSimdFloat32 getSquaredTerminationEps() const;
    hkVector4f m_from;
    hkVector4f m_direction;
    hkTransformf m_aTb;
    hkVector4f m_data;
};

struct LinearCastOutput {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(LinearCastOutput);
    hkSimdFloat32 m_fractionInOut;
    hkVector4f m_normalOut;
};

struct RayCastInput : public hkcdGsk::LinearCastInput {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(RayCastInput);
    RayCastInput(float convexRadiusA, float eps);
};

struct RayCastOutput {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(RayCastOutput);
    hkVector4f m_normalOut;
    hkSimdFloat32 m_fractionInOut;
};

}  // namespace hkcdGsk
