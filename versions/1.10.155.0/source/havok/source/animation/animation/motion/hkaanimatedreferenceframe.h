#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkQsTransformf;
struct hkInternalClassMember;

class hkaAnimatedReferenceFrame : public hkReferencedObject {
public:
    enum hkaReferenceFrameTypeEnum {
        REFERENCE_FRAME_UNKNOWN,
        REFERENCE_FRAME_DEFAULT,
        REFERENCE_FRAME_PARAMETRIC,
    };
    virtual void getReferenceFrame(float, hkQsTransformf &) const = 0;
    virtual void getDeltaReferenceFrame(float, float, int, hkQsTransformf &, float, float) const = 0;
    virtual float getDuration() const = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkaAnimatedReferenceFrame(hkFinishLoadedObjectFlag, hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum);
    hkaAnimatedReferenceFrame(hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum);
    static const hkInternalClassMember Members[0];
    hkEnum<hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum, signed char> m_frameType;  // 0x10
};
