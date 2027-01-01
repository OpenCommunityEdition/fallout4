#pragma once
#include "havok/source/cloth/cloth/constraint/collision/hclcontactpointset.h"

class hclCollidable;
class hclSimClothInstance;
class hkBool;
class hkSimdFloat32;
class hkVector4f;
class hkVector4fComparison;

class hclRegularContactHandler {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static void _solveContact(const hclCollidable *, const hkSimdFloat32 &, const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &, const hkSimdFloat32 &, hkVector4f *, hkVector4f *);
    void handle1Contact(unsigned short, float, const hclCollidable *, const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &, const hkSimdFloat32 &, hkVector4f *, hkVector4f *, const hkSimdFloat32 &);
    void modifySignedDistanceForPinchDetection(hkVector4f &, const hkVector4f &);
    void modifySignedDistanceForPinchDetection(hkSimdFloat32 &, const hkSimdFloat32 &);
};

class hclPinchedContactHandlerCPU {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclPinchedContactHandlerCPU(hclSimClothInstance *, unsigned short);
    void modifySignedDistanceForPinchDetection(hkVector4f &, const hkVector4f &);
    void modifySignedDistanceForPinchDetection(hkSimdFloat32 &, const hkSimdFloat32 &);
    static void solveContact(hkVector4f *, hkVector4f *, const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &, const hkSimdFloat32 &, const hkVector4f &, const hkSimdFloat32 &);
    void pinchedContactLogic(unsigned short, const hkSimdFloat32 &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &, signed char);
    void handle1Contact(unsigned short, float, const hclCollidable *, const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &, const hkSimdFloat32 &, hkVector4f *, hkVector4f *, const hkSimdFloat32 &);
    void handle4PotentialContacts(unsigned short, unsigned short, unsigned short, unsigned short, const hkVector4f &, const hkVector4fComparison &, const hclCollidable *, const hkVector4f *, const hkVector4f *, const hkVector4f &, const hkVector4f &, hkVector4f **, hkVector4f **, const hkSimdFloat32 &);
private:
    hkBool * m_contactEnabledInOut;  // 0x0
    hkBool * m_particlePinchedInOut;  // 0x8
    signed char * m_contactPinchPriorityInOut;  // 0x10
    hclContactPointSet::ContactPoint * m_contactPointsOut;  // 0x18
    unsigned short m_minPinchedParticleIndex;  // 0x20
};
