#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <xmmintrin.h>
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141873330
// hkaSkeletonMapper::hkaSkeletonMapper   hkaskeletonmapper.cpp:29
namespace f4m_141873340 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142dcc230[];
void hkaSkeletonMapperData_op_assign(void*, void*);
void hkaSkeletonMapperData_ctor(void*, void*);

void* hkaSkeletonMapper_ctor(Object* apArg1, void* apArg2)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142dcc230;
    hkaSkeletonMapperData_ctor(&apArg1->m10, apArg2);
    hkaSkeletonMapperData_op_assign(&apArg1->m10, apArg2);
    return apArg1;
}
}   // namespace f4m_141873340

// @f4 0x141874110
// hkaSkeletonMapper::mapPoseLocalSpace   hkaskeletonmapper.cpp:286
namespace f4m_141874120 {
namespace hkaAnimationBinding
{
    enum BlendHint
    {
        BLEND_HINT_NONE = 0
    };
}

class hkQsTransformf
{
public:
    long long m_translation;
    long long m_rotation;
    long long m_scale;
};

class hkaSkeletonMapper
{
public:
    void mapPoseLocalSpace(const hkQsTransformf* poseALocalSpace,
                           hkQsTransformf* poseBLocalSpaceInOut,
                           hkaAnimationBinding::BlendHint blendHint) const;
    void mapPoseLocalSpace(const hkQsTransformf* poseALocalSpace,
                           hkQsTransformf* poseBLocalSpaceInOut,
                           const short* a, const short* b,
                           hkaAnimationBinding::BlendHint blendHint,
                           const float* c, float* d) const;
};

// src: PC_PDB_2019 0x141874120
void hkaSkeletonMapper::mapPoseLocalSpace(const hkQsTransformf* poseALocalSpace,
                                          hkQsTransformf* poseBLocalSpaceInOut,
                                          hkaAnimationBinding::BlendHint blendHint) const
{
    mapPoseLocalSpace(poseALocalSpace, poseBLocalSpaceInOut,
                      (const short*)0, (const short*)0, blendHint,
                      (const float*)0, (float*)0);
}
}   // namespace f4m_141874120

// @f4 0x141874260
// hkaSkeletonMapper::mapPoseLocalSpace   hkaskeletonmapper.cpp:832
namespace f4m_141874270 {
class hkQsTransformf {
public:
    uint8_t pad[48];
};

struct hkContainerHeapAllocator {};

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
};

class hkaAnimationBinding {
public:
    enum BlendHint {
        NORMAL = 0,
        ADDITIVE_DEPRECATED = 1,
        ADDITIVE = 2
    };
};

class hkReferencedObject {
public:
    uint8_t pad[16];
};

class hkaSkeletonMapperData {
public:
    uint8_t pad[176];
};

class hkaSkeletonMapper : public hkReferencedObject {
public:
    void mapPoseLocalSpace(
        const hkQsTransformf* poseALocalSpaceOriginal,
        hkQsTransformf* poseBLocalSpaceInOut,
        const hkArray<short, hkContainerHeapAllocator>& partitionIndicesA,
        hkaAnimationBinding::BlendHint blendHint,
        bool mapToFullPose,
        const float* weightsA,
        float* weightsBOut) const;

    hkaSkeletonMapperData m_mapping;

private:
    static void mapPoseLocalSpaceInternal(
        const hkaSkeletonMapperData& mapping,
        const hkQsTransformf* poseALocalSpaceOriginal,
        hkQsTransformf* poseBLocalSpaceInOut,
        const short* partitionIndicesA,
        const short* partitionIndicesB,
        const hkArray<short, hkContainerHeapAllocator>& partitionIndices,
        hkaAnimationBinding::BlendHint blendHint,
        bool mapToFullPose,
        const float* weightsA,
        float* weightsBOut);
};

