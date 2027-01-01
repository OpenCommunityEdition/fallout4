#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <windows.h>
#include <cstdint>

// @f4 0x141986be0
// hkaMirroredSkeleton::hkaMirroredSkeleton   hkamirroredskeleton.cpp:20
namespace f4m_141986bf0 {
struct hkStringMapOperations {};

template <typename Ops, typename Alloc>
class hkCachedHashMap {
public:
    hkCachedHashMap(Ops ops) throw();
    char m_storage[24];
};

template <typename T>
struct hkaArrayView {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getSize() const { return m_size; }
    const T* begin() const { return m_data; }
};

class hkaSkeleton : public hkReferencedObject {
public:
    char m_name[8];
    hkaArrayView<short> m_parentIndices;
    hkaArrayView<char> m_bones;
    char m_pad[0x78 - 0x38 - 8 + 8];
    hkaArrayView<char> m_partitions;
};

class hkaMirroredSkeleton : public hkReferencedObject {
public:
    hkaMirroredSkeleton(const hkaSkeleton* skeleton) throw();

    short* m_bonePairMap;
    short* m_partitionPairMap;
    const hkaSkeleton* m_skeleton;
    const short* m_parentIndices;
    int m_numBones;
    hkQuaternionf* m_boneInvariants;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_annotationNameMap;
    const void* m_partitions;
    short m_numPartitions;
};

extern const hkQuaternionf DAT_143828650;

template <typename T>
static __forceinline T* hkAllocateChunk(int numElements)
{
    return (T*)hkMemoryRouter::alignedAlloc(hkMemoryRouter::getInstance().heap(), numElements * (int)sizeof(T), 16);
}

// src: PC_PDB_2019 0x141986bf0
hkaMirroredSkeleton::hkaMirroredSkeleton(const hkaSkeleton* skeleton) throw()
    : m_skeleton(skeleton),
      m_parentIndices(skeleton->m_parentIndices.begin()),
      m_annotationNameMap(hkStringMapOperations())
{
    m_numPartitions = (short)(signed char)skeleton->m_partitions.getSize();
    m_partitions = skeleton->m_partitions.begin();
    m_partitionPairMap = hkAllocateChunk<short>(m_numPartitions);
    for (signed char p = 0; p < m_numPartitions; p++)
        m_partitionPairMap[p] = p;

    int numBones = skeleton->m_bones.getSize();
    m_numBones = numBones;
    m_bonePairMap = hkAllocateChunk<short>(numBones);
    m_boneInvariants = hkAllocateChunk<hkQuaternionf>(m_numBones + 1);
    for (short i = 0; i < m_numBones; i++) {
        m_bonePairMap[i] = i;
        m_boneInvariants[i] = DAT_143828650;
    }
    m_boneInvariants[m_numBones] = DAT_143828650;
}
}   // namespace f4m_141986bf0

