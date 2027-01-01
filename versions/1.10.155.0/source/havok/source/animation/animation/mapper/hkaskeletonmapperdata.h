#pragma once
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkaSkeleton;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
namespace hkTrait { template <int T> struct TraitBool; }

class hkaSkeletonMapperData {
public:
    enum MappingType {
        HK_RAGDOLL_MAPPING,
        HK_RETARGETING_MAPPING,
    };
    struct SimpleMapping {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        char operator==(const hkTrait::TraitBool<1> &) const;
        SimpleMapping();
        static const hkInternalClassMember Members[0];
        short m_boneA;  // 0x0
        short m_boneB;  // 0x2
        hkQsTransformf m_aFromBTransform;  // 0x10
    };
    struct ChainMapping {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        char operator==(const hkTrait::TraitBool<1> &) const;
        ChainMapping();
        static const hkInternalClassMember Members[0];
        short m_startBoneA;  // 0x0
        short m_endBoneA;  // 0x2
        short m_startBoneB;  // 0x4
        short m_endBoneB;  // 0x6
        hkQsTransformf m_startAFromBTransform;  // 0x10
        hkQsTransformf m_endAFromBTransform;  // 0x40
    };
    struct PartitionMappingRange {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        char operator==(const hkTrait::TraitBool<1> &) const;
        static const hkInternalClassMember Members[0];
        int m_startMappingIndex;  // 0x0
        int m_numMappings;  // 0x4
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkaSkeletonMapperData(hkFinishLoadedObjectFlag);
    hkaSkeletonMapperData();
    ~hkaSkeletonMapperData();
    static const hkInternalClassMember Members[0];
    hkRefPtr<const hkaSkeleton> m_skeletonA;  // 0x0
    hkRefPtr<const hkaSkeleton> m_skeletonB;  // 0x8
    hkArray<short, hkContainerHeapAllocator> m_partitionMap;  // 0x10
    hkArray<hkaSkeletonMapperData::PartitionMappingRange, hkContainerHeapAllocator> m_simpleMappingPartitionRanges;  // 0x20
    hkArray<hkaSkeletonMapperData::PartitionMappingRange, hkContainerHeapAllocator> m_chainMappingPartitionRanges;  // 0x30
    hkArray<hkaSkeletonMapperData::SimpleMapping, hkContainerHeapAllocator> m_simpleMappings;  // 0x40
    hkArray<hkaSkeletonMapperData::ChainMapping, hkContainerHeapAllocator> m_chainMappings;  // 0x50
    hkArray<short, hkContainerHeapAllocator> m_unmappedBones;  // 0x60
    hkQsTransformf m_extractedMotionMapping;  // 0x70
    hkBool m_keepUnmappedLocal;  // 0xa0
    hkEnum<hkaSkeletonMapperData::MappingType, int> m_mappingType;  // 0xa4
};
