#pragma once

class hkHalf;
class hkVector4f;

namespace hkMxVectorUtil {

namespace hkMxVectorfUtil_Implementation {

template <int T>
struct loadUnpack2H {
    // TODO apply: DEPENDENT apply(const hkHalf *, hkVector4f *)
};

template <int T, int U>
struct gatherUnpackFirstH {
    static void apply(const hkHalf * base, hkVector4f * vOut);
};

template <int T, int U>
struct gatherUnpackSecondH {
    static void apply(const hkHalf * base, hkVector4f * vOut);
};

template <int T, int U>
struct gather3WComponentsH {
    static void apply(hkVector4f * v, const void ** base);
};

template <int T, int U>
struct gatherUnpackPackedUnitVectorWithOffsetH {
    // TODO apply: DEPENDENT apply(hkVector4f *, const DEPENDENT **)
};

}  // namespace hkMxVectorfUtil_Implementation

}  // namespace hkMxVectorUtil
