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

// @f4 0x141876fb0
// hkMemoryAllocator::_bufAlloc<hkaSkeletonMapperData::ChainMapping>   hkmemoryallocator.h:187
namespace f4m_141876fc0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ChainMapping
{
    uint8_t unknown000[0x70];
};

struct hkMemoryAllocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int& size);
};

ChainMapping* hkMemoryAllocator_bufAlloc(hkMemoryAllocator* object, int& size)
{
    int bytes = size * 0x70;
    void* memory = object->unknown018(bytes);
    size = bytes / 0x70;
    return static_cast<ChainMapping*>(memory);
}
}   // namespace f4m_141876fc0

// @f4 0x141877000
// hkMemoryAllocator::_bufAlloc<hkaSkeletonMapperData::PartitionMappingRange>   hkmemoryallocator.h:187
namespace f4m_141877010 {
struct Allocator_141877010 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_2(Allocator_141877010* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace f4m_141877010

// @f4 0x141877040
// hkMemoryAllocator::_bufAlloc<hkaSkeletonMapperData::SimpleMapping>   hkmemoryallocator.h:187
namespace f4m_141877050 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkaSkeletonMapperData {
    struct SimpleMapping {
        uint8_t unknown000[1];
    };
};

struct hkMemoryAllocator {
    virtual void* unknown000(unsigned int);
    virtual void* unknown008(int);
    virtual void unknown010(void*, int);
    virtual void* unknown018(int&);
    virtual void unknown020(void*, int);
    virtual void* unknown028(void*, int, int&);
    virtual void unknown030(void**, int, int);
    virtual void unknown038(void**, int, int);
    virtual void unknown040(void*);
    virtual int unknown048(const void*, int);
    virtual void unknown050();
    virtual void* unknown058();
};

hkaSkeletonMapperData::SimpleMapping* hkMemoryAllocator_bufAlloc_3(hkMemoryAllocator* object, int& reqNumInOut)
{
    int n = reqNumInOut * 64;
    void* memory = object->unknown018(n);
    reqNumInOut = n / 64;
    return (hkaSkeletonMapperData::SimpleMapping*)memory;
}
}   // namespace f4m_141877050

// @f4 0x141877140
// hkAllocateStack<hkaSkeleton::Partition>   hkmemoryrouter.h:372
namespace f4m_141877150 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_141877150 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

void* hkAllocateStack_f(int count)
{
    hkLifoAllocator_141877150* stack = (hkLifoAllocator_141877150*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(count * 16);
}
}   // namespace f4m_141877150

// @f4 0x141877190
// hkDeallocateStack<hkaSkeleton::Partition>   hkmemoryrouter.h:385
namespace f4m_1418771a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void hkLifoAllocator_slowBlockFree(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree

struct hkLifoAllocator {
    void* vtable;              // 00
    void* m_impl;              // 08
    int m_slabSize;            // 10
    char unk14[4];
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            hkLifoAllocator_slowBlockFree(this, p, numBytes);
        }
    }
};

struct Element_1418771a0 {
    char bytes[0x10];
};

// src: PC_PDB_2019 0x1418771a0 (hkDeallocateStack<hkaSkeleton::Partition>)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void hkDeallocateStack_f(Element_1418771a0* ptr, int n)
{
    int numBytes = (n * (int)sizeof(Element_1418771a0) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->fastBlockFree(ptr, numBytes);
}
}   // namespace f4m_1418771a0

// @f4 0x141877200
// hkLocalArray<hkaSkeleton::Partition>::hkLocalArray<hkaSkeleton::Partition>   hklocalarray.h:35
namespace f4m_141877210 {
extern unsigned hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkLifoAllocator
{
public:
    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20

protected:
    void* allocateFromNewSlab(int size);

    template <class T> friend struct hkLocalArray;
};

struct hkaSkeleton { struct Partition { char data[16]; }; };

template <class T>
struct hkLocalArray
{
    hkLocalArray(int capacity);

