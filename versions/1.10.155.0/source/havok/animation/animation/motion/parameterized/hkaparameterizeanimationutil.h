#pragma once
#include "havok/animation/animation/motion/default/hkadefaultanimatedreferenceframe.h"

class hkBool;
class hkQsTransformf;
class hkVector4f;
class hkaAnimatedReferenceFrame;
struct hkResult;

class hkaParameterizeAnimationUtil {
public:
    static hkQsTransformf sampleReferenceFrame(float, const hkQsTransformf *, int, float);
    static void project(const hkaDefaultAnimatedReferenceFrame::MotionExtractionOptions &, const hkQsTransformf &, hkQsTransformf &);
    static void computeLinearSpeed(const hkaAnimatedReferenceFrame *, float &);
    static void computeLinearDirection(const hkaAnimatedReferenceFrame *, const hkVector4f &, const hkVector4f &, float &);
    static void computeMovementDisplacement(const hkaAnimatedReferenceFrame *, const hkVector4f &, hkVector4f &);
    static hkBool computeTurnParameters(const hkaAnimatedReferenceFrame *, const float, const hkVector4f &, const hkVector4f &, const hkVector4f &, float &, float &, hkVector4f &);
    static void computeTurnSpeed(float, float, float, float &, float &);
protected:
    static hkResult fitCircle(const hkVector4f *, int, const hkVector4f &, const hkVector4f &, hkVector4f &, float &);
    static void projectPointOntoCircle(const hkVector4f &, const hkVector4f &, const float, hkVector4f &);
};
