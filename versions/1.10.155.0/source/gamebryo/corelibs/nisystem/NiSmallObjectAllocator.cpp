#include <windows.h>
#include "bscore/bscriticalsection.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"
#include "gamebryo/corelibs/nisystem/nismallobjectallocator.h"

void _NiExternalAlignedFree(void *);

void NiFixedAllocator::Chunk::Init(unsigned __int64 stBlockSize, unsigned char ucBlocks) {
    unsigned char *p = static_cast<unsigned char *>(_NiExternalAlignedMalloc(ucBlocks * stBlockSize, 8));
    m_ucFirstAvailableBlock = 0;
    m_ucBlocksAvailable = ucBlocks;
    m_pucData = p;
    unsigned char i = 0;
    unsigned char *slot = p;
    while (i != ucBlocks) {
        ++i;
        *slot = i;
        slot += stBlockSize;
    }
}

void NiFixedAllocator::Chunk::Reset(unsigned __int64 stBlockSize, unsigned char ucBlocks) {
    m_ucFirstAvailableBlock = 0;
    m_ucBlocksAvailable = ucBlocks;
    unsigned char ucValue = 0;
    unsigned char *pM_pucData = m_pucData;
    while (ucValue != ucBlocks) {
        *pM_pucData = ucValue + 1;
        ucValue = *pM_pucData;
        pM_pucData = &pM_pucData[stBlockSize];
    }
}

void NiFixedAllocator::Chunk::Release() {
    _NiExternalAlignedFree(m_pucData);
}

bool NiFixedAllocator::Chunk::HasAvailable(unsigned char ucNumBlocks) const {
    return m_ucBlocksAvailable == ucNumBlocks;
}

bool NiFixedAllocator::Chunk::HasBlock(unsigned char *p, unsigned __int64 stChunkLength) const {
    return m_pucData <= p && p < &m_pucData[stChunkLength];
}

bool NiFixedAllocator::Chunk::IsFilled() const {
    return m_ucBlocksAvailable == 0;
}

void NiFixedAllocator::Init(unsigned __int64 stBlockSize) {
    m_stBlockSize = stBlockSize;
    m_stNumChunks = 0;
    m_stMaxNumChunks = 0;
    m_pkChunks = 0;
    m_pkAllocChunk = 0;
    if (static_cast<unsigned __int64>(25600 / stBlockSize) > 255)
        m_ucNumBlocks = 255;
    else
        m_ucNumBlocks = 25600 / stBlockSize == 0 ? stBlockSize * 8 : 25600 / stBlockSize;
}

NiFixedAllocator::~NiFixedAllocator() {
    for (unsigned __int64 i = 0; i < m_stNumChunks; ++i)
        _NiExternalAlignedFree(m_pkChunks[i].m_pucData);
    _NiExternalFree(m_pkChunks);
}

void NiFixedAllocator::Pop_Back() {
    --m_stNumChunks;
}

void NiFixedAllocator::Reserve(unsigned __int64 stNewSize) {
    if (stNewSize > m_stMaxNumChunks) {
        NiFixedAllocator::Chunk *pChunk = static_cast<NiFixedAllocator::Chunk *>(_NiExternalRealloc(m_pkChunks, stNewSize << 4));
        m_stMaxNumChunks = stNewSize;
        m_pkChunks = pChunk;
    }
}

void NiFixedAllocator::Deallocate(void *p) {
    m_kCriticalSection.Lock();
    m_pkDeallocChunk = VicinityFind(p);
    DoDeallocate(p);
    m_kCriticalSection.Unlock();
}

NiFixedAllocator::Chunk *NiFixedAllocator::VicinityFind(void *p) {
    Chunk *hi = m_pkDeallocChunk;
    Chunk *loBound = &m_pkDeallocChunk[1];
    Chunk *hiBound = m_pkChunks;
    Chunk *lo = &m_pkChunks[m_stNumChunks];
    unsigned __int64 stChunkLength = m_ucNumBlocks * m_stBlockSize;
    if (loBound == lo)
        loBound = 0;
    for (;;) {
        if (hi) {
            if (hi->HasBlock(static_cast<unsigned char *>(p), stChunkLength))
                return hi;
            if (hi == hiBound) {
                hi = 0;
                if (!loBound)
                    break;
            } else {
                --hi;
            }
        }
        if (loBound) {
            if (loBound->HasBlock(static_cast<unsigned char *>(p), stChunkLength))
                return loBound;
            if (++loBound == lo) {
                loBound = 0;
                if (!hi)
                    break;
            }
        }
    }
    return 0;
}
