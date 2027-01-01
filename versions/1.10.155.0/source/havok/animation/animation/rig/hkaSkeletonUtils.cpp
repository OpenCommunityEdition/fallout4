#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include <cstdint>

// @f4 0x1418852b0
// hkMath::quadReciprocal   hkssemathfuncs.inl:74
namespace f4m_1418852c0 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_1418852c0

// @f4 0x1418852d0
// hkMath::quadReciprocalSquareRoot   hkssemathfuncs.inl:104
namespace f4m_1418852e0 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_1418852e0

// @f4 0x141885300
// hkMath::countBitsSet   hkssemathfuncs.inl:2300
namespace f4m_141885310 {
extern "C" const volatile __m128i DAT_142dbc0f0;
extern "C" const volatile __m128i DAT_142dbc100;
extern "C" const volatile __m128i DAT_142dbc110;

int hkMath_countBitsSet(unsigned int value) {
    __m128i m55 = _mm_load_si128((const __m128i*)&DAT_142dbc110);
    __m128i m33 = _mm_load_si128((const __m128i*)&DAT_142dbc100);
    __m128i m0f = _mm_load_si128((const __m128i*)&DAT_142dbc0f0);
    __m128i x = _mm_cvtsi32_si128((int)value);
    __m128i y = x;
    x = _mm_and_si128(x, m55);
    y = _mm_srli_epi16(y, 1);
    y = _mm_and_si128(y, m55);
    y = _mm_add_epi8(y, x);
    x = y;
    y = _mm_and_si128(y, m33);
    x = _mm_srli_epi16(x, 2);
    x = _mm_and_si128(x, m33);
    x = _mm_add_epi8(x, y);
    __m128i z = x;
    z = _mm_srli_epi16(z, 4);
    z = _mm_add_epi8(z, x);
    z = _mm_and_si128(z, m0f);
    __m128i zero = _mm_setzero_si128();
    z = _mm_sad_epu8(z, zero);
    x = _mm_shuffle_epi32(z, 0x4e);
    x = _mm_add_epi32(x, z);
    return _mm_cvtsi128_si32(x);
}
}   // namespace f4m_141885310

// @f4 0x141885370
// hkMath::intInRange   hkmathfuncs.h:1021
namespace f4m_141885380 {
bool hkMath_intInRange(int value, int low, int high)
{
    return (low <= value) & (value < high);
}
}   // namespace f4m_141885380

