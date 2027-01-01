#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <atomic>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x14175daa0
// hkBlockStreamBase::Stream::initBlockStream   hkblockstreambasestream.cpp:23
namespace f4m_14175dab0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object2
{
    void* m0;
    int m8;
    uint8_t padc[0xc];
    unsigned char m18;
    unsigned char m19;
};

void hkBlockStreamBase_Stream_blockAlloc(Object2*, Object*, unsigned char);

void hkBlockStreamBase_Stream_initBlockStream(Object2* apArg1, Object* apArg2, unsigned char apArg3)
{
    void* value = apArg2->m8;
    apArg1->m8 = 0;
    apArg1->m0 = value;
    (&apArg1->m18)[0] = 0;
    apArg1->m19 = apArg3;
    hkBlockStreamBase_Stream_blockAlloc(apArg1, apArg2, apArg3);
}
}   // namespace f4m_14175dab0

// @f4 0x14175dad0
// hkBlockStreamBase::Stream::reset   hkblockstreambasestream.cpp:38
namespace f4m_14175dae0 {
extern void hkBlockStreamBase_Stream_clear(void);
extern void hkBlockStreamBase_Stream_blockAlloc(uint64_t, uint64_t);

void hkBlockStreamBase_Stream_reset(int64_t argument1,uint64_t argument2)
{
  if (*(int *)(argument1 + 0x28) != 0) {
    if (((*(int *)(argument1 + 8) == 0) && (*(int *)(argument1 + 0x28) == 1)) &&
       (*(char *)(argument1 + 0x18) == '\0')) {
      return;
    }
    hkBlockStreamBase_Stream_clear();
  }
  hkBlockStreamBase_Stream_blockAlloc((uint64_t)(argument1), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_14175dae0

// @f4 0x14175db20
// hkBlockStreamBase::Stream::clear   hkblockstreambasestream.cpp:54
namespace f4m_14175db30 {
struct hkBlockStreamBase
{
    struct Block;
    class Stream;
};

class hkThreadLocalBlockStreamAllocator
{
public:
    void blockFreeBatch(hkBlockStreamBase::Block** blocks, int numBlocks);
};

class hkBlockStreamBase::Stream
{
public:
    void clear(hkThreadLocalBlockStreamAllocator* tlAllocator);

    char pad00[8];
    int m_numTotalElements;             // 0x08
    char pad0c[0x18 - 0x0c];
    bool m_partiallyFreed;              // 0x18
    char pad19[0x20 - 0x19];
    Block** m_blocksData;               // 0x20
    int m_blocksSize;                   // 0x28
};

// src: PC_PDB_2019 0x14175db30
void hkBlockStreamBase::Stream::clear(hkThreadLocalBlockStreamAllocator* tlAllocator)
{
    int numBlocks = m_blocksSize;
    if (m_partiallyFreed)
    {
        Block** src = m_blocksData;
        Block** dst = m_blocksData;
        for (int i = 0; i < numBlocks; i++, src++)
        {
            if (*src)
                *dst++ = *src;
        }
        m_partiallyFreed = false;
        numBlocks = (int)(dst - m_blocksData);
    }
    if (numBlocks != 0)
        tlAllocator->blockFreeBatch(m_blocksData, numBlocks);
    m_blocksSize = 0;
    m_numTotalElements = 0;
}
}   // namespace f4m_14175db30

// @f4 0x14175db90
// hkBlockStreamBase::Stream::append   hkblockstreambasestream.cpp:86
namespace f4m_14175dba0 {
extern "C" {
    extern unsigned char hkContainerHeapAllocator_s_alloc[];
    void hkBlockStreamBase_Stream_clear(void*, void*);
    void hkBlockStreamBase_Stream_blockAlloc(void*, void*);
    void hkArrayBase_insertAt(void*, void*, int, void*, int);
    void hkThreadLocalBlockStreamAllocator_blockFree(void*, void*, void*);
}

struct StreamBlock
{
    uint8_t pad0[0x4];
    int m_index;
    void* m_next;
};

struct Stream
{
    uint8_t pad0[0x8];
    int m_numTotalElements;
    uint8_t padc[0x14];
    void** m_blocks;
    int m_blocksSize;

    void hkBlockStreamBase_Stream_append(void* __restrict tlAllocator, Stream* inStream);
};

void Stream::hkBlockStreamBase_Stream_append(void* __restrict tlAllocator, Stream* inStream)
{
    if (inStream->m_numTotalElements == 0)
    {
        if (m_blocksSize == 0)
            hkBlockStreamBase_Stream_blockAlloc(this, tlAllocator);

        hkBlockStreamBase_Stream_clear(inStream, tlAllocator);
        return;
    }

    int blockIndex = m_blocksSize;
    if (blockIndex != 0)
    {
        if (m_numTotalElements == 0)
        {
            hkThreadLocalBlockStreamAllocator_blockFree(tlAllocator, m_blocks[0], inStream);
            m_blocksSize = 0;
        }
        else
        {
            ((StreamBlock*)m_blocks[blockIndex - 1])->m_next = inStream->m_blocks[0];
        }
    }

    int oldSize = m_blocksSize;
    hkArrayBase_insertAt(&m_blocks, hkContainerHeapAllocator_s_alloc, oldSize, inStream->m_blocks, inStream->m_blocksSize);
    inStream->m_blocksSize = 0;

    for (int i = oldSize; i < m_blocksSize; ++i)
        ((StreamBlock*)m_blocks[i])->m_index = i;

    int numElements = inStream->m_numTotalElements;
    m_numTotalElements += numElements;
    inStream->m_numTotalElements = 0;
}
}   // namespace f4m_14175dba0

// @f4 0x14175dc90
// hkBlockStreamBase::Stream::fixupConsumedBlocks   hkblockstreambasestream.cpp:132
namespace f4m_14175dca0 {
__declspec(noalias) void hkBlockStreamBase_Stream_blockAlloc(__int64, __int64, __int64, __int64);

void hkBlockStreamBase_Stream_fixupConsumedBlocks(__int64 a0, __int64 a1)
{
    __int64 v1004;
    __int64 v1005;
    unsigned int v1006;
    __int64 v1007;
    int v1008;
    unsigned int v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    unsigned int v1014;
    __int64 v1015;
    __int64 v1017;
    __int64 v1018;
    __int64 v1019;
    v1004 = (__int64)((__int64)(a1));
    v1005 = (__int64)((__int64)(a0));
    if ((unsigned char)*(unsigned char*)((char*)((__int64)(a0)) + 24) != (unsigned char)0) {
        v1006 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 40));
        v1007 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 32));
        std::atomic_signal_fence(std::memory_order_seq_cst); v1008 = (unsigned int)((unsigned int)0);
        v1009 = (unsigned int)((unsigned int)0);
        v1010 = (unsigned int)((unsigned int)0);
        v1011 = (__int64)(v1007);
        if ((int)(v1006) > (int)0) {
            v1012 = (unsigned int)(v1006);
            do {
                v1013 = (__int64)(*(__int64*)((char*)(v1007)));
                if (v1013 != (__int64)0) {
                    if (v1010 != (__int64)0) {
                        *(__int64*)((char*)(v1010) + 8) = (__int64)(v1013);
                    }
                    *(__int64*)((char*)(v1011)) = (__int64)(v1013);
                    v1014 = (unsigned int)(*(unsigned short*)((char*)(v1013)));
                    v1011 = (__int64)(v1011 + (__int64)8);
                    ((int*)((char*)(v1013) + 4))[0] = (int)(v1008);
                    v1010 = (__int64)(v1013);
                    v1009 = (unsigned int)(v1009 + v1014);
                    v1008 = (unsigned int)(v1008 + (unsigned int)1);
                }
                v1007 = (__int64)(v1007 + (__int64)8);
                v1012 = (__int64)(v1012 - (__int64)1);
            } while (v1012 != (__int64)0);
            if (v1010 != (__int64)0) {
                *(__int64*)((char*)(v1010) + 8) = (__int64)(v1012);
            }
        }
        v1015 = (__int64)(v1011 - (__int64)*(__int64*)((char*)(v1005) + 32));
        *(int*)((char*)(v1005) + 8) = (int)(v1009);
        v1017 = (__int64)(v1015 >> (unsigned char)3);
        *(int*)((char*)(v1005) + 40) = (int)((unsigned int)(v1017));
        if ((unsigned int)(v1017) == (unsigned int)0) {
            v1018 = (__int64)(v1004);
            v1019 = (__int64)(v1005);
            hkBlockStreamBase_Stream_blockAlloc((__int64)(v1019), (__int64)(v1018), (__int64)(v1017), (__int64)(v1007));
        }
        *(unsigned char*)((char*)(v1005) + 24) = (unsigned char)((unsigned char)0);
    }
    return;
}
}   // namespace f4m_14175dca0

