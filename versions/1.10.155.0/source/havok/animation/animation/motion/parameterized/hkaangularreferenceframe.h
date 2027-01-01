#pragma once
#include "havok/animation/animation/motion/default/hkadefaultanimatedreferenceframe.h"
#include "havok/animation/animation/motion/parameterized/hkaparameterizedreferenceframe.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
struct hkInternalClassMember;

class hkaAngularReferenceFrame : public hkaParameterizedReferenceFrame {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkaAngularReferenceFrame);
    static const hkClass & staticClass();
    hkaAngularReferenceFrame(hkFinishLoadedObjectFlag flag) : hkaParameterizedReferenceFrame(flag) {}
    hkaAngularReferenceFrame(const hkaDefaultAnimatedReferenceFrame *);
    hkaAngularReferenceFrame(const hkaDefaultAnimatedReferenceFrame::MotionExtractionOptions &);
    virtual void getParameters(hkVector4f &) const;
    virtual float getDistanceCovered() const;
private:
    void initialize(const hkaDefaultAnimatedReferenceFrame *);
public:
    static const hkInternalClassMember Members[0];
    float m_topAngle;  // 0x60
    float m_radius;  // 0x64
};
