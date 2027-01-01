#pragma once

class hkSimdFloat32;
class hkVector4f;

namespace hkMxRealf_Implementation {

template <int N, int M>
struct setDotVHR {
    static void apply(hkSimdFloat32 *r, const hkVector4f *v0, const hkVector4f *v1);
};

template <int N, int M>
struct setDotSHR {
    static void apply(hkSimdFloat32 *r, const hkVector4f &r0, const hkVector4f *r1);
};

template <int N, int M>
struct gatherWithOffsetHR {
    static void apply(hkSimdFloat32 *v, const void **base);
};

template <int N, int M, int K>
struct setSqrtInverseHR {
    static void apply(hkSimdFloat32 *v, const hkSimdFloat32 *v0);
};

}  // namespace hkMxRealf_Implementation
