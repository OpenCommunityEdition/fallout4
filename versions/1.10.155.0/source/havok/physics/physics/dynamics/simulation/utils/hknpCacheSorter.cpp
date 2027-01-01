#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include <cstdint>

// @f4 0x1418ed630
// hknpCollisionCacheSorter::mergeCacheRanges   hknpcachesorter.cpp:307
namespace f4m_1418ed640 {
class hkThreadLocalBlockStreamAllocator;

class hkBlockStreamBase
{
public:
    class Stream;

    struct Block
    {
        unsigned char m_header[32];
        unsigned char m_data[4064];
    };

    class Range
    {
    public:
        Block* m_startBlock;
        unsigned short m_startByteOffset;
        unsigned short m_startBlockCount;
        int m_count;
    };

    class Reader
    {
    public:
        void setToRange(const Range* range);

        const void* advance(int size)
        {
            if (--m_remaining > 0)
            {
                const unsigned char* next = reinterpret_cast<const unsigned char*>(
                    static_cast<ptrdiff_t>(size) + reinterpret_cast<ptrdiff_t>(m_current));
                m_current = next;
                return next;
            }
            return advanceToNewBlock();
        }

        const Block* m_block;
        const unsigned char* m_current;
        int m_remainingInRange;
        int m_remaining;

    protected:
        const void* advanceToNewBlock();
    };

    class Writer
    {
    public:
        Writer() : m_stream(0) {}
        void setToEndOfStream(hkThreadLocalBlockStreamAllocator* allocator, Stream* stream);
        void finalize();

        void* reserve(int size)
        {
            if (m_offset + size <= sizeofData)
                return m_block->m_data + m_offset;
            return allocateAndAccessNewBlock();
        }

        void advance(int size)
        {
            m_offset += size;
            ++m_count;
        }

    protected:
        void* allocateAndAccessNewBlock();

    private:
        enum { sizeofData = 4064 };
        Stream* m_stream;
        Block* m_block;
        int m_offset;
        int m_count;
        hkThreadLocalBlockStreamAllocator* m_allocator;
    };
};

class hkBlockStreamBase::Stream {};
class hknpCollisionCacheStream : public hkBlockStreamBase::Stream {};

class hknpSimulationThreadContext
{
public:
    unsigned char m_context[0x278];
    hkThreadLocalBlockStreamAllocator* m_blockAllocator;
};

template <class T>
class hknpGrid
{
public:
    T* m_entries;
    int m_size;
};

struct CollisionCacheHeader
{
    unsigned int m_bodyIdA;
    unsigned int m_bodyIdB;
    unsigned char m_type;
    unsigned char m_sizeInQuads;
};

class hknpCollisionCacheSorter
{
public:
    static void mergeCacheRanges(const hknpSimulationThreadContext& context,
        hknpGrid<hkBlockStreamBase::Range>& ranges, hknpCollisionCacheStream& stream);
};

static void copyCacheQuads(void* destination, const void* source, int count)
{
    const __m128* input = static_cast<const __m128*>(source);
    __m128* output = static_cast<__m128*>(destination);
    do
    {
        *output++ = *input++;
    } while (--count > 0);
}

// src: PC_PDB_2019 0x1418ed640
void hknpCollisionCacheSorter::mergeCacheRanges(const hknpSimulationThreadContext& context,
    hknpGrid<hkBlockStreamBase::Range>& ranges, hknpCollisionCacheStream& stream)
{
    hkBlockStreamBase::Writer writer;
    writer.setToEndOfStream(context.m_blockAllocator, &stream);
    for (int i = 0; i < ranges.m_size; ++i)
    {
        const hkBlockStreamBase::Range& range = ranges.m_entries[i];
        if (range.m_count == 0)
            continue;

        hkBlockStreamBase::Reader reader;
        reader.setToRange(&range);
        const CollisionCacheHeader* cache = reinterpret_cast<const CollisionCacheHeader*>(reader.m_current);
        while (cache)
        {
            const int size = cache->m_sizeInQuads << 4;
            void* destination = writer.reserve(size);
            copyCacheQuads(destination, cache, size >> 4);
            writer.advance(size);
            cache = static_cast<const CollisionCacheHeader*>(reader.advance(cache->m_sizeInQuads << 4));
        }
    }
    writer.finalize();
}
}   // namespace f4m_1418ed640

