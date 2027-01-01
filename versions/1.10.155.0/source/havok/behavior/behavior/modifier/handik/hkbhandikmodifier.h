#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/utils/hkbblendcurveutils.h"
#include "havok/source/behavior/behavior/utils/hkbhandle.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkQsTransformf;
class hkaPose;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
class hkbHandIkModifier;
class hkbNode;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbHandIkModifier : public hkbModifier {
public:
    struct Hand {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Hand);
        static const hkClass & staticClass();
        Hand(hkFinishLoadedObjectFlag flag) : m_localFrameName(flag) {}
        Hand();
        static const hkInternalClassMember Members[0];
        hkVector4f m_elbowAxisLS;  // 0x0
        hkVector4f m_backHandNormalLS;  // 0x10
        hkVector4f m_handOffsetLS;  // 0x20
        hkQuaternionf m_handOrientationOffsetLS;  // 0x30
        float m_maxElbowAngleDegrees;  // 0x40
        float m_minElbowAngleDegrees;  // 0x44
        short m_shoulderIndex;  // 0x48
        short m_shoulderSiblingIndex;  // 0x4a
        short m_elbowIndex;  // 0x4c
        short m_elbowSiblingIndex;  // 0x4e
        short m_wristIndex;  // 0x50
        hkBool m_enforceEndPosition;  // 0x52
        hkBool m_enforceEndRotation;  // 0x53
        hkStringPtr m_localFrameName;  // 0x58
    };
    struct InternalHandData {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(InternalHandData);
        hkVector4f m_currentTargetMS;  // 0x0
        hkQuaternionf m_currentTargetRotationMS;  // 0x10
        hkVector4f m_currentTargetHandNormalMS;  // 0x20
        hkbHandle m_localFrameHandle;  // 0x30
        float m_currentPositionOnFraction;  // 0x60
        float m_targetPositionOnFraction;  // 0x64
        float m_currentNormalOnFraction;  // 0x68
        float m_targetNormalOnFraction;  // 0x6c
        float m_fadeInDuration;  // 0x70
        float m_fadeOutDuration;  // 0x74
        float m_previousTrackOnFraction;  // 0x78
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkbHandIkModifier);
    static const hkClass & staticClass();
    hkbHandIkModifier(hkFinishLoadedObjectFlag flag) : hkbModifier(flag), m_hands(flag), m_internalHandData(flag) {}
protected:
    hkbHandIkModifier(const hkbHandIkModifier &);
public:
    hkbHandIkModifier() : hkbModifier(HKB_NODE_TYPE_OTHER_MODIFIER), m_fadeInOutCurve(hkbBlendCurveUtils::BLEND_CURVE_SMOOTH) {}
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
private:
    void doArmIKModelSpace(int, float, float, float, const hkVector4f &, const hkQuaternionf &, hkaPose &);
    void doArmIKWorldSpace(int, float, float, float, const hkVector4f &, const hkQuaternionf &, const hkQsTransformf &, hkaPose &);
    void orientHand(int, float, const hkVector4f &, const hkQsTransformf &, hkaPose &);
public:
    static const hkInternalClassMember Members[0];
    hkArray<hkbHandIkModifier::Hand, hkContainerHeapAllocator> m_hands;  // 0x58
    hkEnum<hkbBlendCurveUtils::BlendCurve, signed char> m_fadeInOutCurve;  // 0x68
private:
    hkArray<hkbHandIkModifier::InternalHandData, hkContainerHeapAllocator> m_internalHandData;  // 0x70
};