    T* m_data;           // 0x00
    int m_size;                             // 0x08
    int m_capacityAndFlags;                 // 0x0c
    T* m_localMemory;    // 0x10
    int m_initialCapacity;                  // 0x18
};

// src: PC_PDB_2019 0x141877210
template <>
hkLocalArray<hkaSkeleton::Partition>::hkLocalArray(int capacity)
{
    m_capacityAndFlags = 0x80000000;
    m_initialCapacity = capacity;
    m_data = 0;
    m_size = 0;
    void* memory = 0;
    if (capacity != 0)
    {
        hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        int bytes = (capacity * (int)sizeof(hkaSkeleton::Partition) + 127) & ~127;
        char* p = allocator->cur;
        char* next = p + bytes;
        if (bytes > allocator->slabSize || next > allocator->end)
            memory = allocator->allocateFromNewSlab(bytes);
        else
        {
            allocator->cur = next;
            memory = p;
        }
    }
    m_data = (hkaSkeleton::Partition*)memory;
    m_localMemory = (hkaSkeleton::Partition*)memory;
    m_capacityAndFlags = capacity | 0x80000000;
}
}   // namespace f4m_141877210

// @f4 0x141877280
// hkLocalArray<hkaSkeleton::Partition>::~hkLocalArray<hkaSkeleton::Partition>   hklocalarray.h:54
namespace f4m_141877290 {
struct hkStringPtr
{
    void* m_stringAndFlags;
    ~hkStringPtr();
};

struct Partition
{
    hkStringPtr m_name;
    void* m_unused;
};

struct LocalArray
{
    Partition* m_data;             // +0x00
    int m_size;                    // +0x08
    int m_capacity;                // +0x0c
    Partition* m_localMemory;      // +0x10
    int m_initialCapacity;         // +0x18
    char m_pad1c[4];
};

class hkLifoAllocator
{
public:
    void* m_vtable;
    char m_pad08[8];
    int m_blockSize;          // +0x10
    char m_pad14[4];
    void* m_top;              // +0x18
    char m_pad20[8];
    void* m_block;            // +0x28

protected:
    void slowBlockFree(void* p, int size);
    friend void hkLocalArray_dtor(LocalArray* self, int dummy);
};

extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern void* hkContainerHeapAllocator_s_alloc;

// src: PC_PDB_2019 0x141877290
void hkLocalArray_dtor(LocalArray* self, int dummy)
{
    Partition* data = self->m_data;

    if (self->m_localMemory == data)
    {
        for (int i = self->m_size - 1; i >= 0; --i)
            data[i].m_name.~hkStringPtr();
        self->m_size = 0;
    }

    void* local = self->m_localMemory;
    const int blockSize = ((self->m_initialCapacity * 16) + 127) & ~127;
    hkLifoAllocator* tls = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    const int allocSize = (blockSize + 15) & ~15;

    if (blockSize <= tls->m_blockSize &&
        (char*)local + allocSize == tls->m_top &&
        tls->m_block != local)
    {
        tls->m_top = local;
    }
    else
    {
        tls->slowBlockFree(local, allocSize);
    }

    int n = self->m_size - 1;
    Partition* heap = self->m_data;
    if (n >= 0)
    {
        for (; n >= 0; --n)
            heap[n].m_name.~hkStringPtr();
    }

    int cap = self->m_capacity;
    self->m_size = 0;
    if (cap >= 0)
    {
        void** vtable = (void**)hkContainerHeapAllocator_s_alloc;
        void* block = self->m_data;
        int bytes = (cap & 0x3fffffff) * 16;
        ((void (__fastcall *)(void*, void*, int))vtable[4])((void*)&hkContainerHeapAllocator_s_alloc, block, bytes);
    }

    self->m_data = 0;
    self->m_capacity = 0x80000000;
}
}   // namespace f4m_141877290

// @f4 0x141877380
// hkaSkeletonMapper::operator delete   hkaskeletonmapper.h:27
namespace f4m_141877390 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkaSkeletonMapper_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141877390

