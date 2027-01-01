#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/animation/motion/hkaanimatedreferenceframe.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkQsTransformf;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkaDefaultAnimatedReferenceFrame : public hkaAnimatedReferenceFrame {
public:
    struct MotionExtractionOptions {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        MotionExtractionOptions();
        const hkQsTransformf * m_referenceFrameTransforms;  // 0x0
        int m_numReferenceFrameTransforms;  // 0x8
        float m_referenceFrameDuration;  // 0xc
        int m_numSamples;  // 0x10
        hkBool m_allowUpDown;  // 0x14
        hkBool m_allowFrontBack;  // 0x15
        hkBool m_allowRightLeft;  // 0x16
        hkBool m_allowTurning;  // 0x17
        hkVector4f m_up;  // 0x20
        hkVector4f m_forward;  // 0x30
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkaDefaultAnimatedReferenceFrame(hkFinishLoadedObjectFlag, hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum);
    hkaDefaultAnimatedReferenceFrame(const hkaDefaultAnimatedReferenceFrame::MotionExtractionOptions &, hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum);
    hkaDefaultAnimatedReferenceFrame(hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum);
    virtual void getReferenceFrame(float, hkQsTransformf &) const;
    virtual void getDeltaReferenceFrame(float, float, int, hkQsTransformf &, float, float) const;
    virtual float getDuration() const;
    static void project(const hkaDefaultAnimatedReferenceFrame::MotionExtractionOptions &, const hkQsTransformf &, const hkVector4f &, hkVector4f &);
    static const hkInternalClassMember Members[0];
    hkVector4f m_up;  // 0x20
    hkVector4f m_forward;  // 0x30
    float m_duration;  // 0x40
    hkArray<hkVector4f, hkContainerHeapAllocator> m_referenceFrameSamples;  // 0x48
};