// src: PC_PDB_2019 0x141874270
void hkaSkeletonMapper::mapPoseLocalSpace(
    const hkQsTransformf* poseALocalSpaceOriginal,
    hkQsTransformf* poseBLocalSpaceInOut,
    const hkArray<short, hkContainerHeapAllocator>& partitionIndicesA,
    hkaAnimationBinding::BlendHint blendHint,
    bool mapToFullPose,
    const float* weightsA,
    float* weightsBOut) const {
    mapPoseLocalSpaceInternal(
        m_mapping,
        poseALocalSpaceOriginal,
        poseBLocalSpaceInOut,
        nullptr,
        nullptr,
        partitionIndicesA,
        blendHint,
        mapToFullPose,
        weightsA,
        weightsBOut);
}
}   // namespace f4m_141874270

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

// @f4 0x141874390
// hkaSkeletonMapper::mapExtractedMotion   hkaskeletonmapper.cpp:903
namespace f4m_1418743a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
    uint8_t pad81[0x33];
    int mb4; // +0xb4
};

void hkaSkeletonMapper_setMulWithScaling(int, void*, void*, void*);

void hkaSkeletonMapper_mapExtractedMotion(Object* apArg1, void* apArg2, void* apArg3)
{
    hkaSkeletonMapper_setMulWithScaling(apArg1->mb4, apArg3, &apArg1->m80, apArg2);
}
}   // namespace f4m_1418743a0

// @f4 0x1418747b0
// hkaSkeletonMapper::combinedPoseFromAdditivePoseAndReferencePose   hkaskeletonmapper.cpp:1317
namespace f4m_1418747c0 {
void hkaSkeletonMapper_combineSparsePoseWithFullPose();

void hkaSkeletonMapper_combinedPoseFromAdditivePoseAndReferencePose(void)
{
    hkaSkeletonMapper_combineSparsePoseWithFullPose();
    return;
}
}   // namespace f4m_1418747c0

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

// @f4 0x141876fa0
// hkMath::max2<short,short>   hkssemathfuncs.inl:823
namespace f4m_141876fb0 {
namespace hkMath {

// Returns the larger of the two values, converted to the first argument's type.
template <typename T1, typename T2> T1 max2(T1 x, T2 y) // src: PC_PDB_2019 0x141876fb0
{
    return x > y ? x : static_cast<T1>(y);
}

template short max2<short, short>(short x, short y);

} // namespace hkMath
}   // namespace f4m_141876fb0

// @f4 0x141877dc0
// hkArrayBase<hkaSkeleton::Partition>::_pushBack   hkarray.inl:274
namespace f4m_141877dd0 {
struct Object_141877dd0
{
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0a;
    uint32_t unk0c;
};

struct EntryArray_141877dd0
{
    Object_141877dd0* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);
void hkStringPtr_ctor(void*,void*);

void hkArrayBase_pushBack(EntryArray_141877dd0* array, void* lock, const Object_141877dd0* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0x10);

    Object_141877dd0* slot = &array->data[array->size];
    if (slot != 0)
    {
        hkStringPtr_ctor((void*)slot, (void*)entry);
        slot->unk08 = entry->unk08;
        slot->unk0a = entry->unk0a;
    }

    array->size++;
}
}   // namespace f4m_141877dd0

// @f4 0x141878320
// hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141878330 {
struct Object_141878330
{
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0a;
    uint32_t unk0c;
};

struct EntryArray_141878330
{
    Object_141878330* data;
    int32_t size;
    uint32_t capacityBits;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);
void hkStringPtr_ctor(void*,void*);

void hkArray_pushBack(EntryArray_141878330* array, const Object_141878330* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x10);

    Object_141878330* slot = &array->data[array->size];
    if (slot != 0)
    {
        hkStringPtr_ctor((void*)slot, (void*)entry);
        slot->unk08 = entry->unk08;
        slot->unk0a = entry->unk0a;
    }

    ++array->size;
}
}   // namespace f4m_141878330