// @f4 0x141877500
// hkArray<hkaSkeletonMapperData::PartitionMappingRange,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_141877510 {
struct hkMemoryAllocator_141877510 {
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray_141877510 {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray_141877510& operator=(const hkArray_141877510& a);
};

// src: PC_PDB_2019 0x141877510
hkArray_141877510& hkArray_141877510::operator=(const hkArray_141877510& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator_141877510*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator_141877510*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace f4m_141877510

// @f4 0x1418775b0
// hkArray<hkaSkeletonMapperData::SimpleMapping,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_1418775c0 {
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator() = 0;
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern char hkContainerHeapAllocator_s_alloc[];

struct hkQsTransformf
{
    __m128 m_translation;
    __m128 m_rotation;
    __m128 m_scale;

    hkQsTransformf& operator=(const hkQsTransformf& other)
    {
        m_translation = other.m_translation;
        m_rotation = other.m_rotation;
        m_scale = other.m_scale;
        return *this;
    }
};

namespace hkaSkeletonMapperData
{
struct __declspec(align(16)) SimpleMapping
{
    int16_t m_boneA;
    int16_t m_boneB;
    hkQsTransformf m_aFromBTransform;
};
}

template <class T>
class hkArrayBase
{
protected:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x1418775c0
template <>
hkArray<hkaSkeletonMapperData::SimpleMapping, hkContainerHeapAllocator>&
hkArray<hkaSkeletonMapperData::SimpleMapping, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < a.m_size)
    {
        hkMemoryAllocator& alloc = *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, capacity * static_cast<int>(sizeof(hkaSkeletonMapperData::SimpleMapping)));
        }

        int numBytes = a.m_size * static_cast<int>(sizeof(hkaSkeletonMapperData::SimpleMapping));
        m_data = static_cast<hkaSkeletonMapperData::SimpleMapping*>(alloc.bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / static_cast<int>(sizeof(hkaSkeletonMapperData::SimpleMapping));
    }

    int count = a.m_size;
    m_size = count;
    hkaSkeletonMapperData::SimpleMapping* dest = m_data;
    const hkaSkeletonMapperData::SimpleMapping* source = a.m_data;
    for (int i = 0; i < count; ++i)
    {
        dest[i].m_boneA = source[i].m_boneA;
        dest[i].m_boneB = source[i].m_boneB;
        dest[i].m_aFromBTransform = source[i].m_aFromBTransform;
    }
    return *this;
}
}   // namespace f4m_1418775c0

// @f4 0x141877690
// hkRefPtr<hkaSkeleton const >::operator=   hkrefptr.inl:73
namespace f4m_1418776a0 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x1418776a0)

struct hkRefObj_1418776a0 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_1418776a0*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_1418776a0 {
    const hkRefObj_1418776a0* m_pntr;

    void hkRefPtr_op_assign(const hkRefPtr_1418776a0& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_1418776a0(hkRefPtr_1418776a0* a, const hkRefPtr_1418776a0& b) {
    a->hkRefPtr_op_assign(b);
}
}   // namespace f4m_1418776a0

// @f4 0x1418777c0
// hkaSkeletonMapperData::operator=
namespace f4m_1418777d0 {
// Mapping data between two skeletons: the two skeletons, the partition map and ranges, the simple and chain
// mappings, the unmapped bones and the extracted motion transform. Assignment copies every member.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkaSkeleton : public hkReferencedObject
{
};

class hkaSkeletonMapperData
{
public:
    enum MappingType
    {
        HK_RAGDOLL_MAPPING,
        HK_RETARGETING_MAPPING
    };

    struct PartitionMappingRange
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

        int m_startMappingIndex;
        int m_numMappings;
    };

    struct SimpleMapping
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

        hkInt16 m_boneA;
        hkInt16 m_boneB;
        hkQsTransformf m_aFromBTransform;
    };

    struct ChainMapping
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

