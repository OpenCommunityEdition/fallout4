#pragma once

template <int T> class hkSimdInt;

namespace hkSimdInt128Impl {

template <int T, int U>
struct Shr {
    static void shr(const hkSimdInt<128> &, hkSimdInt<128> &);
};

}  // namespace hkSimdInt128Impl
