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
