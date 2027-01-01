// The inline functions and templates of headers that the original's compiler wrote out for hkaSplineCompressedAnimation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaSplineCompressedAnimation;

#include <xmmintrin.h>
#include "havok/animation/animation/animation/splinecompressed/hkasplinecompressedanimation.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadFloor)(const __m128 &) = &hkMath::quadFloor;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template unsigned char const * hkaAnimation::DataChunk::getPtr<unsigned char>() const;
template unsigned int const * hkaAnimation::DataChunk::getPtr<unsigned int>() const;
template hkaSplineCompressedAnimation const * hkaAnimation::DataChunk::getPtr<hkaSplineCompressedAnimation>() const;
template void hkVector4f::load<2>(float const *);
template void hkaSplineCompressedAnimation::readAlign<1>(unsigned char const *__restrict &);
template void hkaSplineCompressedAnimation::readAlign<2>(unsigned char const *__restrict &);
template void hkaSplineCompressedAnimation::readAlign<4>(unsigned char const *__restrict &);
template void hkaAnimation::DataChunk::setArray<unsigned int>(unsigned int const *, unsigned int);
template void hkaAnimation::DataChunk::setObject<hkaSplineCompressedAnimation>(hkaSplineCompressedAnimation const *);
template void hkVector4f::store<1, (hkMathIoMode)1>(float *) const;
template hkaSplineCompressedAnimation::TrackCompressionParams const & hkArrayBase<hkaSplineCompressedAnimation::TrackCompressionParams>::operator[](int) const;
template struct EmitConversion<hkEnum<hkaSplineCompressedAnimation::TrackCompressionParams::RotationQuantization, unsigned char>, hkaSplineCompressedAnimation::TrackCompressionParams::RotationQuantization>;
template struct EmitConversion<hkEnum<hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization, unsigned char>, hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization>;
template int hkArrayBase<hkaSplineCompressedAnimation::TrackCompressionParams>::getSize() const;
