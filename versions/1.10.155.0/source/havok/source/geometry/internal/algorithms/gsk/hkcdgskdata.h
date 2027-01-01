#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkSimdFloat32;
class hkcdVertex;

namespace hkcdGsk {

struct Cache {
    typedef unsigned char VertexId;
    void setDims(int dimA, int dimB, int userData);
    int getDimA() const;
    int getDimB() const;
    unsigned char dimBisNot3_orPenetrating();
    void init();
    void pack(int dimA, int dimB, int status, const hkcdVertex * verticesOfAinA, const hkcdVertex * verticesOfBinA);
    const unsigned char * getVertexIdsA() const;
    const unsigned char * getVertexIdsB() const;
protected:
    unsigned char m_vertexIds[4];  // 0x0
    unsigned char m_dimAb;  // 0x4
};

struct GetClosestPointInput {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    GetClosestPointInput();
    hkTransformf m_aTb;  // 0x0
    hkPadSpu<unsigned int> m_handlePenetration;  // 0x40
    hkSimdFloat32 m_coreCollisionTolerance;  // 0x50
    hkPadSpu<float> m_terminationGrowthRate;  // 0x60
};

struct GetClosestPointOutput {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkSimdFloat32 getDistance();
    hkSimdFloat32 m_distance;  // 0x0
    hkVector4f m_normalInA;  // 0x10
    hkVector4f m_pointAinA;  // 0x20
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    LinearCastInput(float convexRadiusA, float convexRadiusB, float eps);
    const hkSimdFloat32 getRadiusAB() const;
    const hkSimdFloat32 getSquaredTerminationEps() const;
    hkVector4f m_from;  // 0x0
    hkVector4f m_direction;  // 0x10
    hkTransformf m_aTb;  // 0x20
    hkVector4f m_data;  // 0x60
};

struct LinearCastOutput {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkSimdFloat32 m_fractionInOut;  // 0x0
    hkVector4f m_normalOut;  // 0x10
};

struct RayCastInput : public hkcdGsk::LinearCastInput {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    RayCastInput(float convexRadiusA, float eps);
};

struct RayCastOutput {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkVector4f m_normalOut;  // 0x0
    hkSimdFloat32 m_fractionInOut;  // 0x10
};

}  // namespace hkcdGsk
