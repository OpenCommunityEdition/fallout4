#pragma once

class hkHalf;
class hkVector4f;

namespace hkMxVectorUtil {

namespace hkMxVectorfUtil_Implementation {

template <int N>
struct loadUnpack2H {
    static void apply(const hkHalf *base, hkVector4f *vOut0);
};

template <int N, int M>
struct gatherUnpackFirstH {
    static void apply(const hkHalf *base, hkVector4f *vOut);
};

template <int N, int M>
struct gatherUnpackSecondH {
    static void apply(const hkHalf *base, hkVector4f *vOut);
};

template <int N, int M>
struct gather3WComponentsH {
    static void apply(hkVector4f *v, const void **base);
};

template <int N, int M>
struct gatherUnpackPackedUnitVectorWithOffsetH {
    static void apply(hkVector4f *v, const void **base);
};

}  // namespace hkMxVectorfUtil_Implementation

}  // namespace hkMxVectorUtil
