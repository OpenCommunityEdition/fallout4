#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkMotionState;

namespace hkAabbUtil {

struct OffsetAabbInput {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkPadSpu<const hkMotionState *> m_motionState;  // 0x0
    hkTransformf m_transforms[4];  // 0x10
    hkPadSpu<int> m_numTransforms;  // 0x110
    hkTransformf m_startTransform;  // 0x120
    hkTransformf m_endTransformInv;  // 0x160
};

}  // namespace hkAabbUtil
