#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <xmmintrin.h>
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1418742e0
// hkaSkeletonMapper::mapPose   hkaskeletonmapper.cpp:873
namespace f4m_1418742f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0xb4];
    int mb4; // +0xb4
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
{
    void* m0; // +0x0
};

void hkaSkeletonMapper_mapPose(Object*, void*, void*, void*, int);
void hkaSkeletonMapper_mapPoseLocalSpace(Object*, void*, void*, int);
Object3* hkaPose_getSyncedPoseLocalSpace(void*);
Object2* hkaPose_getSyncedPoseModelSpace(void*, void*, void*, int);
Object5* hkaPose_accessSyncedPoseLocalSpace(void*);
Object4* hkaPose_accessSyncedPoseModelSpace(void*);

void hkaSkeletonMapper_mapPose_2(Object* apArg1, void* apArg2, void* apArg3, int apArg4)
{
    if (apArg1->mb4 == 0)
    {
        Object2* result = (Object2*)(hkaPose_getSyncedPoseModelSpace(apArg2, apArg2, apArg3, apArg4));
        void* value2 = result->m0;
        Object3* result2 = (Object3*)hkaPose_getSyncedPoseLocalSpace(apArg3);
        void* value4 = result2->m0;
        Object4* result3 = (Object4*)hkaPose_accessSyncedPoseModelSpace(apArg3);
        hkaSkeletonMapper_mapPose(apArg1, value2, value4, result3->m0, apArg4);
    }
    else
    {
        if (apArg1->mb4 == 1)
        {
            Object3* result5 = (Object3*)hkaPose_getSyncedPoseLocalSpace(apArg2);
            void* value8 = result5->m0;
            Object5* result6 = (Object5*)hkaPose_accessSyncedPoseLocalSpace(apArg3);
            hkaSkeletonMapper_mapPoseLocalSpace(apArg1, value8, result6->m0, 0);
        }
    }
}
}   // namespace f4m_1418742f0

// @f4 0x1418747c0
// hkaSkeletonMapper::additivePoseFromCombinedPoseAndReferencePose   hkaskeletonmapper.cpp:1336
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1418747d0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f

class hkaAnimationBinding {
public:
    enum BlendHint { NORMAL = 0, ADDITIVE_DEPRECATED = 1, ADDITIVE = 2 };
};

class hkaSkeletonMapper {
public:
    static void combineSparsePoseWithFullPose(const hkQsTransformf* combinedPose, const hkQsTransformf* referencePose,
                                              const hkInt16* boneToTrackIndices, int startBoneIndex, int numBones,
                                              hkaAnimationBinding::BlendHint additiveHint, hkQsTransformf* poseOut);
    static void additivePoseFromCombinedPoseAndReferencePose(const hkQsTransformf* combinedPose,
                                                             const hkQsTransformf* referencePose,
                                                             const hkInt16* boneToTrackIndices, int startBoneIndex,
                                                             int numBones, hkaAnimationBinding::BlendHint additiveHint,
                                                             hkQsTransformf* additivePoseOut);
};