// @f4 0x1418edc30
// hknpCacheSorter_sortCachesByLinkAndBodyId   hknpcachesorter.cpp:67
namespace f4m_1418edc40 {
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
struct hknpBodyIdPair {
  hknpBodyId m_bodyA, m_bodyB;
};
struct CacheInfo {
  int m_linkIndex;
  hknpBodyIdPair m_bodyPair;
  const void *m_data;
  struct CompareLinks {};
  struct CompareBodyIds {};
};
extern void hkAlgorithm_quickSortRecursive(CacheInfo *, int, int, CacheInfo::CompareLinks);
extern void hkAlgorithm_quickSortRecursive_2(CacheInfo *, int, int, CacheInfo::CompareBodyIds);

namespace hkAlgorithm {
template <class Compare>
inline void quickSort(CacheInfo *data, int count, Compare comp);
template <>
inline void quickSort(CacheInfo *data, int count,
                      CacheInfo::CompareLinks comp) {
  if (count > 1)
    hkAlgorithm_quickSortRecursive(data, 0, count - 1, comp);
}
template <>
inline void quickSort(CacheInfo *data, int count,
                      CacheInfo::CompareBodyIds comp) {
  if (count > 1)
    hkAlgorithm_quickSortRecursive_2(data, 0, count - 1, comp);
}

} // namespace hkAlgorithm

// src: PC_PDB_2019 0x1418edc40
void hknpCacheSorter_sortCachesByLinkAndBodyId(CacheInfo *__restrict data,
                                               int numData, int maxKey) {
  if (numData < 50) {
    hkAlgorithm::quickSort(data, numData, CacheInfo::CompareLinks());
    return;
  }
  int *offsets = hkAllocateStack<int>(maxKey);
  CacheInfo *__restrict temp = hkAllocateStack<CacheInfo>(numData);
  for (int i = 0; i < maxKey; ++i)
    offsets[i] = 0;
  for (int i = 0; i < numData; ++i) {
    ++offsets[data[i].m_linkIndex];
    temp[i] = data[i];
  }
  int total = 0;
  for (int i = 0; i < maxKey; ++i) {
    int count = offsets[i];
    offsets[i] = total;
    total += count;
  }
  for (int i = 0; i < numData; ++i)
    data[offsets[temp[i].m_linkIndex]++] = temp[i];
  int start = 0;
  for (int i = 0; i < maxKey; ++i) {
    int end = offsets[i];
    int n = end - start;
    if (n)
      hkAlgorithm::quickSort(data + start, n, CacheInfo::CompareBodyIds());
    start = end;
  }
  hkDeallocateStack(temp, numData);
  hkDeallocateStack(offsets, maxKey);
}
}   // namespace f4m_1418edc40

// @f4 0x1418edec0
// hknpCacheSorter_sortAndCopyDeactivatedCaches   hknpcachesorter.cpp:399
namespace f4m_1418eded0 {
class hkThreadLocalBlockStreamAllocator;
class hknpModifierSharedData;
struct hknpCollisionCache;

// src: PC_PDB_2019 callee symbols
class hkBlockStreamBase
{
public:
    struct Block;
    class Stream
    {
    public:
        hkThreadLocalBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
    };

    class Writer
    {
    public:
        Writer() : m_stream(0) {}

        void setToEndOfStream(hkThreadLocalBlockStreamAllocator* allocator, Stream* stream);
        void finalize();

        void advanceToNewBlock()
        {
            if (m_currentByteOffset != 0) {
                m_currentByteOffset = BLOCK_DATA_SIZE;
                allocateAndAccessNewBlock();
            }
        }

        Stream* m_stream;
        Block* m_currentBlock;
        int m_currentByteOffset;
        int m_currentBlockNumElements;
        hkThreadLocalBlockStreamAllocator* m_allocator;
        Block* m_previousBlock;

    protected:
        void* allocateAndAccessNewBlock();

    private:
        enum { BLOCK_DATA_SIZE = 4096 - 32 };
    };

    class Range
    {
    public:
        void setStartPoint(const Writer* __restrict writer)
        {
            int totalElements = writer->m_stream->m_numTotalElements;
            const hkUint16 byteLocation = static_cast<hkUint16>(writer->m_currentByteOffset);
            const hkUint16 elementIndex = static_cast<hkUint16>(writer->m_currentBlockNumElements);
            Block* block = writer->m_currentBlock;
            const int startCount = -totalElements - writer->m_currentBlockNumElements;
            m_startBlock = block;
            m_startByteLocation = byteLocation;
            m_startBlockElementIndex = elementIndex;
            m_numElements = startCount;
        }

        void setStartPointExclusive(Writer* __restrict writer)
        {
            writer->advanceToNewBlock();
            setStartPoint(writer);
        }

        void setEndPoint(const Writer* __restrict writer);

        void setEndPointExclusive(Writer* __restrict writer)
        {
            writer->advanceToNewBlock();
            setEndPoint(writer);
        }

