#pragma once

template <int N> class hkSimdInt;

namespace hkSimdInt128Impl {

template <int N, int M>
struct Shr {
    static void shr(const hkSimdInt<128> &, hkSimdInt<128> &);
};

}  // namespace hkSimdInt128Impl
