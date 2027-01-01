#pragma once

class hkSimdFloat32;
class hkVector4f;

namespace hkMxRealf_Implementation {

template <int T, int U>
struct setDotSHR {
    static void apply(hkSimdFloat32 * r, const hkVector4f & r0, const hkVector4f * r1);
};

}  // namespace hkMxRealf_Implementation