        Block* m_startBlock;
        hkUint16 m_startByteLocation;
        hkUint16 m_startBlockElementIndex;
        int m_numElements;
    };
};

class hknpCollisionCacheStream : public hkBlockStreamBase::Stream
{
};

class hknpCollisionCacheWriter : public hkBlockStreamBase::Writer
{
};

// src: reasoned names for the fields used when deactivating collision caches
struct hknpBodyIdPair;

class hknpDeactivatedIsland
{
public:
    hkBlockStreamBase::Range m_collisionCaches;
    hkBlockStreamBase::Range m_childCollisionCaches;
    hkArray<hkUint32> m_bodyIds;
    hkArray<hkUint32> m_activationInfo;
    hkArray<hknpBodyIdPair> m_deletedCachePairs;
    hkUint16 m_islandId;
    hkUint16 m_unknown052;
    hkUint32 m_unknown054;
    hkBool m_useExclusiveCacheBlocks;
};

class hknpWorld
{
public:
    hkUint64 m_unknown000;
    hkUint64 m_unknown008;
    hkUint64 m_unknown010;
    hkUint64 m_unknown018;
    hkUint64 m_unknown020;
    hkUint64 m_unknown028;
    hkUint64 m_unknown030;
    hkUint64 m_unknown038;
    hkUint64 m_unknown040;
    hkUint64 m_unknown048;
    hkUint64 m_unknown050;
    hkUint64 m_unknown058;
    hkUint64 m_unknown060;
    hkUint64 m_unknown068;
    hkUint64 m_unknown070;
    hkUint64 m_unknown078;
    hkUint64 m_unknown080;
    hkUint64 m_unknown088;
    hkUint64 m_unknown090;
    hkUint64 m_unknown098;
    hkUint64 m_unknown0a0;
    hkUint64 m_unknown0a8;
    hkUint64 m_unknown0b0;
    hkUint64 m_unknown0b8;
    hkUint64 m_unknown0c0;
    hkUint64 m_unknown0c8;
    hkUint64 m_unknown0d0;
    hkUint64 m_unknown0d8;
    hkUint64 m_unknown0e0;
    hkUint64 m_unknown0e8;
    hkUint64 m_unknown0f0;
    hkUint64 m_unknown0f8;
    hkUint64 m_unknown100;
    hkUint64 m_unknown108;
    hkUint64 m_unknown110;
    hkUint64 m_unknown118;
    hkUint64 m_unknown120;
    hkUint64 m_unknown128;
    hkUint64 m_unknown130;
    hkUint64 m_unknown138;
    hkUint64 m_unknown140;
    hkUint64 m_unknown148;
    hkUint64 m_unknown150;
    hkUint64 m_unknown158;
    hkUint64 m_unknown160;
    hkUint64 m_unknown168;
    hkUint64 m_unknown170;
    hkUint64 m_unknown178;
    hkUint64 m_unknown180;
    hkUint64 m_unknown188;
    hkUint64 m_unknown190;
    hkUint64 m_unknown198;
    hkUint64 m_unknown1a0;
    hkUint64 m_unknown1a8;
    hkUint64 m_unknown1b0;
    hkUint64 m_unknown1b8;
    hkUint64 m_unknown1c0;
    hkUint64 m_unknown1c8;
    hkUint64 m_unknown1d0;
    hkUint64 m_unknown1d8;
    hkUint64 m_unknown1e0;
    hkUint64 m_unknown1e8;
    hkUint64 m_unknown1f0;
    hkUint64 m_unknown1f8;
    hkUint64 m_unknown200;
    hkUint64 m_unknown208;
    hkUint64 m_unknown210;
    hkUint64 m_unknown218;
    hkUint64 m_unknown220;
    hkUint64 m_unknown228;
    hkUint64 m_unknown230;
    hkUint64 m_unknown238;
    hkUint64 m_unknown240;
    hkUint64 m_unknown248;
    hkUint64 m_unknown250;
    hkUint64 m_unknown258;
    hkUint64 m_unknown260;
    hkUint64 m_unknown268;
    hkUint64 m_unknown270;
    hkUint64 m_unknown278;
    hkUint64 m_unknown280;
    hkUint64 m_unknown288;
    hkUint64 m_unknown290;
    hkUint64 m_unknown298;
    hkUint64 m_unknown2a0;
    hkUint64 m_unknown2a8;
    hkUint64 m_unknown2b0;
    hkUint64 m_unknown2b8;
    hkUint64 m_unknown2c0;
    hkUint64 m_unknown2c8;
    hkUint64 m_unknown2d0;
    hkUint64 m_unknown2d8;
    hkUint64 m_unknown2e0;
    hkUint64 m_unknown2e8;
    hkUint64 m_unknown2f0;
    hkUint64 m_unknown2f8;
    hkUint64 m_unknown300;
    hkUint64 m_unknown308;
    hkUint64 m_unknown310;
    hkUint64 m_unknown318;
    hkUint64 m_unknown320;
    hkUint64 m_unknown328;
    hkUint64 m_unknown330;
    hkUint64 m_unknown338;
    hkUint64 m_unknown340;
    hkUint64 m_unknown348;
    hkUint64 m_unknown350;
    hkUint64 m_unknown358;
    hkUint64 m_unknown360;
    hkUint64 m_unknown368;
    hkUint64 m_unknown370;
    hkUint64 m_unknown378;
    hkUint64 m_unknown380;
    hkUint64 m_unknown388;
    hkUint64 m_unknown390;
    hkUint64 m_unknown398;
    hkUint64 m_unknown3a0;
    hkUint64 m_unknown3a8;
    hkUint64 m_unknown3b0;
    hkUint64 m_unknown3b8;
    hkUint64 m_unknown3c0;
    hkUint64 m_unknown3c8;
    hkUint64 m_unknown3d0;
    hkUint64 m_unknown3d8;
    hkUint64 m_unknown3e0;
    hkUint64 m_unknown3e8;
    hkUint64 m_unknown3f0;
    hkUint64 m_unknown3f8;
    hkUint64 m_unknown400;
    hkUint64 m_unknown408;
    hkUint64 m_unknown410;
    hkUint64 m_unknown418;
    hkUint64 m_unknown420;
    hkUint64 m_unknown428;
    hkUint64 m_unknown430;
    hkUint64 m_unknown438;
    hkUint64 m_unknown440;
    hkUint64 m_unknown448;
    hkUint64 m_unknown450;
    hkUint64 m_unknown458;
    hkUint64 m_unknown460;
    hkUint64 m_unknown468;
    hkUint64 m_unknown470;
    hkUint64 m_unknown478;
    hkUint64 m_unknown480;
    hkUint64 m_unknown488;
    hkUint64 m_unknown490;
    hkUint64 m_unknown498;
    hkUint64 m_unknown4a0;
    hkBool m_deleteCachesOnDeactivation;
};

class hknpSimulationThreadContext
{
public:
    hknpWorld* m_world;
    hkUint64 m_unknown008;
    hkUint64 m_unknown010;
    hkUint64 m_unknown018;
    hkUint64 m_unknown020;
    hkUint64 m_unknown028;
    hkUint64 m_unknown030;
    hkUint64 m_unknown038;
    hkUint64 m_unknown040;
    hkUint64 m_unknown048;
    hkUint64 m_unknown050;
    hkUint64 m_unknown058;
    hkUint64 m_unknown060;
    hkUint64 m_unknown068;
    hkUint64 m_unknown070;
    hkUint64 m_unknown078;
    hkUint64 m_unknown080;
    hkUint64 m_unknown088;
    hkUint64 m_unknown090;
    hkUint64 m_unknown098;
    hkUint64 m_unknown0a0;
    hkUint64 m_unknown0a8;
    hkUint64 m_unknown0b0;
    hkUint64 m_unknown0b8;
    hkUint64 m_unknown0c0;
    hkUint64 m_unknown0c8;
    hkUint64 m_unknown0d0;
    hkUint64 m_unknown0d8;
    hkUint64 m_unknown0e0;
    hkUint64 m_unknown0e8;
    hkUint64 m_unknown0f0;
    hkUint64 m_unknown0f8;
    hkUint64 m_unknown100;
    hkUint64 m_unknown108;
    hkUint64 m_unknown110;
    hkUint64 m_unknown118;
    hkUint64 m_unknown120;
    hkUint64 m_unknown128;
    hkUint64 m_unknown130;
    hkUint64 m_unknown138;
    hkUint64 m_unknown140;
    hkUint64 m_unknown148;
    hkUint64 m_unknown150;
    hkUint64 m_unknown158;
    hkUint64 m_unknown160;
    hkUint64 m_unknown168;
    hkUint64 m_unknown170;
    hkUint64 m_unknown178;
    hkUint64 m_unknown180;
    hkUint64 m_unknown188;
    hkUint64 m_unknown190;
    hkUint64 m_unknown198;
    hkUint64 m_unknown1a0;
    hkUint64 m_unknown1a8;
    hkUint64 m_unknown1b0;
    hkUint64 m_unknown1b8;
    hkUint64 m_unknown1c0;
    hkUint64 m_unknown1c8;
    hkUint64 m_unknown1d0;
    hkUint64 m_unknown1d8;
    hkUint64 m_unknown1e0;
    hkUint64 m_unknown1e8;
    hkUint64 m_unknown1f0;
    hkUint64 m_unknown1f8;
    hkUint64 m_unknown200;
    hkUint64 m_unknown208;
    hkUint64 m_unknown210;
    hkUint64 m_unknown218;
    hkUint64 m_unknown220;
    hkUint64 m_unknown228;
    hkUint64 m_unknown230;
    hkUint64 m_unknown238;
    hkUint64 m_unknown240;
    hkUint64 m_unknown248;
    hkUint64 m_unknown250;
    hkUint64 m_unknown258;
    hkUint64 m_unknown260;
    hkUint64 m_unknown268;
    hkUint64 m_unknown270;
    hkThreadLocalBlockStreamAllocator* m_heapAllocator;
};

class hknpDeactivationManager
{
public:
    static void deactivateCaches(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
                                 bool deleteCaches, const hknpCollisionCache* cache,
                                 hknpCollisionCacheStream& mergedChildCacheStream,
                                 hknpCollisionCacheWriter& writer, hknpCollisionCacheWriter& childWriter,
                                 hkArray<hknpBodyIdPair>& deletedCachePairs);
};

namespace
{
// src: PC_PDB_2019 quickSortRecursive specialization
struct CacheInfo
{
    hkUint32 m_islandId;
    hkUint32 m_unknown004;
    hkUint64 m_unknown008;
    const hknpCollisionCache* m_cache;
};

struct CacheInfoLess
{
    bool operator()(const CacheInfo& left, const CacheInfo& right) const
    {
        return left.m_islandId < right.m_islandId;
    }
};
}

extern "C" void hkAlgorithm_quickSortRecursive(CacheInfo* entries, int first, int last, CacheInfoLess less);

namespace hkAlgorithm
{
// src: reasoned wrapper for the recursive quicksort
inline void quickSort(CacheInfo* entries, int size, CacheInfoLess less)
{
    if (size > 1) {
        hkAlgorithm_quickSortRecursive(entries, 0, size - 1, less);
    }
}
}

// src: PC_PDB_2019 0x1418eded0
void hknpCacheSorter_sortAndCopyDeactivatedCaches(const hknpSimulationThreadContext& tl,
                                                 const hknpModifierSharedData& sharedData,
                                                 hkArray<CacheInfo>& cacheInfos,
                                                 hknpDeactivatedIsland** deactivatedIslands, int numIslands,
                                                 hknpCollisionCacheStream& mergedChildCacheStreamIn,
                                                 hknpCollisionCacheStream& inactiveCacheStreamOut,
                                                 hknpCollisionCacheStream& inactiveChildCacheStreamOut)
{
    hkAlgorithm::quickSort(cacheInfos.begin(), cacheInfos.getSize(), CacheInfoLess());

    hknpCollisionCacheWriter writer;
    writer.setToEndOfStream(tl.m_heapAllocator, &inactiveCacheStreamOut);
    hknpCollisionCacheWriter childWriter;
    childWriter.setToEndOfStream(tl.m_heapAllocator, &inactiveChildCacheStreamOut);

    int cacheIndex = 0;
    const int numCaches = cacheInfos.getSize();
    for (int islandIndex = 0; islandIndex < numIslands; ++islandIndex) {
        hknpDeactivatedIsland* island = deactivatedIslands[islandIndex];
        if (!island) {
            continue;
        }

        if (island->m_useExclusiveCacheBlocks) {
            island->m_collisionCaches.setStartPointExclusive(&writer);
            island->m_childCollisionCaches.setStartPointExclusive(&childWriter);
        } else {
            island->m_collisionCaches.setStartPoint(&writer);
            island->m_childCollisionCaches.setStartPoint(&childWriter);
        }

        while (cacheIndex < numCaches && cacheInfos[cacheIndex].m_islandId == island->m_islandId) {
            hknpDeactivationManager::deactivateCaches(tl, sharedData, static_cast<bool>(tl.m_world->m_deleteCachesOnDeactivation),
                                                      cacheInfos[cacheIndex].m_cache, mergedChildCacheStreamIn,
                                                      writer, childWriter, island->m_deletedCachePairs);
            ++cacheIndex;
        }

        if (island->m_useExclusiveCacheBlocks) {
            island->m_collisionCaches.setEndPointExclusive(&writer);
            island->m_childCollisionCaches.setEndPointExclusive(&childWriter);
        } else {
            island->m_collisionCaches.setEndPoint(&writer);
            island->m_childCollisionCaches.setEndPoint(&childWriter);
        }
    }

    childWriter.finalize();
    writer.finalize();
}
}   // namespace f4m_1418eded0