// src: PC_PDB_2019 0x1418747d0
void hkaSkeletonMapper::additivePoseFromCombinedPoseAndReferencePose(const hkQsTransformf* combinedPose,
                                                                     const hkQsTransformf* referencePose,
                                                                     const hkInt16* boneToTrackIndices,
                                                                     int startBoneIndex, int numBones,
                                                                     hkaAnimationBinding::BlendHint additiveHint,
                                                                     hkQsTransformf* additivePoseOut) {
    hkQsTransformf* inverseReference = hkAllocateStack<hkQsTransformf>(numBones);
    for (int i = 0; i < numBones; i++) {
        const hkQsTransformf& reference = referencePose[startBoneIndex + i];
        hkQsTransformf& inverse = inverseReference[i];
        hkVector4f& translation = inverse.m_translation;
        translation.setRotatedInverseDir(reference.m_rotation, reference.m_translation);
        translation.setNeg<4>(translation);
        inverse.m_rotation.setInverse(reference.m_rotation);
        inverse.m_scale.setReciprocal(reference.m_scale);
        inverse.m_scale.zeroComponent<3>();
    }
    combineSparsePoseWithFullPose(combinedPose, inverseReference, boneToTrackIndices, 0, numBones, additiveHint,
                                  additivePoseOut);
    hkDeallocateStack(inverseReference, numBones);
}
}   // namespace f4m_1418747d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1418749c0
// hkaSkeletonMapper::combineSparsePoseWithFullPose   hkaskeletonmapper.cpp:1259
namespace f4m_1418749d0 {
// src: PC_PDB_2019 0x1418749d0
// The animation classes below are minimal stand-ins for the types this unit
// needs; only the members and signatures used here are declared.

namespace hkaAnimationBinding
{
    enum BlendHint
    {
        BLEND_HINT_NONE = 0,
        BLEND_HINT_ADDITIVE = 1,
        BLEND_HINT_ADDITIVE_SEQUENTIAL = 2
    };
}

class hkaAdditiveAnimationUtility
{
public:
    static void applyAdditiveTransform(hkQsTransformf const& reference,
                                       hkQsTransformf const& delta,
                                       hkaAnimationBinding::BlendHint hint,
                                       hkQsTransformf& result);
};

class hkaSkeletonMapper
{
public:
    static void combineSparsePoseWithFullPose(
        hkQsTransformf const* sparsePose,
        hkQsTransformf const* fullPose,
        short const* sparsePoseBoneToTrackIndices,
        int startBoneIndex,
        int numBones,
        hkaAnimationBinding::BlendHint additiveHint,
        hkQsTransformf* sparseMulFull_sparseOut);
};

void hkaSkeletonMapper::combineSparsePoseWithFullPose(
    hkQsTransformf const* sparsePose,
    hkQsTransformf const* fullPose,
    short const* sparsePoseBoneToTrackIndices,
    int startBoneIndex,
    int numBones,
    hkaAnimationBinding::BlendHint additiveHint,
    hkQsTransformf* sparseMulFull_sparseOut)
{
    if (!sparsePoseBoneToTrackIndices)
    {
        for (int i = 0; i < numBones; ++i)
        {
            hkaAdditiveAnimationUtility::applyAdditiveTransform(
                fullPose[startBoneIndex + i], sparsePose[i], additiveHint,
                sparseMulFull_sparseOut[i]);
        }
    }
    else
    {
        hkQsTransformf trackTransform;
        for (int i = 0; i < numBones; ++i)
        {
            const short index = sparsePoseBoneToTrackIndices[i];
            if (index >= 0)
            {
                trackTransform = sparsePose[index];
                hkaAdditiveAnimationUtility::applyAdditiveTransform(
                    fullPose[i], trackTransform, additiveHint,
                    sparseMulFull_sparseOut[index]);
            }
        }
    }
}
}   // namespace f4m_1418749d0

// @f4 0x1418753d0
// hkaSkeletonMapper::checkTransform   hkaskeletonmapper.cpp:1080
namespace f4m_1418753e0 {
// src: PC_PDB_2019 0x1418753e0
class hkaSkeletonMapperData
{
public:
    enum MappingType : int;
};

// src: PC_PDB_2019 0x1418753e0
class hkaSkeletonMapper
{
public:
    static bool checkTransform(hkaSkeletonMapperData::MappingType type, const hkQsTransformf& q);
};

extern "C" const float DAT_142c4b194;

// src: PC_PDB_2019 0x1418753e0
bool hkaSkeletonMapper::checkTransform(hkaSkeletonMapperData::MappingType, const hkQsTransformf& q)
{
    if (!q.getRotation().isOk(DAT_142c4b194))
        return false;

    if (!q.getTranslation().isOk<3>())
        return false;

    const hkQuadFloat32& scale = q.getScale().getQuad();
    const hkUint8 xyzMask = hkVector4ComparisonMask::MASK_XYZ;
    const hkUint8 ordered =
        static_cast<hkUint8>(_mm_movemask_ps(_mm_cmpord_ps(scale, scale)) & xyzMask);
    const hkBool32 scaleIsOk = ordered == xyzMask;
    return scaleIsOk;
}
}   // namespace f4m_1418753e0

// @f4 0x141876ee0
// _normalize3TwoAtOnce   hkaskeletonmapper.cpp:47
namespace f4m_141876ef0 {
// src: PC_PDB_2019 0x141876ef0
// Normalizes two vectors (xyz) with one inverse square root.
void normalize3TwoAtOnce(hkVector4f& a, hkVector4f& b)
{
	hkVector4f lenSq;
	lenSq.setAll(a.lengthSquared<3>());
	lenSq.setXYZ_W(lenSq, b.lengthSquared<3>());
	hkVector4f invLen;
	invLen.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(lenSq);
	a.mul(invLen.getComponent<0>());
	b.mul(invLen.getComponent<3>());
}
}   // namespace f4m_141876ef0

// @f4 0x141876f80
// _getBoneIndexFromPartition   hkaskeletonmapper.cpp:64
namespace f4m_141876f90 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

int getBoneIndexFromPartition(bool mapToFullPose, int boneIndex, int partitionStartIndex, int offset)
{
    if (mapToFullPose)
        return boneIndex;
    return offset + boneIndex - partitionStartIndex;
}
}   // namespace f4m_141876f90
