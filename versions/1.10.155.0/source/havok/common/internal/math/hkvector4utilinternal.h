#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"

namespace hkVector4UtilInternal {

static hkSimdFloat32 surfaceArea(const hkAabb &aabb);

}  // namespace hkVector4UtilInternal

#include "havok/common/internal/math/hkvector4utilinternal.inl"
