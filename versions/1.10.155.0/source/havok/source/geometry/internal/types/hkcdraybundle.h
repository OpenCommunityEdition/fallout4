#pragma once
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/source/common/base/math/vector/hkfourtransposedpointsf.h"

struct hkcdRayBundle {
    void getDirection(hkFourTransposedPointsf & directionOut) const;
    hkFourTransposedPointsf m_start;  // 0x0
    hkFourTransposedPointsf m_end;  // 0x30
    hkVector4fComparison m_activeRays;  // 0x60
};
