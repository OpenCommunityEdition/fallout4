#pragma once

class hkHalf;
class hkVector4f;

namespace hkMxHalf8f_Implementation {

template <int T, int U>
struct scatterH8H {
    static void apply(const hkVector4f * v, hkHalf * base);
};

}  // namespace hkMxHalf8f_Implementation
