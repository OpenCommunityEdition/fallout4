#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/source/common/base/memory/system/util/hkmemorysnapshot.h"

class hkBool;
template <class T, class U> class hkEnum;

class hkFreeList {
public:
    struct Element {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkFreeList::Element * m_next;  // 0x0
    };
    struct Block {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkFreeList::Block * m_next;  // 0x0
        unsigned char * m_elementsAlloc;  // 0x8
        unsigned char * m_elements;  // 0x10
        unsigned __int64 m_numElements;  // 0x18
    };
    typedef void (*MemoryWalkCallback)(void *, unsigned __int64, bool, int, void *);
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
    hkFreeList();
    hkFreeList(unsigned __int64, unsigned __int64, unsigned __int64, hkMemoryAllocator *, hkMemoryAllocator *);
    ~hkFreeList();
    void init(unsigned __int64, unsigned __int64, unsigned __int64, hkMemoryAllocator *, hkMemoryAllocator *);
    hkBool canAlloc();
    void * alloc();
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
    unsigned __int64 getNumFreeElements() const;
    unsigned __int64 getTotalNumElements() const;
    unsigned __int64 getNumUsedElements() const;
    unsigned __int64 getBlockSize() const;
    int addToSnapshot(hkMemorySnapshot &, hkEnum<hkMemorySnapshot::StatusBits, signed char>, int);
    void walkMemory(void (*)(void *, unsigned __int64, bool, int, void *), int, void *);
    const hkFreeList::Block * getActiveBlocks() const;
    const hkFreeList::Block * getFreeBlocks() const;
    static unsigned __int64 bestBlockSize(unsigned __int64, unsigned __int64);
    static int calcNumBlocks(const hkFreeList::Block *);
    int _getSortedBlockHeads(const hkFreeList::Block **, int);
protected:
    void * addSpace();
    unsigned __int64 _calcNumFreeElements() const;
    static unsigned __int64 _calcTotalNumElements(hkFreeList::Block *);
    unsigned __int64 _calcTotalNumElements() const;
    unsigned __int64 _calcNumUsedElements() const;
    int _freeBlocks(hkFreeList::Block *);
    unsigned __int64 _calculateBlockAllocatedSize(hkFreeList::Block *) const;
    void _init(unsigned __int64, unsigned __int64, unsigned __int64, hkMemoryAllocator *, hkMemoryAllocator *);
    static hkBool _compareBlocks(const hkFreeList::Block *, const hkFreeList::Block *);
    static hkBool _compareElements(const hkFreeList::Element *, const hkFreeList::Element *);
    void _addBlockElements(hkFreeList::Block *);
    void _walkMemoryBlockList(hkFreeList::Block *, void (*)(void *, unsigned __int64, bool, int, void *), int, void *);
    hkBool _checkFreeBlocks();
    unsigned int _calcBlockFree(hkFreeList::Block *);
    void _moveTopToFree();
    hkFreeList::Element * m_free;  // 0x0
    unsigned __int64 m_elementSize;  // 0x8
    hkFreeList::Block * m_lastIncrementalBlock;  // 0x10
    hkFreeList::Block * m_activeBlocks;  // 0x18
    hkFreeList::Block * m_freeBlocks;  // 0x20
    unsigned __int64 m_blockSize;  // 0x28
    unsigned __int64 m_align;  // 0x30
    unsigned __int64 m_numBlockElements;  // 0x38
    unsigned char * m_top;  // 0x40
    unsigned char * m_blockEnd;  // 0x48
    hkMemoryAllocator * m_elementAllocator;  // 0x50
    hkMemoryAllocator * m_blockAllocator;  // 0x58
    unsigned __int64 m_totalNumElements;  // 0x60
public:
    unsigned __int64 m_numFreeElements;  // 0x68
};
