#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/geometry/localframe/hklocalframe.h"
#include "havok/source/animation/animation/rig/hkabone.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkLocalFrame;
class hkQsTransformf;
class hkaBone;
class hkaSkeleton;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkaSkeleton : public hkReferencedObject {
public:
    struct LocalFrameOnBone {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(LocalFrameOnBone);
        static const hkClass & staticClass();
        LocalFrameOnBone(hkFinishLoadedObjectFlag flag) : m_localFrame(flag) {}
        LocalFrameOnBone();
        static const hkInternalClassMember Members[0];
        hkRefPtr<hkLocalFrame> m_localFrame;  // 0x0
        short m_boneIndex;  // 0x8
    };
    struct Partition {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Partition);
        static const hkClass & staticClass();
        Partition(const hkaSkeleton::Partition & partition) :
            m_name(partition.m_name),
            m_startBoneIndex(partition.m_startBoneIndex),
            m_numBones(partition.m_numBones) {
        }
        Partition(hkFinishLoadedObjectFlag flag) : m_name(flag) {}
        Partition(short startBoneIndex, short numBones) : m_startBoneIndex(startBoneIndex), m_numBones(numBones) {}
        Partition();
        void initWithoutName(short, short);
        unsigned int isBonePresentWithinPartition(short) const;
        short getEndBoneIndex() const { return m_startBoneIndex - 1 + m_numBones; }
        static const hkInternalClassMember Members[0];
        hkStringPtr m_name;  // 0x0
        short m_startBoneIndex;  // 0x8
        short m_numBones;  // 0xa
    };
    class PartitionStartBoneLess {
    public:
        hkBool operator()(const hkaSkeleton::Partition &, const hkaSkeleton::Partition &);
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkaSkeleton);
    static const hkClass & staticClass();

    hkaSkeleton(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_name(flag), m_parentIndices(flag), m_bones(flag), m_referencePose(flag), m_referenceFloats(flag),
          m_floatSlots(flag), m_localFrames(flag), m_partitions(flag) {}

    hkaSkeleton(const hkaSkeleton & skel);
    hkaSkeleton() {}
    hkLocalFrame * getLocalFrameForBone(int) const;
    short getPartitionIndexFromName(const char *) const;
    short getPartitionIndexForBone(short) const;
    static const hkInternalClassMember Members[0];
    hkStringPtr m_name;  // 0x10
    hkArray<short, hkContainerHeapAllocator> m_parentIndices;  // 0x18
    hkArray<hkaBone, hkContainerHeapAllocator> m_bones;  // 0x28
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_referencePose;  // 0x38
    hkArray<float, hkContainerHeapAllocator> m_referenceFloats;  // 0x48
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_floatSlots;  // 0x58
    hkArray<hkaSkeleton::LocalFrameOnBone, hkContainerHeapAllocator> m_localFrames;  // 0x68
    hkArray<hkaSkeleton::Partition, hkContainerHeapAllocator> m_partitions;  // 0x78
};
