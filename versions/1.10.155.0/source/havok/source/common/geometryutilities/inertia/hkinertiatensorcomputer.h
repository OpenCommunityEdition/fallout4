#pragma once
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkSimdFloat32;
struct hkInternalClassMember;
struct hkMassProperties;

struct hkMassProperties {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkMassProperties(hkFinishLoadedObjectFlag);
    hkMassProperties();
    void scaleToDensity(const hkSimdFloat32 &);
    void scaleToMass(const hkSimdFloat32 &);
    static const hkInternalClassMember Members[0];
    float m_volume;  // 0x0
    float m_mass;  // 0x4
    hkVector4f m_centerOfMass;  // 0x10
    hkMatrix3f m_inertiaTensor;  // 0x20
};

struct hkMassElement {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkMassElement(const hkMassProperties &, const hkTransformf &);
    hkMassElement();
    hkMassProperties m_properties;  // 0x0
    hkTransformf m_transform;  // 0x50
};
