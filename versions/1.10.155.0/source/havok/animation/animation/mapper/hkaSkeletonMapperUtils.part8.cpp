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
