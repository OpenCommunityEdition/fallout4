#pragma once

class hkQuaternionf;
class hkVector4f;

namespace hkMxQuaternionf_Implementation {

template <int T, int U>
struct gatherQH {
    static void apply(hkVector4f * v, const hkQuaternionf * base);
};

template <int T, int U>
struct scatterQHR {
    // TODO apply: DEPENDENT apply(const hkVector4f *, hkRotationf *)
};

}  // namespace hkMxQuaternionf_Implementation
