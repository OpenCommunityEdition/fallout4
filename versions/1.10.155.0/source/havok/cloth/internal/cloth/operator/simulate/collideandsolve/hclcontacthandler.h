#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/cloth/cloth/constraint/collision/hclcontactpointset.h"

class hclCollidable;
class hclSimClothInstance;
class hkBool;
class hkSimdFloat32;
class hkVector4f;
class hkVector4fComparison;

class hclRegularContactHandler {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hclRegularContactHandler);
    static void _solveContact(const hclCollidable *, const hkSimdFloat32 &, const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &, const hkSimdFloat32 &, hkVector4f * __restrict, hkVector4f * __restrict);
    void handle1Contact(unsigned short, float, const hclCollidable *, const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &, const hkSimdFloat32 &, hkVector4f * __restrict, hkVector4f * __restrict, const hkSimdFloat32 &);
    void modifySignedDistanceForPinchDetection(hkVector4f &, const hkVector4f &) {}
    void modifySignedDistanceForPinchDetection(hkSimdFloat32 &, const hkSimdFloat32 &) {}
};

class hclPinchedContactHandlerCPU {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hclPinchedContactHandlerCPU);
    hclPinchedContactHandlerCPU(hclSimClothInstance *, unsigned short);
    void modifySignedDistanceForPinchDetection(hkVector4f &, const hkVector4f &);
    void modifySignedDistanceForPinchDetection(hkSimdFloat32 &, const hkSimdFloat32 &);
    static void solveContact(hkVector4f * __restrict, hkVector4f * __restrict, const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &, const hkSimdFloat32 &, const hkVector4f &, const hkSimdFloat32 &);
    void pinchedContactLogic(unsigned short, const hkSimdFloat32 &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &, signed char);
    void handle1Contact(unsigned short, float, const hclCollidable *, const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &, const hkSimdFloat32 &, hkVector4f * __restrict, hkVector4f * __restrict, const hkSimdFloat32 &);
    void handle4PotentialContacts(unsigned short, unsigned short, unsigned short, unsigned short, const hkVector4f &, const hkVector4fComparison &, const hclCollidable *, const hkVector4f *, const hkVector4f *, const hkVector4f &, const hkVector4f &, hkVector4f **, hkVector4f **, const hkSimdFloat32 &);
private:
    hkBool * m_contactEnabledInOut;  // 0x0
    hkBool * m_particlePinchedInOut;  // 0x8
    signed char * m_contactPinchPriorityInOut;  // 0x10
    hclContactPointSet::ContactPoint * m_contactPointsOut;  // 0x18
    unsigned short m_minPinchedParticleIndex;  // 0x20
};
