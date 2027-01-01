#pragma once
#include <new>
#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bsmain\\BSDataBuffer.h"

class BSDataBufferHeapAllocator {
public:
    static char *Allocate(unsigned int auiSize) { return new char[auiSize]; }

    static void Free(char *apMemory) {
        if (apMemory)
            delete[] apMemory;
    }
};

// One piece of memory with up to T blocks of different kinds in it. The headers of the blocks are at the end of it.
template <int T, class U>
class BSTDataBuffer {
public:
    enum SYSTEM_IDS {
        UNUSED = 255,
    };

    class Block {
    public:
        unsigned int QSize() const { return uiSize; }
        unsigned char QID() const { return ucID; }

    private:
        friend class BSTDataBuffer<T, U>;

        Block() : uiSize(0), ucID(UNUSED) {}
        Block(unsigned char aucID, unsigned int auiSize) : uiSize(auiSize), ucID(aucID) {}

        unsigned int uiSize : 24;
        unsigned int ucID : 8;
    };

    BSTDataBuffer(unsigned int auiSize) : pBuffer(0), uiSize(0) { _AllocateBuffer(auiSize); }

    BSTDataBuffer(const BSTDataBuffer<T, U> &aCopy) : uiSize(aCopy.uiSize) {
        if (aCopy.pBuffer) {
            unsigned int uiallocSize = uiSize + sizeof(Block) * T;
            pBuffer = U::Allocate(uiallocSize);
            memcpy_s(pBuffer, uiallocSize, aCopy.pBuffer, uiallocSize);
        } else {
            pBuffer = 0;
        }
    }

    ~BSTDataBuffer() { FreeBuffer(); }

    unsigned int QTotalSize() const { return uiSize; }
    char *QStart() const { return pBuffer; }
    char *QEnd() const { return _GetBuffer<char>(uiSize); }

    // Only for a buffer that has no memory yet.
    bool SetSize(unsigned int auiSize) {
        bool bresult = uiSize == 0;
        if (bresult)
            _AllocateBuffer(auiSize);
        return bresult;
    }

    void SwapData(BSTDataBuffer<T, U> &aOther) {
        char *pbuffer = pBuffer;
        unsigned int uisize = uiSize;
        pBuffer = aOther.pBuffer;
        uiSize = aOther.uiSize;
        aOther.pBuffer = pbuffer;
        aOther.uiSize = uisize;
    }

    template <class DataType> DataType *GetBuffer(unsigned char aucID, unsigned int &arCount) const {
        DataType *pbuffer;
        unsigned int uioffset;
        Block *pblock = _GetBlock(aucID, uioffset);
        if (pblock) {
            pbuffer = _GetBuffer<DataType>(uioffset);
            arCount = pblock->QSize() / sizeof(DataType);
        } else {
            pbuffer = 0;
            arCount = 0;
        }
        return pbuffer;
    }

    template <class DataType> DataType *AllocateBlock(unsigned char aucID, unsigned int auiCount) {
        return reinterpret_cast<DataType *>(_AllocateBlock(aucID, auiCount * sizeof(DataType)));
    }

protected:
    void FreeBuffer() {
        if (pBuffer)
            U::Free(pBuffer);
        pBuffer = 0;
        uiSize = 0;
    }

private:
    void _AllocateBuffer(unsigned int auiSize) {
        if (auiSize) {
            uiSize = auiSize;
            unsigned int uiallocSize = auiSize + sizeof(Block) * T;
            pBuffer = U::Allocate(uiallocSize);
            Block *pblocks = reinterpret_cast<Block *>(QEnd());
            for (unsigned int i = 0; i < T; ++i)
                new (&pblocks[i]) Block();
        }
    }

    Block *_GetBlock(unsigned char aucID, unsigned int &arOffset) const {
        Block *pblock = reinterpret_cast<Block *>(QEnd());
        if (pblock) {
            unsigned int uioffset = 0;
            for (unsigned int i = 0; i < T; ++i) {
                if (pblock->QID() == aucID) {
                    arOffset = uioffset;
                    return pblock;
                }
                if (pblock->QID() == UNUSED)
                    break;
                uioffset += pblock->QSize();
                ++pblock;
            }
        }
        arOffset = 0;
        return 0;
    }

    template <class DataType> DataType *_GetBuffer(unsigned int auiOffset) const {
        return pBuffer ? reinterpret_cast<DataType *>(pBuffer + auiOffset) : 0;
    }

    char *_AllocateBlock(unsigned char aucID, unsigned int auiSize) {
        char *presult = 0;
        unsigned int uioffset;
        Block *pblock = _GetBlock(aucID, uioffset);
        BSASSERT(376, !pblock, "The buffer already has a block with this ID");
        pblock = _GetBlock(UNUSED, uioffset);
        if (pblock) {
            char *pstart = pBuffer + uioffset;
            if (pstart + auiSize <= QEnd()) {
                new (pblock) Block(aucID, auiSize);
                presult = pstart;
            }
        }
        return presult;
    }

    char *pBuffer;
    unsigned int uiSize;
};
