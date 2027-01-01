#pragma once

class hkSimdFloat32;
class hkVector4f;

namespace hkMxRealf_Implementation {

template <int T, int U>
struct setDotVHR {
    static void apply(hkSimdFloat32 * r, const hkVector4f * v0, const hkVector4f * v1);
};

template <int T, int U>
struct gatherWithOffsetHR {
    static void apply(hkSimdFloat32 * v, const void ** base);
};

template <int T, int U, int V>
struct setSqrtInverseHR {
    static void apply(hkSimdFloat32 * v, const hkSimdFloat32 * v0);
};

}  // namespace hkMxRealf_Implementation
