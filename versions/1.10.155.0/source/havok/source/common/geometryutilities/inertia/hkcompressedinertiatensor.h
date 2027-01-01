#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkpackedvector3.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/math/vector/hkpackedvector3.h"

class hkClass;
struct hkDiagonalizedMassProperties;
struct hkInternalClassMember;
struct hkMassProperties;

struct hkDiagonalizedMassProperties {
    void pack(const hkMassProperties &);
    void unpack(hkMassProperties *) const;
    float m_volume;  // 0x0
    float m_mass;  // 0x4
    unsigned char m_padding[8];  // 0x8
    hkVector4f m_centerOfMass;  // 0x10
    hkVector4f m_inertiaTensor;  // 0x20
    hkQuaternionf m_majorAxisSpace;  // 0x30
};

struct hkCompressedMassProperties {
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void pack(const hkDiagonalizedMassProperties &);
    void pack(const hkMassProperties &);
    void unpack(hkDiagonalizedMassProperties *) const;
    void unpack(hkMassProperties &) const;
    static const hkInternalClassMember Members[0];
    hkPackedVector3 m_centerOfMass;  // 0x0
    hkPackedVector3 m_inertia;  // 0x8
    hkPackedUnitVector<4> m_majorAxisSpace;  // 0x10
    float m_mass;  // 0x18
    float m_volume;  // 0x1c
};
