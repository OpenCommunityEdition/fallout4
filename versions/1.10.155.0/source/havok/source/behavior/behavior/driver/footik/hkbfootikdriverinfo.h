#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkaSkeleton;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbFootIkDriverInfo : public hkReferencedObject {
public:
    struct Leg {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Leg);
        static const hkClass & staticClass();
        Leg(hkFinishLoadedObjectFlag flag) {}
        Leg();
        static const hkInternalClassMember Members[0];
        hkVector4f m_kneeAxisLS;  // 0x0
        hkVector4f m_footEndLS;  // 0x10
        float m_footPlantedAnkleHeightMS;  // 0x20
        float m_footRaisedAnkleHeightMS;  // 0x24
        float m_maxAnkleHeightMS;  // 0x28
        float m_minAnkleHeightMS;  // 0x2c
        float m_maxKneeAngleDegrees;  // 0x30
        float m_minKneeAngleDegrees;  // 0x34
#if HK_SOURCE_STATE != 1  // not in the older sources
        float m_maxAnkleAngleDegrees;  // 0x38
#endif
        short m_hipIndex;  // 0x3c
        short m_hipSiblingIndex;  // 0x3e
        short m_kneeIndex;  // 0x40
        short m_kneeSiblingIndex;  // 0x42
        short m_ankleIndex;  // 0x44
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkbFootIkDriverInfo);
    static const hkClass & staticClass();
    hkbFootIkDriverInfo(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_legs(flag) {}
    hkbFootIkDriverInfo();
    bool isValid(const hkaSkeleton *, hkStringPtr &) const;
    static const hkInternalClassMember Members[0];
    hkArray<hkbFootIkDriverInfo::Leg, hkContainerHeapAllocator> m_legs;  // 0x10
    float m_raycastDistanceUp;  // 0x20
    float m_raycastDistanceDown;  // 0x24
    float m_originalGroundHeightMS;  // 0x28
    float m_verticalOffset;  // 0x2c
    unsigned int m_collisionFilterInfo;  // 0x30
    float m_forwardAlignFraction;  // 0x34
    float m_sidewaysAlignFraction;  // 0x38
    float m_sidewaysSampleWidth;  // 0x3c
    hkBool m_lockFeetWhenPlanted;  // 0x40
    hkBool m_useCharacterUpVector;  // 0x41
    hkBool m_isQuadrupedNarrow;  // 0x42
    hkBool m_keepSourceFootEndAboveGround;  // 0x43
};