// @f4 0x141885390
// hkaSkeletonUtils::transformLocalPoseToModelPose   hkaskeletonutils.cpp:49
namespace f4m_1418853a0 {
extern uint8_t hkQsTransformf_identityStorage_f[];
extern void hkaSkeletonUtils_transformLocalPoseToWorldPose(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkaSkeletonUtils_transformLocalPoseToModelPose(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  hkaSkeletonUtils_transformLocalPoseToWorldPose((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(hkQsTransformf_identityStorage_f), (uint64_t)(argument3), (uint64_t)(argument4));
  return;
}
}   // namespace f4m_1418853a0

// @f4 0x141885540
// hkaSkeletonUtils::transformModelPoseToLocalPose   hkaskeletonutils.cpp:67
namespace f4m_141885550 {
extern uint8_t hkQsTransformf_identityStorage_f[];
extern void hkaSkeletonUtils_transformWorldPoseToLocalPose(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkaSkeletonUtils_transformModelPoseToLocalPose(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  hkaSkeletonUtils_transformWorldPoseToLocalPose((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(hkQsTransformf_identityStorage_f), (uint64_t)(argument3), (uint64_t)(argument4));
  return;
}
}   // namespace f4m_141885550

// @f4 0x141886390
// hkaSkeletonUtils::enforceSkeletonConstraintsModelSpace   hkaskeletonutils.cpp:122
namespace f4m_1418863a0 {
// src: PC_PDB_2019 0x1418863a0
extern const hkQuadFloat32 DAT_143828570;

struct hkaBone {
    hkStringPtr m_name;
    hkBool m_lockTranslation;
    char m_pad[7];
};

class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<short, hkContainerHeapAllocator> m_parentIndices;
    hkArray<hkaBone, hkContainerHeapAllocator> m_bones;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_referencePose;
    hkArray<float, hkContainerHeapAllocator> m_referenceFloats;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_floatSlots;
    hkArray<void*, hkContainerHeapAllocator> m_localFrames;
    hkArray<void*, hkContainerHeapAllocator> m_partitions;
};

__forceinline void rotDir(hkVector4f& dst, hkQuaternionfParameter quat, hkVector4fParameter direction)
{
    hkSimdFloat32 qreal = quat.m_vec.getComponent<3>();
    hkSimdFloat32 q2minus1 = qreal * qreal - hkSimdFloat32::convert(DAT_143828570);
    hkVector4f ret;
    ret.setMul(direction, q2minus1);
    hkSimdFloat32 imagDotDir = quat.getImag().dot<3>(direction);
    ret.addMul(quat.getImag(), imagDotDir);
    hkVector4f imagCrossDir;
    imagCrossDir.setCross(quat.getImag(), direction);
    ret.addMul(imagCrossDir, qreal);
    dst.setAdd(ret, ret);
}

namespace hkaSkeletonUtils {
void enforceSkeletonConstraintsModelSpace(hkaSkeleton const& skeleton, hkQsTransformf* poseModelInOut)
{
    int count = skeleton.m_bones.getSize();
    for (int i = 0; i < count; ++i) {
        short parent = skeleton.m_parentIndices[i];
        if (skeleton.m_bones[i].m_lockTranslation) {
            const hkVector4f& refTrans = skeleton.m_referencePose[i].m_translation;
            if (parent != -1) {
                hkQsTransformf& boneTransform = poseModelInOut[i];
                const hkQsTransformf& parentTransform = poseModelInOut[parent];
                rotDir(boneTransform.m_translation, parentTransform.m_rotation, refTrans);
                boneTransform.m_translation.setAdd(boneTransform.m_translation, parentTransform.m_translation);
            } else {
                poseModelInOut[i].m_translation = refTrans;
            }
        }
    }
}
}
}   // namespace f4m_1418863a0

// @f4 0x141886500
// hkaSkeletonUtils::enforcePoseConstraintsModelSpace   hkaskeletonutils.cpp:149
namespace f4m_141886510 {
extern "C" {
extern const hkSimdFloat32 DAT_143828570;
}

struct hkaBone {
    hkStringPtr m_name;
    hkBool m_lockTranslation;
};

class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hkaSkeletonUtils {
public:
    static void enforcePoseConstraintsModelSpace(
        const hkaSkeleton& skeleton,
        const hkQsTransformf* constraintsLocal,
        hkQsTransformf* poseModelInOut);
};

// src: PC_PDB_2019 0x141886510
void hkaSkeletonUtils::enforcePoseConstraintsModelSpace(
    const hkaSkeleton& skeleton,
    const hkQsTransformf* constraintsLocal,
    hkQsTransformf* poseModelInOut)
{
    int numBones = skeleton.m_bones.getSize();
    for (int i = 0; i < numBones; ++i) {
        hkInt16 parent = skeleton.m_parentIndices[i];
        if (skeleton.m_bones[i].m_lockTranslation) {
            if (parent != -1) {
                const hkQsTransformf& parentTransform = poseModelInOut[parent];
                const hkQuaternionf& quat = parentTransform.m_rotation;
                const hkVector4f& direction = constraintsLocal[i].m_translation;

                hkSimdFloat32 qreal = quat.m_vec.getComponent<3>();
                hkSimdFloat32 q2minus1 = qreal * qreal - DAT_143828570;

                hkVector4f ret;
                ret.setMul(direction, q2minus1);

                hkSimdFloat32 imagDotDir = quat.getImag().dot<3>(direction);
                ret.addMul(quat.getImag(), imagDotDir);

                hkVector4f imagCrossDir;
                imagCrossDir.setCross(quat.getImag(), direction);
                ret.addMul(imagCrossDir, qreal);

                hkVector4f rotated;
                rotated.setAdd(ret, ret);
                poseModelInOut[i].m_translation.setAdd(parentTransform.m_translation, rotated);
            } else {
                poseModelInOut[i].m_translation = constraintsLocal[i].m_translation;
            }
        }
    }
}
}   // namespace f4m_141886510

// @f4 0x141886600
// hkaSkeletonUtils::findBoneWithName   hkaskeletonutils.cpp:294
namespace f4m_141886610 {
struct Table_141886610 {
    uint8_t unk00[0x28];
    uint64_t* entries;
    int32_t count;
};

int32_t hkString_strCasecmp(void* context, uint64_t key);

int32_t hkaSkeletonUtils_findBoneWithName(Table_141886610* table, void* context, int (*callback)(void*, uint64_t))
{
    int32_t count = table->count;
    int (*handler)(void*, uint64_t) = callback;
    if (handler == 0)
        handler = hkString_strCasecmp;

    uint16_t index = 0;
    if (count > 0)
    {
        do
        {
            uint64_t key = table->entries[(int16_t)index * 2] & 0xfffffffffffffffe;
            if (handler(context, key) == 0)
                return index;
            ++index;
        } while ((int32_t)(int16_t)index < count);
    }
    return -1;
}
}   // namespace f4m_141886610

// @f4 0x141886f30
// hkaSkeletonUtils::getAncestors   hkaskeletonutils.cpp:352
namespace f4m_141886f40 {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elemSize);
};

struct hkContainerHeapAllocator { };

template <typename T, typename A>
class hkArray
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    void pushBack(const T& t)
    {
        if (m_size == (m_capacityAndFlags & CAPACITY_MASK))
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, (int)sizeof(T));
        m_data[m_size] = t;
        ++m_size;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    short m_memSizeAndFlags;
    short m_referenceCount;
};

class hkaSkeleton : public hkReferencedObject
{
public:
    void* m_name;
    hkArray<short, hkContainerHeapAllocator> m_parentIndices;
};

class hkaSkeletonUtils
{
public:
    static void getAncestors(const hkaSkeleton& skeleton, short startBone, hkArray<short, hkContainerHeapAllocator>& bonesOut);
};

// src: PC_PDB_2019 0x141886f40
void hkaSkeletonUtils::getAncestors(const hkaSkeleton& skeleton, short startBone, hkArray<short, hkContainerHeapAllocator>& bonesOut)
{
    short parent = skeleton.m_parentIndices.m_data[startBone];
    while (parent != -1)
    {
        bonesOut.pushBack(parent);
        parent = skeleton.m_parentIndices.m_data[parent];
    }
}
}   // namespace f4m_141886f40

