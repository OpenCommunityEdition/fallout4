#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <cstdint>
#include <Windows.h>

// @f4 0x1419e8cf0
// hkFreeList::hkFreeList   hkfreelist.cpp:97
namespace f4m_1419e8d00 {
class hkMemoryAllocator;

class hkFreeList
{
public:
    hkFreeList(unsigned __int64 elementSize, unsigned __int64 align, unsigned __int64 blockSize, hkMemoryAllocator* elementAllocator, hkMemoryAllocator* blockAllocator);
protected:
    void _init(unsigned __int64 elementSize, unsigned __int64 align, unsigned __int64 blockSize, hkMemoryAllocator* elementAllocator, hkMemoryAllocator* blockAllocator);
};

// src: PC_PDB_2019 0x1419e8d00
hkFreeList::hkFreeList(unsigned __int64 elementSize, unsigned __int64 align, unsigned __int64 blockSize, hkMemoryAllocator* elementAllocator, hkMemoryAllocator* blockAllocator)
{
    _init(elementSize, align, blockSize, elementAllocator, blockAllocator);
}
}   // namespace f4m_1419e8d00

// @f4 0x1419e8d70
// hkFreeList::init   hkfreelist.cpp:169
namespace f4m_1419e8d80 {
class hkFreeList;
class hkMemoryAllocator;

class hkFreeList
{
public:
    // src: PC_PDB_2019 0x1419e8dd0
    void freeAllMemory();
    // src: PC_PDB_2019 0x1419e8d80
    void init(unsigned __int64, unsigned __int64, unsigned __int64, hkMemoryAllocator*, hkMemoryAllocator*);
protected:
    // src: PC_PDB_2019 0x1419e9870
    void _init(unsigned __int64, unsigned __int64, unsigned __int64, hkMemoryAllocator*, hkMemoryAllocator*);
};

// src: PC_PDB_2019 0x1419e8d80 (function name)
// src: PDB 1.10.155 (parameter names)
void hkFreeList::init(unsigned __int64 elementSize, unsigned __int64 align, unsigned __int64 blockSize, hkMemoryAllocator* elementAllocator, hkMemoryAllocator* blockAllocator)
{
    freeAllMemory();
    _init(elementSize, align, blockSize, elementAllocator, blockAllocator);
}
}   // namespace f4m_1419e8d80

// @f4 0x1419e8dc0
// hkFreeList::freeAllMemory   hkfreelist.cpp:277
namespace f4m_1419e8dd0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    uint8_t pad30[0x10];
    void* m40; // +0x40
    void* m48; // +0x48
    uint8_t pad50[0x10];
    void* m60; // +0x60
    void* m68; // +0x68
};

void hkFreeList_freeBlocks(Object*, void*);

void hkFreeList_freeAllMemory(Object* apArg1)
{
    hkFreeList_freeBlocks(apArg1, apArg1->m18);
    void* value = apArg1->m20;
    apArg1->m18 = 0;
    hkFreeList_freeBlocks(apArg1, value);
    apArg1->m20 = 0;
    apArg1->m0 = 0;
    apArg1->m28 = 0;
    apArg1->m68 = 0;
    apArg1->m60 = 0;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m10 = 0;
}
}   // namespace f4m_1419e8dd0

// @f4 0x1419e8e20
// hkFreeList::freeAll   hkfreelist.cpp:923
namespace f4m_1419e8e30 {
void hkFreeList_freeAll(uint64_t *argument1)
{
  int64_t *value1;
  int64_t value2;
  uint64_t value3;

  argument1[0xd] = argument1[0xc];
  value1 = (int64_t *)argument1[3];
  if (value1 != (int64_t *)0x0) {
    *argument1 = 0;
    value2 = *value1;
    while (value2 != 0) {
      value1 = (int64_t *)*value1;
      value2 = *value1;
    }
    *value1 = argument1[4];
    value3 = argument1[3];
    argument1[3] = 0;
    argument1[8] = 0;
    argument1[9] = 0;
    argument1[2] = 0;
    argument1[4] = value3;
  }
  return;
}
}   // namespace f4m_1419e8e30

// @f4 0x1419e8e70
// hkFreeList::getMemoryStatistics   hkfreelist.cpp:959
namespace f4m_1419e8e80 {
struct Source_1419e8e80 {
    uint64_t unk00;           
    uint64_t unk08;           
    uint64_t unk10;           
    uint64_t unk18;           
    uint64_t unk20;           
    uint64_t unk28;           
    uint64_t unk30;           
    uint64_t unk38;           
    uint64_t unk40;           
    uint64_t unk48;           
    uint64_t unk50;           
    uint64_t unk58;           
    uint64_t unk60;           
    uint64_t unk68;           
};

struct Result_1419e8e80 {
    uint64_t unk00;           
    uint64_t unk08;           
    uint64_t unk10;           
    uint64_t unk18;           
    uint64_t unk20;           
    uint64_t unk28;           
};

uint64_t hkFreeList_calculateBlockAllocatedSize(Source_1419e8e80* source, uint64_t value);

void hkFreeList_getMemoryStatistics(Source_1419e8e80* source, Result_1419e8e80* result)
{
    result->unk00 = hkFreeList_calculateBlockAllocatedSize(source, source->unk20) + hkFreeList_calculateBlockAllocatedSize(source, source->unk18);
    uint64_t offset = source->unk68;
    uint64_t scale = source->unk08;
    uint64_t span = source->unk60;
    uint64_t product = scale * offset;
    result->unk18 = product;
    uint64_t remaining = span - offset;
    uint64_t scaledRemaining = remaining * source->unk08;
    result->unk08 = scaledRemaining;
    uint64_t finalScale = source->unk08;
    result->unk20 = product;
    result->unk28 = finalScale;
}
}   // namespace f4m_1419e8e80