// @f4 0x14175dd40
// hkBlockStreamBase::Stream::freeAllBlocksBeforeRange   hkblockstreambasestream.cpp:180
namespace f4m_14175dd50 {
class hkThreadLocalBlockStreamAllocator;

struct hkBlockStreamBase
{
    struct Block
    {
        int m_unused;
        int m_numElements;      // 0x04
    };

    class Range
    {
    public:
        Block* m_startBlock;                // 0x00
    };

    class Stream
    {
    public:
        void freeAllBlocksBeforeRange(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator, const Range* range);
        void fixupConsumedBlocks(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator);

    protected:
        void freeBlockWithIndex(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator, Block* __restrict block, int blockIndex);

    public:
        char pad00[0x20];
        Block** m_blocks;                   // 0x20
    };
};

// src: PC_PDB_2019 0x14175dd50
void hkBlockStreamBase::Stream::freeAllBlocksBeforeRange(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator, const Range* range)
{
    for (int i = 0; i < range->m_startBlock->m_numElements; ++i)
        freeBlockWithIndex(tlAllocator, m_blocks[i], i);
    fixupConsumedBlocks(tlAllocator);
}
}   // namespace f4m_14175dd50

// @f4 0x14175dfa0
// hkBlockStreamBase::Stream::blockAlloc   hkblockstreambasestream.cpp:239
namespace f4m_14175dfb0 {
extern const __m128 DAT_143828470;

class hkBlockStreamAllocator;
class hkThreadLocalBlockStreamAllocator;

namespace hkBlockStreamBase
{
    struct Block
    {
        unsigned int m_numElementsAndBytesUsed;
        int m_blockIndexInStream;
        Block* m_next;
        hkBlockStreamAllocator* m_allocator;
        class Stream* m_blockStream;
        unsigned char m_data[4064];
    };