// @f4 0x141886fc0
// hkaSkeletonUtils::markDescendants   hkaskeletonutils.cpp:364
namespace f4m_141886fd0 {
// hkaSkeleton layout from the PC development build's symbols (m_name at 16,
// m_parentIndices at 24, m_bones at 40; hkArray's size at offset 8).
struct hkaBone
{
    hkStringPtr m_name;
    hkBool m_lockTranslation;
};

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hkaSkeletonUtils
{
public:
    static void markDescendants(const hkaSkeleton* skeleton, int startBone, bool* out, bool includeStart);
};

// src: PC_PDB_2019 0x141886fd0
void hkaSkeletonUtils::markDescendants(const hkaSkeleton* skeleton, int startBone, bool* out, bool includeStart)
{
    for (int i = 0; i < startBone; ++i)
        out[i] = false;

    out[startBone] = true;

    for (int i = startBone + 1; i < skeleton->m_bones.getSize(); ++i)
    {
        const hkInt16& parent = skeleton->m_parentIndices[i];
        out[i] = parent >= 0 && out[parent];
    }

    out[startBone] = includeStart;
}
}   // namespace f4m_141886fd0

// @f4 0x1418872b0
// hkaSkeletonUtils::getModelSpaceScale   hkaskeletonutils.cpp:534
namespace f4m_1418872c0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern __m128 DAT_143828480;

struct hkaSkeleton
{
    uint8_t unknown000[0x18];
    int16_t* parentIndices;
};

struct hkQsTransformf
{
    uint8_t unknown000[0x20];
    __m128 scale;
};

struct hkVector4f
{
    __m128 value;
};

void hkaSkeletonUtils_getModelSpaceScale(hkaSkeleton const& skeleton, hkQsTransformf const* transforms, int boneIndex, hkVector4f& result)
{
    __m128 scale = DAT_143828480;
    if (boneIndex != -1)
    {
        int16_t const* parents = skeleton.parentIndices;
        int current = boneIndex;
        do
        {
            int parent = parents[current];
            scale = _mm_mul_ps(scale, transforms[current].scale);
            current = parent;
        } while (current != -1);
    }
    result.value = scale;
}
}   // namespace f4m_1418872c0

