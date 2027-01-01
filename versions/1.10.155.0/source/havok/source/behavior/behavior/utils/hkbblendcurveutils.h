#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
struct hkInternalClassMember;

class hkbBlendCurveUtils {
public:
    enum BlendCurve {
        BLEND_CURVE_SMOOTH,
        BLEND_CURVE_LINEAR,
        BLEND_CURVE_LINEAR_TO_SMOOTH,
        BLEND_CURVE_SMOOTH_TO_LINEAR,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbBlendCurveUtils);
    static const hkClass & staticClass();
    static float evaluateBlendCurve(int, float);
    static float computeFractionOfRemaining(int, float, float);
    static const hkInternalClassMember Members[0];
};
