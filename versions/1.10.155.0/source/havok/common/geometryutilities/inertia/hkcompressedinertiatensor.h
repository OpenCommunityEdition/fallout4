#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkpackedvector3.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
struct hkDiagonalizedMassProperties;
struct hkInternalClassMember;
struct hkMassProperties;

struct hkDiagonalizedMassProperties {
    void pack(const hkMassProperties &);
    void unpack(hkMassProperties *) const;
    float m_volume;
    float m_mass;
    unsigned char m_padding[8];
    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor;
    hkQuaternionf m_majorAxisSpace;
};

struct hkCompressedMassProperties {
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkCompressedMassProperties);
    void pack(const hkDiagonalizedMassProperties &);
    void pack(const hkMassProperties &);
    void unpack(hkDiagonalizedMassProperties *) const;
    void unpack(hkMassProperties &) const;
    static const hkInternalClassMember Members[];
    hkPackedVector3 m_centerOfMass;
    hkPackedVector3 m_inertia;
    hkPackedUnitVector<4> m_majorAxisSpace;
    float m_mass;
    float m_volume;
};
