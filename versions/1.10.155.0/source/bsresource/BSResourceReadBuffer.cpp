#include "bscore/bsassert.h"
#include "bsresource/bsresourcereadbuffer.local.h"

namespace BSResource { namespace ReadBuffer { void *AllocateAlign(unsigned __int64, unsigned __int64); } }
const unsigned __int64 BLOCK_FREE = 0x80000000;

namespace {

void *BufferDesc::AllocateAlign(unsigned int aSize, unsigned int aAlignment) {
    void *presult = nullptr;
    if (pBase) {
        BlockHeader *pheader = reinterpret_cast<BlockHeader *>(pCurr);
        char *pmemLoc = reinterpret_cast<char *>(pheader + 1);
        if (aAlignment) {
            unsigned int uiover = (aAlignment - 1) & static_cast<unsigned int>(reinterpret_cast<unsigned __int64>(pmemLoc));
            if (uiover) {
                pmemLoc += aAlignment - uiover;
                pheader = reinterpret_cast<BlockHeader *>(pmemLoc) - 1;
            }
        }
        char *pnextStackLoc = pmemLoc + aSize;
        if (pnextStackLoc < pEnd) {
            pheader->Size = aSize;
            pheader->pPrev = pLastBlock;
            pLastBlock = pheader;
            pCurr = pnextStackLoc;
            presult = pmemLoc;
        }
    }
    return presult;
}

void BufferDesc::Deallocate(void *apPtr) {
    if (pBase) {
        BSASSERT(102, apPtr >= pBase && apPtr < pEnd, "Invalid block");
        (static_cast<BlockHeader *>(apPtr) - 1)->Size |= BLOCK_FREE;
        // The memory comes back once all blocks behind it are free, too.
        BlockHeader *pheader = pLastBlock;
        bool bmore = true;
        while (bmore) {
            if (!pheader) {
                pCurr = static_cast<char *>(pBase);
                bmore = false;
            } else if (pheader->Size & BLOCK_FREE) {
                pCurr = reinterpret_cast<char *>(pheader);
                pheader = pheader->pPrev;
            } else {
                bmore = false;
            }
        }
        pLastBlock = pheader;
    }
}

}  // namespace

namespace BSResource { namespace ReadBuffer {

void *Allocate(unsigned __int64 aSize) {
    return AllocateAlign(aSize, 16);
}

bool Contains(void *apPtr) {
    return apPtr >= BufferDesc::QInstance().pBase && apPtr < BufferDesc::QInstance().pEnd;
}

}}  // namespace BSResource::ReadBuffer
