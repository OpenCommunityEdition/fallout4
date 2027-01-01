#pragma once

class hkInt64Vector4;

namespace hkInt64Vector4Impl {

template <int N>
struct Shr {
    static void shr(const hkInt64Vector4 &, hkInt64Vector4 &, int);
};

}  // namespace hkInt64Vector4Impl
