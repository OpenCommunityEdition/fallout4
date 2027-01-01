#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/animation/mapper/hkaskeletonmapperdata.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkQsTransformf;
class hkVector4f;
class hkaSkeleton;
class hkaSkeletonMapper;
struct hkContainerHeapAllocator;
struct hkResult;

class hkaSkeletonMapperUtils {
public:
    struct UserChain {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        const char * m_start;  // 0x0
        const char * m_end;  // 0x8
    };
    struct UserMapping {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        const char * m_boneIn;  // 0x0
        const char * m_boneOut;  // 0x8
    };
    class ExtractedMotionParams {
    public:
        enum ExtractedMotionMode {
            HK_USE_BOUNDING_BOX_DIAGONAL,
            HK_USE_BONE_LENGTHS,
            HK_USE_FACTORS_DIRECTLY,
        };
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ExtractedMotionParams();
        void computeExtractedMotionTransforms(hkaSkeletonMapperData::MappingType, const hkQsTransformf *, int, const hkQsTransformf *, int, hkQsTransformf &, hkQsTransformf &);
        static void getPoseMinMax(const hkQsTransformf *, int, hkVector4f &, hkVector4f &);
        hkEnum<hkaSkeletonMapperUtils::ExtractedMotionParams::ExtractedMotionMode, int> m_mode;  // 0x0
        int m_extractedMotionBoneA;  // 0x4
        int m_extractedMotionBoneB;  // 0x8
        float m_extractedMotionFactorA;  // 0xc
        float m_extractedMotionFactorB;  // 0x10
    };
    struct Params {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Params();
        Params(const hkaSkeletonMapperUtils::Params &);
        const hkaSkeleton * m_skeletonA;  // 0x0
        const hkaSkeleton * m_skeletonB;  // 0x8
        int (*m_compareNames)(const char *, const char *);  // 0x10
        float m_positionMatchTolerance;  // 0x18
        float m_rotationMatchTolerance;  // 0x1c
        hkArray<hkaSkeletonMapperUtils::UserMapping, hkContainerHeapAllocator> m_userPartitionMappingsAtoB;  // 0x20
        hkArray<hkaSkeletonMapperUtils::UserChain, hkContainerHeapAllocator> m_userChains;  // 0x30
        hkArray<hkaSkeletonMapperUtils::UserMapping, hkContainerHeapAllocator> m_userMappingsAtoB;  // 0x40
        hkArray<hkaSkeletonMapperUtils::UserMapping, hkContainerHeapAllocator> m_userMappingsBtoA;  // 0x50
        hkBool m_autodetectPartitionMap;  // 0x60
        hkBool m_autodetectSimple;  // 0x61
        hkBool m_autodetectChains;  // 0x62
        hkEnum<hkaSkeletonMapperData::MappingType, int> m_mappingType;  // 0x64
        hkaSkeletonMapperUtils::ExtractedMotionParams m_motionParams;  // 0x68
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static bool createPartitionMapping(const hkaSkeletonMapperUtils::Params &, hkaSkeletonMapperData &, hkaSkeletonMapperData &);
    static void createMapping(const hkaSkeletonMapperUtils::Params &, hkaSkeletonMapperData &, hkaSkeletonMapperData &);
    static const hkaSkeletonMapperData::SimpleMapping * findSimpleMapping(short, const hkaSkeletonMapperData &);
    static hkResult lockTranslationsAutomatically(const hkaSkeletonMapperData &);
    static void scaleMapping(hkaSkeletonMapper &, float);
private:
    static void computeMappingTransform(hkaSkeletonMapperData::MappingType, const hkQsTransformf &, const hkQsTransformf &, hkQsTransformf &, float, float);
    static void computeMappingTransform(hkaSkeletonMapperData::MappingType, const hkQsTransformf *, short, const hkQsTransformf *, short, hkQsTransformf &, float, float);
    static void computeChainMapping(hkaSkeletonMapperData::MappingType, const hkaSkeleton *, const hkQsTransformf *, short, short, const hkaSkeleton *, const hkQsTransformf *, short, short, hkaSkeletonMapperData::ChainMapping &);
    static void computeChainLengthAndPosition(const hkaSkeleton *, const hkQsTransformf *, short, short, float &, hkVector4f &);
    static bool checkRotation(const hkaSkeletonMapperUtils::Params &, const hkaSkeleton *, const hkaSkeleton *, short, short, const hkQsTransformf &, const hkQsTransformf &);
    static void addUserMappings(const hkaSkeletonMapperUtils::Params &, const hkaSkeleton *, const hkaSkeleton *, const hkQsTransformf *, const hkQsTransformf *, const hkArray<hkaSkeletonMapperUtils::UserMapping, hkContainerHeapAllocator> &, hkaSkeletonMapperData &, hkArray<short, hkContainerHeapAllocator> &);
};
