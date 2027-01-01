#pragma once

class hkVector4f;

struct hknpContactJacobianCompressedUtil {
    template <int N>
    static void pack(const hkVector4f &, const hkVector4f &, hkVector4f *__restrict, int);
    static void unpack(const hkVector4f *packedHalfArray, hkVector4f *v0, hkVector4f *v1, int pairIndex);
    static void unpack(const hkVector4f *packedHalfArray, hkVector4f *v0, hkVector4f *v1);
};