// @f4 0x141986d40
// hkaMirroredSkeleton::~hkaMirroredSkeleton   hkamirroredskeleton.cpp:51
namespace f4m_141986d50 {
extern uint8_t DAT_142c4a7c0[];
extern uint8_t DAT_142de1e68[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryRouter_alignedFree(uint64_t, uint64_t);
extern void hkCachedHashMap_dtor(uint64_t);

void hkaMirroredSkeleton_dtor(uint64_t *argument1)
{
  uint64_t value1;
  int64_t value2;

  value1 = argument1[3];
  *argument1 = reinterpret_cast<uint64_t>(DAT_142de1e68);
  value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkMemoryRouter_alignedFree((uint64_t)(*(uint64_t *)(value2 + 0x58)), (uint64_t)(value1));
  value1 = argument1[2];
  value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkMemoryRouter_alignedFree((uint64_t)(*(uint64_t *)(value2 + 0x58)), (uint64_t)(value1));
  value1 = argument1[7];
  value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkMemoryRouter_alignedFree((uint64_t)(*(uint64_t *)(value2 + 0x58)), (uint64_t)(value1));
  hkCachedHashMap_dtor((uint64_t)(argument1 + 8));
  *argument1 = reinterpret_cast<uint64_t>(DAT_142c4a7c0);
  return;
}
}   // namespace f4m_141986d50

// @f4 0x141986e10
// hkaMirroredSkeleton::mirrorExtractedMotion   hkamirroredskeleton.cpp:162
namespace f4m_141986e20 {
void hkaMirroredSkeleton_mirrorPairedBone(void*, void*, int, unsigned char);

void hkaMirroredSkeleton_mirrorExtractedMotion(void* apArg1, void* apArg2)
{
    hkaMirroredSkeleton_mirrorPairedBone(apArg1, apArg2, 0, 1);
}
}   // namespace f4m_141986e20

// @f4 0x141987270
// hkaMirroredSkeleton::setAllBoneInvariantsFromSymmetricPose   hkamirroredskeleton.cpp:377
namespace f4m_141987280 {
void* hkaPose_getSyncedPoseModelSpace(void* arg);
void hkaMirroredSkeleton_setAllBoneInvariantsFromSymmetricPose(void* self, void* a, float b, void* c);

void hkaMirroredSkeleton_setAllBoneInvariantsFromSymmetricPose_2(void* self, void* a, float b, void* c)
{
    void* result = hkaPose_getSyncedPoseModelSpace(c);
    hkaMirroredSkeleton_setAllBoneInvariantsFromSymmetricPose(self, a, b, *(void**)result);
}
}   // namespace f4m_141987280

// @f4 0x1419875d0
// hkaMirroredSkeleton::getBoneInvariant   hkamirroredskeleton.cpp:490
namespace f4m_1419875e0 {
struct Table_1419875e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* entries;
};

void* hkaMirroredSkeleton_getBoneInvariant(const Table_1419875e0* table, int index)
{
    return (uint8_t*)table->entries + (int64_t)(index + 1) * 16;
}
}   // namespace f4m_1419875e0

// @f4 0x1419875f0
// hkaMirroredSkeleton::setBoneInvariant   hkamirroredskeleton.cpp:482
namespace f4m_141987600 {
// addr: 0x141987600
// src: reasoned name

struct hkQuaternionf_141987600
{
    __m128 m_quad;
};

struct hkaMirroredSkeleton_141987600
{
    char m_padding[0x38];
    __m128* m_boneInvariants;
};

void hkaMirroredSkeleton_setBoneInvariant(hkaMirroredSkeleton_141987600* self, int bone, const hkQuaternionf_141987600* axis)
{
    self->m_boneInvariants[bone + 1] = axis->m_quad;
}
}   // namespace f4m_141987600

// @f4 0x141987610
// hkaMirroredSkeleton::setPartitionPairMap   hkamirroredskeleton.cpp:167
namespace f4m_141987620 {
struct Holder_141987620
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    void* target;     
};

void hkString_memCpy(void* target, int index, int count);

void hkaMirroredSkeleton_setPartitionPairMap(Holder_141987620* holder, int index, int count)
{
    return hkString_memCpy(holder->target, index, count + count);
}
}   // namespace f4m_141987620

// @f4 0x141987630
// hkaMirroredSkeleton::getPartitionPair   hkamirroredskeleton.cpp:174
namespace f4m_141987640 {
// src: PC_PDB_2019 0x141987640
unsigned int hkaMirroredSkeleton_getPartitionPair(void* self, short index) {
    if (index < 0) return 0xFFFFFFFF; unsigned short* table = *(unsigned short**)((char*)self + 0x18); return table[index];
}
}   // namespace f4m_141987640

// @f4 0x141987650
// hkaMirroredSkeleton::setBonePair   hkamirroredskeleton.cpp:223
namespace f4m_141987660 {
void hkaMirroredSkeleton_setBonePair(int64_t argument1,short argument2,short argument3)
{
  *(short *)(*(int64_t *)(argument1 + 0x10) + (int64_t)argument2 * 2) = argument3;
  *(short *)(*(int64_t *)(argument1 + 0x10) + (int64_t)argument3 * 2) = argument2;
  return;
}
}   // namespace f4m_141987660

// @f4 0x141987680
// hkaMirroredSkeleton::setBonePairMap   hkamirroredskeleton.cpp:249
namespace f4m_141987690 {
struct Holder_141987690
{
    uint64_t unk00;   
    uint64_t unk08;   
    void* ptr;        
};

void hkString_memCpy(void* ptr, int index, int count);

void hkaMirroredSkeleton_setBonePairMap(Holder_141987690* holder, int index, int count)
{
    hkString_memCpy(holder->ptr, index, count + count);
}
}   // namespace f4m_141987690

