#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <new>
#include <cstdint>
#include <intrin.h>

// @f4 0x1419a47d0
// hkaSkeletonMapperUtils::ExtractedMotionParams::computeExtractedMotionTransforms   hkaskeletonmapperutils.cpp:1191
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1419a47e0 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

struct hkaSkeletonMapperData { enum MappingType { HK_RAGDOLL_MAPPING, HK_RETARGETING_MAPPING }; };
struct hkaSkeletonMapperUtils {
    struct ExtractedMotionParams {
        enum ExtractedMotionMode { SKELETON_BOUNDS, MOTION_BONE, MANUAL };
        hkEnum<ExtractedMotionMode,int> m_mode;
        int m_extractedMotionBoneA, m_extractedMotionBoneB;
        float m_extractedMotionFactorA, m_extractedMotionFactorB;
        static void getPoseMinMax(const hkQsTransformf*, int, hkVector4f&, hkVector4f&);
        void computeExtractedMotionTransforms(hkaSkeletonMapperData::MappingType, const hkQsTransformf*, int,
            const hkQsTransformf*, int, hkQsTransformf&, hkQsTransformf&);
    };
};

// src: PC_PDB_2019 0x1419a47e0
void hkaSkeletonMapperUtils::ExtractedMotionParams::computeExtractedMotionTransforms(hkaSkeletonMapperData::MappingType type,
    const hkQsTransformf* poseAMS, int numBonesA, const hkQsTransformf* poseBMS, int numBonesB,
    hkQsTransformf& aMotionOut, hkQsTransformf& bMotionOut) {
    aMotionOut.setIdentity();
    bMotionOut.setIdentity();
    hkSimdFloat32 scaleAB = hkSimdFloat32::fromFloat(m_extractedMotionFactorB / m_extractedMotionFactorA);
    hkSimdFloat32 scaleBA = hkSimdFloat32::fromFloat(m_extractedMotionFactorA / m_extractedMotionFactorB);
    if (m_mode == SKELETON_BOUNDS) {
        hkVector4f aMin, aMax, bMin, bMax;
        getPoseMinMax(poseAMS, numBonesA, aMin, aMax);
        getPoseMinMax(poseBMS, numBonesB, bMin, bMax);
        aMax.sub(aMin);
        bMax.sub(bMin);
        hkSimdFloat32 lengthA = aMax.length<3>();
        hkSimdFloat32 lengthB = bMax.length<3>();
        hkVector4f av, bv, ab;
        hkSimdFloat32 ratioBA;
        av.setAll(lengthA);
        bv.setAll(lengthB);
        ab.setDiv(bv, av);
        ab.mul(scaleAB);
        ratioBA.setDiv(lengthA, lengthB);
        aMotionOut.m_scale = ab;
        ratioBA.mul(scaleBA);
        bMotionOut.m_scale.setAll(ratioBA);
    } else if (m_mode == MOTION_BONE) {
        hkSimdFloat32 lengthA = poseAMS[m_extractedMotionBoneA].m_translation.length<3>();
        hkSimdFloat32 lengthB = poseBMS[m_extractedMotionBoneB].m_translation.length<3>();
        hkVector4f av, bv, ab;
        hkSimdFloat32 ratioBA;
        av.setAll(lengthA);
        bv.setAll(lengthB);
        ab.setDiv(bv, av);
        ab.mul(scaleAB);
        ratioBA.setDiv(lengthA, lengthB);
        aMotionOut.m_scale = ab;
        ratioBA.mul(scaleBA);
        bMotionOut.m_scale.setAll(ratioBA);
    } else {
        aMotionOut.m_scale.setAll(scaleAB);
        bMotionOut.m_scale.setAll(scaleBA);
    }
}
}   // namespace f4m_1419a47e0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1419a4ac0
// hkaSkeletonMapperUtils::ExtractedMotionParams::getPoseMinMax   hkaskeletonmapperutils.cpp:1178
namespace f4m_1419a4ad0 {
// static void hkaSkeletonMapperUtils::ExtractedMotionParams::getPoseMinMax(hkQsTransformf const* poseModelSpace, int numBones, hkVector4f& minOut, hkVector4f& maxOut)
// src: PC_PDB_2019 0x1419a4ad0
extern const __m128 DAT_143828660; // hkVector4f constant: HK_QUADREAL_MAX
extern const __m128 DAT_1438286b0; // hkVector4f constant: HK_QUADREAL_MINUS_MAX

struct hkQsTransformf_1419a4ad0
{
    __m128 m_translation;
    __m128 m_rotation;
    __m128 m_scale;
};

void hkaSkeletonMapperUtils_ExtractedMotionParams_getPoseMinMax(const hkQsTransformf_1419a4ad0* poseModelSpace, int numBones, __m128& minOut, __m128& maxOut)
{
    minOut = DAT_143828660;
    maxOut = DAT_1438286b0;
    for (int i = 0; i < numBones; i++)
    {
        minOut = _mm_min_ps(minOut, poseModelSpace[i].m_translation);
        maxOut = _mm_max_ps(maxOut, poseModelSpace[i].m_translation);
    }
}
}   // namespace f4m_1419a4ad0

// @f4 0x1419a8890
// hkaSkeletonMapperUtils::scaleMapping   hkaskeletonmapperutils.cpp:1091
namespace f4m_1419a88a0 {
class hkaSkeleton;

class hkaSkeletonMapperData
{
public:
    struct SimpleMapping
    {
        hkInt16 m_boneA;
        hkInt16 m_boneB;
        hkQsTransformf m_aFromBTransform;
    };

    struct ChainMapping
    {
        hkInt16 m_startBoneA;
        hkInt16 m_endBoneA;
        hkInt16 m_startBoneB;
        hkInt16 m_endBoneB;
        hkQsTransformf m_startAFromBTransform;
        hkQsTransformf m_endAFromBTransform;
    };

    const hkaSkeleton* m_skeletonA;
    const hkaSkeleton* m_skeletonB;
    hkUint8 m_partitionData[0x30];
    hkArray<SimpleMapping> m_simpleMappings;
    hkArray<ChainMapping> m_chainMappings;
};

class hkaSkeletonMapper : public hkReferencedObject
{
public:
    hkaSkeletonMapperData m_mapping;
};

class hkaSkeletonMapperUtils
{
public:
    static void scaleMapping(hkaSkeletonMapper& mapper, hkReal scale);
};

// src: PC_PDB_2019 0x1419a88a0
void hkaSkeletonMapperUtils::scaleMapping(hkaSkeletonMapper& mapper, hkReal scale)
{
    hkSimdFloat32 scaleFactor;
    scaleFactor.setFromFloat(scale);
    hkaSkeletonMapperData& mapping = mapper.m_mapping;
    hkArray<hkaSkeletonMapperData::SimpleMapping>& simpleMappings = mapping.m_simpleMappings;
    for (int i = 0; i < simpleMappings.getSize(); ++i) {
        hkVector4f& translation = simpleMappings.begin()[i].m_aFromBTransform.m_translation;
        translation.mul(scaleFactor);
    }

    for (int i = 0; i < mapping.m_chainMappings.getSize(); ++i) {
        mapping.m_chainMappings[i].m_startAFromBTransform.m_translation.mul(scaleFactor);
        hkQsTransformf& endTransform = mapping.m_chainMappings[i].m_endAFromBTransform;
        hkVector4f endTranslation = endTransform.getTranslation();
        endTranslation.mul(scaleFactor);
        endTransform.setTranslation(endTranslation);
    }
}
}   // namespace f4m_1419a88a0

// @f4 0x1419a8920
// hkaSkeletonMapperUtils::computeMappingTransform   hkaskeletonmapperutils.cpp:1116
namespace f4m_1419a8930 {
class hkQsTransformf { public: uint64_t data[6]; };
class hkaSkeletonMapperData { public: enum MappingType { HK_RAGDOLL_MAPPING, HK_RETARGETING_MAPPING }; };
class hkaSkeletonMapperUtils {
private:
    static void computeMappingTransform(hkaSkeletonMapperData::MappingType mappingType, const hkQsTransformf& a, const hkQsTransformf& b, hkQsTransformf& out, float w1, float w2);
    static void computeMappingTransform(hkaSkeletonMapperData::MappingType mappingType, const hkQsTransformf* poseA, short boneA, const hkQsTransformf* poseB, short boneB, hkQsTransformf& out, float w1, float w2);
};

// src: PC_PDB_2019 0x1419a8930
void hkaSkeletonMapperUtils::computeMappingTransform(hkaSkeletonMapperData::MappingType mappingType, const hkQsTransformf* poseA, short boneA, const hkQsTransformf* poseB, short boneB, hkQsTransformf& out, float w1, float w2) {
    computeMappingTransform(mappingType, poseA[boneA], poseB[boneB], out, w1, w2);
}
}   // namespace f4m_1419a8930

