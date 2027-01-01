#pragma once
#include "havok/common/base/math/vector/hkfourtransposedpointsf.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"

struct hkcdRayBundle {
    void getDirection(hkFourTransposedPointsf &directionOut) const;
    hkFourTransposedPointsf m_start;
    hkFourTransposedPointsf m_end;
    hkVector4fComparison m_activeRays;
};
