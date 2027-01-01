#pragma once
#include "havok/animation/animation/motion/default/hkadefaultanimatedreferenceframe.h"
#include "havok/animation/animation/motion/parameterized/hkaparameterizedreferenceframe.h"
#include "havok/common/base/math/vector/hkvector4f.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkaDirectionalReferenceFrame : public hkaParameterizedReferenceFrame {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkaDirectionalReferenceFrame(hkFinishLoadedObjectFlag);
    hkaDirectionalReferenceFrame(const hkaDefaultAnimatedReferenceFrame *);
    hkaDirectionalReferenceFrame(const hkaDefaultAnimatedReferenceFrame::MotionExtractionOptions &);
    virtual void getParameters(hkVector4f &) const;
    virtual float getDistanceCovered() const;
    static const hkInternalClassMember Members[0];
    hkVector4f m_movementDir;  // 0x60
};