// @f4 0x1419876a0
// hkaMirroredSkeleton::getBonePair   hkamirroredskeleton.cpp:184
namespace f4m_1419876b0 {
// src: PC_PDB_2019 0x1419876b0
unsigned int hkaMirroredSkeleton_getBonePair(void* self, short index) {
    if (index < 0) return 0xFFFFFFFF;
    unsigned short* table = *(unsigned short**)((char*)self + 0x10);
    return table[index];
}
}   // namespace f4m_1419876b0

// @f4 0x1419876c0
// hkaMirroredSkeleton::setAnnotationPair   hkamirroredskeleton.cpp:230
namespace f4m_1419876d0 {
extern void hkCachedHashMap_insert(uint64_t, uint64_t, uint64_t);

void hkaMirroredSkeleton_setAnnotationPair(int64_t argument1,int64_t argument2,int64_t argument3)
{
  hkCachedHashMap_insert((uint64_t)(argument1 + 0x40), (uint64_t)(*(uint64_t *)(argument2 + 8) & 0xfffffffffffffffe), (uint64_t)(*(uint64_t *)(argument3 + 8) & 0xfffffffffffffffe));
  hkCachedHashMap_insert((uint64_t)(argument1 + 0x40), (uint64_t)(*(uint64_t *)(argument3 + 8) & 0xfffffffffffffffe), (uint64_t)(*(uint64_t *)(argument2 + 8) & 0xfffffffffffffffe));
  return;
}
}   // namespace f4m_1419876d0

// @f4 0x141987720
// hkaMirroredSkeleton::setAnnotationNamePair   hkamirroredskeleton.cpp:236
namespace f4m_141987730 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void hkCachedHashMap_insert(void*, void*, void*);

void hkaMirroredSkeleton_setAnnotationNamePair(Object* apArg1, void* apArg2, void* apArg3)
{
    hkCachedHashMap_insert(&apArg1->m40, apArg2, apArg3);
    hkCachedHashMap_insert(&apArg1->m40, apArg3, apArg2);
}
}   // namespace f4m_141987730

// @f4 0x141987770
// hkaMirroredSkeleton::getAnnotationNamePair   hkamirroredskeleton.cpp:207
namespace f4m_141987780 {
struct hkStringMapOperations;

template <class Operations, class Allocator>
class hkCachedHashMap
{
public:
    hkResult get(hkUlong key, hkUlong* value) const;

private:
    struct Pair;
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

class hkaSkeleton;

class hkaMirroredSkeleton : public hkReferencedObject
{
public:
    const char* getAnnotationNamePair(const char* name) const;

private:
    short* m_bonePairMap;
    short* m_partitionPairMap;
    const hkaSkeleton* m_skeleton;
    const short* m_boneParents;
    int m_numBones;
    hkQuaternionf* m_boneInvariants;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_annotationPairMap;
};

// src: PC_PDB_2019 0x141987780
const char* hkaMirroredSkeleton::getAnnotationNamePair(const char* name) const
{
    hkUlong pairedName;
    if (m_annotationPairMap.get(reinterpret_cast<hkUlong>(name), &pairedName) == HK_SUCCESS)
        return reinterpret_cast<const char*>(pairedName);
    return name;
}
}   // namespace f4m_141987780

// @f4 0x141987c20
// hkaMirroredSkeleton::getDataChunks   hkamirroredskeleton.cpp:509
namespace f4m_141987c30 {
class hkaAnimation {
public:
    struct DataChunk {
        void set(const void* data, unsigned int size) {
            m_data = reinterpret_cast<const unsigned char*>(data);
            m_size = size;
        }
        template <typename T>
        void setArray(const T* data, int count) {
            m_data = reinterpret_cast<const unsigned char*>(data);
            m_size = static_cast<unsigned int>(count * sizeof(T));
        }

        const unsigned char* m_data;
        unsigned int m_size;
    };
};

struct hkQuaternionf {
    uint8_t pad[16];
};

class hkaMirroredSkeleton {
public:
    void getDataChunks(hkaAnimation::DataChunk* dataOut) const;