// @f4 0x1419e8ef0
// hkFreeList::findGarbage   hkfreelist.cpp:533
namespace f4m_1419e8f00 {
class hkFreeList
{
public:
    struct Element
    {
        Element* m_next;
    };

    struct Block
    {
        Block* m_next;
        hkUint8* m_elementsAlloc;
        hkUint8* m_elements;
        hk_size_t m_numElements;
    };

    int findGarbage();

protected:
    void _moveTopToFree();

    Element* m_free;
    hk_size_t m_elementSize;
    Block* m_lastIncrementalBlock;
    Block* m_activeBlocks;
    Block* m_freeBlocks;
    hk_size_t m_blockSize;
    hk_size_t m_align;
    hk_size_t m_numBlockElements;
    hkUint8* m_top;
    hkUint8* m_blockEnd;
    hkMemoryAllocator* m_elementAllocator;
    hkMemoryAllocator* m_blockAllocator;
    hk_size_t m_totalNumElements;
    hk_size_t m_numFreeElements;
};

// hkAlgorithm::sortList<hkFreeList::Element>
hkFreeList::Element* hkAlgorithm_sortList(hkFreeList::Element* head);

hkFreeList::Block* _sortByAllocationAddress(hkFreeList::Block* blocks);

// src: PC_PDB_2019 0x1419e8f00
int hkFreeList::findGarbage()
{
    if (!m_activeBlocks)
    {
        return 0;
    }

    // Sort the blocks and the free elements by address, so they can be walked together
    m_activeBlocks = _sortByAllocationAddress(m_activeBlocks);
    _moveTopToFree();
    m_free = hkAlgorithm_sortList(m_free);

    // Dummy list heads, so the first block and element unlink like the rest
    Block activeBlocksHead;
    activeBlocksHead.m_next = m_activeBlocks;
    Element freeElementsHead;
    freeElementsHead.m_next = m_free;

    Block* prevBlock = &activeBlocksHead;
    Element* prevElement = &freeElementsHead;

    int numFreeBlocks = 0;
    Element* cur = freeElementsHead.m_next;
    Block* block = activeBlocksHead.m_next;
    while (block)
    {
        hkUint8* start = block->m_elements;
        hkUint8* end = start + block->m_numElements * m_elementSize;

        // Count how many consecutive free elements start the block
        while (start == (hkUint8*)cur && start < end)
        {
            cur = cur->m_next;
            start += m_elementSize;
        }

        if (start == end)
        {
            // Every element is free: move the block to the free block list, and drop its elements
            prevBlock->m_next = block->m_next;
            numFreeBlocks++;
            block->m_next = m_freeBlocks;
            m_freeBlocks = block;
            block = prevBlock->m_next;
            prevElement->m_next = cur;
        }
        else
        {
            // Skip the free elements that are in this block
            while (cur && (hkUint8*)cur < end)
            {
                cur = cur->m_next;
            }
            while (prevElement->m_next != cur)
            {
                prevElement = prevElement->m_next;
            }
            prevBlock = block;
            block = block->m_next;
        }
    }

    m_free = freeElementsHead.m_next;
    m_activeBlocks = activeBlocksHead.m_next;
    m_lastIncrementalBlock = nullptr;
    return numFreeBlocks;
}
}   // namespace f4m_1419e8f00

// @f4 0x1419e9000
// hkFreeList::incrementalFindGarbage   hkfreelist.cpp:395
namespace f4m_1419e9010 {
struct Item_1419e9010 {
    Item_1419e9010* next;
};

struct Queue_1419e9010 {
    uint64_t unk00;
    uint64_t unk08;
    Item_1419e9010** headSlot;
    Item_1419e9010* tail;
    Item_1419e9010* freeList;
};

int hkFreeList_calcBlockFree(Queue_1419e9010* queue, Item_1419e9010* item);

bool* hkFreeList_incrementalFindGarbage(Queue_1419e9010* queue, bool* empty, int maxCount, int* countOut)
{
    int count = 0;
    do {
        if (count >= maxCount)
            break;

        Item_1419e9010* item;
        if (queue->headSlot != 0) {
            item = *queue->headSlot;
            if (item == 0) {
                *countOut = count;
                *empty = true;
                queue->headSlot = 0;
                return empty;
            }
            if (hkFreeList_calcBlockFree(queue, item)) {
                *queue->headSlot = item->next;
                item->next = queue->freeList;
                queue->freeList = item;
            } else {
                queue->headSlot = &item->next;
            }
        } else {
            item = queue->tail;
            if (item == 0) {
                *countOut = count;
                *empty = true;
                queue->headSlot = 0;
                return empty;
            }
            if (hkFreeList_calcBlockFree(queue, item)) {
                queue->tail = item->next;
                item->next = queue->freeList;
                queue->freeList = item;
            } else {
                queue->headSlot = &item->next;
            }
        }
        ++count;
    } while (true);

    *countOut = count;
    *empty = queue->headSlot == 0;
    return empty;
}
}   // namespace f4m_1419e9010

// @f4 0x1419e90f0
// hkFreeList::freeAllFreeBlocks   hkfreelist.cpp:759
namespace f4m_1419e9100 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void hkFreeList_freeBlocks(Object*, void*);

