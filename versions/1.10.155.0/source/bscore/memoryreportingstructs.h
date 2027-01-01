#pragma once

struct MemoryStats {
    const char * pName;  // 0x0
    unsigned __int64 uiUsedSize;  // 0x8
    unsigned __int64 uiCommittedSize;  // 0x10
    unsigned __int64 uiReservedSize;  // 0x18
    unsigned int uiOverhead;  // 0x20
    unsigned __int64 uiFreeSize;  // 0x28
};

struct HeapStats {
    void Endian();
    const char * pHeapName;  // 0x0
    unsigned __int64 MemHeapSize;  // 0x8
    unsigned __int64 MemHeapCommitted;  // 0x10
    unsigned __int64 iMemAllocatedToBlocks;  // 0x18
    int iNumBlocks;  // 0x20
    int iNumFreeBlocks;  // 0x24
    unsigned __int64 iMemFreeInBlocks;  // 0x28
    unsigned __int64 iMemUsedInBlocks;  // 0x30
    unsigned __int64 iSmallestFreeBlock;  // 0x38
    unsigned __int64 iLargestFreeBlock;  // 0x40
    unsigned __int64 iHeapOverhead;  // 0x48
    unsigned __int64 iFreeListOverhead;  // 0x50
    unsigned __int64 iBlockOverhead;  // 0x58
    unsigned __int64 iTotalFree;  // 0x60
};

struct HeapModule {
    void Endian();
    static const unsigned int MAX_HP_LEN;
    char pName[256];  // 0x0
    int iSize;  // 0x100
};

struct HeapBucket {
    void Endian();
    int iSize;  // 0x0
    int iCount;  // 0x4
};

class MemoryPoolStats {
public:
    void Endian();
    const char * pDesc;  // 0x0
    unsigned int iOverhead;  // 0x8
    unsigned int iBlockSize;  // 0xc
    unsigned int iReservedMem;  // 0x10
    unsigned int iReservedPages;  // 0x14
    unsigned int iCommittedMem;  // 0x18
    unsigned int iCommittedPages;  // 0x1c
    unsigned int iHighCommittedPages;  // 0x20
    unsigned int iFreeBlocks;  // 0x24
    unsigned int iUsedBlocks;  // 0x28
};

class HeapBlockStats {
public:
    void Endian();
    static const unsigned int HBS_FLAGS_FREE;
    unsigned int iOverhead;  // 0x0
    unsigned int iSize;  // 0x4
    unsigned int iFlags;  // 0x8
    unsigned int iContext;  // 0xc
    unsigned int iCategory;  // 0x10
    int iLogIndex;  // 0x14
};