// @f4 0x141887d30
// hkBitFieldImpl::inplaceBitwiseOp<hkBitFieldInplaceStorage<8>,hkBitFieldInplaceStorage<8>,unsigned int (__cdecl*)(unsigned int,unsigned int)>   hkbitfield.inl:209
namespace f4m_141887d40 {
struct BitFieldWords {
    unsigned int* m_words;  // 00 (the word array)
    int m_numWords;         // 08
};

// src: PC_PDB_2019 0x141887d40 (hkBitFieldImpl::inplaceBitwiseOp<...>)
// ret = op(ret, a) word by word, from the last word down.
void hkBitFieldImpl_inplaceBitwiseOp(BitFieldWords* ret, const BitFieldWords* a, unsigned int (*op)(unsigned int, unsigned int))
{
    int i = a->m_numWords;
    unsigned int* retWords = ret->m_words;
    const unsigned int* aWords = a->m_words;
    while (i--) {
        retWords[i] = op(retWords[i], aWords[i]);
    }
}
}   // namespace f4m_141887d40

// @f4 0x141887e20
// hkAllocateStack<hkBool>   hkmemoryrouter.h:372
namespace f4m_141887e30 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_141887e30 {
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
    hkLifoAllocator_141887e30* stack = (hkLifoAllocator_141887e30*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(count);
}
}   // namespace f4m_141887e30

// @f4 0x141887e70
// hkDeallocateStack<hkBool>   hkmemoryrouter.h:385
namespace f4m_141887e80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct hkBool {
    char m_bool;
};

struct hkLifoAllocatorState {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

void hkLifoAllocator_slowBlockFree(hkLifoAllocatorState* allocator, void* p, int numBytes);

// src: PC_PDB_2019 0x141887e80
void hkDeallocateStack_f(hkBool* ptr, int n)
{
    int numBytes = (n + 127) & ~127;
    hkLifoAllocatorState* lifo = static_cast<hkLifoAllocatorState*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int alignedBytes = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && reinterpret_cast<char*>(ptr) + alignedBytes == lifo->m_cur && lifo->m_firstNonLifoEnd != ptr) {
        lifo->m_cur = ptr;
    } else {
        hkLifoAllocator_slowBlockFree(lifo, ptr, alignedBytes);
    }
}
}   // namespace f4m_141887e80

// @f4 0x141888030
// hkBitFieldInplaceStorage<8>::hkBitFieldInplaceStorage<8>   hkbitfield.h:211
namespace f4m_141888040 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
    unsigned char m10; // +0x10
    uint8_t pad11[0x1f];
    int m30; // +0x30
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserve(void*, void*, Object*, int, int);

Object* hkBitFieldInplaceStorage_ctor(Object* apArg1, void* apArg2, int apArg3)
{
    int tmp;
    apArg1->mc = 0x80000008;
    apArg1->m0 = &apArg1->m10;
    apArg1->m8 = (apArg3 + 0x1f) >> 5;
    (&apArg1->m30)[0] = apArg3;
    if (((int)(apArg1->mc & 0x3fffffff)) < ((apArg3 + 0x1f) >> 5))
    {
        hkArrayUtil_reserve(&tmp, hkContainerHeapAllocator_s_alloc, apArg1, (((apArg3 + 0x1f) >> 5) < ((int)((apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff))) ? (apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff) : (apArg3 + 0x1f) >> 5), 4);
    }
    apArg1->m8 = (apArg3 + 0x1f) >> 5;
    return apArg1;
}
}   // namespace f4m_141888040

// @f4 0x1418880b0
// hkBitFieldStorage<hkInplaceArray<unsigned int,8,hkContainerHeapAllocator> >::hkBitFieldStorage<hkInplaceArray<unsigned int,8,hkContainerHeapAllocator> >   hkbitfield.h:61
namespace f4m_1418880c0 {
struct hkResult { hkResult() {} int res; };
class hkMemoryAllocator;
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& alloc, void* arr, int n, int elemSize); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkInplaceUintArray8
{
    uint32_t* m_data;
    int m_size;
    uint32_t m_capacityAndFlags;
    uint32_t m_storage[8];

    hkInplaceUintArray8() : m_data(m_storage), m_size(0), m_capacityAndFlags(0x80000008) {}

    void reserve(int n)
    {
        int capacity = m_capacityAndFlags & 0x3fffffff;
        if (capacity < n)
        {
            int grown = capacity * 2;
            if (n < grown)
                n = grown;
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, n, 4);
        }
    }
    void setSize(int n)
    {
        reserve(n);
        m_size = n;
    }
};

struct hkBitFieldStorage
{
    hkInplaceUintArray8 m_words;
    int m_numBits;

    hkBitFieldStorage(int startBit, int numBits);
};