void hkFreeList_freeAllFreeBlocks(Object* apArg1)
{
    hkFreeList_freeBlocks(apArg1, apArg1->m20);
    apArg1->m20 = 0;
}
}   // namespace f4m_1419e9100

// @f4 0x1419e9120
// hkFreeList::addToSnapshot   hkfreelist.cpp:690
namespace f4m_1419e9130 {
// Havok 2014.1 hkMemorySnapshot.h
class hkMemorySnapshot
{
	public:

		typedef int ProviderId;
		typedef int AllocationId;

		enum StatusBits
		{
			STATUS_OVERHEAD,
			STATUS_USED,
			STATUS_UNUSED,
		};
		typedef hkEnum<StatusBits,hkInt8> Status;

		AllocationId addItem(ProviderId id, Status status, const void* address, int size);
};

// Havok 2014.1 hkFreeList.h
class hkFreeList
{
	public:

		struct Element
		{
			Element* m_next;
		};

		struct Block
		{
			Block* m_next;
			hkUint8* m_elementsAlloc;
			hkUint8* m_elements;
			hk_size_t m_numElements;
		};

	protected:

		void _moveTopToFree();

	public:

		int addToSnapshot(hkMemorySnapshot& snap, hkMemorySnapshot::Status usage, int parentId);

	protected:

		Element* m_free;
		hk_size_t m_elementSize;
		Block* m_lastIncrementalBlock;
		Block* m_activeBlocks;
		Block* m_freeBlocks;
		hk_size_t m_blockSize;
		hk_size_t m_align;
		hk_size_t m_numBlockElements;
		hkUint8* m_top;
		hkUint8* m_blockEnd;
		hkMemoryAllocator* m_elementAllocator;
		hkMemoryAllocator* m_blockAllocator;
		hk_size_t m_totalNumElements;

	public:

		hk_size_t m_numFreeElements;
};

hkFreeList::Block* _sortByAllocationAddress( hkFreeList::Block* blocks );

// hkAlgorithm::sortList<hkFreeList::Element> (Havok 2014.1 hkSort.h), out-of-line copy the map does not name
hkFreeList::Element* hkAlgorithm_sortList( hkFreeList::Element* head );

// src: PC_PDB_2019 0x1419e9130
int hkFreeList::addToSnapshot(hkMemorySnapshot& snap, hkMemorySnapshot::Status usage, int parentId)
{
	const hkMemorySnapshot::Status freeStatus = (usage == hkMemorySnapshot::STATUS_USED) ? hkMemorySnapshot::Status(hkMemorySnapshot::STATUS_UNUSED) : usage;

	for (Block* block = m_freeBlocks; block; block = block->m_next)
	{
		hkUint8* end = block->m_elements + block->m_numElements * m_elementSize;
		for (hkUint8* p = block->m_elements; p < end; p += m_elementSize)
		{
			snap.addItem(parentId, freeStatus, p, int(m_elementSize));
		}
	}

	if (m_activeBlocks || m_free)
	{
		m_activeBlocks = _sortByAllocationAddress(m_activeBlocks);
		_moveTopToFree();
		m_free = hkAlgorithm_sortList(m_free);

		Element* curFree = m_free;
		for (Block* block = m_activeBlocks; block; block = block->m_next)
		{
			hkUint8* end = block->m_elements + block->m_numElements * m_elementSize;
			for (hkUint8* p = block->m_elements; p < end; p += m_elementSize)
			{
				if (p == (hkUint8*)curFree)
				{
					snap.addItem(parentId, freeStatus, p, int(m_elementSize));
					curFree = curFree->m_next;
				}
				else
				{
					snap.addItem(parentId, usage, p, int(m_elementSize));
				}
			}
		}
	}
	return 0;
}
}   // namespace f4m_1419e9130

// @f4 0x1419e9290
// hkFreeList::walkMemory   hkfreelist.cpp:642
namespace f4m_1419e92a0 {
class hkMemoryAllocator;

typedef unsigned char hkUint8;
typedef void (*hkMemoryWalkCallback)(void* start, unsigned __int64 size, bool allocated, int pool, void* param);

// src: PC_PDB_2019 (hkFreeList)
class hkFreeList
{
public:
    struct Element
    {
        Element* m_next;                        // 00
    };

    struct Block
    {
        Block* m_next;                          // 00
        void* m_base;                           // 08
        hkUint8* m_start;                       // 10
        unsigned __int64 m_numElements;         // 18
    };

    void walkMemory(hkMemoryWalkCallback callback, int pool, void* param);

protected:
    void _walkMemoryBlockList(Block* block, hkMemoryWalkCallback callback, int pool, void* param);
    void _moveTopToFree();

