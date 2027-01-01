#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <new>
#include <stdint.h>

// @f4 0x141747580
// hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >::countOnes   hkbitfield.inl:441
namespace f4m_141747590 {
struct hkContainerHeapAllocator;
template <typename T, typename A> class hkArray;
template <typename S> struct hkBitFieldStorage;

template <typename S> class hkBitFieldBase
{
public:
    static int countOnes(const unsigned int* words, int numBits);
};

extern const __m128i DAT_142dbc110;
extern const __m128i DAT_142dbc100;
extern const __m128i DAT_142dbc0f0;

// src: PC_PDB_2019 0x141747590
template <>
int hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > >::countOnes(const unsigned int* words, int numBits)
{
    int count = 0;
    unsigned int mask = ~(0xffffffffu << ((numBits - 1) & 31));
    mask = (mask << 1) | 1;
    int index = ((numBits + 31) >> 5) - 1;
    __int64 wideIndex = index;
    if (wideIndex >= 0)
    {
        const __m128i alternatingBits = DAT_142dbc110;
        const __m128i alternatingPairs = DAT_142dbc100;
        const __m128i lowNibbles = DAT_142dbc0f0;
        const __m128i zero = _mm_castps_si128(_mm_setzero_ps());
        do
        {
            __m128i wordBits = _mm_cvtsi32_si128(words[wideIndex] & mask);
            __m128i evenBits = _mm_and_si128(wordBits, alternatingBits);
            __m128i pairCounts = _mm_add_epi8(_mm_and_si128(_mm_srli_epi16(wordBits, 1), alternatingBits), evenBits);
            __m128i lowPairCounts = _mm_and_si128(pairCounts, alternatingPairs);
            __m128i nibbleCounts = _mm_add_epi8(_mm_and_si128(_mm_srli_epi16(pairCounts, 2), alternatingPairs), lowPairCounts);
            __m128i byteCounts = _mm_and_si128(_mm_add_epi8(_mm_srli_epi16(nibbleCounts, 4), nibbleCounts), lowNibbles);
            __m128i partialSums = _mm_sad_epu8(byteCounts, zero);
            count += _mm_cvtsi128_si32(_mm_add_epi32(_mm_shuffle_epi32(partialSums, 0x4e), partialSums));

            --wideIndex;
            mask = ~0u;
        } while (wideIndex >= 0);
    }
    return count;
}
}   // namespace f4m_141747590

// @f4 0x141747630
// hkbNode::createAndAccessNodeInfo   hkbnode.inl:74
namespace f4m_141747640 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkbNode;
class hkbBehaviorGraph;
struct hkbNodeChildInfo;

template <class T>
struct hkArray
{
    hkArray() throw() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkbNodeInfo
{
    hkbNodeInfo(hkbNode* nodeClone) throw()
    {
        m_nodeTemplate = 0;
        m_behavior = 0;
        m_rootwardmostParentClone = 0;
        m_parentClone = 0;
        m_nodeClone = nodeClone;
        m_index = -1;
        m_numParents = 0;
        m_countParents = 0;
        m_flags = 0;
    }

    void* operator new(size_t, void* p) throw() { return p; }

    hkbNode* m_nodeTemplate;
    hkbNode* m_nodeClone;
    hkbBehaviorGraph* m_behavior;
    hkbNode* m_rootwardmostParentClone;
    hkbNode* m_parentClone;
    hkArray<hkbNodeChildInfo> m_activeChildren;
    short m_index;
    unsigned char m_numParents;
    unsigned char m_countParents;
    signed char m_flags;
};

class hkbNode
{
public:
    char pad[0x48];
    hkbNodeInfo* m_nodeInfo;
    hkbNodeInfo& createAndAccessNodeInfo();
};

// src: PC_PDB_2019 0x141747640
hkbNodeInfo& hkbNode::createAndAccessNodeInfo()
{
    if (!m_nodeInfo)
    {
        void* mem = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkbNodeInfo));
        m_nodeInfo = mem ? new (mem) hkbNodeInfo(this) : 0;
    }
    return *m_nodeInfo;
}
}   // namespace f4m_141747640

// @f4 0x141747ba0
// hkbGeneratorPartitionInfo::hasSameNumBones   hkbgeneratorpartitioninfo.inl:76
namespace f4m_141747bb0 {
int __declspec(noalias) hkBitFieldBase_countOnes(__int64, int);

struct PartitionInfo
{
    unsigned int m_boneMask[8]; // +0x0
    unsigned int m_partitionMask; // +0x20
    short m_numBones; // +0x24
    short m_numMaxPartitions; // +0x26
};

bool hkbGeneratorPartitionInfo_hasSameNumBones(__int64 selfPtr, __int64 infoPtr, unsigned short numBonesInOutput)
{
    int count;
    if (((const PartitionInfo*)selfPtr)->m_numMaxPartitions > 0)
    {
        count = hkBitFieldBase_countOnes(selfPtr + 0x20, 0x20);
        if ((unsigned short)count != (unsigned short)((const PartitionInfo*)selfPtr)->m_numMaxPartitions)
            goto checkBones;
    }
    if (((const PartitionInfo*)infoPtr)->m_numMaxPartitions <= 0)
        goto returnTrue;
    count = hkBitFieldBase_countOnes(infoPtr + 0x20, 0x20);
    if ((unsigned short)count == (unsigned short)((const PartitionInfo*)infoPtr)->m_numMaxPartitions)
        goto returnTrue;
checkBones:
    if ((unsigned short)((const PartitionInfo*)selfPtr)->m_numBones != numBonesInOutput)
        return false;
returnTrue:
    return true;
}
}   // namespace f4m_141747bb0

// @f4 0x141747db0
// hkbGeneratorPartitionInfo::isAllPartitions   hkbgeneratorpartitioninfo.inl:71
namespace f4m_141747dc0 {
extern uint16_t hkBitFieldBase_countOnes(void* buffer, uint32_t size);

struct Record_141747dc0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t data[0x20];
    uint16_t checksum;
};

bool hkbGeneratorPartitionInfo_isAllPartitions(Record_141747dc0* record)
{
    uint16_t expected = *(uint16_t*)((uint8_t*)record + 0x26);
    if ((int16_t)expected > 0)
    {
        if (hkBitFieldBase_countOnes(record->data, 0x20) != expected)
            return false;
    }
    return true;
}
}   // namespace f4m_141747dc0