// src: PC_PDB_2019 0x1418880c0
hkBitFieldStorage::hkBitFieldStorage(int startBit, int numBits)
{
    int numWords = (numBits + 31) >> 5;
    m_words.m_size = numWords;
    m_numBits = numBits;
    m_words.reserve(numWords);
    m_words.m_size = numWords;
}
}   // namespace f4m_1418880c0

// @f4 0x141888150
// hkInplaceBitField<256>::hkInplaceBitField<256>   hkbitfield.h:552
namespace f4m_141888160 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
    unsigned char m10; // +0x10
    uint8_t pad11[0x1f];
    int m30; // +0x30
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkArrayUtil_reserve(void*, void*, Object*, int, int);

Object* hkInplaceBitField_ctor(Object* apArg1)
{
    __int64 tmp;
    apArg1->m8 = 8;
    apArg1->mc = 0x80000008;
    (&apArg1->m0)[0] = (Object2*)&apArg1->m10;
    apArg1->m30 = 0x100;
    if (((int)((&apArg1->mc)[0] & 0x3fffffff)) < 8)
    {
        hkArrayUtil_reserve(&tmp, hkContainerHeapAllocator_s_alloc, apArg1, (((int)((apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff))) > 8 ? (apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff) : 8), 4);
    }
    apArg1->m8 = 8;
    Object2* value2 = (&apArg1->m0)[0];
    (&apArg1->m0->m0)[0] = 0;
    value2->m8 = 0;
    value2->m10 = 0;
    value2->m18 = 0;
    return apArg1;
}
}   // namespace f4m_141888160

// @f4 0x1418881e0
// hkLocalArray<hkBool>::hkLocalArray<hkBool>   hklocalarray.h:35
namespace f4m_1418881f0 {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);

struct hkLifoAllocator_1418881f0 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkLocalArray_1418881f0 {
    uint8_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    uint8_t* m_localMemory;
    int32_t m_initialCapacity;

    hkLocalArray_1418881f0(int32_t capacity);
};

// Constructs a Havok LIFO-backed local array with the requested initial capacity.
// src: PC_PDB_2019 0x1418881f0
hkLocalArray_1418881f0::hkLocalArray_1418881f0(int32_t capacity)
    : m_data(nullptr)
    , m_size(0)
    , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
    , m_initialCapacity(capacity)
{
    uint8_t* mem = nullptr;
    if (capacity != 0) {
        hkLifoAllocator_1418881f0* lifo = static_cast<hkLifoAllocator_1418881f0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(uint8_t))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<uint8_t*>(cur);
        } else {
            mem = static_cast<uint8_t*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
    }
    m_data = mem;
    m_localMemory = mem;
    m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1418881f0

// @f4 0x141888260
// hkArray<hkBool,hkContainerHeapAllocator>::~hkArray<hkBool,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141888270 {
// addr: 0x141888270
// src: reasoned buffer release with allocator free

class Allocator_141888270 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_141888270 hkContainerHeapAllocator_s_alloc;

struct ByteBuffer_141888270 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArray_dtor(ByteBuffer_141888270* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_141888270* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141888270

// @f4 0x1418882d0
// hkBitFieldBase<hkBitFieldInplaceStorage<8> >::~hkBitFieldBase<hkBitFieldInplaceStorage<8> >   hkbitfield.inl:69
namespace f4m_1418882e0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkBitFieldBase_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1418882e0

// @f4 0x141888330
// hkBitFieldInplaceStorage<8>::~hkBitFieldInplaceStorage<8>
namespace f4m_141888340 {
// src: PC_PDB_2019 0x140060630 (twin 0x141888340)

struct hkMemoryAllocator_141888340 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141888340 {
    uint32_t f;
};

template <typename T>
struct hkArray_141888340 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141888340*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141888340<Elem_141888340>;
}   // namespace f4m_141888340

// @f4 0x141888390
// hkBitFieldStorage<hkInplaceArray<unsigned int,8,hkContainerHeapAllocator> >::~hkBitFieldStorage<hkInplaceArray<unsigned int,8,hkContainerHeapAllocator> >
namespace f4m_1418883a0 {
struct hkContainerHeapAllocator
{
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <typename T, int N, typename Allocator>
class hkInplaceArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T m_inlineStorage[N];
};

template <typename Storage>
class hkBitFieldStorage
{
public:
    Storage m_words;
    int m_numBits;

    ~hkBitFieldStorage();
};

// src: PC_PDB_2019 0x1418883a0
template <>
hkBitFieldStorage<hkInplaceArray<unsigned int, 8, hkContainerHeapAllocator> >::~hkBitFieldStorage()
{
    m_words.m_size = 0;
    if (m_words.m_capacityAndFlags >= 0)
    {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(m_words.m_data, static_cast<int>((m_words.m_capacityAndFlags & 0x3fffffff) * 4));
    }
    m_words.m_data = nullptr;
    m_words.m_capacityAndFlags = static_cast<int>(0x80000000u);
}
}   // namespace f4m_1418883a0

// @f4 0x1418883f0
// hkInplaceArray<unsigned int,8,hkContainerHeapAllocator>::~hkInplaceArray<unsigned int,8,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_141888400 {
// src: PC_PDB_2019 0x140060630 (twin 0x141888400)

struct hkMemoryAllocator_141888400 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141888400 {
    uint32_t f;
};

template <typename T>
struct hkArray_141888400 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141888400*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141888400<Elem_141888400>;
}   // namespace f4m_141888400