    Element* m_free;                            // 00
    unsigned __int64 m_elementSize;             // 08
    Block* m_lastIncrementalBlock;              // 10
    Block* m_activeBlocks;                      // 18
    Block* m_freeBlocks;                        // 20
    unsigned __int64 m_blockSize;               // 28
    unsigned __int64 m_align;                   // 30
    unsigned __int64 m_numBlockElements;        // 38
    hkUint8* m_top;                             // 40
    hkUint8* m_blockEnd;                        // 48
    hkMemoryAllocator* m_elementAllocator;      // 50
    hkMemoryAllocator* m_blockAllocator;        // 58
    unsigned __int64 m_totalNumElements;        // 60
    unsigned __int64 m_numFreeElements;         // 68
};

hkFreeList::Block* _sortByAllocationAddress(hkFreeList::Block* blocks);

// hkAlgorithm::sortList<hkFreeList::Element> (template instance not bound in the symbol map, so called by address)
hkFreeList::Element* hkAlgorithm_sortList(hkFreeList::Element* head);

// src: PC_PDB_2019 0x1419e92a0 (Havok/Common/Base/Memory/Allocator/FreeList/hkFreeList.cpp)
// Reports every element of the free list to the callback: free blocks first, then each element of the active blocks,
// flagged allocated unless it is on the (address-sorted) free element list.
void hkFreeList::walkMemory(hkMemoryWalkCallback callback, int pool, void* param)
{
    _walkMemoryBlockList(m_freeBlocks, callback, pool, param);

    if (m_activeBlocks == 0 && m_free == 0)
        return;

    m_activeBlocks = _sortByAllocationAddress(m_activeBlocks);
    _moveTopToFree();
    m_free = hkAlgorithm_sortList(m_free);

    Element* freeElement = m_free;
    for (Block* block = m_activeBlocks; block; block = block->m_next)
    {
        hkUint8* cur = block->m_start;
        hkUint8* end = cur + m_elementSize * block->m_numElements;
        for (; cur < end; cur += m_elementSize)
        {
            if ((void*)cur == (void*)freeElement)
            {
                callback(cur, m_elementSize, false, pool, param);
                freeElement = freeElement->m_next;
            }
            else
            {
                callback(cur, m_elementSize, true, pool, param);
            }
        }
    }
}
}   // namespace f4m_1419e92a0

// @f4 0x1419e9390
// hkFreeList::bestBlockSize   hkfreelist.cpp:916
namespace f4m_1419e93a0 {
void* hkFreeList_bestBlockSize(void* base, uint64_t index)
{
    if (index <= 0x10)
        return (uint8_t*)base + 0x20;
    return (uint8_t*)base + index + 0x10;
}
}   // namespace f4m_1419e93a0

// @f4 0x1419e93b0
// hkFreeList::calcNumBlocks   hkfreelist.cpp:175
namespace f4m_1419e93c0 {
int hkFreeList_calcNumBlocks(uint64_t *argument1)
{
  int value1;

  value1 = 0;
  for (; argument1 != (uint64_t *)0x0; argument1 = (uint64_t *)*argument1) {
    value1 = value1 + 1;
  }
  return value1;
}
}   // namespace f4m_1419e93c0

// @f4 0x1419e93e0
// hkFreeList::_getSortedBlockHeads   hkfreelist.cpp:980
namespace f4m_1419e93f0 {
void* hkAlgorithm_sortList_2(void* handle);

struct PairHolder_1419e93f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* first;   
    void* second;  
};

int32_t hkFreeList_getSortedBlockHeads(PairHolder_1419e93f0* holder, void** out)
{
    holder->first = hkAlgorithm_sortList_2(holder->first);
    holder->second = hkAlgorithm_sortList_2(holder->second);

    int32_t count = 0;
    if (holder->first != 0) {
        out[0] = holder->first;
        count = 1;
    }
    if (holder->second != 0) {
        out[count] = holder->second;
        ++count;
    }
    return count;
}
}   // namespace f4m_1419e93f0

// @f4 0x1419e9440
// hkFreeList::addSpace   hkfreelist.cpp:767
namespace f4m_1419e9450 {
// Havok 2014.1 hkFreeList.h
class hkFreeList
{
	public:

		struct Element
		{
			Element* m_next;
		};

		struct Block
		{
			Block* m_next;
			hkUint8* m_elementsAlloc;
			hkUint8* m_elements;
			hk_size_t m_numElements;
		};

		static hk_size_t __cdecl bestBlockSize(hk_size_t elementSpace, hk_size_t align);

	protected:

		void* addSpace();

		void _addBlockElements(Block* block)
		{
			m_top = block->m_elements;
			m_blockEnd = block->m_elements + block->m_numElements * m_elementSize;
		}

	protected:

		Element* m_free;
		hk_size_t m_elementSize;
		Block* m_lastIncrementalBlock;
		Block* m_activeBlocks;
		Block* m_freeBlocks;
		hk_size_t m_blockSize;
		hk_size_t m_align;
		hk_size_t m_numBlockElements;
		hkUint8* m_top;
		hkUint8* m_blockEnd;
		hkMemoryAllocator* m_elementAllocator;
		hkMemoryAllocator* m_blockAllocator;
		hk_size_t m_totalNumElements;

	public:

