#include "gamebryo/corelibs/nisystem/nismallobjectallocator.h"

void * _NiExternalAlignedMalloc(unsigned __int64 stSizeInBytes, unsigned __int64 stAlignment);
void * _NiExternalRealloc(void * pvMem, unsigned __int64 stSizeInBytes);

void NiFixedAllocator::Chunk::Init(unsigned __int64 stBlockSize, unsigned char ucBlocks) {
    unsigned char * p = static_cast<unsigned char *>(_NiExternalAlignedMalloc(ucBlocks *stBlockSize, 8));
    m_ucFirstAvailableBlock = 0;
    m_ucBlocksAvailable = ucBlocks;
    m_pucData = p;
    unsigned char i = 0;
    unsigned char * slot = p;
    while (i != ucBlocks) {
        ++i;
        *slot = i;
        slot += stBlockSize;
    }
}

void NiFixedAllocator::Reserve(unsigned __int64 stNewSize) {
    if (stNewSize > m_stMaxNumChunks) {
        NiFixedAllocator::Chunk * pChunk = static_cast<NiFixedAllocator::Chunk *>(_NiExternalRealloc(m_pkChunks, stNewSize << 4));
        m_stMaxNumChunks = stNewSize;
        m_pkChunks = pChunk;
    }
}