// @f4 0x141888450
// hkInplaceBitField<256>::~hkInplaceBitField<256>
namespace f4m_141888460 {
// src: PC_PDB_2019 0x140060630 (twin 0x141888460)

struct hkMemoryAllocator_141888460 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141888460 {
    uint32_t f;
};

template <typename T>
struct hkArray_141888460 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141888460*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141888460<Elem_141888460>;
}   // namespace f4m_141888460

// @f4 0x141888560
// hkBitFieldBase<hkBitFieldInplaceStorage<8> >::operator=
namespace f4m_141888570 {
void hkBitFieldStorage_op_assign(void*);

void* hkBitFieldBase_op_assign(void* apArg1)
{
    hkBitFieldStorage_op_assign(apArg1);
    return apArg1;
}
}   // namespace f4m_141888570

// @f4 0x141888580
// hkBitFieldInplaceStorage<8>::operator=
namespace f4m_141888590 {
void hkBitFieldStorage_op_assign(void*);

void* hkBitFieldInplaceStorage_op_assign(void* apArg1)
{
    hkBitFieldStorage_op_assign(apArg1);
    return apArg1;
}
}   // namespace f4m_141888590

// @f4 0x1418885a0
// hkBitFieldStorage<hkInplaceArray<unsigned int,8,hkContainerHeapAllocator> >::operator=
namespace f4m_1418885b0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);         // 0x18
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void reserveExactly(int n)
    {
        if (!(m_capacityAndFlags & DONT_DEALLOCATE_FLAG))
            Allocator::get().bufFree(m_data, getCapacity() * (int)sizeof(T));
        int numBytes = n * (int)sizeof(T);
        m_data = (T*)Allocator::get().bufAlloc(numBytes);
        m_capacityAndFlags = numBytes / (int)sizeof(T);
    }

    hkArray& operator=(const hkArray& a)
    {
        const int n = a.m_size;
        if (getCapacity() < n)
            reserveExactly(n);
        m_size = n;
        const T* src = a.m_data;
        T* dst = m_data;
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
        return *this;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, int N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

template <typename Storage>
struct hkBitFieldStorage
{
    hkBitFieldStorage& operator=(const hkBitFieldStorage& that);

    Storage m_words;
    int m_numBits;
};

// src: PC_PDB_2019 0x1418885b0
template <>
hkBitFieldStorage<hkInplaceArray<unsigned int, 8, hkContainerHeapAllocator> >&
hkBitFieldStorage<hkInplaceArray<unsigned int, 8, hkContainerHeapAllocator> >::operator=(const hkBitFieldStorage& that)
{
    if ((m_words.m_capacityAndFlags & 0x3FFFFFFF) < that.m_words.m_size)
    {
        if (m_words.m_capacityAndFlags >= 0)
            hkContainerHeapAllocator::get().bufFree(m_words.m_data, (m_words.m_capacityAndFlags & 0x3FFFFFFF) * 4);
        int numBytes = that.m_words.m_size * 4;
        m_words.m_data = (unsigned int*)hkContainerHeapAllocator::get().bufAlloc(numBytes);
        m_words.m_capacityAndFlags = numBytes / 4;
    }
    int n = that.m_words.m_size;
    m_words.m_size = n;
    unsigned int* dst = m_words.m_data;
    const unsigned int* src = that.m_words.m_data;
    for (int i = 0; i < n; i++)
        dst[i] = src[i];
    m_numBits = that.m_numBits;
    return *this;
}
}   // namespace f4m_1418885b0