		hk_size_t m_numFreeElements;
};

// src: PC_PDB_2019 0x1419e9450
void* hkFreeList::addSpace()
{
	if (m_freeBlocks)
	{
		Block* block = m_freeBlocks;
		m_freeBlocks = block->m_next;

		_addBlockElements(block);

		block->m_next = m_activeBlocks;
		m_activeBlocks = block;

		m_numFreeElements--;

		void* data = reinterpret_cast<void*>(m_top);
		m_top += m_elementSize;
		return data;
	}

	if (m_blockSize <= 0)
	{
		hk_size_t numElements = hkMath::max2(hk_size_t(1), hk_size_t(256) / m_elementSize);
		m_blockSize = bestBlockSize(m_elementSize * numElements, m_align);
	}

	Block* block;
	if (m_blockAllocator)
	{
		block = static_cast<Block*>(m_blockAllocator->blockAlloc(sizeof(Block)));
		if (!block)
		{
			return 0;
		}

		int size = int(m_blockSize);
		void* mem = m_elementAllocator->bufAlloc(size);
		if (!mem)
		{
			m_blockAllocator->blockFree(block, sizeof(Block));
			return 0;
		}

		block->m_elementsAlloc = static_cast<hkUint8*>(mem);

		// HK_NEXT_MULTIPLE_OF (Havok 2014.1 hkBaseDefs.h)
		hkUint8* start = (hkUint8*)( ((hk_size_t(mem)) + ((m_align)-1)) & (~((m_align)+(hk_size_t(mem))*0-1)) );

		if (start == mem && size == int(m_blockSize))
		{
			block->m_numElements = m_numBlockElements;
			block->m_elements = static_cast<hkUint8*>(mem);
		}
		else
		{
			hk_size_t numElements = (size - (start - static_cast<hkUint8*>(mem))) / m_elementSize;
			block->m_elements = start;
			block->m_numElements = numElements;
		}
	}
	else
	{
		int size = int(m_blockSize);
		void* mem = m_elementAllocator->bufAlloc(size);
		if (!mem)
		{
			return 0;
		}

		block = static_cast<Block*>(mem);

		// HK_NEXT_MULTIPLE_OF (Havok 2014.1 hkBaseDefs.h)
		hkUint8* start = (hkUint8*)( ((hk_size_t(block + 1)) + ((m_align)-1)) & (~((m_align)+(hk_size_t(block + 1))*0-1)) );
		block->m_elementsAlloc = 0;

		block->m_numElements = (size - (start - static_cast<hkUint8*>(mem))) / m_elementSize;
		block->m_elements = start;
	}

	_addBlockElements(block);

	block->m_next = m_activeBlocks;
	m_activeBlocks = block;

	m_totalNumElements += block->m_numElements;
	m_numFreeElements += block->m_numElements - 1;

	void* data = reinterpret_cast<void*>(m_top);
	m_top += m_elementSize;
	return data;
}
}   // namespace f4m_1419e9450

// @f4 0x1419e9620
// hkFreeList::_calcNumFreeElements   hkfreelist.cpp:461
namespace f4m_1419e9630 {
int64_t hkFreeList_calcNumFreeElements(uint64_t *argument1)
{
  uint64_t *value1;
  int64_t value2;

  value2 = 0;
  for (value1 = (uint64_t *)*argument1; value1 != (uint64_t *)0x0; value1 = (uint64_t *)*value1)
  {
    value2 = value2 + 1;
  }
  value2 = value2 + (uint64_t)(argument1[9] - argument1[8]) / (uint64_t)argument1[1];
  for (value1 = (uint64_t *)argument1[4]; value1 != (uint64_t *)0x0;
      value1 = (uint64_t *)*value1) {
    value2 = value2 + value1[3];
  }
  return value2;
}
}   // namespace f4m_1419e9630

// @f4 0x1419e9680
// hkFreeList::_calcTotalNumElements   hkfreelist.cpp:528
namespace f4m_1419e9690 {
// src: PC_PDB_2019 0x1419e9690
// hkFreeList::_calcTotalNumElements
// Returns the number of elements held by the free list: the elements of its
// free blocks plus the elements of its active blocks.

class hkFreeList
{
public:
    struct Element;
    struct Block;

protected:
    unsigned __int64 _calcTotalNumElements() const;

    static unsigned __int64 _calcTotalNumElements(Block* block);

private:
    Element* m_free;                  // 0x00
    unsigned __int64 m_elementSize;   // 0x08
    Block* m_lastIncrementalBlock;    // 0x10
    Block* m_activeBlocks;            // 0x18
    Block* m_freeBlocks;              // 0x20
};

unsigned __int64 hkFreeList::_calcTotalNumElements() const
{
    return _calcTotalNumElements(m_freeBlocks) + _calcTotalNumElements(m_activeBlocks);
}
}   // namespace f4m_1419e9690

// @f4 0x1419e96c0
// hkFreeList::_calcTotalNumElements   hkfreelist.cpp:486
namespace f4m_1419e96d0 {
int64_t hkFreeList_calcTotalNumElements(uint64_t *argument1)
{
  int64_t value1;

  value1 = 0;
  for (; argument1 != (uint64_t *)0x0; argument1 = (uint64_t *)*argument1) {
    value1 = value1 + argument1[3];
  }
  return value1;
}
}   // namespace f4m_1419e96d0

// @f4 0x1419e96f0
// hkFreeList::_freeBlocks   hkfreelist.cpp:243
namespace f4m_1419e9700 {
// src: PC_PDB_2019 0x1419e9700
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);   // slot 2 (+0x10)
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);      // slot 4 (+0x20)
};

class hkFreeList
{
public:
    struct Block
    {
        Block* m_next;
        void* m_memory;
        void* m_pad10;
        unsigned __int64 m_numElements;
    };
    char pad[0x28];
    int m_blockSize;                        // +0x28
    char pad2c[0x24];
    hkMemoryAllocator* m_elementAllocator;  // +0x50
    hkMemoryAllocator* m_blockAllocator;    // +0x58
    unsigned __int64 m_totalNumElements;    // +0x60
    unsigned __int64 m_numFreeElements;     // +0x68
protected:
    int _freeBlocks(Block* cur);
};

