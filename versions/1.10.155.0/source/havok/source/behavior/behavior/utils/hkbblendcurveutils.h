#pragma once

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    static float evaluateBlendCurve(int, float);
    static float computeFractionOfRemaining(int, float, float);
    static const hkInternalClassMember Members[0];
};
