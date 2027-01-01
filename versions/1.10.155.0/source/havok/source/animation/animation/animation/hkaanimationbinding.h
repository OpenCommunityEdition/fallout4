#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkaAnimation;
class hkaAnimationBinding;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkaAnimationBinding : public hkReferencedObject {
public:
    enum BlendHint {
        NORMAL,
        ADDITIVE_DEPRECATED,
        ADDITIVE,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkaAnimationBinding);
    static const hkClass & staticClass();

    hkaAnimationBinding(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_originalSkeletonName(flag), m_animation(flag), m_transformTrackToBoneIndices(flag),
          m_floatTrackToFloatSlotIndices(flag), m_partitionIndices(flag) {}

    hkaAnimationBinding(const hkaAnimationBinding &);
    hkaAnimationBinding() : m_blendHint(NORMAL) {}
    static short findTrackIndexFromBoneIndex(short, int, const short *);
    short findTrackIndexFromBoneIndex(short) const;
    short findTrackIndexFromSlotIndex(short) const;
    bool isMonotonic() const;
    void setIdentity();
    static const hkInternalClassMember Members[0];
    hkStringPtr m_originalSkeletonName;  // 0x10
    hkRefPtr<hkaAnimation> m_animation;  // 0x18
    hkArray<short, hkContainerHeapAllocator> m_transformTrackToBoneIndices;  // 0x20
    hkArray<short, hkContainerHeapAllocator> m_floatTrackToFloatSlotIndices;  // 0x30
    hkArray<short, hkContainerHeapAllocator> m_partitionIndices;  // 0x40
    hkEnum<hkaAnimationBinding::BlendHint, signed char> m_blendHint;  // 0x50
};