// @f4 0x1419a9270
// hkaSkeletonMapperUtils::computeChainLengthAndPosition   hkaskeletonmapperutils.cpp:1255
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1419a9280 {
// Bind the stock Havok math constants used in this unit.
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree
#undef g_vectorfConstants

class hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;

    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};

class hkaSkeletonMapperUtils
{
    static void computeChainLengthAndPosition(const hkaSkeleton* skeleton, const hkQsTransformf* localPose,
                                              short startBone, short endBone, float& chainLength,
                                              hkVector4f& chainPosition);
};

// src: PC_PDB_2019 0x1419a9280
void hkaSkeletonMapperUtils::computeChainLengthAndPosition(const hkaSkeleton* skeleton,
                                                          const hkQsTransformf* localPose, short startBone,
                                                          short endBone, float& chainLength,
                                                          hkVector4f& chainPosition)
{
    hkSimdFloat32 length;
    length.setZero();
    chainPosition.setZero();
    for (short bone = endBone; bone > startBone; bone = skeleton->m_parentIndices[bone]) {
        const hkQsTransformf& local = localPose[bone];
        const hkVector4f& imaginary = local.getRotation().getImag();
        const hkVector4f position = chainPosition;
        const hkSimdFloat32 real = imaginary.getComponent<3>();
        const hkSimdFloat32 dot = imaginary.dot<3>(position);
        hkVector4f cross;
        cross.setCross(imaginary, position);
        hkVector4f rotated;
        hkVector4f parallel;
        parallel.setMul(position, real * real - hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
        rotated.setMul(imaginary, dot);
        rotated.add(parallel);
        rotated.addMul(cross, real);
        chainPosition.setAdd(rotated, rotated);
        chainPosition.add(local.getTranslation());
        length.add(local.getTranslation().length<3>());
    }
    chainLength = length.getReal();
}
}   // namespace f4m_1419a9280
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419a93c0
// hkaSkeletonMapperUtils::checkRotation   hkaskeletonmapperutils.cpp:1323
namespace f4m_1419a93d0 {
class hkaSkeleton;

class hkaSkeletonMapperUtils
{
public:
	struct Params
	{
		const hkaSkeleton* m_skeletonA;
		const hkaSkeleton* m_skeletonB;
		void* m_compareNames;
		hkReal m_positionMatchTolerance;
		hkReal m_rotationMatchTolerance;
		hkUint8 m_pad20[0x44];
		int m_mappingType;
		hkUint8 m_pad68[0x18];
	};

	static bool checkRotation(const Params& params, const hkaSkeleton* skeletonA, const hkaSkeleton* skeletonB, hkInt16 boneA, hkInt16 boneB, const hkQsTransformf& aToBTransform, const hkQsTransformf& bToATransform);
};

// src: PC_PDB_2019 0x1419a93d0
bool hkaSkeletonMapperUtils::checkRotation(const Params& params, const hkaSkeleton* skeletonA, const hkaSkeleton* skeletonB, hkInt16 boneA, hkInt16 boneB, const hkQsTransformf& aToBTransform, const hkQsTransformf& bToATransform)
{
	if (params.m_mappingType != 1)
	{
		return true;
	}
	const hkReal angleA = hkMath::fabs(aToBTransform.getRotation().getAngle());
	const hkReal angleB = hkMath::fabs(bToATransform.getRotation().getAngle());
	const hkReal maxAngle = hkMath::max2(angleA, angleB);
	if (maxAngle > params.m_rotationMatchTolerance)
	{
		return false;
	}
	return true;
}
}   // namespace f4m_1419a93d0

// @f4 0x1419a9470
// hkaSkeletonMapperUtils::addUserMappings   hkaskeletonmapperutils.cpp:1359
namespace f4m_1419a9480 {
// src: PC_PDB_2019 (hkaSkeleton, 136 bytes); only the type is needed here.
class hkaSkeleton;

// src: PC_PDB_2019 (hkaSkeletonUtils)
class hkaSkeletonUtils {
public:
    typedef int (*StringCompareFunc)(const char*, const char*);
    static hkInt16 findBoneWithName(const hkaSkeleton& skeleton, const char* name, StringCompareFunc compare);
};

// src: PC_PDB_2019 (hkaSkeletonMapperData, 176 bytes)
class hkaSkeletonMapperData {
public:
    enum MappingType { HK_RAGDOLL_MAPPING, HK_RETARGETING_MAPPING };

    struct SimpleMapping {
        hkInt16 m_boneA;
        hkInt16 m_boneB;
        hkQsTransformf m_aFromBTransform;
    };

    struct PartitionMappingRange {
        int m_startMappingIndex;
        int m_numMappings;
    };

    const hkaSkeleton* m_skeletonA;
    const hkaSkeleton* m_skeletonB;
    hkArray<hkInt16> m_partitionMap;
    hkArray<PartitionMappingRange> m_simpleMappingPartitionRanges;
    hkArray<PartitionMappingRange> m_chainMappingPartitionRanges;
    hkArray<SimpleMapping> m_simpleMappings;
};

// src: PC_PDB_2019 (hkaSkeletonMapperUtils)
class hkaSkeletonMapperUtils {
public:
    struct UserMapping {
        const char* m_boneIn;
        const char* m_boneOut;
    };

    struct UserChain;

    struct Params {
        const hkaSkeleton* m_skeletonA;
        const hkaSkeleton* m_skeletonB;
        hkaSkeletonUtils::StringCompareFunc m_compareNames;
        float m_positionMatchTolerance;
        float m_rotationMatchTolerance;
        hkArray<UserMapping> m_userPartitionMappingsAtoB;
        hkArray<UserChain> m_userChains;
        hkArray<UserMapping> m_userMappingsAtoB;
        hkArray<UserMapping> m_userMappingsBtoA;
        hkBool m_autodetectPartitionMap;
        hkBool m_autodetectSimple;
        hkBool m_autodetectChains;
        hkaSkeletonMapperData::MappingType m_mappingType;
    };

private:
    static void computeMappingTransform(hkaSkeletonMapperData::MappingType type, const hkQsTransformf* poseA, hkInt16 boneA, const hkQsTransformf* poseB, hkInt16 boneB, hkQsTransformf& aFromBOut, float positionTolerance, float rotationTolerance);
    static bool checkRotation(const Params& params, const hkaSkeleton* skeletonA, const hkaSkeleton* skeletonB, hkInt16 boneA, hkInt16 boneB, const hkQsTransformf& aFromB, const hkQsTransformf& bFromA);
    static void addUserMappings(const Params& params, const hkaSkeleton* skeletonA, const hkaSkeleton* skeletonB, const hkQsTransformf* poseA, const hkQsTransformf* poseB, const hkArray<UserMapping>& userMappingsAtoB, hkaSkeletonMapperData& aToB, hkArray<hkInt16>& map_BtoA);
};

// hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::_insertAt (PDB name; not bound in the symbol map).
void hkArrayBase_insertAt(hkArrayBase<hkaSkeletonMapperData::SimpleMapping>* array, hkMemoryAllocator& alloc, int i, const hkaSkeletonMapperData::SimpleMapping& t);

// g_vectorfConstants[HK_QUADREAL_0001] and [HK_QUADREAL_1]
extern const __m128 DAT_143828650;
extern const __m128 DAT_143828480;

// File-static helpers of hkaSkeletonMapperUtils.cpp (PDB: _isBoneMapValid, _invalidBoneMapWarning,
// _updatePartitionMappingRangesAndGetIndex).
int isBoneMapValid(hkInt16 boneA, hkInt16 boneB, const hkaSkeleton* skeletonA, const hkaSkeleton* skeletonB, const hkArray<hkInt16>& partitionMap, const hkaSkeletonMapperUtils::Params& params);
void invalidBoneMapWarning(int result, const hkaSkeletonMapperUtils::UserMapping& mapping);
int updatePartitionMappingRangesAndGetIndex(hkInt16 bone, hkArray<hkaSkeletonMapperData::PartitionMappingRange>& ranges, const hkaSkeletonMapperData& data, int numMappings);

// src: PC_PDB_2019 0x1419a9480
void hkaSkeletonMapperUtils::addUserMappings(const Params& params, const hkaSkeleton* skeletonA, const hkaSkeleton* skeletonB, const hkQsTransformf* poseA, const hkQsTransformf* poseB, const hkArray<UserMapping>& userMappingsAtoB, hkaSkeletonMapperData& aToB, hkArray<hkInt16>& map_BtoA)
{
    const int numMappings = userMappingsAtoB.getSize();
    for (int i = 0; i < numMappings; i++)
    {
        const UserMapping& userMapping = userMappingsAtoB[i];
        const hkInt16 boneA = hkaSkeletonUtils::findBoneWithName(*skeletonA, userMapping.m_boneIn, params.m_compareNames);
        const hkInt16 boneB = hkaSkeletonUtils::findBoneWithName(*skeletonB, userMapping.m_boneOut, params.m_compareNames);

        int result = isBoneMapValid(boneA, boneB, skeletonA, skeletonB, aToB.m_partitionMap, params);
        if (result == 0)
        {
            hkaSkeletonMapperData::SimpleMapping simpleMapping;
            simpleMapping.m_boneA = boneA;
            simpleMapping.m_boneB = boneB;
            // hkQsTransformf::setIdentity, with the g_vectorfConstants entries the symbol map does not bind
            simpleMapping.m_aFromBTransform.m_translation.setZero();
            simpleMapping.m_aFromBTransform.m_rotation.m_vec.m_quad = DAT_143828650;
            simpleMapping.m_aFromBTransform.m_scale.m_quad = DAT_143828480;
            computeMappingTransform(params.m_mappingType, poseA, boneA, poseB, boneB, simpleMapping.m_aFromBTransform, params.m_positionMatchTolerance, 1.0f);

            int index = updatePartitionMappingRangesAndGetIndex(boneA, aToB.m_simpleMappingPartitionRanges, aToB, aToB.m_simpleMappings.getSize());
            hkArrayBase_insertAt(&aToB.m_simpleMappings, hkContainerHeapAllocator::s_alloc, index, simpleMapping);
            map_BtoA[boneB] = boneA;

            checkRotation(params, skeletonA, skeletonB, boneA, boneB, simpleMapping.m_aFromBTransform, simpleMapping.m_aFromBTransform);
        }
        else
        {
            invalidBoneMapWarning(result, userMapping);
        }
    }
}
}   // namespace f4m_1419a9480