// @f4 0x1418ee2b0
// hkAllocateStack<`anonymous namespace'::CacheInfo>   hkmemoryrouter.h:372
namespace f4m_1418ee2c0 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_1418ee2c0 {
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
    hkLifoAllocator_1418ee2c0* stack = (hkLifoAllocator_1418ee2c0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(count * 24);
}
}   // namespace f4m_1418ee2c0

// @f4 0x1418ee300
// hkDeallocateStack<`anonymous namespace'::CacheInfo>   hkmemoryrouter.h:385
namespace f4m_1418ee310 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

// The thread's scrap heap: a stack of blocks; the newest block can be handed back by moving the top down.
struct ScrapHeap8ee310
{
	void*  unk00;    // 00
	void*  unk08;    // 08
	int    m_limit;  // 10: largest block served from the stack
	int    unk14;    // 14
	char*  m_top;    // 18: end of the newest block
	void*  unk20;    // 20
	void*  m_floor;  // 28
};

// The TLS slot that holds the thread's scrap heap.
extern unsigned long hkMemoryRouter_s_memoryRouter;

// The scrap heap's general free (block and its 16-byte aligned size).
void hkLifoAllocator_slowBlockFree(ScrapHeap8ee310* a_heap, void* a_block, int a_size);

// Frees a scrap block of a_count 24-byte elements: when it is the newest block on the thread's scrap stack, the top
// just moves back down to it; otherwise the heap's general free takes it.
void hkDeallocateStack_f(void* a_block, int a_count)
{
	int size = (a_count * 24 + 0x7f) & ~0x7f;
	ScrapHeap8ee310* heap = static_cast<ScrapHeap8ee310*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
	int aligned = (size + 0xf) & ~0xf;
	if (size <= heap->m_limit && static_cast<char*>(a_block) + aligned == heap->m_top && heap->m_floor != a_block) {
		heap->m_top = static_cast<char*>(a_block);
		return;
	}
	hkLifoAllocator_slowBlockFree(heap, a_block, aligned);
}
}   // namespace f4m_1418ee310

