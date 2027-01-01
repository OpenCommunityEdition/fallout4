#pragma once
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hktrait.h"

class hkClass;
class hkSimdDouble64;
class hkSimdFloat32;
class hkVector4d;
class hkVector4f;
struct hkInternalClassMember;

struct hkPackedVector3 {
    union s2u {
        union {
            short i16[4];
            unsigned int u32[2];
        };
    };
    static const hkClass &staticClass();
    void pack(const hkVector4d &);
    void pack(const hkVector4f &);
    void _pack(const hkVector4d &);
    void _pack(const hkVector4f &);
    void unpack(hkVector4d &) const;
    void unpack(hkVector4f &) const;
    void unpackAligned16(hkVector4d &) const;
    void unpackAligned16(hkVector4f &) const;
    static const hkInternalClassMember Members[];
    short m_values[4];
};

struct hkPackedVector8_3 {
    union s2u {
        union {
            signed char i8[4];
            unsigned int u32;
        };
    };
    static const hkClass &staticClass();
    HK_DECLARE_POD_TYPE();
    void pack(const hkVector4d &);
    void pack(const hkVector4f &);
    void _pack(const hkVector4d &);
    void _pack(const hkVector4f &);
    void unpack(hkVector4d &) const;
    void unpack(hkVector4f &) const;
    void setZero();
    static const hkInternalClassMember Members[];
    union {
        signed char m_u8[4];
        unsigned int m_u32;
    } m_values;
};

template <int N>
class hkPackedUnitVector {
public:
    void set(const hkSimdDouble64 &, const hkSimdDouble64 &, const hkSimdDouble64 &, const hkSimdDouble64 &);
    void set(const hkSimdFloat32 &, const hkSimdFloat32 &, const hkSimdFloat32 &, const hkSimdFloat32 &);
    void set(double, double, double, double);
    void set(float, float, float, float);
    void set(int, int, int, int);
    void setZero();
    void pack(const hkVector4d &vIn);
    void pack(const hkVector4f &vIn);
    void unpack(hkVector4d *) const;
    void unpack(hkVector4f *__restrict ) const;
    void unpackAligned16(hkVector4d *vecOut) const;
    void unpackAligned16(hkVector4f *__restrict vecOut) const;
protected:
    unsigned short m_vec[N];
};

struct hkPackedUnitVector8 {
    void setZero();
    bool isZero() const;
    void unpack(hkVector4f *) const;
    void pack(const hkVector4f &);
    unsigned int m_packed;
};

#include "havok/common/base/math/vector/hkpackedvector3.inl"