// @f4 0x1419a9680
// _isBoneMapValid   hkaskeletonmapperutils.cpp:39
namespace f4m_1419a9690 {
class hkaSkeleton : public hkReferencedObject
{
public:
    struct Partition
    {
        uint64_t uiUnknown00;      // meaning unknown
        hkInt16 startBoneIndex;    // guessed name: first bone of the partition
        hkInt16 boneCount;         // guessed name: bones in the partition

        // guessed name
        hkBool32 containsBone(hkInt16 boneIndex) const
        {
            const int boneIndexInt = boneIndex;   // widen once for both tests
            return (startBoneIndex <= boneIndexInt) & (boneIndexInt < startBoneIndex + boneCount);
        }
    };

    hkInt16 getPartitionIndexForBone(hkInt16 boneIndex) const
    {
        for (hkInt16 i = 0; i < m_partitions.getSize(); ++i)
        {
            if (m_partitions[i].containsBone(boneIndex))
            {
                return i;
            }
        }
        return -1;
    }

    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    uint64_t uiUnknown28;   // m_bones (hkArray), not used here
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;   // m_referencePose (hkArray), not used here
    uint64_t uiUnknown40;
    uint64_t uiUnknown48;   // m_referenceFloats (hkArray), not used here
    uint64_t uiUnknown50;
    uint64_t uiUnknown58;   // m_floatSlots (hkArray), not used here
    uint64_t uiUnknown60;
    uint64_t uiUnknown68;   // m_localFrames (hkArray), not used here
    uint64_t uiUnknown70;
    hkArray<Partition> m_partitions;
};

class hkaSkeletonMapperUtils
{
public:
    struct Params   // guessed name
    {
        uint64_t uiUnknown00;   // meaning unknown
        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        uint64_t uiUnknown20;   // meaning unknown
        uint64_t uiUnknown28;   // meaning unknown
        uint64_t uiUnknown30;   // meaning unknown
        uint64_t uiUnknown38;   // meaning unknown
        uint64_t uiUnknown40;   // meaning unknown
        uint64_t uiUnknown48;   // meaning unknown
        uint64_t uiUnknown50;   // meaning unknown
        uint64_t uiUnknown58;   // meaning unknown
        uint32_t uiUnknown60;   // meaning unknown
        int iCheckPartitions;   // guessed name: 0 skips the partition test
    };
};

// src: PC_PDB_2019 0x1419a9690
int _isBoneMapValid(hkInt16 boneA, hkInt16 boneB, const hkaSkeleton& skeletonA, const hkaSkeleton& skeletonB,
    const hkArray<hkInt16>& aToBPartitionMap, const hkaSkeletonMapperUtils::Params& params)
{
    if (boneA == -1 || boneB == -1)
    {
        return 1;
    }
    if (params.iCheckPartitions == 0 || skeletonA.m_partitions.getSize() == 0)
    {
        return 0;
    }
    int partitionA = skeletonA.getPartitionIndexForBone(boneA);
    int partitionB = skeletonB.getPartitionIndexForBone(boneB);
    if (partitionA == -1 || partitionB == -1)
    {
        return 2;
    }
    if (aToBPartitionMap[partitionA] != partitionB)
    {
        return 3;
    }
    return 0;
}
}   // namespace f4m_1419a9690

// @f4 0x1419a97e0
// _updatePartitionMappingRangesAndGetIndexInternal   hkaskeletonmapperutils.cpp:74
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419a97f0 {
// updatePartitionMappingRangesAndGetIndexInternal: _updatePartitionMappingRangesAndGetIndexInternal  // src: Havok 2014.1.0 SDK, hkaAnimation.lib
// (hkaSkeletonMapperUtils.obj; its symbol and variable records). File-static in the original unit; the shared map does
// not name it, so it goes under its placeholder with external linkage.
// Written after the Havok 2014.1.0 SDK (Animation/Animation/Mapper/hkaSkeletonMapperData.h).
// Makes room for one more mapping in a partition: returns the mapping index it gets and shifts the start of every
// later partition that holds mappings.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Animation/Animation/Mapper/hkaSkeletonMapperData.h (the members this file uses); a private
// stand-in until include/ has the class
class hkaSkeletonMapperData
{
	public:
		struct PartitionMappingRange
		{
			int m_startMappingIndex;
			int m_numMappings;
		};

		hkUint8 unknown000[0x10];
		hkArray<hkInt16> m_partitionMap;
};

// src: Havok 2014.1.0 SDK, hkaAnimation.lib (hkaSkeletonMapperUtils.obj): hkaSkeletonMapperUtils.cpp is not shipped;
// the body follows its debug build (statement order, blocks, calls and variable names)
int updatePartitionMappingRangesAndGetIndexInternal( int partitionIndexA, hkArray<hkaSkeletonMapperData::PartitionMappingRange>& partitionMappingRanges, hkaSkeletonMapperData& aToB, const int numMappings )
{
	const int numPartitions = aToB.m_partitionMap.getSize();

	hkaSkeletonMapperData::PartitionMappingRange& partitionMappingRange = partitionMappingRanges[partitionIndexA];
	int mappingIndex = -1;

	if ( partitionMappingRange.m_startMappingIndex != -1 )
	{
		mappingIndex = partitionMappingRange.m_startMappingIndex + partitionMappingRange.m_numMappings;

		for ( int i = partitionIndexA + 1; i < numPartitions; i++ )
		{
			if ( partitionMappingRanges[i].m_startMappingIndex != -1 )
			{
				partitionMappingRanges[i].m_startMappingIndex++;
			}
		}
	}
	else
	{
		for ( int i = partitionIndexA + 1; i < numPartitions; i++ )
		{
			if ( partitionMappingRanges[i].m_startMappingIndex != -1 )
			{
				if ( mappingIndex == -1 )
				{
					mappingIndex = partitionMappingRanges[i].m_startMappingIndex;
				}

				partitionMappingRanges[i].m_startMappingIndex++;
			}
		}

		if ( mappingIndex == -1 )
		{
			mappingIndex = numMappings;
		}

		partitionMappingRange.m_startMappingIndex = mappingIndex;
	}

	partitionMappingRange.m_numMappings++;

	return mappingIndex;
}
}   // namespace f4m_1419a97f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419a98b0
// _updatePartitionMappingRangesAndGetIndex   hkaskeletonmapperutils.cpp:126
namespace f4m_1419a98c0 {
struct hkaSkeletonPartition1419a98c0 {
    void* m_name;
    int16_t m_startBoneIndex;
    int16_t m_numBones;
    int32_t m_pad0c;
};

struct hkaSkeleton1419a98c0 {
    unsigned char pad00[0x78];
    hkaSkeletonPartition1419a98c0* m_partitions;
    int32_t m_numPartitions;
};

struct hkaSkeletonMapperData1419a98c0 {
    hkaSkeleton1419a98c0* m_skeletonA;
    unsigned char pad08[0x9c];
    int32_t m_mappingType;
};

int updatePartitionMappingRangesAndGetIndexInternal(int partitionIndex, void* partitionMappingRanges, hkaSkeletonMapperData1419a98c0* aToB, int numMappings);

// src: PC_PDB_2019 0x1419a98c0
int _updatePartitionMappingRangesAndGetIndex(int16_t boneA, void* partitionMappingRanges, hkaSkeletonMapperData1419a98c0* aToB, int numMappings)
{
    hkaSkeleton1419a98c0* skeletonA = aToB->m_skeletonA;
    int32_t count = skeletonA->m_numPartitions;
    int16_t index = 0;

    if (count > 0) {
        hkaSkeletonPartition1419a98c0* partitions = skeletonA->m_partitions;
        int32_t bone = boneA;
        do {
            hkaSkeletonPartition1419a98c0& partition = partitions[index];
            int32_t start = partition.m_startBoneIndex;
            int32_t end = start + partition.m_numBones;
            if ((bone < end) & (start <= bone))
                goto found;
            ++index;
        } while (index < count);
    }
    index = -1;
found:
    int partitionIndex = index;
    if (aToB->m_mappingType != 0 && partitionIndex != -1)
        return updatePartitionMappingRangesAndGetIndexInternal(partitionIndex, partitionMappingRanges, aToB, numMappings);
    return numMappings;
}
}   // namespace f4m_1419a98c0

