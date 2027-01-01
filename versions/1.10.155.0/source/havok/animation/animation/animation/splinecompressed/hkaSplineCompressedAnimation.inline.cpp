// The inline functions and templates of headers that the original's compiler wrote out for hkaSplineCompressedAnimation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/animation/animation/animation/splinecompressed/hkasplinecompressedanimation.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkVector4f::load<2>(float const *);
template void hkVector4f::store<1, 1>(float *) const;
template hkaSplineCompressedAnimation::TrackCompressionParams const & hkArrayBase<hkaSplineCompressedAnimation::TrackCompressionParams>::operator[](int) const;
template int hkArrayBase<hkaSplineCompressedAnimation::TrackCompressionParams>::getSize() const;
