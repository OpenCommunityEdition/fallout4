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
    HK_DECLARE_CLASS_ALLOCATOR(hkaAnimatedReferenceFrame);
    static const hkClass & staticClass();
    hkaAnimatedReferenceFrame(hkFinishLoadedObjectFlag, hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum);
    hkaAnimatedReferenceFrame(hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum frameType) : m_frameType(frameType) {}
    static const hkInternalClassMember Members[0];
    hkEnum<hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum, signed char> m_frameType;  // 0x10
};
