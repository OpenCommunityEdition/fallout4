#pragma once

class hkHalf;
class hkVector4d;

namespace hkMxVectorUtil {

namespace hkMxVectordUtil_Implementation {

template <int N>
struct loadUnpack2H {
    static void apply(const hkHalf *, hkVector4d *);
};

}  // namespace hkMxVectordUtil_Implementation

}  // namespace hkMxVectorUtil
