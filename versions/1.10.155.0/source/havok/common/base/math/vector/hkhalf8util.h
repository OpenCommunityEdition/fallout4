#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"

// Two vectors as eight halves.
namespace hkHalf8Util {

template <hkMathRoundingMode R, hkMathIoMode A> void pack(const hkVector4f &v0, const hkVector4f &v1, hkHalf *__restrict packedHalf8);
template <hkMathRoundingMode R> void packInterleaved(const hkVector4f &v0, const hkVector4f &v1, hkVector4f &packedHalf8);
template <hkMathIoMode A> void unpack(const hkHalf *__restrict packedHalf8, hkVector4f *__restrict v0, hkVector4f *__restrict v1);
void unpackFirst(const hkHalf *packedHalf8, hkVector4f &v0);
void unpackSecond(const hkHalf *packedHalf8, hkVector4f &v1);
void unpackFirstInterleaved(const hkVector4f &packedHalf8, hkVector4f &v0);
void unpackSecondInterleaved(const hkVector4f &packedHalf8, hkVector4f &v1);
void unpackInterleaved(const hkVector4f &packedHalf8, hkVector4f &v0, hkVector4f &v1);

}  // namespace hkHalf8Util

#include "havok/common/base/math/vector/sse/hkssehalf8futil.inl"
