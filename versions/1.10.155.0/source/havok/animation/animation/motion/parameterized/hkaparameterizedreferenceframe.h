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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkaParameterizedReferenceFrame(hkFinishLoadedObjectFlag);
    hkaParameterizedReferenceFrame(const hkaDefaultAnimatedReferenceFrame *);
    hkaParameterizedReferenceFrame(const hkaDefaultAnimatedReferenceFrame::MotionExtractionOptions &);
    hkaParameterizedReferenceFrame();
    virtual ~hkaParameterizedReferenceFrame();
    static const hkInternalClassMember Members[0];
};
