#pragma once

class hkVector4d;
template <int N> class hkMxVectord;

namespace hkMxVectord_Implementation {

template <int N, int M>
struct hAddH {
    static void apply(const hkMxVectord<N> &, hkVector4d &);
};

template <int N, int M>
struct hMinH {
    static void apply(const hkMxVectord<N> &, hkVector4d &);
};

template <int N, int M>
struct hMaxH {
    static void apply(const hkMxVectord<N> &, hkVector4d &);
};

template <int N>
struct componentCountToSelectMask {
};

}  // namespace hkMxVectord_Implementation