// @f4 0x1419a9970
// _invalidBoneMapWarning   hkaskeletonmapperutils.cpp:140
namespace f4m_1419a9980 {
extern uint8_t DAT_142c4c16c[];
extern uint8_t DAT_142de3ce4[];
extern void hkError_messageWarning(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkErrStream_ctor(uint64_t, uint64_t, uint64_t);
extern void hkErrStream_dtor(uint64_t);
extern uint64_t hkOstream_op_shift_left(uint64_t, uint64_t);

void invalidBoneMapWarning(int argument1,uint64_t *argument2)
{
  uint64_t value1;
  uint8_t buffer228 [32];
  uint8_t buffer208 [512];

  if (argument1 == 1) {
    hkErrStream_ctor((uint64_t)(buffer228), (uint64_t)(buffer208), (uint64_t)(0x200));
    value1 = hkOstream_op_shift_left((uint64_t)(buffer228), (uint64_t)("Couldn\'t find bones for mapping ("));
    value1 = hkOstream_op_shift_left((uint64_t)(value1), (uint64_t)(*argument2));
    value1 = hkOstream_op_shift_left((uint64_t)(value1), (uint64_t)(DAT_142de3ce4));
    value1 = hkOstream_op_shift_left((uint64_t)(value1), (uint64_t)(argument2[1]));
    hkOstream_op_shift_left((uint64_t)(value1), (uint64_t)(DAT_142c4c16c));
    value1 = 0x8f;
  }
  else if (argument1 == 2) {
    hkErrStream_ctor((uint64_t)(buffer228), (uint64_t)(buffer208), (uint64_t)(0x200));
    value1 = hkOstream_op_shift_left((uint64_t)(buffer228), (uint64_t)("Couldn\'t find partitions corresponding to the bones for mapping ("));
    value1 = hkOstream_op_shift_left((uint64_t)(value1), (uint64_t)(*argument2));
    value1 = hkOstream_op_shift_left((uint64_t)(value1), (uint64_t)(DAT_142de3ce4));
    value1 = hkOstream_op_shift_left((uint64_t)(value1), (uint64_t)(argument2[1]));
    hkOstream_op_shift_left((uint64_t)(value1), (uint64_t)(DAT_142c4c16c));
    value1 = 0x93;
  }
  else {
    hkErrStream_ctor((uint64_t)(buffer228), (uint64_t)(buffer208), (uint64_t)(0x200));
    value1 = hkOstream_op_shift_left((uint64_t)(buffer228), (uint64_t)("The bone mapping ("));
    value1 = hkOstream_op_shift_left((uint64_t)(value1), (uint64_t)(*argument2));
    value1 = hkOstream_op_shift_left((uint64_t)(value1), (uint64_t)(DAT_142de3ce4));
    value1 = hkOstream_op_shift_left((uint64_t)(value1), (uint64_t)(argument2[1]));
    hkOstream_op_shift_left((uint64_t)(value1), (uint64_t)(") is incorrect as the partitions to which they belong conflicts with the partition map"));
    value1 = 0x97;
  }
  hkError_messageWarning((uint64_t)(0xabba1c64), (uint64_t)(buffer208), (uint64_t)("Mapper\\hkaSkeletonMapperUtils.cpp"), (uint64_t)(value1));
  hkErrStream_dtor((uint64_t)(buffer228));
  return;
}
}   // namespace f4m_1419a9980

// @f4 0x1419a9ad0
// _getBoneRange   hkaskeletonmapperutils.cpp:156
namespace f4m_1419a9ae0 {
void getBoneRange(int argument1,int64_t argument2,int argument3,int *argument4,int *argument5)
{
  int value1;

  if ((argument3 == 0) || (*(int *)(argument2 + 0x80) == 0)) {
    *argument4 = 0;
    *argument5 = *(int *)(argument2 + 0x30);
    return;
  }
  value1 = (int)*(short *)(*(int64_t *)(argument2 + 0x78) + 8 + (int64_t)argument1 * 0x10);
  *argument4 = value1;
  *argument5 = *(short *)(*(int64_t *)(argument2 + 0x78) + 10 + (int64_t)argument1 * 0x10) + value1;
  return;
}
}   // namespace f4m_1419a9ae0

// @f4 0x1419a9b20
// _isBoneWithinRange   hkaskeletonmapperutils.cpp:171
namespace f4m_1419a9b30 {
template <class T>
struct SkeletonArray {
    T* data;
    int size;
    int capacityAndFlags;
};

class hkaBone;
class hkQsTransform;

class hkaSkeleton : public hkReferencedObject {
public:
    struct Partition {
        const char* name;
        short startBoneIndex;
        short numBones;
    };

    struct LocalFrameOnBone;
    const char* name;
    SkeletonArray<short> parentIndices;
    SkeletonArray<hkaBone> bones;
    SkeletonArray<hkQsTransform> referencePose;
    SkeletonArray<float> referenceFloats;
    SkeletonArray<const char*> floatSlots;
    SkeletonArray<LocalFrameOnBone> localFrames;
    SkeletonArray<Partition> partitions;
};

// src: PC_PDB_2019 0x1419a9b30
bool _isBoneWithinRange(int partitionIndex, const hkaSkeleton* skeleton, int mappingType, short boneIndex) {
    if (!mappingType || !skeleton->partitions.size)
        return true;

    const int bone = boneIndex;
    const hkaSkeleton::Partition& partition = skeleton->partitions.data[partitionIndex];
    const int first = partition.startBoneIndex;
    const int end = first + partition.numBones;
    const int beforeEnd = bone < end ? 1 : 0;
    const int atOrAfterStart = first <= bone ? 1 : 0;
    return (beforeEnd & atOrAfterStart) ? true : false;
}
}   // namespace f4m_1419a9b30

// @f4 0x1419a9b70
// hkArrayUtil::construct<Match>   hkarrayutil.inl:15
namespace f4m_1419a9b80 {
// src: PC_PDB_2019 (Match), 8 bytes
struct Match {
    uint8_t m_data[8];
};

namespace hkTrait {
// src: PC_PDB_2019 (hkTrait::TraitBool<b>)
template <bool b>
struct TraitBool {
};
}

template <class T>
struct TraitValue {
    enum { value = 0 };
};

// src: PC_PDB_2019 (hkArrayUtil), static members
struct hkArrayUtil {
    template <class T>
    static void construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x1419a9b80
template void hkArrayUtil::construct<Match>(Match* t, int n, hkTrait::TraitBool<false>);
}   // namespace f4m_1419a9b80

// @f4 0x1419a9b80
// hkArrayUtil::constructWithArray<hkaSkeletonMapperData::ChainMapping>   hkarrayutil.inl:43
namespace f4m_1419a9b90 {
class hkVector4f
{
public:
    hkVector4f() {}
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

struct hkaSkeletonMapperData
{
    struct ChainMapping
    {
        short m_startBoneA;
        short m_endBoneA;
        short m_startBoneB;
        short m_endBoneB;
        hkQsTransformf m_startAFromBTransform;
        hkQsTransformf m_endAFromBTransform;
    };
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
};
}

class hkArrayUtil
{
public:
    template <typename T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<true>);
};

// src: PC_PDB_2019 0x1419a9b90
// The plain-data overload: copies n elements by assignment.
template <typename T>
void hkArrayUtil::constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<true>)
{
    for (int i = 0; i < n; ++i)
    {
        t[i] = tcopy[i];
    }
}

template void hkArrayUtil::constructWithArray<hkaSkeletonMapperData::ChainMapping>(
    hkaSkeletonMapperData::ChainMapping* t, int n, const hkaSkeletonMapperData::ChainMapping* tcopy, hkTrait::TraitBool<true>);
}   // namespace f4m_1419a9b90

