#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/utils/hkbblendcurveutils.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkaSkeleton;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbHandIkDriverInfo : public hkReferencedObject {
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
        hkQuaternionf m_handOrienationOffsetLS;  // 0x30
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
    HK_DECLARE_CLASS_ALLOCATOR(hkbHandIkDriverInfo);
    static const hkClass & staticClass();
    hkbHandIkDriverInfo(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_hands(flag) {}
    hkbHandIkDriverInfo();
    bool isValid(const hkaSkeleton *, hkStringPtr &) const;
    static const hkInternalClassMember Members[0];
    hkArray<hkbHandIkDriverInfo::Hand, hkContainerHeapAllocator> m_hands;  // 0x10
    hkEnum<hkbBlendCurveUtils::BlendCurve, signed char> m_fadeInOutCurve;  // 0x20
};
