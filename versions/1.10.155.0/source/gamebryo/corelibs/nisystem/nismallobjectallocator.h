#pragma once
#include "bscore/bscriticalsection.h"

class NiFixedAllocator;
class NiSmallObjectAllocator;

class NiFixedAllocator {
public:
    struct Chunk {
        Chunk() : m_pucData(0), m_ucFirstAvailableBlock(0), m_ucBlocksAvailable(0) {}
        void Init(unsigned __int64 stBlockSize, unsigned char ucBlocks);
        void *Allocate(unsigned __int64 stBlockSize);
        void Deallocate(void *p, unsigned __int64 stBlockSize);
        void Reset(unsigned __int64 stBlockSize, unsigned char ucBlocks);
        void Release();
        bool HasAvailable(unsigned char ucNumBlocks) const;
        bool HasBlock(unsigned char *p, unsigned __int64 stChunkLength) const;
        bool IsFilled() const;
        unsigned char *m_pucData;
        unsigned char m_ucFirstAvailableBlock;
        unsigned char m_ucBlocksAvailable;
    };
private:
    void Push_Back(Chunk &kChunk);
    void Pop_Back();
    void Reserve(unsigned __int64 stNewSize);
    void DoDeallocate(void *p);
    Chunk *VicinityFind(void *p);
public:
    NiFixedAllocator();
    ~NiFixedAllocator();
    void Init(unsigned __int64 stBlockSize);
    void *Allocate();
    void Deallocate(void *p);
    unsigned __int64 BlockSize() const;
    bool operator<(unsigned __int64) const;
    unsigned __int64 GetNumChunks() const;
private:
    unsigned __int64 m_stBlockSize;
    unsigned char m_ucNumBlocks;
    Chunk *m_pkChunks;
    unsigned __int64 m_stNumChunks;
    unsigned __int64 m_stMaxNumChunks;
    Chunk *m_pkAllocChunk;
    Chunk *m_pkDeallocChunk;
    Chunk *m_pkEmptyChunk;
    BSCriticalSection m_kCriticalSection;
};

class NiSmallObjectAllocator {
    NiSmallObjectAllocator(const NiSmallObjectAllocator &stChunkSize);
public:
    NiSmallObjectAllocator(unsigned __int64 stChunkSize);
    void *Allocate(unsigned __int64 stNumBytes);
    void Deallocate(void *p, unsigned __int64 stNumBytes);
    NiFixedAllocator *GetFixedAllocatorForSize(unsigned __int64 stNumBytes);
private:
    NiSmallObjectAllocator &operator=(const NiSmallObjectAllocator &);
    NiFixedAllocator m_kPool[256];
};