// @f4 0x1419a9c20
// hkArrayUtil::constructWithArray<hkaSkeletonMapperData::SimpleMapping>   hkarrayutil.inl:43
namespace f4m_1419a9c30 {
struct hkQsTransform_1419a9c30 {
    __m128 m_translation;  // 00
    __m128 m_rotation;     // 10
    __m128 m_scale;        // 20

    hkQsTransform_1419a9c30& operator=(const hkQsTransform_1419a9c30& other)
    {
        m_translation = other.m_translation;
        m_rotation = other.m_rotation;
        m_scale = other.m_scale;
        return *this;
    }
};

struct SimpleMapping_1419a9c30 {
    short m_boneA;                               // 00
    short m_boneB;                               // 02
    hkQsTransform_1419a9c30 m_aFromBTransform;   // 10

    SimpleMapping_1419a9c30& operator=(const SimpleMapping_1419a9c30& other)
    {
        m_boneA = other.m_boneA;
        m_boneB = other.m_boneB;
        m_aFromBTransform = other.m_aFromBTransform;
        return *this;
    }
};

// src: PC_PDB_2019 0x1419a9c30 (hkArrayUtil::constructWithArray<hkaSkeletonMapperData::SimpleMapping>)
// Copy-constructs n mappings at t from tcopy.
void hkArrayUtil_constructWithArray(SimpleMapping_1419a9c30* t, int n, const SimpleMapping_1419a9c30* tcopy)
{
    for (int i = 0; i < n; i++) {
        t[i] = tcopy[i];
    }
}
}   // namespace f4m_1419a9c30

// @f4 0x1419a9c70
// hkArrayUtil::constructWithArray<hkaSkeletonMapperUtils::UserChain>   hkarrayutil.inl:52
namespace f4m_1419a9c80 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl,
// Common/Base/Types/Traits/hkTraitIsPod.h
// src: PC_PDB_2019 0x1419a9c80 (hkArrayUtil::constructWithArray<hkaSkeletonMapperUtils::UserChain>)
// src: PDB 1.10.155 (the size of hkaSkeletonMapperUtils::UserChain)
class hkaSkeletonMapperUtils
{
public:
    struct UserChain
    {
        uint8_t unknown000[0x10];
    };
};

namespace hkTrait
{
    template <bool B>
    struct TraitBool
    {
    };

    typedef TraitBool<false> TypeIsClass;
}

struct hkArrayUtil
{
    template <typename T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy[i]);
        }
    }
};

template void hkArrayUtil::constructWithArray<hkaSkeletonMapperUtils::UserChain>(
    hkaSkeletonMapperUtils::UserChain* t, int n, const hkaSkeletonMapperUtils::UserChain* tcopy, hkTrait::TypeIsClass);
}   // namespace f4m_1419a9c80

// @f4 0x1419a9ca0
// hkArrayUtil::constructWithArray<hkaSkeletonMapperUtils::UserMapping>   hkarrayutil.inl:52
namespace f4m_1419a9cb0 {
struct Elem_1419a9cb0
{
    Elem_1419a9cb0() {}
    Elem_1419a9cb0(const Elem_1419a9cb0& o) : a(o.a), b(o.b) {}
    uint64_t a;
    uint64_t b;
};

void hkArrayUtil_constructWithArray_2(Elem_1419a9cb0* dst, int n, const Elem_1419a9cb0* src)
{
    for (int i = 0; i < n; i++)
        ::new (dst + i) Elem_1419a9cb0(src[i]);
}
}   // namespace f4m_1419a9cb0

// @f4 0x1419a9cd0
// hkArrayUtil::constructWithCopy<hkaSkeletonMapperData::ChainMapping>   hkarrayutil.inl:24
namespace f4m_1419a9ce0 {
struct hkaSkeletonMapperData
{
    struct ChainMapping
    {
        hkInt16 m_startBoneA;
        hkInt16 m_endBoneA;
        hkInt16 m_startBoneB;
        hkInt16 m_endBoneB;
        hkQsTransformf m_startAFromBTransform;
        hkQsTransformf m_endAFromBTransform;
    };
};

void hkArrayUtil_constructWithCopy(hkaSkeletonMapperData::ChainMapping* t, int n, const hkaSkeletonMapperData::ChainMapping& tcopy)
{
    for (int i = 0; i < n; ++i)
        t[i] = tcopy;
}
}   // namespace f4m_1419a9ce0

// @f4 0x1419a9d60
// hkArrayUtil::constructWithCopy<hkaSkeletonMapperData::PartitionMappingRange>   hkarrayutil.inl:24
namespace f4m_1419a9d70 {
// src: PC_PDB_2019 0x1419a9d70
// hkArrayUtil::constructWithCopy<hkaSkeletonMapperData::PartitionMappingRange>
// Copies one element value into each of the n slots.

namespace hkTrait
{

template <int N>
struct TraitBool
{
};

}   // namespace hkTrait

class hkaSkeletonMapperData
{
public:
	struct PartitionMappingRange
	{
		int m_startMappingIndex;   // 0x0
		int m_numMappings;        // 0x4
	};
};

struct hkArrayUtil
{
	template <class T>
	static void constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<1>);
};

template <class T>
void hkArrayUtil::constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<1>)
{
	for (int i = 0; i < n; ++i)
	{
		t[i] = tcopy;
	}
}

template void hkArrayUtil::constructWithCopy<hkaSkeletonMapperData::PartitionMappingRange>(hkaSkeletonMapperData::PartitionMappingRange* t, int n, hkaSkeletonMapperData::PartitionMappingRange const& tcopy, hkTrait::TraitBool<1>);
}   // namespace f4m_1419a9d70