// @f4 0x141888660
// hkInplaceArray<unsigned int,8,hkContainerHeapAllocator>::operator=   hkarray.inl:648
namespace f4m_141888670 {
class Object_141884eb0;

class Allocator_141888670 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int32_t* sizeInBytes);
    virtual void unk20(void* block, int32_t sizeInBytes);
};

struct Object_141888670 {
    uint32_t* data;    
    int32_t size;      
    int32_t capacity;  
};

extern Object_141884eb0 hkContainerHeapAllocator_s_alloc;

static inline Allocator_141888670* GlobalAllocator_141888670()
{
    return reinterpret_cast<Allocator_141888670*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

Object_141888670* hkInplaceArray_op_assign(Object_141888670* destination, const Object_141888670* source)
{
    int32_t capacity = destination->capacity;
    int32_t decoded = capacity & 0x3fffffff;
    if (decoded < source->size)
    {
        if (capacity >= 0)
            GlobalAllocator_141888670()->unk20(destination->data, decoded * 4);
        int32_t sizeInBytes = source->size * 4;
        destination->data = (uint32_t*)GlobalAllocator_141888670()->unk18(&sizeInBytes);
        destination->capacity = sizeInBytes / 4;
    }
    int32_t count = source->size;
    uint32_t* dst = destination->data;
    destination->size = count;
    const uint32_t* src = source->data;
    for (int32_t index = 0; index < count; ++index)
        dst[index] = src[index];
    return destination;
}
}   // namespace f4m_141888670

// @f4 0x141888710
// hkInplaceBitField<256>::operator=
namespace f4m_141888720 {
void hkBitFieldStorage_op_assign(void*);

void* hkInplaceBitField_op_assign(void* apArg1)
{
    hkBitFieldStorage_op_assign(apArg1);
    return apArg1;
}
}   // namespace f4m_141888720

// @f4 0x141888740
// hkArrayBase<hkBool>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141888750 {
// src: PC_PDB_2019 0x141888750
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct FlagByte_141888750
{
	char m_pad[1];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<FlagByte_141888750>;
}   // namespace f4m_141888750

// @f4 0x1418887a0
// hkArrayBase<hkBool>::_reserve   hkarray.inl:76
namespace f4m_1418887b0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1418887b0 {
    uint8_t unk00[1];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418887b0
template <>
hkResult hkArrayBase<Elem_1418887b0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1418887b0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1418887b0

// @f4 0x1418887f0
// hkArrayBase<hkQsTransformf>::_reserve   hkarray.inl:76
namespace f4m_141888800 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141888800 {
    uint8_t unk00[48];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141888800
template <>
hkResult hkArrayBase<Elem_141888800>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141888800)));
    }
    return hkResult(0);
}
}   // namespace f4m_141888800

// @f4 0x141888840
// hkArrayBase<short>::_setSize   hkarray.inl:310
namespace f4m_141888850 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141888850 {
    uint8_t unk00[2];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141888850
template <>
void hkArrayBase<Elem_141888850>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141888850)));
    }
    m_size = n;
}
}   // namespace f4m_141888850

// @f4 0x1418888a0
// hkArrayBase<hkBool>::_setSize   hkarray.inl:319
namespace f4m_1418888b0 {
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

class hkBool
{
public:
    char unk00;
};

// src: PC_PDB_2019 0x1418888b0
template <>
void hkArrayBase<hkBool>::_setSize(hkMemoryAllocator& alloc, int n, hkBool const& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(hkBool)));
    }
    hkArrayUtil::destruct<hkBool>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<hkBool>(m_data + m_size, n - m_size, fill);
    m_size = n;
}
}   // namespace f4m_1418888b0

