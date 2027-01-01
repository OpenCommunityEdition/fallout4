#pragma once
#include "havok/animation/animation/motion/default/hkadefaultanimatedreferenceframe.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
struct hkInternalClassMember;

class hkaParameterizedReferenceFrame : public hkaDefaultAnimatedReferenceFrame {
public:
    virtual void getParameters(hkVector4f &) const = 0;
    virtual float getDistanceCovered() const = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkaParameterizedReferenceFrame);
    static const hkClass & staticClass();
    hkaParameterizedReferenceFrame(hkFinishLoadedObjectFlag flag) : hkaDefaultAnimatedReferenceFrame(flag, REFERENCE_FRAME_PARAMETRIC) {}
    hkaParameterizedReferenceFrame(const hkaDefaultAnimatedReferenceFrame *);
    hkaParameterizedReferenceFrame(const hkaDefaultAnimatedReferenceFrame::MotionExtractionOptions &arMotionExtractionOptions) :
        hkaDefaultAnimatedReferenceFrame(arMotionExtractionOptions, hkaAnimatedReferenceFrame::REFERENCE_FRAME_PARAMETRIC) {
    }
    hkaParameterizedReferenceFrame();
    virtual ~hkaParameterizedReferenceFrame() {}
    static const hkInternalClassMember Members[0];
};