// @f4 0x1418ee390
// hkAlgorithm::quickSort<`anonymous namespace'::CacheInfo,A0x00f55e97::CacheInfo::CompareBodyIds>   hksort.inl:143
namespace f4m_1418ee3a0 {
// src: PC_PDB_2019 0x1418ee3a0
// No name is bound to this address in the shared symbol map, so the entry keeps
// its placeholder name.

// The element the sort orders.
struct CacheInfo;

// The comparison functor the sort carries along.
struct Less
{
    unsigned char m_pad; // 0x00
};

// The engine's recursive sorter, called by its original address.
extern void hkAlgorithm_quickSortRecursive_2(CacheInfo* pArr, int lo, int hi, Less cmpLess);

// Sorts the array through the recursive sorter.
void hkAlgorithm_quickSort(CacheInfo* pArr, int iSize, Less cmpLess)
{
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive_2(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace f4m_1418ee3a0

// @f4 0x1418ee3b0
// hkAlgorithm::quickSort<`anonymous namespace'::CacheInfo,hkAlgorithm::less<`anonymous namespace'::CacheInfo> >   hksort.inl:143
namespace f4m_1418ee3c0 {
// src: REASONED - hkAlgorithm::quickSort over an element type in an anonymous namespace; the shared
// map holds no name for the element or for the recursive helper, so both are placed by address.

struct CacheInfo
{
};

class LessCacheInfo
{
public:
    unsigned char m_compare;   // 0x00
};

void hkAlgorithm_quickSortRecursive(CacheInfo *pArr, int iLow, int iHigh, unsigned char cmpLess);

void hkAlgorithm_quickSort_2(CacheInfo *pArr, int iSize, LessCacheInfo cmpLess)
{
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive(pArr, 0, iSize - 1, cmpLess.m_compare);
}
}   // namespace f4m_1418ee3c0

// @f4 0x1418ee3d0
// hkAlgorithm::quickSortRecursive<`anonymous namespace'::CacheInfo,A0x00f55e97::CacheInfo::CompareBodyIds>   hksort.inl:92
namespace f4m_1418ee3e0 {
struct hknpBodyId
{
	unsigned int m_value;

	hknpBodyId& operator=(hknpBodyId other) { m_value = other.m_value; return *this; }
};

struct hknpBodyIdPair
{
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
};

struct CacheInfo
{
	int m_linkIndex;
	hknpBodyIdPair m_bodyPair;
	const void* m_data;
};

struct CompareBodyIds
{
	bool operator()(const CacheInfo& a, const CacheInfo& b) const
	{
		return *(const unsigned __int64*)&a.m_bodyPair < *(const unsigned __int64*)&b.m_bodyPair;
	}
};

// src: PC_PDB_2019 0x1418ee3e0
void hkAlgorithm_quickSortRecursive_2(CacheInfo* pArr, int d, int h, CompareBodyIds cmpLess)
{
	int i, j;
	__declspec(align(16)) CacheInfo str;
begin:
	i = h;
	j = d;

	str = pArr[(d + h) >> 1];

	do
	{
		while (cmpLess(pArr[j], str)) { j++; }
		while (cmpLess(str, pArr[i])) { i--; }

		if (i >= j)
		{
			if (i != j)
			{
				__declspec(align(16)) CacheInfo zal;
				CacheInfo& pi = pArr[i];
				CacheInfo& pj = pArr[j];
				zal = pi; pi = pj, pj = zal;
			}

			i--;
			j++;
		}
	} while (j <= i);

	if (d < i)
	{
		hkAlgorithm_quickSortRecursive_2(pArr, d, i, cmpLess);
	}

	if (j < h)
	{
		d = j;
		goto begin;
	}
}
}   // namespace f4m_1418ee3e0

// @f4 0x1418ee550
// hkAlgorithm::quickSortRecursive<`anonymous namespace'::CacheInfo,hkAlgorithm::less<`anonymous namespace'::CacheInfo> >   hksort.inl:92
#pragma push_macro("HK_ALIGN16")
namespace f4m_1418ee560 {
#define HK_ALIGN16(x) __declspec(align(16)) x

// src: PDB 1.10.155
struct CacheInfo
{
    int m_linkIndex;
    unsigned int m_bodyAValue;
    unsigned int m_bodyBValue;
    const void* m_data;

    CacheInfo() {}

    CacheInfo(const CacheInfo& o)
        : m_linkIndex(o.m_linkIndex), m_bodyAValue(o.m_bodyAValue),
          m_bodyBValue(o.m_bodyBValue), m_data(o.m_data)
    {
    }

    CacheInfo& operator=(const CacheInfo& o)
    {
        m_linkIndex = o.m_linkIndex;
        m_bodyAValue = o.m_bodyAValue;
        m_bodyBValue = o.m_bodyBValue;
        m_data = o.m_data;
        return *this;
    }
};

// src: PDB 1.10.155
struct CacheInfoLess
{
    int operator()(const CacheInfo& a, const CacheInfo& b) const
    {
        if (a.m_linkIndex != b.m_linkIndex)
            return a.m_linkIndex < b.m_linkIndex;
        return *(const unsigned long long*)&a.m_bodyAValue < *(const unsigned long long*)&b.m_bodyAValue;
    }
};

void hkAlgorithm_quickSortRecursive(CacheInfo* pArr, int d, int h, CacheInfoLess cmpLess) // src: PC_PDB_2019 0x1418ee560
{
    int i, j;
    HK_ALIGN16(CacheInfo str);

begin:
    i = h;
    j = d;

    str = pArr[(d + h) >> 1];

    do
    {
        while (cmpLess(pArr[j], str))
            ++j;
        while (cmpLess(str, pArr[i]))
            --i;

        if (i >= j)
        {
            if (i != j)
            {
                HK_ALIGN16(CacheInfo zal);
                CacheInfo& pi = pArr[i];
                CacheInfo& pj = pArr[j];
                zal = pi;
                pi = pj, pj = zal;
            }
            --i;
            ++j;
        }
    } while (j <= i);

    if (d < i)
        hkAlgorithm_quickSortRecursive(pArr, d, i, cmpLess);

    if (j < h)
    {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_1418ee560
#pragma pop_macro("HK_ALIGN16")

// @f4 0x1418ee760
// hkLocalArray<`anonymous namespace'::CacheInfo>::hkLocalArray<`anonymous namespace'::CacheInfo>   hklocalarray.h:35
namespace f4m_1418ee770 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Thread-local slot holding the calling thread's memory router.
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stack-like (last in, first out) allocator: bump pointer inside the current slab.
class hkLifoAllocator
{

public:
    virtual ~hkLifoAllocator();

    void* BlockAlloc(int numBytes)
    {
        int alignedSize = (numBytes + 127) & ~127;
        void* block = m_cur;
        void* next = static_cast<char*>(block) + alignedSize;
        if (alignedSize <= m_slabSize && next <= m_end)
        {
            m_cur = next;
        }
        else
        {
            block = allocateFromNewSlab(alignedSize);
        }
        return block;
    }

protected:
    void* allocateFromNewSlab(int nbytes);

public:
    void* m_data;      // +0x08
    int m_slabSize;    // +0x10
    void* m_cur;       // +0x18
    void* m_end;       // +0x20
};

// Per-thread memory router; its stack allocator is the first member.
class hkMemoryRouter
{
public:
    hkLifoAllocator m_stack;

    static hkMemoryRouter& GetThreadRouter() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
};

template <class T>
inline T* AllocateStack(int count)
{
    return static_cast<T*>(hkMemoryRouter::GetThreadRouter().stack().BlockAlloc(count * static_cast<int>(sizeof(T))));
}

struct hkContainerHeapAllocator
{
};

template <class T, class Allocator>
class hkArray
{
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace
{
    struct CacheInfo
    {
        void* m_cache;
        int m_key;
        int m_index;
        void* m_extra;
    };
}

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x1418ee770
template <>
hkLocalArray<CacheInfo>::hkLocalArray(int capacity) : m_initialCapacity(capacity)
{
    CacheInfo* memory = capacity ? AllocateStack<CacheInfo>(capacity) : 0;
    m_data = memory;
    m_localMemory = memory;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1418ee770

// @f4 0x1418ee7f0
// hkLocalBuffer<`anonymous namespace'::CacheInfo>::hkLocalBuffer<`anonymous namespace'::CacheInfo>   hklocalbuffer.h:69
namespace f4m_1418ee800 {
// src: PC_PDB_2019 0x1418ee800
// hkLocalBuffer<`anonymous namespace'::CacheInfo>::hkLocalBuffer

extern "C" DWORD hkMemoryRouter_s_memoryRouter;

namespace
{
class CacheInfo
{
public:
    unsigned char m_storage[24];
};
}

class hkLifoAllocator
{
public:
    void* allocate(int byteCount)
    {
        int rounded = (byteCount + 0x7f) & ~0x7f;
        char* block = m_current;
        char* next = block + rounded;
        if (rounded <= m_slabSize && next <= m_slabEnd)
        {
            m_current = next;
            return block;
        }
        return allocateFromNewSlab(rounded);
    }

protected:
    void* allocateFromNewSlab(int byteCount);

private:
    unsigned char m_reserved[0x10];
    int m_slabSize;
    unsigned char m_reserved2[4];
    char* m_current;
    char* m_slabEnd;
};

template<class T>
class hkLocalBuffer
{
public:
    hkLocalBuffer(int capacity, const char* what);

    T* m_data;
    int m_size;
};

template<class T>
hkLocalBuffer<T>::hkLocalBuffer(int capacity, const char* what)
{
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    m_data = (T*)allocator->allocate((int)sizeof(T) * capacity);
    m_size = capacity;
}

template hkLocalBuffer<CacheInfo>::hkLocalBuffer(int, const char*);
}   // namespace f4m_1418ee800

// @f4 0x1418ee880
// hkArray<`anonymous namespace'::CacheInfo,hkContainerHeapAllocator>::~hkArray<`anonymous namespace'::CacheInfo,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1418ee890 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418ee890)

struct hkMemoryAllocator_1418ee890 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1418ee890 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_1418ee890 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1418ee890() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418ee890*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418ee890<Elem_1418ee890>;
}   // namespace f4m_1418ee890

// @f4 0x1418ee8f0
// hkLocalArray<`anonymous namespace'::CacheInfo>::~hkLocalArray<`anonymous namespace'::CacheInfo>   hklocalarray.h:54
namespace f4m_1418ee900 {
// src: Havok (hkLocalArray<T>::~hkLocalArray): returns the local buffer to the thread's LIFO allocator (hkDeallocateStack; frees in place when it is
// the last block of the slab, otherwise hkLifoAllocator::slowBlockFree, hkLifoAllocator_slowBlockFree), then
// the hkArray base frees heap storage through hkContainerHeapAllocator::s_alloc (hkContainerHeapAllocator_s_alloc).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkLifoAllocator)
class LifoStack1418ee900
{
public:
    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            hkLifoAllocator_slowBlockFree(p, numBytes);
    }

    void hkLifoAllocator_slowBlockFree(void* p, int numBytes) throw();   // hkLifoAllocator::slowBlockFree

    void* m_vtable;              // 00
    void* m_impl;                // 08
    int m_slabSize;              // 10
    void* m_cur;                 // 18
    void* m_end;                 // 20
    void* m_firstNonLifoEnd;     // 28
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot; its LIFO stack comes first)
class MemRouter1418ee900
{
public:
    static MemRouter1418ee900& getInstance() { return *(MemRouter1418ee900*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    LifoStack1418ee900& stack() { return m_stack; }

    LifoStack1418ee900 m_stack;   // 00
};

template <class T>
void hkDeallocateStack1418ee900(T* p, int n)
{
    MemRouter1418ee900::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// src: Havok (hkMemoryAllocator)
class MemAlloc1418ee900
{
public:
    virtual ~MemAlloc1418ee900();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);   // slot 4
};

extern MemAlloc1418ee900 hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

struct Element1418ee900
{
    char data[0x18];
};

// src: Havok (hkArrayBase<T> / hkArray<T, hkContainerHeapAllocator>)
template <class T>
class hkArray1418ee900
{
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    ~hkArray1418ee900() { _clearAndDeallocate(hkContainerHeapAllocator_s_alloc); }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    void _clearAndDeallocate(MemAlloc1418ee900& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.bufFree(m_data, getCapacity() * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkLocalArray<T>: an hkArray whose first buffer comes from the thread's LIFO allocator)
template <class T>
class hkLocalArray1418ee900 : public hkArray1418ee900<T>
{
public:
    ~hkLocalArray1418ee900()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack1418ee900(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;          // 10
    int m_initialCapacity;     // 18
};

template class hkLocalArray1418ee900<Element1418ee900>;
}   // namespace f4m_1418ee900

// @f4 0x1418ee9b0
// hkLocalBuffer<`anonymous namespace'::CacheInfo>::~hkLocalBuffer<`anonymous namespace'::CacheInfo>   hklocalbuffer.h:76
namespace f4m_1418ee9c0 {
// Thread-local heap state used by the scrap-allocation fast path.
struct ScrapHeapTls {
    uint64_t unk00;
    uint64_t unk08;
    int capacity;          // 0x10: largest scrap block this heap can serve
    int unk14;
    char* cacheEnd;        // 0x18: end of the last cached allocation
    uint64_t unk20;
    char* currentBlock;    // 0x28: block currently owned by this heap
};

// A scrap request: the buffer to place and its element count.
struct ScrapRequest {
    char* data;            // 0x00
    int count;             // 0x08
};

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* TlsGetValue(uint32_t dwTlsIndex);
extern "C" void hkLifoAllocator_slowBlockFree(void* tls, char* data, int aligned);

void hkLocalBuffer_dtor(ScrapRequest* request)
{
    int count = request->count;
    char* data = request->data;
    uint32_t tlsIndex = hkMemoryRouter_s_memoryRouter;

    // Round the 24-byte-per-element request up to a 128-byte block.
    int rounded = ((count + count + count) * 8 + 127) & ~127;

    ScrapHeapTls* tls = (ScrapHeapTls*)TlsGetValue(tlsIndex);
    int aligned = (rounded + 15) & ~15;

    // Reuse the cached block when it still ends exactly at this buffer and
    // the buffer is not already the heap's current block; otherwise grow.
    if (rounded > tls->capacity ||
        data + aligned != tls->cacheEnd ||
        tls->currentBlock == data)
    {
        hkLifoAllocator_slowBlockFree(tls, data, aligned);
    }
    else
    {
        tls->cacheEnd = data;
    }
}
}   // namespace f4m_1418ee9c0

// @f4 0x1418eeaf0
// hkArrayBase<`anonymous namespace'::CacheInfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1418eeb00 {
// src: PC_PDB_2019 0x1418eeb00

struct hkMemoryAllocator_1418eeb00 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_1418eeb00 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_1418eeb00(hkArrayBase_1418eeb00* self, hkMemoryAllocator_1418eeb00* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_1418eeb00

// @f4 0x1418eeb60
// hkArray<`anonymous namespace'::CacheInfo,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1418eeb70 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418eeb70)

struct hkMemoryAllocator_1418eeb70 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1418eeb70 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_1418eeb70 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1418eeb70() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418eeb70*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418eeb70<Elem_1418eeb70>;
}   // namespace f4m_1418eeb70

// @f4 0x1418eec30
// hkBlockStreamBase::Range::setEndPointExclusive   hkblockstreambaserange.inl:70
namespace f4m_1418eec40 {
struct Data1418eec40_1418eec40 {
    uint8_t unk00[0x10];
    int32_t value10;
};

void hkBlockStreamBase_Writer_allocateAndAccessNewBlock(Data1418eec40_1418eec40* data);
void hkBlockStreamBase_Range_setEndPoint(void* object, Data1418eec40_1418eec40* data);

void hkBlockStreamBase_Range_setEndPointExclusive(void* object, Data1418eec40_1418eec40* data)
{
    if (data->value10 != 0) {
        data->value10 = 0xfe0;
        hkBlockStreamBase_Writer_allocateAndAccessNewBlock(data);
    }
    return hkBlockStreamBase_Range_setEndPoint(object, data);
}
}   // namespace f4m_1418eec40

// @f4 0x1418eec70
// hkBlockStreamBase::Range::setStartPointExclusive   hkblockstreambaserange.inl:64
namespace f4m_1418eec80 {
struct Data1418eec40_1418eec40;

struct Source_1418eec80 {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

struct Result_1418eec80 {
    void* unk00;
    uint16_t unk08;
    uint16_t unk0a;
    int32_t unk0c;
};
void hkBlockStreamBase_Writer_allocateAndAccessNewBlock(Data1418eec40_1418eec40*);

void hkBlockStreamBase_Range_setStartPointExclusive(Result_1418eec80* result, Source_1418eec80* source)
{
    if (source->unk10 != 0)
    {
        source->unk10 = 0xfe0;
        hkBlockStreamBase_Writer_allocateAndAccessNewBlock((Data1418eec40_1418eec40*)source);
    }

    int32_t offset = *(int32_t*)((uint8_t*)*(void**)source + 8);
    offset += source->unk14;

    result->unk00 = source->unk08;
    result->unk08 = (uint16_t)source->unk10;
    result->unk0a = (uint16_t)source->unk14;
    result->unk0c = -offset;
}
}   // namespace f4m_1418eec80