int hkFreeList::_freeBlocks(Block* cur)
{
    int num = 0;
    while (cur)
    {
        m_totalNumElements -= cur->m_numElements;
        m_numFreeElements -= cur->m_numElements;
        num++;
        Block* next = cur->m_next;
        if (m_blockAllocator)
        {
            m_elementAllocator->bufFree(cur->m_memory, m_blockSize);
            m_blockAllocator->blockFree(cur, sizeof(Block));
        }
        else
        {
            m_elementAllocator->bufFree(cur, m_blockSize);
        }
        cur = next;
    }
    return num;
}
}   // namespace f4m_1419e9700

// @f4 0x1419e97a0
// hkFreeList::_calculateBlockAllocatedSize   hkfreelist.cpp:497
namespace f4m_1419e97b0 {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual int getAllocatedSize(const void* obj, int nbytes);  // 48
};

class hkFreeList
{
public:
	struct Block
	{
		Block* m_next;       // 00
		char* m_start;       // 08
		uint64_t unk10;      // 10
		uint64_t unk18;      // 18
	};

	size_t _calculateBlockAllocatedSize(Block* cur) const;

	uint8_t unk00[0x28];
	int m_blockSize;                        // 28
	uint8_t unk2C[0x24];
	hkMemoryAllocator* m_elementAllocator;  // 50
	hkMemoryAllocator* m_blockAllocator;    // 58
};

// src: PC_PDB_2019 0x1419e97b0
size_t hkFreeList::_calculateBlockAllocatedSize(Block* cur) const
{
	size_t total = 0;
	if (m_blockAllocator) {
		for (; cur; cur = cur->m_next) {
			total += m_blockAllocator->getAllocatedSize(cur, sizeof(Block));
			total += m_elementAllocator->getAllocatedSize(cur->m_start, m_blockSize);
		}
	} else {
		for (; cur; cur = cur->m_next)
			total += m_elementAllocator->getAllocatedSize(cur, m_blockSize);
	}
	return total;
}
}   // namespace f4m_1419e97b0

// @f4 0x1419e9860
// hkFreeList::_init   hkfreelist.cpp:121
namespace f4m_1419e9870 {
extern DWORD hkMemoryRouter_s_memoryRouter;

struct Allocator_1419e9870
{
    uint64_t unk00;                 
    uint64_t alignment;             
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    uint64_t unk28;                 
    uint64_t unk30;                 
    uint64_t unk38;                 
    uint64_t unk40;                 
    uint64_t unk48;                 
    void* tlsValue;                 
    uint64_t unk58;                 
    uint64_t unk60;                 
    uint64_t unk68;                 
};

void hkFreeList_init(Allocator_1419e9870* allocator, uint64_t start, uint64_t end, uint64_t size, void* tlsArg, uint64_t extra)
{
    void* tls = tlsArg;
    if (tls == 0) {
        tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls = *(void**)((uint8_t*)tls + 0x58);
    }

    allocator->tlsValue = tls;
    allocator->unk00 = 0;
    allocator->unk18 = 0;
    allocator->unk20 = 0;
    allocator->unk58 = extra;
    allocator->unk28 = size;
    allocator->unk30 = end;
    allocator->unk40 = 0;
    allocator->unk48 = 0;
    allocator->unk68 = 0;
    allocator->unk60 = 0;
    allocator->unk10 = 0;

    uint64_t align = end;
    if (start < end) {
        align = end;
    } else {
        align = (start + end - 1) & ~(end - 1);
    }

    allocator->alignment = align;
    allocator->unk38 = size / align;
}
}   // namespace f4m_1419e9870

// @f4 0x1419e9910
// hkFreeList::_walkMemoryBlockList   hkfreelist.cpp:625
namespace f4m_1419e9920 {
struct RangeNode_1419e9920 {
    RangeNode_1419e9920* next;
    uint8_t pad[8];
    uint8_t* begin;
    uint64_t count;
};

struct RangeList_1419e9920 {
    uint8_t pad[8];
    uint64_t stride;
};

void hkFreeList_walkMemoryBlockList(RangeList_1419e9920* list, RangeNode_1419e9920* node, void (*callback)(uint8_t*, uint64_t, int, int, void*), int arg4, void* arg5)
{
    if (!node)
        return;

    uint64_t stride = list->stride;
    do
    {
        uint8_t* begin = node->begin;
        uint8_t* end = begin + node->count * stride;
        while (begin < end)
        {
            callback(begin, stride, 0, arg4, arg5);
            stride = list->stride;
            begin += stride;
        }
        node = node->next;
    } while (node);
}
}   // namespace f4m_1419e9920

// @f4 0x1419e99c0
// hkFreeList::_checkFreeBlocks   hkfreelist.cpp:186
namespace f4m_1419e99d0 {
class hkBool
{
public:
    hkBool(bool b) : m_bool(b ? 1 : 0) {}
    char m_bool;
};

class hkMemoryAllocator;

class hkFreeList
{
public:
    struct Element
    {
        Element* m_next;
    };

    struct Block
    {
        Block* m_next;              // 0x00
        void* m_pad08;              // 0x08
        unsigned char* m_start;     // 0x10
        unsigned __int64 m_numElements; // 0x18
    };

    hkBool _checkFreeBlocks();

protected:
    unsigned __int64 _calcNumFreeElements() const;
    unsigned __int64 _calcTotalNumElements() const;

public:

