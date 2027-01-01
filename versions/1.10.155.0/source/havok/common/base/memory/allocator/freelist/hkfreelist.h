#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/memory/system/util/hkmemorysnapshot.h"

class hkBool;
template <class ENUM, class STORAGE> class hkEnum;

class hkFreeList {
public:
    struct Element {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Element);
        Element *m_next;
    };
    struct Block {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Block);
        Block *m_next;
        unsigned char *m_elementsAlloc;
        unsigned char *m_elements;
        unsigned __int64 m_numElements;
    };
    typedef void (*MemoryWalkCallback)(void *, unsigned __int64, bool, int, void *);
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    hkFreeList();
    hkFreeList(unsigned __int64, unsigned __int64, unsigned __int64, hkMemoryAllocator *, hkMemoryAllocator *);
    ~hkFreeList() { freeAllMemory(); }
    void init(unsigned __int64, unsigned __int64, unsigned __int64, hkMemoryAllocator *, hkMemoryAllocator *);
    hkBool canAlloc();
    void *alloc();
    void free(void *);
    void allocBatch(void **, int);
    void freeBatch(void **, int);
    void freeAllMemory();
    void freeAll();
    unsigned __int64 getElementSize() const;
    hkBool isOk();
    hkBool isFreeElementAvailable() const;
    void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const;
    int findGarbage();
    hkBool incrementalFindGarbage(int, int &);
    void garbageCollect();
    int freeAllFreeBlocks();
    hkBool hasFreeBlocks() const;
    unsigned __int64 getNumFreeElements() const { return m_numFreeElements; }
    unsigned __int64 getTotalNumElements() const { return m_totalNumElements; }
    unsigned __int64 getNumUsedElements() const;
    unsigned __int64 getBlockSize() const;
    int addToSnapshot(hkMemorySnapshot &, hkEnum<hkMemorySnapshot::StatusBits, signed char>, int);
    void walkMemory(void (*)(void *, unsigned __int64, bool, int, void *), int, void *);
    const Block *getActiveBlocks() const;
    const Block *getFreeBlocks() const;
    static unsigned __int64 bestBlockSize(unsigned __int64, unsigned __int64);
    static int calcNumBlocks(const Block *);
    int _getSortedBlockHeads(const Block **, int);
protected:
    void *addSpace();
    unsigned __int64 _calcNumFreeElements() const;
    static unsigned __int64 _calcTotalNumElements(Block *);
    unsigned __int64 _calcTotalNumElements() const;
    unsigned __int64 _calcNumUsedElements() const;
    int _freeBlocks(Block *);
    unsigned __int64 _calculateBlockAllocatedSize(Block *) const;
    void _init(unsigned __int64, unsigned __int64, unsigned __int64, hkMemoryAllocator *, hkMemoryAllocator *);
    static hkBool _compareBlocks(const Block *, const Block *);
    static hkBool _compareElements(const Element *, const Element *);
    
    void _addBlockElements(Block *block) {
        m_top = block->m_elements;
        m_blockEnd = block->m_elements + block->m_numElements * m_elementSize;
    }

    void _walkMemoryBlockList(Block *, void (*)(void *, unsigned __int64, bool, int, void *), int, void *);
    hkBool _checkFreeBlocks();
    unsigned int _calcBlockFree(Block *);
    void _moveTopToFree();
    Element *m_free;
    unsigned __int64 m_elementSize;
    Block *m_lastIncrementalBlock;
    Block *m_activeBlocks;
    Block *m_freeBlocks;
    unsigned __int64 m_blockSize;
    unsigned __int64 m_align;
    unsigned __int64 m_numBlockElements;
    unsigned char *m_top;
    unsigned char *m_blockEnd;
    hkMemoryAllocator *m_elementAllocator;
    hkMemoryAllocator *m_blockAllocator;
    unsigned __int64 m_totalNumElements;
public:
    unsigned __int64 m_numFreeElements;
};

#include "havok/common/base/memory/allocator/freelist/hkfreelist.inl"
