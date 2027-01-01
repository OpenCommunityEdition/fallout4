#pragma once

class hkSimdDouble64;
class hkSimdFloat32;
class hkVector4d;
class hkVector4f;

template <int T>
class hkPackedUnitVector {
public:
    void set(const hkSimdDouble64 &, const hkSimdDouble64 &, const hkSimdDouble64 &, const hkSimdDouble64 &);
    void set(const hkSimdFloat32 &, const hkSimdFloat32 &, const hkSimdFloat32 &, const hkSimdFloat32 &);
    void set(double, double, double, double);
    void set(float, float, float, float);
    void set(int, int, int, int);
    void setZero();
    void pack(const hkVector4d & vIn);
    void pack(const hkVector4f & vIn);
    void unpack(hkVector4d *) const;
    void unpack(hkVector4f *) const;
    void unpackAligned16(hkVector4d * vecOut) const;
    void unpackAligned16(hkVector4f * vecOut) const;
protected:
    unsigned short m_vec[T];
};

struct hkPackedUnitVector8 {
    void setZero();
    bool isZero() const;
    void unpack(hkVector4f *) const;
    void pack(const hkVector4f &);
    unsigned int m_packed;  // 0x0
};