    class Stream
    {
    public:
        Block* blockAlloc(hkThreadLocalBlockStreamAllocator* tlAllocator);

        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        Stream* m_blockStreamPpu;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block*, 24, hkContainerHeapAllocator> m_blocks;
    };
}

class hkThreadLocalBlockStreamAllocator
{
public:
    hkBlockStreamBase::Block* blockAlloc();
};

// src: PC_PDB_2019 0x14175dfb0
hkBlockStreamBase::Block* hkBlockStreamBase::Stream::blockAlloc(hkThreadLocalBlockStreamAllocator* tlAllocator)
{
    Block* block = tlAllocator->blockAlloc();
    if (m_zeroNewBlocks)
    {
        hkString::memClear128(block, sizeof(Block));
    }
    else
    {
        __m128 zero = DAT_143828470;
        reinterpret_cast<__m128*>(block)[0] = zero;
        reinterpret_cast<__m128*>(block)[1] = zero;
    }
    hkBlockStreamAllocator* alloc = m_allocator;
    int idx = m_blocks.getSize();
    block->m_allocator = alloc;
    block->m_blockIndexInStream = idx;
    m_blocks.pushBack(block);
    return block;
}
}   // namespace f4m_14175dfb0

// @f4 0x14175e030
// hkBlockStreamBase::Stream::popBack   hkblockstreambasestream.cpp:294
namespace f4m_14175e040 {
extern void hkThreadLocalBlockStreamAllocator_blockFree(uint64_t, uint64_t);

int64_t hkBlockStreamBase_Stream_popBack(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = *(int64_t *)
           (*(int64_t *)(argument1 + 0x20) + -0x10 + (int64_t)*(int *)(argument1 + 0x28) * 8);
  hkThreadLocalBlockStreamAllocator_blockFree((uint64_t)(argument2), (uint64_t)(*(uint64_t *)
                         (*(int64_t *)(argument1 + 0x20) + -8 +
                         (int64_t)*(int *)(argument1 + 0x28) * 8)));
  *(uint64_t *)(value1 + 8) = 0;
  *(int *)(argument1 + 0x28) = *(int *)(argument1 + 0x28) + -1;
  return value1;
}
}   // namespace f4m_14175e040

