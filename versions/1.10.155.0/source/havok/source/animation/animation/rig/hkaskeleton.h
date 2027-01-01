#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        LocalFrameOnBone(hkFinishLoadedObjectFlag);
        LocalFrameOnBone();
        static const hkInternalClassMember Members[0];
        hkRefPtr<hkLocalFrame> m_localFrame;  // 0x0
        short m_boneIndex;  // 0x8
    };
    struct Partition {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        Partition(const hkaSkeleton::Partition & partition);
        Partition(hkFinishLoadedObjectFlag partition);
        Partition(short, short);
        Partition();
        void initWithoutName(short, short);
        unsigned int isBonePresentWithinPartition(short) const;
        short getEndBoneIndex() const;
        static const hkInternalClassMember Members[0];
        hkStringPtr m_name;  // 0x0
        short m_startBoneIndex;  // 0x8
        short m_numBones;  // 0xa
    };
    class PartitionStartBoneLess {
    public:
        hkBool operator()(const hkaSkeleton::Partition &, const hkaSkeleton::Partition &);
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkaSkeleton(hkFinishLoadedObjectFlag skel);
    hkaSkeleton(const hkaSkeleton & skel);
    hkaSkeleton();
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
