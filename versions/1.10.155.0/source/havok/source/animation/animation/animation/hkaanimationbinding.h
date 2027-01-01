#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkaAnimationBinding(hkFinishLoadedObjectFlag);
    hkaAnimationBinding(const hkaAnimationBinding &);
    hkaAnimationBinding();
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
