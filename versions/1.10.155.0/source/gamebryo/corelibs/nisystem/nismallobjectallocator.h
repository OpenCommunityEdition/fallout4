#pragma once
#include "bscore/bscriticalsection.h"

class NiFixedAllocator;
class NiSmallObjectAllocator;

class NiFixedAllocator {
public:
    struct Chunk {
        Chunk();
        void Init(unsigned __int64 stBlockSize, unsigned char ucBlocks);
        void * Allocate(unsigned __int64 stBlockSize);
        void Deallocate(void * p, unsigned __int64 stBlockSize);
        void Reset(unsigned __int64 stBlockSize, unsigned char ucBlocks);
        void Release();
        bool HasAvailable(unsigned char ucNumBlocks) const;
        bool HasBlock(unsigned char * p, unsigned __int64 stChunkLength) const;
        bool IsFilled() const;
        unsigned char * m_pucData;  // 0x0
        unsigned char m_ucFirstAvailableBlock;  // 0x8
        unsigned char m_ucBlocksAvailable;  // 0x9
    };
private:
    void Push_Back(NiFixedAllocator::Chunk & kChunk);
    void Pop_Back();
    void Reserve(unsigned __int64 stNewSize);
    void DoDeallocate(void * p);
    NiFixedAllocator::Chunk * VicinityFind(void * p);
public:
    NiFixedAllocator();
    ~NiFixedAllocator();
    void Init(unsigned __int64 stBlockSize);
    void * Allocate();
    void Deallocate(void * p);
    unsigned __int64 BlockSize() const;
    bool operator<(unsigned __int64) const;
    unsigned __int64 GetNumChunks() const;
private:
    unsigned __int64 m_stBlockSize;  // 0x0
    unsigned char m_ucNumBlocks;  // 0x8
    NiFixedAllocator::Chunk * m_pkChunks;  // 0x10
    unsigned __int64 m_stNumChunks;  // 0x18
    unsigned __int64 m_stMaxNumChunks;  // 0x20
    NiFixedAllocator::Chunk * m_pkAllocChunk;  // 0x28
    NiFixedAllocator::Chunk * m_pkDeallocChunk;  // 0x30
    NiFixedAllocator::Chunk * m_pkEmptyChunk;  // 0x38
    BSCriticalSection m_kCriticalSection;  // 0x40
};

class NiSmallObjectAllocator {
    NiSmallObjectAllocator(const NiSmallObjectAllocator & stChunkSize);
public:
    NiSmallObjectAllocator(unsigned __int64 stChunkSize);
    void * Allocate(unsigned __int64 stNumBytes);
    void Deallocate(void * p, unsigned __int64 stNumBytes);
    NiFixedAllocator * GetFixedAllocatorForSize(unsigned __int64 stNumBytes);
private:
    NiSmallObjectAllocator & operator=(const NiSmallObjectAllocator &);
    NiFixedAllocator m_kPool[256];  // 0x0
};
