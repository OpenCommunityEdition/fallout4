#pragma once
#include "havok/common/base/math/vector/hkfourtransposedpointsf.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkpRayShapeCollectionFilter;

struct hkpShapeRayBundleCastInput {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpShapeRayBundleCastInput);
    hkpShapeRayBundleCastInput();
    hkFourTransposedPointsf m_from;
    hkFourTransposedPointsf m_to;
    unsigned int m_filterInfo;
    unsigned __int64 m_userData;
    const hkpRayShapeCollectionFilter *m_rayShapeCollectionFilter;
};