        hkInt16 m_startBoneA;
        hkInt16 m_endBoneA;
        hkInt16 m_startBoneB;
        hkInt16 m_endBoneB;
        hkQsTransformf m_startAFromBTransform;
        hkQsTransformf m_endAFromBTransform;
    };

    hkaSkeletonMapperData& operator=(const hkaSkeletonMapperData& other);

    hkRefPtr<const hkaSkeleton> m_skeletonA;
    hkRefPtr<const hkaSkeleton> m_skeletonB;
    hkArray<hkInt16, ContainerHeap> m_partitionMap;
    hkArray<PartitionMappingRange, ContainerHeap> m_simpleMappingPartitionRanges;
    hkArray<PartitionMappingRange, ContainerHeap> m_chainMappingPartitionRanges;
    hkArray<SimpleMapping, ContainerHeap> m_simpleMappings;
    hkArray<ChainMapping, ContainerHeap> m_chainMappings;
    hkArray<hkInt16, ContainerHeap> m_unmappedBones;
    hkQsTransformf m_extractedMotionMapping;
    hkBool m_keepUnmappedLocal;
    hkEnum<MappingType, hkInt32> m_mappingType;
};

// src: PC_PDB_2019 0x1418777d0
hkaSkeletonMapperData& hkaSkeletonMapperData::operator=(const hkaSkeletonMapperData& other)
{
    m_skeletonA = other.m_skeletonA;
    m_skeletonB = other.m_skeletonB;
    m_partitionMap = other.m_partitionMap;
    m_simpleMappingPartitionRanges = other.m_simpleMappingPartitionRanges;
    m_chainMappingPartitionRanges = other.m_chainMappingPartitionRanges;
    m_simpleMappings = other.m_simpleMappings;
    m_chainMappings = other.m_chainMappings;
    m_unmappedBones = other.m_unmappedBones;
    m_extractedMotionMapping = other.m_extractedMotionMapping;
    m_keepUnmappedLocal = other.m_keepUnmappedLocal;
    m_mappingType = other.m_mappingType;
    return *this;
}
}   // namespace f4m_1418777d0

// @f4 0x141877d60
// hkaSkeletonMapper::`scalar deleting destructor'
namespace f4m_141877d70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkaSkeletonMapper_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141877d70(hkObj* self, uint32_t flags) {
    hkaSkeletonMapper_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xc0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141877d70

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

// @f4 0x141877e40
// hkArrayBase<short>::_setSize   hkarray.inl:319
namespace f4m_141877e50 {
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

// src: PC_PDB_2019 0x141877e50
template <>
void hkArrayBase<short>::_setSize(hkMemoryAllocator& alloc, int n, short const& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(short)));
    }
    hkArrayUtil::destruct<short>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<short>(m_data + m_size, n - m_size, fill);
    m_size = n;
}
}   // namespace f4m_141877e50

// @f4 0x141877ff0
// hkArrayBase<hkaSkeletonMapperData::ChainMapping>::copyFromArray   hkarray.inl:119
namespace f4m_141878000 {
typedef int16_t hkInt16;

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

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

protected:
    // Assigns a's elements (plain-data version): reallocates exactly when the capacity is too small, then copies.
    // src: PC_PDB_2019 0x141878000
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>)
    {
        if (getCapacity() < a.getSize())
        {
            if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
                alloc.bufFree(m_data, getCapacity() * int(sizeof(T)));
            int n = a.getSize();
            m_data = alloc._bufAlloc<T>(n);
            m_capacityAndFlags = n;
        }
        m_size = a.getSize();
        copy(m_data, a.m_data, m_size);
        return *this;
    }

public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template hkArrayBase<hkaSkeletonMapperData::ChainMapping>& hkArrayBase<hkaSkeletonMapperData::ChainMapping>::copyFromArray(
    hkMemoryAllocator& alloc, const hkArrayBase<hkaSkeletonMapperData::ChainMapping>& a, hkTrait::TraitBool<true>);
}   // namespace f4m_141878000

