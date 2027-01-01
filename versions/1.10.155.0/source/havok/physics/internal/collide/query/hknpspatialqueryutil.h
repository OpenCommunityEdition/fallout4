#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"

namespace hknpSpatialQueryUtil {

void setTransformWithScale(const hkTransformf &transform, const hkVector4f &scale, const hkVector4f &scaleOffset, hkTransformf *__restrict transformOut);

}  // namespace hknpSpatialQueryUtil

#include "havok/physics/internal/collide/query/hknpspatialqueryutil.inl"
