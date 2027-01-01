#pragma once

class hkVector4d;
template <int T> class hkMxVectord;

namespace hkMxVectord_Implementation {

template <int T, int U>
struct hAddH {
    static void apply(const hkMxVectord<T> &, hkVector4d &);
};

template <int T, int U>
struct hMinH {
    static void apply(const hkMxVectord<T> &, hkVector4d &);
};

template <int T, int U>
struct hMaxH {
    static void apply(const hkMxVectord<T> &, hkVector4d &);
};

template <int T>
struct componentCountToSelectMask {
};

}  // namespace hkMxVectord_Implementation
