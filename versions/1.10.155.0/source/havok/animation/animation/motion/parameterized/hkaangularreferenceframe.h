#pragma once
#include "havok/animation/animation/motion/default/hkadefaultanimatedreferenceframe.h"
#include "havok/animation/animation/motion/parameterized/hkaparameterizedreferenceframe.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
struct hkInternalClassMember;

class hkaAngularReferenceFrame : public hkaParameterizedReferenceFrame {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkaAngularReferenceFrame(hkFinishLoadedObjectFlag);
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
