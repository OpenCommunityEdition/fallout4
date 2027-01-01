#pragma once

class hkQuaternionf;
class hkRotationf;
class hkVector4f;

namespace hkMxQuaternionf_Implementation {

template <int N, int M>
struct gatherQH {
    static void apply(hkVector4f *v, const hkQuaternionf *base);
};

template <int N, int M>
struct scatterQHR {
    static void apply(const hkVector4f *v, hkRotationf *base);
};

}  // namespace hkMxQuaternionf_Implementation