    uint8_t base_pad[16];
    short* m_bonePairMap;
    short* m_partitionPairMap;
    const void* m_skeleton;
    const short* m_parentIndices;
    int m_numBones;
    hkQuaternionf* m_boneInvariants;
    uint8_t m_annotationNameMap[24];
    const uint8_t (*m_partitions)[16];
    short m_numPartitions;
};

int hkaMirroredSkeleton_numBones(const hkaMirroredSkeleton* self);

// src: PC_PDB_2019 0x141987c30
void hkaMirroredSkeleton::getDataChunks(hkaAnimation::DataChunk* dataOut) const {
    dataOut[0].set(this, sizeof(*this));
    dataOut[1].set(m_parentIndices, hkaMirroredSkeleton_numBones(this) * sizeof(short));
    dataOut[2].setArray(m_boneInvariants, hkaMirroredSkeleton_numBones(this) + 1);
    dataOut[3].set(m_bonePairMap, hkaMirroredSkeleton_numBones(this) * sizeof(short));
    dataOut[4].set(m_partitions, m_numPartitions * 16);
}
}   // namespace f4m_141987c30

// @f4 0x141988080
// hkaMirroredSkeleton::getBoneParent   hkamirroredskeleton.cpp:497
namespace f4m_141988090 {
// src: PC_PDB_2019 0x141988090

// A mirrored skeleton: the parent index of every bone is one table lookup.
class hkaMirroredSkeleton
{
public:
    uint8_t m_reserved[0x28];

private:
    const short* m_parentIndices;

    int getBoneParent(int bone) const;
};

// src: PC_PDB_2019 0x141988090
int hkaMirroredSkeleton::getBoneParent(int bone) const
{
    return m_parentIndices[bone];
}
}   // namespace f4m_141988090

// @f4 0x1419880a0
// hkaMirroredSkeleton::canonicalize   hkamirroredskeleton.cpp:463
namespace f4m_1419880b0 {
// Havok's g_vectorfConstants[HK_QUADREAL_1] (the table itself is not in the shared symbol map).
extern const hkQuadFloat32 DAT_143828480;

// src: PC_PDB_2019 (class name and member)
class hkaMirroredSkeleton : public hkReferencedObject {
private:
    void canonicalize(hkQuaternionf& qInOut, float tolerance, const hkQuaternionf* const cardinals, int n);
};

// src: PC_PDB_2019 0x1419880b0
void hkaMirroredSkeleton::canonicalize(hkQuaternionf& qInOut, float tolerance, const hkQuaternionf* const cardinals, int n)
{
    hkSimdFloat32 tol;
    tol.setFromFloat(tolerance);
    for (int i = 0; i < n; i++) {
        hkSimdFloat32 dot;
        dot.setAbs(cardinals[i].m_vec.dot<4>(qInOut.m_vec));
        if (dot.isGreaterEqual(hkSimdFloat32::convert(DAT_143828480) - tol)) {
            qInOut = cardinals[i];
            return;
        }
    }
}
}   // namespace f4m_1419880b0

// @f4 0x141988120
// hkaMirroredSkeleton::inplaceSwap   hkamirroredskeleton.cpp:140
namespace f4m_141988130 {
struct hkQsTransformf_141988130
{
    __m128 m10;
    __m128 m0;
    __m128 m20;
    hkQsTransformf_141988130& operator=(const hkQsTransformf_141988130& rhs_) { m10 = rhs_.m10; m0 = rhs_.m0; m20 = rhs_.m20; return *this; }
};

void hkaMirroredSkeleton_inplaceSwap(hkQsTransformf_141988130* qInOut, const short* bonePairMap, int numBones)
{
    if (numBones > 0)
    {
        int i = 0;
        do
        {
            int j = bonePairMap[i];
            if (j >= 0 && j < i)
            {
                hkQsTransformf_141988130 tmp = qInOut[i];
                qInOut[i] = qInOut[j];
                qInOut[j] = tmp;
            }
            ++i;
        } while (i < numBones);
    }
}
}   // namespace f4m_141988130

// @f4 0x1419881c0
// hkaMirroredSkeleton::numBones   hkamirroredskeleton.cpp:543
namespace f4m_1419881d0 {
// src: PC_PDB_2019 0x1419881d0  
struct hkaMirroredSkeleton_numBones
{
    uint8_t pad0[0x30];   // 0x00
    int value;                // 0x30
    int get() const;
};

int hkaMirroredSkeleton_numBones::get() const
{
    return value;
}
}   // namespace f4m_1419881d0

// @f4 0x1419881d0
// hkaAnimation::DataChunk::getPtr<hkaMirroredSkeleton>   hkaanimation.h:101
namespace f4m_1419881e0 {
// src: PC_PDB_2019 0x1419881e0  hkaMirroredSkeleton const* hkaAnimation::DataChunk::getPtr<hkaMirroredSkeleton>() const
struct hkaAnimation_DataChunk_getPtr
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* hkaAnimation_DataChunk_getPtr::getPtr() const
{
    return ptr;
}
}   // namespace f4m_1419881e0

// @f4 0x141988350
// hkaPose::hkaPose   hkapose.inl:231
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141988360 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    // Grows the buffer to exactly n elements if it is smaller.  src: reasoned
    HK_FORCE_INLINE void reserveExactly(int n)
    {
        if (getCapacity() < n) {
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n, sizeof(T));
        }
    }
    // Grows the buffer to at least n elements, doubling when it can.  src: reasoned
    HK_FORCE_INLINE void reserve(int n)
    {
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
    }
    // Resizes the array.  src: reasoned
    HK_FORCE_INLINE void setSize(int n)
    {
        reserve(n);
        m_size = n;
    }
    // Resizes the array and sets the new elements to fill.  src: reasoned
    HK_FORCE_INLINE void setSize(int n, const T& fill)
    {
        reserve(n);
        const int numNew = n - m_size;
        T* p = m_data + m_size;
        for (int i = 0; i < numNew; i++) {
            p[i] = fill;
        }
        m_size = n;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};
