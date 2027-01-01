#pragma once
#include "havok/animation/animation/motion/default/hkadefaultanimatedreferenceframe.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkaParameterizedAnimationReferenceFrame : public hkaDefaultAnimatedReferenceFrame {
public:
    enum ParameterType {
        UNKNOWN,
        LINEAR_SPEED,
        LINEAR_DIRECTION,
        TURN_SPEED,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkaParameterizedAnimationReferenceFrame);
    static const hkClass & staticClass();

    hkaParameterizedAnimationReferenceFrame(hkFinishLoadedObjectFlag flag)
        : hkaDefaultAnimatedReferenceFrame(flag, REFERENCE_FRAME_DEFAULT), m_parameterValues(flag), m_parameterTypes(flag) {}

    hkaParameterizedAnimationReferenceFrame(const hkaDefaultAnimatedReferenceFrame &);
    void addParameter(hkaParameterizedAnimationReferenceFrame::ParameterType, float);
    void removeParameter(hkaParameterizedAnimationReferenceFrame::ParameterType, float);
    hkBool containsParameter(hkaParameterizedAnimationReferenceFrame::ParameterType) const;
    void getParameterValue1D(hkaParameterizedAnimationReferenceFrame::ParameterType, float &) const;
    void getParameterValue2D(hkaParameterizedAnimationReferenceFrame::ParameterType, hkaParameterizedAnimationReferenceFrame::ParameterType, float &, float &) const;
    static void transformCoordinates(hkaParameterizedAnimationReferenceFrame::ParameterType, hkaParameterizedAnimationReferenceFrame::ParameterType, float &, float &);
    static const hkInternalClassMember Members[0];
    hkArray<float, hkContainerHeapAllocator> m_parameterValues;  // 0x60
    hkArray<int, hkContainerHeapAllocator> m_parameterTypes;  // 0x70
};
