#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"

struct hkGskManifoldConvertOut {
    hkVector4f m_pointOnA;
    hkVector4f m_AminusB;
    hkVector4f m_normal;
};

enum hkGskManifold_convertFeatureResult {
    HK_FEATURE_VALID = 1,
    HK_FEATURE_INVALID,
    HK_FEATURE_WITHIN_KEEP_DISTANCE = 4,
    HK_FEATURE_PAST_KEEP_DISTANCE = 8,
    HK_FEATURE_DISTANCE_UNCHECKED = 16,
};