// A transform stored as translation, rotation and scale.  src: modding community (Buffout 4 PDB)
class hkQsTransformf {
public:
    __m128 m_translation;
    __m128 m_rotation;
    __m128 m_scale;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    long m_memSizeAndRefCount;
};
// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    const char* m_stringAndFlag;
};
class hkaBone;

// The bones and float slots of a character.  src: PC_PDB_2019 (class name, field names and types of 0x141988360)
class hkaSkeleton : public hkReferencedObject {
public:
    struct LocalFrameOnBone;
    struct Partition;

    hkStringPtr m_name;                                  // +10
    hkArray<short> m_parentIndices;                      // +18
    hkArray<hkaBone> m_bones;                            // +28
    hkArray<hkQsTransformf> m_referencePose;             // +38
    hkArray<float> m_referenceFloats;                    // +48
    hkArray<hkStringPtr> m_floatSlots;                   // +58
    hkArray<LocalFrameOnBone> m_localFrames;             // +68
    hkArray<Partition> m_partitions;                     // +78
};

// A pose of a skeleton, in local and model space.  src: PC_PDB_2019 (class name, field names and types of 0x141988360)
class hkaPose {
public:
    hkaPose(const hkaSkeleton* skeleton);

    const hkaSkeleton* m_skeleton;                 // +00
    hkArray<hkQsTransformf> m_localPose;           // +08
    hkArray<hkQsTransformf> m_modelPose;           // +18
    hkArray<unsigned int> m_boneFlags;             // +28
    hkBool m_modelInSync;                          // +38
    hkBool m_localInSync;                          // +39
    hkArray<float> m_floatSlotValues;              // +40
};

// Makes room for every bone and float slot of the skeleton; the float values start at zero.
// src: PC_PDB_2019 0x141988360
hkaPose::hkaPose(const hkaSkeleton* skeleton) : m_skeleton(skeleton), m_modelInSync(false), m_localInSync(false)
{
    const int numBones = m_skeleton->m_bones.getSize();
    const int numBonesRoundedUp = (numBones + 3) & ~3;
    m_modelPose.reserveExactly(numBonesRoundedUp);
    m_localPose.reserveExactly(numBonesRoundedUp);
    m_boneFlags.reserveExactly(numBonesRoundedUp);
    m_modelPose.setSize(numBones);
    m_localPose.setSize(numBones);
    m_boneFlags.setSize(numBones);

    const int numFloatSlots = m_skeleton->m_floatSlots.getSize();
    m_floatSlotValues.reserveExactly((numFloatSlots + 3) & ~3);
    m_floatSlotValues.setSize(numFloatSlots, 0.0f);
}
}   // namespace f4m_141988360
#pragma pop_macro("HK_FORCE_INLINE")