// @f4 0x1419a9d90
// hkArrayUtil::destruct<Match>   hkarrayutil.inl:66
namespace f4m_1419a9da0 {
namespace hkaSkeletonMapperUtils {
// src: PC_PDB_2019 (hkaSkeletonMapperUtils::UserMapping), 16 bytes
struct UserMapping {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkaSkeletonMapperUtils::UserChain), 16 bytes
struct UserChain {
    uint8_t m_data[16];
};
}

namespace hkTrait {
// src: PC_PDB_2019 (hkTrait::TraitBool<b>)
template <bool b>
struct TraitBool {
};
}

template <class T>
struct TraitValue {
    enum { value = 0 };
};

// src: PC_PDB_2019 (hkArrayUtil), static members
struct hkArrayUtil {
    template <class T>
    static void destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x1419a9da0
template void hkArrayUtil::destruct<hkaSkeletonMapperUtils::UserMapping>(hkaSkeletonMapperUtils::UserMapping* t, int n, hkTrait::TraitBool<false>);
}   // namespace f4m_1419a9da0

// @f4 0x1419a9da0
// hkArrayUtil::destruct<hkaSkeletonMapperUtils::UserChain>   hkarrayutil.inl:66
namespace f4m_1419a9db0 {
namespace hkaSkeletonMapperUtils {
// src: PC_PDB_2019 (hkaSkeletonMapperUtils::UserChain), 16 bytes
struct UserChain {
    uint8_t m_data[16];
};
}

namespace hkTrait {
// src: PC_PDB_2019 (hkTrait::TraitBool<b>)
template <bool b>
struct TraitBool {
};
}

template <class T>
struct TraitValue {
    enum { value = 0 };
};

// src: PC_PDB_2019 (hkArrayUtil), static members
struct hkArrayUtil {
    template <class T>
    static void destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x1419a9db0
template void hkArrayUtil::destruct<hkaSkeletonMapperUtils::UserChain>(hkaSkeletonMapperUtils::UserChain* t, int n, hkTrait::TraitBool<false>);
}   // namespace f4m_1419a9db0

// @f4 0x1419a9db0
// hkArrayUtil::destruct<hkaSkeletonMapperUtils::UserMapping>   hkarrayutil.inl:66
namespace f4m_1419a9dc0 {
// The duplicate entry of hkArrayUtil::destruct<hkaSkeletonMapperUtils::UserMapping>:
// the real decorated name belongs to 0x1419a9da0, so this copy keeps its own name.
// src: PC_PDB_2019 0x1419a9dc0
extern "C" void hkArrayUtil_destruct()
{
}
}   // namespace f4m_1419a9dc0

// @f4 0x1419aa410
// hkArray<Match,hkContainerHeapAllocator>::~hkArray<Match,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1419aa420 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
struct Match { int m_a; int m_b; };

// src: PC_PDB_2019 0x1419aa420
template <>
hkArray<Match, hkContainerHeapAllocator>::~hkArray() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace f4m_1419aa420

// @f4 0x1419aa470
// hkArray<hkaSkeletonMapperUtils::UserChain,hkContainerHeapAllocator>::~hkArray<hkaSkeletonMapperUtils::UserChain,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1419aa480 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419aa480)

struct hkMemoryAllocator_1419aa480 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419aa480 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1419aa480 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419aa480*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419aa480<Elem_1419aa480>;
}   // namespace f4m_1419aa480

// @f4 0x1419aa4d0
// hkArray<hkaSkeletonMapperUtils::UserMapping,hkContainerHeapAllocator>::~hkArray<hkaSkeletonMapperUtils::UserMapping,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1419aa4e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419aa4e0)

struct hkMemoryAllocator_1419aa4e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419aa4e0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1419aa4e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419aa4e0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419aa4e0<Elem_1419aa4e0>;
}   // namespace f4m_1419aa4e0

// @f4 0x1419aa560
// hkaSkeletonMapperUtils::Params::~Params
namespace f4m_1419aa570 {
class MemoryAllocator_1419aa570 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct List_1419aa570 {
    void* data;             
    uint32_t size;          
    uint32_t capacity;      
};

struct Container_1419aa570 {
    uint8_t unk00[0x20];
    List_1419aa570 list20;  
    List_1419aa570 list30;  
    List_1419aa570 list40;  
    List_1419aa570 list50;  
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

static inline MemoryAllocator_1419aa570* Allocator_1419aa570()
{
    return reinterpret_cast<MemoryAllocator_1419aa570*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

static inline void FreeList_1419aa570(List_1419aa570& list)
{
    uint32_t capacity = list.capacity;
    list.size = 0;
    if ((int)capacity >= 0)
        Allocator_1419aa570()->unk20(list.data, (capacity & 0x3fffffff) * 16);
    list.data = 0;
    list.capacity = 0x80000000;
}

void hkaSkeletonMapperUtils_Params_dtor(Container_1419aa570* container)
{
    FreeList_1419aa570(container->list50);
    FreeList_1419aa570(container->list40);
    FreeList_1419aa570(container->list30);
    FreeList_1419aa570(container->list20);
}
}   // namespace f4m_1419aa570

// @f4 0x1419aa660
// hkArray<hkaSkeletonMapperUtils::UserChain,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_1419aa670 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* memory, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* memory, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get()
    {
        return hkContainerHeapAllocator_s_alloc;
    }
};

struct hkResult
{
    int m_enum;
    hkResult& operator=(const hkResult&);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElems, int elemSize);
};

namespace hkaSkeletonMapperUtils
{
struct UserChain
{
    uint64_t m_data;
    uint64_t m_size;
};
}

template <class T>
class hkArrayBase
{
protected:
    enum { CAPACITY_MASK = 0x3fffffff };
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x1419aa670
template <>
hkArray<hkaSkeletonMapperUtils::UserChain, hkContainerHeapAllocator>&
hkArray<hkaSkeletonMapperUtils::UserChain, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    const int otherSize = a.m_size;
    const int minSize = otherSize > m_size ? m_size : otherSize;
    const int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < otherSize)
    {
        int newCapacity = otherSize;
        if (newCapacity < capacity * 2)
            newCapacity = capacity * 2;
        hkResult result = hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, newCapacity, static_cast<int>(sizeof(hkaSkeletonMapperUtils::UserChain)));
    }

    const hkaSkeletonMapperUtils::UserChain* source = a.m_data;
    hkaSkeletonMapperUtils::UserChain* dest = m_data;
    for (int i = 0; i < minSize; ++i)
        dest[i] = source[i];

    const int count = otherSize - minSize;
    const hkaSkeletonMapperUtils::UserChain* source2 = a.m_data + minSize;
    hkaSkeletonMapperUtils::UserChain* dest2 = m_data + minSize;
    for (int i = 0; i < count; ++i)
    {
        hkaSkeletonMapperUtils::UserChain* p = dest2 + i;
        if (p)
            *p = source2[i];
    }
    m_size = otherSize;
    return *this;
}
}   // namespace f4m_1419aa670

// @f4 0x1419aa750
// hkArray<hkaSkeletonMapperUtils::UserMapping,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_1419aa760 {
struct hkResult { hkResult() {} int res; };
class hkMemoryAllocator;
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& alloc, void* arr, int n, int elemSize); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

struct hkaSkeletonMapperUtils
{
    struct UserMapping
    {
        static void* operator new(size_t, void* p) { return p; }
        static void operator delete(void*, void*) {}
        uint64_t m_lo;
        uint64_t m_hi;
    };
};

template <class T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class A>
struct hkArray : hkArrayBase<T>
{
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x1419aa760
template <>
hkArray<hkaSkeletonMapperUtils::UserMapping, hkContainerHeapAllocator>&
hkArray<hkaSkeletonMapperUtils::UserMapping, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    typedef hkaSkeletonMapperUtils::UserMapping UserMapping;
    int n = a.m_size;
    int numCommon = n > m_size ? m_size : n;
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < n)
    {
        int grown = capacity * 2;
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        hkArrayUtil::_reserve(allocator, this, n < grown ? grown : n, sizeof(hkaSkeletonMapperUtils::UserMapping));
    }
    const UserMapping* src = a.m_data;
    UserMapping* dst = m_data;
    for (int i = 0; i < numCommon; ++i)
        dst[i] = src[i];
    const UserMapping* tailSrc = a.m_data + numCommon;
    UserMapping* tail = m_data + numCommon;
    int numTail = n - numCommon;
    for (int i = 0; i < numTail; ++i)
        new (&tail[i]) UserMapping(tailSrc[i]);
    m_size = n;
    return *this;
}
}   // namespace f4m_1419aa760

// @f4 0x1419aa8c0
// hkArrayBase<Match>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1419aa8d0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1419aa8d0

// @f4 0x1419aa920
// hkArrayBase<hkaSkeletonMapperUtils::UserChain>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1419aa930 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1419aa930)

struct hkMemoryAllocator_1419aa930 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1419aa930 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_1419aa930 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1419aa930& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1419aa930<Elem_1419aa930>;
}   // namespace f4m_1419aa930

// @f4 0x1419aa980
// hkArrayBase<hkaSkeletonMapperUtils::UserMapping>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1419aa990 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1419aa990)

struct hkMemoryAllocator_1419aa990 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1419aa990 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_1419aa990 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1419aa990& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1419aa990<Elem_1419aa990>;
}   // namespace f4m_1419aa990