// @f4 0x141888930
// hkArrayBase<hkQsTransformf>::_setSize   hkarray.inl:310
namespace f4m_141888940 {
struct hkResult {
    int m_enum;
    hkResult() {}
    hkResult(int e) : m_enum(e) {}
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

class hkQsTransformf {
    float m_data[12];
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141888940
template <typename T>
void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & CAPACITY_MASK;
    if (cap < n) {
        int cap2 = 2 * cap;
        int req = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, req, static_cast<int>(sizeof(T)));
    }
    m_size = n;
}

template void hkArrayBase<hkQsTransformf>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_141888940

// @f4 0x1418889f0
// hkBitFieldBase<hkBitFieldInplaceStorage<8> >::assignAll   hkbitfield.inl:76
namespace f4m_141888a00 {
struct BitField
{
    uint32_t* words;
    uint32_t wordCount;
};

void hkBitFieldBase_assignAll(BitField* field, int bitVal)
{
    uint32_t* dest = field->words;
    uint32_t last = field->wordCount;
    --last;
    if ((int)last >= 0)
        for (uint32_t i = 0; i <= last; ++i)
            dest[i] = (uint32_t)-bitVal;
}
}   // namespace f4m_141888a00

// @f4 0x141888a10
// hkBitFieldBase<hkBitFieldInplaceStorage<8> >::assignRange   hkbitfield.inl:96
namespace f4m_141888a20 {
typedef uint32_t hkUint32;

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, unsigned N, typename Allocator = hkContainerHeapAllocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

namespace hkString
{
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void memSet4(void* dst, const int value, int numWords)
    {
        hkUint32* dst32 = reinterpret_cast<hkUint32*>(dst);
        for (int i = numWords - 1; i >= 0; --i)
            *(dst32++) = value;
    }
}

template<unsigned NUM_WORDS>
struct hkBitFieldInplaceStorage
{
    hkInplaceArray<hkUint32, NUM_WORDS> m_words;
    int m_numBits;
};

template<typename STORAGE>
class hkBitFieldBase
{
public:
    void assignRange(int startBit, int numBits, int bitVal);

    STORAGE m_storage;
};

// Sets bits [startBit, startBit + numBits) to bitVal (0 or 1).
// src: PC_PDB_2019 0x141888a20
template<typename STORAGE>
void hkBitFieldBase<STORAGE>::assignRange(int startBit, int numBits, int bitVal)
{
    const int endBit = startBit + numBits;
    const int startWord = startBit >> 5;
    const int endWord = endBit >> 5;
    const hkUint32 startMask = 0xffffffff << (startBit & 31);
    const hkUint32 endMask = ~(0xffffffff << (endBit & 31));
    const hkUint32 fillValue = hkUint32(-bitVal);
    hkUint32* words = m_storage.m_words.m_data;

    if (startWord != endWord)
    {
        words[startWord] = (words[startWord] & ~startMask) | (fillValue & startMask);
        if (endMask)
            words[endWord] = (words[endWord] & ~endMask) | (fillValue & endMask);
        hkString::memSet4(&words[startWord + 1], fillValue, endWord - startWord - 1);
    }
    else
    {
        const hkUint32 mask = startMask & endMask;
        if (mask)
            words[startWord] = (words[startWord] & ~mask) | (fillValue & mask);
    }
}

template void hkBitFieldBase<hkBitFieldInplaceStorage<8> >::assignRange(int startBit, int numBits, int bitVal);
}   // namespace f4m_141888a20

// @f4 0x141888c80
// hkArray<hkBool,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141888c90 {
// addr: 0x141888c90
// src: reasoned from disassembly

class Allocator_141888c90 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_141888c90 hkContainerHeapAllocator_s_alloc;

struct ByteBuffer_141888c90 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArray_clearAndDeallocate(ByteBuffer_141888c90* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_141888c90* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141888c90

// @f4 0x141888d80
// hkArray<short,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141888d90 {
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
    void setSize(int size);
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

// src: PC_PDB_2019 0x141888d90
template <>
void hkArray<short, hkContainerHeapAllocator>::setSize(int size) {
    reserve(size);
    m_size = size;
}
}   // namespace f4m_141888d90

// @f4 0x141888de0
// hkArray<hkBool,hkContainerHeapAllocator>::setSize   hkarray.h:349
namespace f4m_141888df0 {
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

class hkBool
{
public:
    char m_bool;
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
    // src: PC_PDB_2019 0x141888df0
    void setSize(int n, const T& fill)
    {
        this->_setSize(Allocator::get(this), n, fill);
    }
};

template void hkArray<hkBool, hkContainerHeapAllocator>::setSize(int n, hkBool const& fill);
}   // namespace f4m_141888df0

// @f4 0x141888e70
// hkArray<hkQsTransformf,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_141888e80 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141888e80 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_141888e80 {
    uint8_t unk00[48];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141888e80
template <>
void hkArray<Elem_141888e80, Alloc_141888e80>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141888e80::get(), this, newCap, static_cast<int>(sizeof(Elem_141888e80)));
    }
    m_size = n;
}
}   // namespace f4m_141888e80
