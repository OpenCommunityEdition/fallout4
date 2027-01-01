#pragma once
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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        Leg(hkFinishLoadedObjectFlag);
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
        short m_hipIndex;  // 0x38
        short m_hipSiblingIndex;  // 0x3a
        short m_kneeIndex;  // 0x3c
        short m_kneeSiblingIndex;  // 0x3e
        short m_ankleIndex;  // 0x40
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbFootIkDriverInfo(hkFinishLoadedObjectFlag);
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