// @f4 0x1419aa9e0
// hkArrayBase<Match>::_expandOne   hkarray.inl:361
namespace f4m_1419aa9f0 {
// src: PC_PDB_2019 0x1419aa9f0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct Match
{
	char m_pad[8];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1419aa9f0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Match>;
}   // namespace f4m_1419aa9f0

// @f4 0x1419aaa30
// hkArrayBase<hkaSkeletonMapperData::ChainMapping>::_insertAt   hkarray.inl:436
namespace f4m_1419aaa40 {
class hkMemoryAllocator;

class hkaSkeletonMapperData
{
public:
    struct ChainMapping;
};

template <class T>
class hkArrayBase
{
public:
    void _insertAt(hkMemoryAllocator& alloc, int i, const T* p, int n);
};

// src: REASONED (no name in the shared symbol map; inserts one chain mapping)
void hkArrayBase_insertAt_2(hkArrayBase<hkaSkeletonMapperData::ChainMapping>& array, hkMemoryAllocator& alloc,
                   int i, const hkaSkeletonMapperData::ChainMapping* p)
{
    array._insertAt(alloc, i, p, 1);
}
}   // namespace f4m_1419aaa40

// @f4 0x1419aaa50
// hkArrayBase<hkaSkeletonMapperData::ChainMapping>::_insertAt   hkarray.inl:400
namespace f4m_1419aaa60 {
// src: PC_PDB_2019 0x1419aaa60
// No name is bound to this address in the shared symbol map, so the entry keeps
// its placeholder name.

class hkMemoryAllocator;

class hkaSkeletonMapperData
{
public:
    struct ChainMapping;
};

typedef hkaSkeletonMapperData::ChainMapping ChainMapping;

// The engine's dynamic array base: the storage, its size and its capacity with
// flags.
struct hkArrayBase
{
    ChainMapping* m_data;   // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c
};

// The engine's splice routine, called by its original address.
extern void hkArrayBase_spliceInto(hkArrayBase* pArray, hkMemoryAllocator& alloc, int i, int j,
                          ChainMapping const* t, int count);

// Inserts a run of chain mappings at an index: the run is spliced in at the
// front.
void hkArrayBase_insertAt_3(hkArrayBase* pArray, hkMemoryAllocator& alloc, int i, ChainMapping const* t,
                   int count)
{
    hkArrayBase_spliceInto(pArray, alloc, i, 0, t, count);
}
}   // namespace f4m_1419aaa60

// @f4 0x1419aaa70
// hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::_insertAt   hkarray.inl:436
namespace f4m_1419aaa80 {
class hkMemoryAllocator;

class hkaSkeletonMapperData
{
public:
    struct SimpleMapping;
};

template <class T>
class hkArrayBase
{
public:
    void _insertAt(hkMemoryAllocator& alloc, int i, const T* p, int n);
};

// src: REASONED (no name in the shared symbol map; inserts one simple mapping)
void hkArrayBase_insertAt(hkArrayBase<hkaSkeletonMapperData::SimpleMapping>& array, hkMemoryAllocator& alloc,
                   int i, const hkaSkeletonMapperData::SimpleMapping* p)
{
    array._insertAt(alloc, i, p, 1);
}
}   // namespace f4m_1419aaa80

// @f4 0x1419aaa90
// hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::_insertAt   hkarray.inl:400
namespace f4m_1419aaaa0 {
// src: PC_PDB_2019 0x1419aaaa0
// hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::_insertAt
// Inserts count elements at the given index through the splice path.

class hkMemoryAllocator
{
};

class hkaSkeletonMapperData
{
public:
	struct SimpleMapping
	{
	};
};

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
	void _spliceInto(hkMemoryAllocator& alloc, int i, int front, T const* t, int count);
};

template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count)
{
	_spliceInto(alloc, i, 0, t, count);
}

template void hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::_insertAt(hkMemoryAllocator& alloc, int i, hkaSkeletonMapperData::SimpleMapping const* t, int count);
}   // namespace f4m_1419aaaa0

// @f4 0x1419aaab0
// hkArrayBase<hkaSkeletonMapperData::ChainMapping>::_pushBack   hkarray.inl:274
namespace f4m_1419aaac0 {
struct QwordArray_1419ab380;

struct Object_1419aaac0
{
    uint16_t unk00;      
    uint16_t unk02;      
    uint16_t unk04;      
    uint16_t unk06;      
    uint64_t unk08;      
    __m128 unk10;        
    __m128 unk20;        
    __m128 unk30;        
    __m128 unk40;        
    __m128 unk50;        
    __m128 unk60;        
};

struct EntryArray_1419aaac0
{
    Object_1419aaac0* data;   
    int32_t size;            
    uint32_t capacity;       
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray_1419ab380*,uint32_t);

void hkArrayBase_pushBack(EntryArray_1419aaac0* array, void* allocator, const Object_1419aaac0* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, (QwordArray_1419ab380*)array, 0x70);

    Object_1419aaac0* slot = array->data + array->size;
    slot->unk00 = entry->unk00;
    slot->unk02 = entry->unk02;
    slot->unk04 = entry->unk04;
    slot->unk06 = entry->unk06;
    slot->unk10 = entry->unk10;
    slot->unk20 = entry->unk20;
    slot->unk30 = entry->unk30;
    slot->unk40 = entry->unk40;
    slot->unk50 = entry->unk50;
    slot->unk60 = entry->unk60;

    ++array->size;
}
}   // namespace f4m_1419aaac0

// @f4 0x1419aab50
// hkArrayBase<hkaSkeletonMapperData::ChainMapping>::_reserve   hkarray.inl:76
namespace f4m_1419aab60 {
struct HashSlot_1419aab60
{
    uint32_t value;
};

struct HashTable_1419aab60
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_1419aab60* slot, void* key, HashTable_1419aab60* table, int capacity, int mode);

HashSlot_1419aab60* hkArrayBase_reserve(HashTable_1419aab60* table, HashSlot_1419aab60* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x70);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1419aab60

// @f4 0x1419aaba0
// hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>::_reserve   hkarray.inl:76
namespace f4m_1419aabb0 {
struct HashSlot_1419aab60;
struct HashTable_1419aab60;

struct HashSlot_1419aabb0
{
    uint32_t value;
};

struct HashTable_1419aabb0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1419aab60*,void*,HashTable_1419aab60*,int,int);

HashSlot_1419aabb0* hkArrayBase_reserve_2(HashTable_1419aabb0* table, HashSlot_1419aabb0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1419aab60*)slot, key, (HashTable_1419aab60*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1419aabb0

// @f4 0x1419aabf0
// hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::_reserve   hkarray.inl:76
namespace f4m_1419aac00 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1419aac00 {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419aac00
template <>
hkResult hkArrayBase<Elem_1419aac00>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1419aac00)));
    }
    return hkResult(0);
}
}   // namespace f4m_1419aac00

// @f4 0x1419aac40
// hkArrayBase<hkaSkeletonMapperUtils::UserChain>::_reserve   hkarray.inl:76
namespace f4m_1419aac50 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1419aac50 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419aac50
template <>
hkResult hkArrayBase<Elem_1419aac50>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1419aac50)));
    }
    return hkResult(0);
}
}   // namespace f4m_1419aac50

// @f4 0x1419aac90
// hkArrayBase<hkaSkeletonMapperUtils::UserMapping>::_reserve   hkarray.inl:76
namespace f4m_1419aaca0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1419aaca0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419aaca0
template <>
hkResult hkArrayBase<Elem_1419aaca0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1419aaca0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1419aaca0

// @f4 0x1419aace0
// hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>::_setSize   hkarray.inl:319
namespace f4m_1419aacf0 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

class hkaSkeletonMapperData
{
public:
    struct PartitionMappingRange
    {
    public:
        void* unk00;
    };
};

// src: PC_PDB_2019 0x1419aacf0
template <>
void hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>::_setSize(hkMemoryAllocator& alloc, int n, hkaSkeletonMapperData::PartitionMappingRange const& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(hkaSkeletonMapperData::PartitionMappingRange)));
    }
    hkArrayUtil::destruct<hkaSkeletonMapperData::PartitionMappingRange>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<hkaSkeletonMapperData::PartitionMappingRange>(m_data + m_size, n - m_size, fill);
    m_size = n;
}
}   // namespace f4m_1419aacf0

// @f4 0x1419aad70
// hkArrayBase<hkaSkeletonMapperData::ChainMapping>::_spliceInto   hkarray.inl:382
namespace f4m_1419aad80 {
typedef int16_t hkInt16;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

namespace hkMemUtil
{
    void memMove(void* dst, const void* src, int nbytes);
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return static_cast<T*>(p);
    }
};

namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    void operator=(const hkQuaternionf& q) { m_vec = q.m_vec; }

    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkaSkeletonMapperData
{
public:
    struct ChainMapping
    {
        hkInt16 m_startBoneA;
        hkInt16 m_endBoneA;
        hkInt16 m_startBoneB;
        hkInt16 m_endBoneB;
        hkQsTransformf m_startAFromBTransform;
        hkQsTransformf m_endAFromBTransform;
    };
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares these HK_FORCE_INLINE.)
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    // Replaces numdel elements at index with numtoinsert copies from p (plain-data version).
    // src: PC_PDB_2019 0x1419aad80
    void _spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const T* p, int numtoinsert)
    {
        const int newsize = m_size + numtoinsert - numdel;
        const int numtomove = m_size - index - numdel;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index + numdel, numtomove * int(sizeof(T)));
        copy(m_data + index, p, numtoinsert);
        m_size = newsize;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkaSkeletonMapperData::ChainMapping>::_spliceInto(hkMemoryAllocator& alloc, int index, int numdel,
                                                                           const hkaSkeletonMapperData::ChainMapping* p, int numtoinsert);
}   // namespace f4m_1419aad80