// @f4 0x141878120
// hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>::copyFromArray   hkarray.inl:119
namespace f4m_141878130 {
// hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>::copyFromArray
// src: PDB 1.10.155

class hkMemoryAllocator
{
public:
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* memory, int numBytes) = 0;
    virtual void* blockRealloc(void* memory, int numBytes) = 0;
    virtual void* bufAlloc(int& numBytes) = 0;
    virtual void bufFree(void* memory, int numBytes) = 0;
};

struct hkaSkeletonMapperData
{
    struct PartitionMappingRange
    {
        int partitionIndex;
        int rangeIndex;
    };
};

template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        ELEMENT_SIZE = sizeof(T)
    };

    hkArrayBase& copyFromArray(hkMemoryAllocator* allocator, const hkArrayBase& array);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
hkArrayBase<T>& hkArrayBase<T>::copyFromArray(hkMemoryAllocator* allocator, const hkArrayBase& array)
{
    int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < array.m_size)
    {
        if (m_capacityAndFlags >= 0)
        {
            allocator->bufFree(m_data, capacity * ELEMENT_SIZE);
        }

        int numBytes = array.m_size * ELEMENT_SIZE;
        m_data = static_cast<T*>(allocator->bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / ELEMENT_SIZE;
    }

    int count = array.m_size;
    m_size = count;
    T* dst = m_data;
    const T* src = array.m_data;
    for (int i = 0; i < count; ++i)
    {
        dst[i] = src[i];
    }
    return *this;
}

template class hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>;
}   // namespace f4m_141878130

// @f4 0x1418781e0
// hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::copyFromArray   hkarray.inl:119
namespace f4m_1418781f0 {
// src: PDB 1.10.155

struct hkTrait {
    template <bool B> struct TraitBool {};
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4f {
    __m128 m_quad;
    __forceinline hkVector4f& operator=(const hkVector4f& o) { m_quad = o.m_quad; return *this; }
};

class __declspec(align(16)) hkQsTransformf {
public:
    hkVector4f m_translation;
    hkVector4f m_rotation;
    hkVector4f m_scale;
    __forceinline hkQsTransformf& operator=(const hkQsTransformf& o) {
        m_translation = o.m_translation;
        m_rotation = o.m_rotation;
        m_scale = o.m_scale;
        return *this;
    }
};

struct hkaSkeletonMapperData {
    struct __declspec(align(16)) SimpleMapping {
        int16_t m_boneA;
        int16_t m_boneB;
        hkQsTransformf m_aFromBTransform;
    };
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkArrayBase<T>& copyFromArray_1418781f0(hkMemoryAllocator& alloc, const hkArrayBase<T>& a, hkTrait::TraitBool<true>);
};

template <>
hkArrayBase<hkaSkeletonMapperData::SimpleMapping>& hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::copyFromArray_1418781f0(hkMemoryAllocator& alloc, const hkArrayBase<hkaSkeletonMapperData::SimpleMapping>& a, hkTrait::TraitBool<true>) {
    int oldCap = getCapacity();
    if (oldCap < a.m_size) {
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, oldCap * static_cast<int>(sizeof(hkaSkeletonMapperData::SimpleMapping)));
        }
        int numBytes = a.m_size * static_cast<int>(sizeof(hkaSkeletonMapperData::SimpleMapping));
        m_data = static_cast<hkaSkeletonMapperData::SimpleMapping*>(alloc.bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / static_cast<int>(sizeof(hkaSkeletonMapperData::SimpleMapping));
    }
    int n = a.m_size;
    m_size = n;
    hkaSkeletonMapperData::SimpleMapping* dst = m_data;
    const hkaSkeletonMapperData::SimpleMapping* src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace f4m_1418781f0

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

// @f4 0x1418783a0
// hkArray<short,hkContainerHeapAllocator>::setSize   hkarray.h:349
namespace f4m_1418783b0 {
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

    // Resizes to n elements, filling new ones with a copy of fill.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1418783b0
    void setSize(int n, const T& fill)
    {
        this->_setSize(Allocator::get(this), n, fill);
    }
};

template void hkArray<short, hkContainerHeapAllocator>::setSize(int n, short const& fill);
}   // namespace f4m_1418783b0