    Element* m_free;                        // 0x00
    unsigned __int64 m_elementSize;         // 0x08
    Block* m_lastIncrementalBlock;          // 0x10
    Block* m_activeBlocks;                  // 0x18
    Block* m_freeBlocks;                    // 0x20
    unsigned __int64 m_blockSize;           // 0x28
    unsigned __int64 m_align;               // 0x30
    unsigned __int64 m_numBlockElements;    // 0x38
    unsigned char* m_top;                   // 0x40
    unsigned char* m_blockEnd;              // 0x48
    hkMemoryAllocator* m_elementAllocator;  // 0x50
    hkMemoryAllocator* m_blockAllocator;    // 0x58
    unsigned __int64 m_totalNumElements;    // 0x60
    unsigned __int64 m_numFreeElements;     // 0x68
};

// src: PC_PDB_2019 0x1419e99d0
hkBool hkFreeList::_checkFreeBlocks()
{
    if (_calcNumFreeElements() != m_numFreeElements)
        return false;
    if (_calcTotalNumElements() != m_totalNumElements)
        return false;

    Element* cur = m_free;
    while (cur)
    {
        unsigned __int64 addr = (unsigned __int64)cur;
        if ((addr & (m_align - 1)) != 0)
            return false;

        Block* block = m_activeBlocks;
        while (block)
        {
            unsigned __int64 start = (unsigned __int64)block->m_start;
            if (addr >= start && addr < start + block->m_numElements * m_elementSize)
                break;
            block = block->m_next;
        }
        if (!block)
            return false;

        unsigned __int64 offset = addr - (unsigned __int64)block->m_start;
        if (offset % m_elementSize != 0)
            return false;

        cur = cur->m_next;
    }
    return true;
}
}   // namespace f4m_1419e99d0

// @f4 0x1419e9c40
// hkFreeList::_moveTopToFree   hkfreelist.cpp:375
namespace f4m_1419e9c50 {
struct FreeList_1419e9c50
{
    void* head;          
    uint64_t stride;     
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t cursor;     
    uint64_t limit;      
};

void hkFreeList_moveTopToFree(FreeList_1419e9c50* list)
{
    uint64_t cursor = list->cursor;
    void* head = list->head;

    if (cursor < list->limit)
    {
        do
        {
            *(void**)cursor = head;
            head = (void*)cursor;
            cursor += list->stride;
        } while (cursor < list->limit);
    }

    list->head = head;
    list->limit = 0;
    list->cursor = 0;
}
}   // namespace f4m_1419e9c50

// @f4 0x1419e9c80
// _sortByAllocationAddress   hkfreelist.cpp:16
namespace f4m_1419e9c90 {
class hkFreeList
{
public:
    struct Block
    {
        Block* m_next;
        unsigned char* m_elementsAlloc;
        unsigned char* m_elements;
        unsigned __int64 m_numElements;
    };
};

// src: PC_PDB_2019 0x1419e9c90
hkFreeList::Block* _sortByAllocationAddress(hkFreeList::Block* headPtr)
{
    if (!headPtr)
        return 0;

    hkFreeList::Block preHead;

    int insize = 1;
    hkFreeList::Block* p = headPtr;
    for (;;)
    {
        int nmerges = 0;
        preHead.m_next = 0;
        hkFreeList::Block* tail = &preHead;
        while (p)
        {
            ++nmerges;
            hkFreeList::Block* q = p;
            int psize = 0;
            while (psize < insize && q)
            {
                q = q->m_next;
                ++psize;
            }
            int qsize = insize;
            while (psize > 0 && qsize > 0 && q)
            {
                hkFreeList::Block* e;
                if (p->m_elementsAlloc <= q->m_elementsAlloc)
                {
                    e = p; p = p->m_next; --psize;
                }
                else
                {
                    e = q; q = q->m_next; --qsize;
                }
                tail->m_next = e;
                tail = e;
            }
            while (psize > 0)
            {
                tail->m_next = p;
                tail = p;
                p = p->m_next;
                --psize;
            }
            while (qsize > 0 && q)
            {
                tail->m_next = q;
                tail = q;
                q = q->m_next;
                --qsize;
            }
            p = q;
        }
        tail->m_next = 0;
        if (nmerges <= 1)
            return preHead.m_next;
        insize *= 2;
        p = preHead.m_next;
    }
}
}   // namespace f4m_1419e9c90

// @f4 0x1419e9d80
// hkAllocateStack<hkFreeList::Element *>   hkmemoryrouter.h:372
namespace f4m_1419e9d90 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x1419e9d90)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_1419e9d90 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc_1419e9d90* self, int size);

void* hkAllocateStack_f(int n, const char*) {
    StackAlloc_1419e9d90* s = reinterpret_cast<StackAlloc_1419e9d90*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace f4m_1419e9d90

// @f4 0x1419e9dd0
// hkDeallocateStack<hkFreeList::Element *>   hkmemoryrouter.h:385
namespace f4m_1419e9de0 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1419e9de0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_1419e9de0 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc_1419e9de0* self, void* ptr, int size);

