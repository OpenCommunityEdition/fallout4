#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkMotionState;

namespace hkAabbUtil {

struct OffsetAabbInput {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(OffsetAabbInput);
    hkPadSpu<const hkMotionState *> m_motionState;
    hkTransformf m_transforms[4];
    hkPadSpu<int> m_numTransforms;
    hkTransformf m_startTransform;
    hkTransformf m_endTransformInv;
};

}  // namespace hkAabbUtil