// @f4 0x14175e080
// hkBlockStreamBase::Stream::freeBlockWithIndex   hkblockstreambasestream.cpp:333
namespace f4m_14175e090 {
extern void hkThreadLocalBlockStreamAllocator_blockFree(uint64_t, uint64_t);

void hkBlockStreamBase_Stream_freeBlockWithIndex(int64_t argument1,uint64_t argument2,uint64_t argument3,int argument4)
{
  *(uint64_t *)(*(int64_t *)(argument1 + 0x20) + (int64_t)argument4 * 8) = 0;
  *(uint8_t *)(argument1 + 0x18) = 1;
  hkThreadLocalBlockStreamAllocator_blockFree((uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_14175e090

// @f4 0x14175e140
// hkPadSpu<hkBlockStreamAllocator *>::operator hkBlockStreamAllocator *   hkbasetypes.h:883
namespace f4m_14175e150 {
// src: PC_PDB_2019 0x14175e150  hkPadSpu<hkBlockStreamAllocator*>::operator hkBlockStreamAllocator*
struct hkPadSpu
{
    void* ptr;                // 0x00
    void* hkPadSpu_op_convert() const;
};

void* hkPadSpu::hkPadSpu_op_convert() const
{
    return ptr;
}
}   // namespace f4m_14175e150

// @f4 0x14175e340
// hkArray<hkBlockStreamBase::Block *,hkContainerHeapAllocator>::insertAt   hkarray.h:355
namespace f4m_14175e350 {
// src: PC_PDB_2019 0x14175e350
// hkArray<hkBlockStreamBase::Block*, hkContainerHeapAllocator>::insertAt
// Inserts count elements at the given index through the array base's splice path.

class hkMemoryAllocator
{
};

struct hkContainerHeapAllocator
{
};

struct hkContainerTempAllocator
{
};

class hkBlockStreamBase
{
public:
	struct Block
	{
	};
};

// The engine's allocator instances.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
};

template <class T, class ALLOC>
class hkArray : public hkArrayBase<T>
{
public:
	void insertAt(int i, T const* t, int count);
};

template <class T, class ALLOC>
void hkArray<T, ALLOC>::insertAt(int i, T const* t, int count)
{
	_insertAt(hkContainerHeapAllocator_s_alloc, i, t, count);
}

template void hkArray<hkBlockStreamBase::Block*, hkContainerHeapAllocator>::insertAt(int i, hkBlockStreamBase::Block* const* t, int count);
}   // namespace f4m_14175e350