void hkDeallocateStack_f(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc_1419e9de0* s = reinterpret_cast<StackAlloc_1419e9de0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace f4m_1419e9de0

// @f4 0x1419e9e60
// hkAlgorithm::quickSortRecursive<hkFreeList::Element *,hkBool (__cdecl*)(hkFreeList::Element const *,hkFreeList::Element const *)>   hksort.inl:92
namespace f4m_1419e9e70 {
// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h and hkSort.inl,
// Common/Base/Memory/Allocator/FreeList/hkFreeList.h, Common/Base/Types/hkBaseTypes.h

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    operator bool() const { return m_bool != 0; }

private:
    char m_bool;
};

class hkFreeList
{
public:
    struct Element
    {
        Element* m_next;
    };
};

namespace hkAlgorithm
{
    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i, j;
        __declspec(align(16)) T str;
    begin:
        i = h;
        j = d;

        str = pArr[(d + h) >> 1];

        do
        {
            while (cmpLess(pArr[j], str))
            {
                j++;
            }
            while (cmpLess(str, pArr[i]))
            {
                i--;
            }

            if (i >= j)
            {
                if (i != j)
                {
                    __declspec(align(16)) T zal;
                    T& pi = pArr[i];
                    T& pj = pArr[j];
                    zal = pi;
                    pi = pj;
                    pj = zal;
                }

                i--;
                j++;
            }
        } while (j <= i);

        if (d < i)
        {
            quickSortRecursive(pArr, d, i, cmpLess);
        }

        if (j < h)
        {
            d = j;
            goto begin;
        }
    }
}

// src: f4decomp symbol map (the target's own decorated name: this instantiation)
template void hkAlgorithm::quickSortRecursive<hkFreeList::Element*, hkBool (*)(const hkFreeList::Element*, const hkFreeList::Element*)>(
    hkFreeList::Element** pArr, int d, int h, hkBool (*cmpLess)(const hkFreeList::Element*, const hkFreeList::Element*));
}   // namespace f4m_1419e9e70

// @f4 0x1419ea020
// hkAlgorithm::sortList<hkFreeList::Block>   hksort.h:243
namespace f4m_1419ea030 {
void hkAlgorithm_sortList_3();

void hkAlgorithm_sortList_2(void)
{
    hkAlgorithm_sortList_3();
    return;
}
}   // namespace f4m_1419ea030

// @f4 0x1419ea030
// hkAlgorithm::sortList<hkFreeList::Element>   hksort.h:243
namespace f4m_1419ea040 {
void hkAlgorithm_sortList_3();

void hkAlgorithm_sortList(void)
{
    hkAlgorithm_sortList_3();
    return;
}
}   // namespace f4m_1419ea040

// @f4 0x1419ea040
// hkEnum<enum hkMemorySnapshot::StatusBits,signed char>::hkEnum<enum hkMemorySnapshot::StatusBits,signed char>   hkbasetypes.h:753
namespace f4m_1419ea050 {
// src: PC_PDB_2019 0x1419ea050
//
// hkEnum<enum hkMemorySnapshot::StatusBits, signed char>::hkEnum
// Stores the enum value into the single-byte storage field and returns this.

namespace hkMemorySnapshot {
    enum StatusBits : signed char {
        STATUS_NONE = 0
    };
}

struct hkEnumStorage {
    char m_storage;
};

hkEnumStorage* hkEnum_ctor(hkEnumStorage* self, hkMemorySnapshot::StatusBits e) {
    self->m_storage = static_cast<char>(e);
    return self;
}
}   // namespace f4m_1419ea050

// @f4 0x1419ea050
// hkFixedArray<hkFreeList::Element *>::hkFixedArray<hkFreeList::Element *>   hklocalbuffer.h:43
namespace f4m_1419ea060 {
// src: PC_PDB_2019 0x1419ea060  hkFixedArray<hkFreeList::Element*>::hkFixedArray<hkFreeList::Element*>()
struct hkFixedArray_ctor
{
    hkFixedArray_ctor();
};

hkFixedArray_ctor::hkFixedArray_ctor()
{
}
}   // namespace f4m_1419ea060

// @f4 0x1419ea060
// hkLocalBuffer<hkFreeList::Element *>::hkLocalBuffer<hkFreeList::Element *>   hklocalbuffer.h:69
namespace f4m_1419ea070 {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;

protected:
    void* allocateFromNewSlab(int numBytes);

public:
    char* blockAlloc(int numBytes)
    {
        char* p = m_cur;
        char* end = p + numBytes;
        if (numBytes > m_slabSize || end > m_end)
            return static_cast<char*>(allocateFromNewSlab(numBytes));
        m_cur = end;
        return p;
    }
};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what);
};

class hkFreeList { public: struct Element; };

// src: PC_PDB_2019 0x1419ea070
template <>
hkLocalBuffer<hkFreeList::Element*>::hkLocalBuffer(int capacity, const char*)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (capacity * static_cast<int>(sizeof(hkFreeList::Element*)) + 127) & ~127;
    m_data = reinterpret_cast<hkFreeList::Element**>(allocator->blockAlloc(numBytes));
    m_size = capacity;
}
}   // namespace f4m_1419ea070

// @f4 0x1419ea0d0
// hkLocalBuffer<hkFreeList::Element *>::~hkLocalBuffer<hkFreeList::Element *>   hklocalbuffer.h:76
namespace f4m_1419ea0e0 {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x1419ea0e0
extern unsigned int hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char m_pad2[8];
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};

struct Elem_1419ea0e0
{
	char m_pad[8];
};

template <typename T>
class hkLocalBuffer
{
public:
	T* m_pData;
	int m_iSize;

	~hkLocalBuffer()
	{
		hkLifoAllocator::free(m_pData, m_iSize * (int)sizeof(T));
	}
};

template class hkLocalBuffer<Elem_1419ea0e0>;
}   // namespace f4m_1419ea0e0

// @f4 0x1419ea1a0
// hkFreeList::_compareElements   hkfreelist.h:176
namespace f4m_1419ea1b0 {
bool* hkFreeList_compareElements(bool* result, uint64_t left, uint64_t right)
{
    *result = left < right;
    return result;
}
}   // namespace f4m_1419ea1b0