// @f4 0x1419aaec0
// hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::_spliceInto   hkarray.inl:382
namespace f4m_1419aaed0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

namespace hkMemUtil
{
    void memMove(void* dst, const void* src, int nbytes);
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Replaces numdel elements at index with numtoinsert elements copied from p (POD).
    // src: PC_PDB_2019 0x1419aaed0
    void _spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const T* p, int numtoinsert)
    {
        int newsize = m_size - numdel + numtoinsert;
        int numToMove = m_size - index - numdel;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index + numdel, numToMove * static_cast<int>(sizeof(T)));
        hkArrayUtil::copy<T>(m_data + index, p, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    hkVector4f    m_translation;
    hkQuaternionf m_rotation;
    hkVector4f    m_scale;
};

class hkaSkeletonMapperData
{
public:
    struct SimpleMapping
    {
        short          m_boneA;
        short          m_boneB;
        hkQsTransformf m_aFromBTransform;
    };
};

template void hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::_spliceInto(hkMemoryAllocator& alloc, int index, int numdel, hkaSkeletonMapperData::SimpleMapping const* p, int numtoinsert);
}   // namespace f4m_1419aaed0

// @f4 0x1419ab010
// hkArray<Match,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1419ab020 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419ab020)

struct hkMemoryAllocator_1419ab020 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419ab020 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419ab020 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419ab020*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419ab020<Elem_1419ab020>;
}   // namespace f4m_1419ab020

// @f4 0x1419ab070
// hkArray<hkaSkeletonMapperUtils::UserChain,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1419ab080 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419ab080)

struct hkMemoryAllocator_1419ab080 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419ab080 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1419ab080 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419ab080*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419ab080<Elem_1419ab080>;
}   // namespace f4m_1419ab080

// @f4 0x1419ab0d0
// hkArray<hkaSkeletonMapperUtils::UserMapping,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1419ab0e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419ab0e0)

struct hkMemoryAllocator_1419ab0e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1419ab0e0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1419ab0e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419ab0e0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419ab0e0<Elem_1419ab0e0>;
}   // namespace f4m_1419ab0e0

// @f4 0x1419ab190
// hkArrayBase<hkaSkeletonMapperUtils::UserChain>::copyFromArray   hkarray.inl:137
namespace f4m_1419ab1a0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};

class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}

struct hkaSkeletonMapperUtils
{
    struct UserChain
    {
        const char* m_start;
        const char* m_end;
    };
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }

    static __forceinline void constructWithArray(T* t, int n, const T* tcopy)
    {
        for (int i = 0; i < n; ++i)
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T(tcopy[i]);
    }

protected:
    // Assigns a's elements: reserve, destroy the surplus, assign the overlap, copy-construct the rest.
    // src: PC_PDB_2019 0x1419ab1a0
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<false>)
    {
        const int oldSize = m_size;
        const int newSize = a.getSize();
        const int copiedSize = newSize > oldSize ? oldSize : newSize;
        _reserve(alloc, newSize);
        destruct(m_data + newSize, oldSize - newSize);
        copy(m_data, a.m_data, copiedSize);
        constructWithArray(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);
        m_size = newSize;
        return *this;
    }

public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template hkArrayBase<hkaSkeletonMapperUtils::UserChain>& hkArrayBase<hkaSkeletonMapperUtils::UserChain>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<hkaSkeletonMapperUtils::UserChain>& a, hkTrait::TraitBool<false>);
}   // namespace f4m_1419ab1a0

// @f4 0x1419ab280
// hkArrayBase<hkaSkeletonMapperUtils::UserMapping>::copyFromArray   hkarray.inl:137
namespace f4m_1419ab290 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};

class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}

struct hkaSkeletonMapperUtils
{
    struct UserMapping
    {
        const char* m_boneIn;
        const char* m_boneOut;
    };
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }

    static __forceinline void constructWithArray(T* t, int n, const T* tcopy)
    {
        for (int i = 0; i < n; ++i)
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T(tcopy[i]);
    }

protected:
    // Assigns a's elements: reserve, destroy the surplus, assign the overlap, copy-construct the rest.
    // src: PC_PDB_2019 0x1419ab290
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<false>)
    {
        const int oldSize = m_size;
        const int newSize = a.getSize();
        const int copiedSize = newSize > oldSize ? oldSize : newSize;
        _reserve(alloc, newSize);
        destruct(m_data + newSize, oldSize - newSize);
        copy(m_data, a.m_data, copiedSize);
        constructWithArray(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);
        m_size = newSize;
        return *this;
    }

public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template hkArrayBase<hkaSkeletonMapperUtils::UserMapping>& hkArrayBase<hkaSkeletonMapperUtils::UserMapping>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<hkaSkeletonMapperUtils::UserMapping>& a, hkTrait::TraitBool<false>);
}   // namespace f4m_1419ab290

// @f4 0x1419ab370
// hkArray<Match,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_1419ab380 {
struct QwordArray_1419ab380 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, QwordArray_1419ab380* array, uint32_t itemSize);

uint64_t* hkArray_expandOne(QwordArray_1419ab380* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_1419ab380

// @f4 0x1419ab3f0
// hkaSkeleton::getPartitionIndexForBone   hkaskeleton.inl:100
namespace f4m_1419ab400 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct BonePartition
{
    uint8_t unknown000[0x8];
    short startBone;
    short boneCount;
    uint8_t unknown00c[0x4];
};

struct hkaSkeleton
{
    uint8_t unknown000[0x78];
    BonePartition* partitions;
    int partitionCount;
};

short hkaSkeleton_getPartitionIndexForBone(const hkaSkeleton* object, short boneIndex)
{
    int zero = 0;
    short index = (short)zero;
    int count = object->partitionCount;
    if (count > 0)
    {
        BonePartition* partitions = object->partitions;
        int target = boneIndex;
        for (; (int)index < count; ++index)
        {
            const BonePartition& partition = partitions[index];
            int before = zero;
            int after = zero;
            before = target < partition.startBone + partition.boneCount;
            after = partition.startBone <= target;
            if (before & after)
                return index;
        }
    }
    return -1;
}
}   // namespace f4m_1419ab400

// @f4 0x1419ab4c0
// hkArray<hkaSkeletonMapperData::ChainMapping,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1419ab4d0 {
struct QwordArray_1419ab380;

struct Object_1419ab4d0
{
    uint16_t unk00;      
    uint16_t unk02;      
    uint16_t unk04;      
    uint16_t unk06;      
    uint64_t unk08;      
    __m128 unk10;        
    __m128 unk20;        
    __m128 unk30;        
    __m128 unk40;        
    __m128 unk50;        
    __m128 unk60;        
};

struct EntryArray_1419ab4d0
{
    Object_1419ab4d0* data;   
    int32_t size;            
    uint32_t capacity;       
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray_1419ab380*,uint32_t);

void hkArray_pushBack(EntryArray_1419ab4d0* array, const Object_1419ab4d0* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray_1419ab380*)array, 0x70);

    Object_1419ab4d0* slot = array->data + array->size;
    slot->unk00 = entry->unk00;
    slot->unk02 = entry->unk02;
    slot->unk04 = entry->unk04;
    slot->unk06 = entry->unk06;
    slot->unk10 = entry->unk10;
    slot->unk20 = entry->unk20;
    slot->unk30 = entry->unk30;
    slot->unk40 = entry->unk40;
    slot->unk50 = entry->unk50;
    slot->unk60 = entry->unk60;

    ++array->size;
}
}   // namespace f4m_1419ab4d0

// @f4 0x1419ab560
// hkArray<hkaSkeletonMapperData::PartitionMappingRange,hkContainerHeapAllocator>::setSize   hkarray.h:349
namespace f4m_1419ab570 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void setSize(int size, const T& fill);
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkaSkeletonMapperData { public: struct PartitionMappingRange { int m_startMappingIndex; int m_numMappings; }; };
typedef hkaSkeletonMapperData::PartitionMappingRange CState;

// src: PC_PDB_2019 0x1419ab570
template <>
void hkArray<CState, hkContainerHeapAllocator>::setSize(int size, const CState& fill) {
    reserve(size);
    const int numToFill = size - m_size;
    CState* dst = m_data + m_size;
    for (int i = 0; i < numToFill; ++i)
        dst[i] = fill;
    m_size = size;
}
}   // namespace f4m_1419ab570
