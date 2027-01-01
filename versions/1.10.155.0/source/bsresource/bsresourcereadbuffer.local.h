#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstsingleton.h"

template <class T> struct BSTSingletonSDMOpStaticBuffer;

namespace {

struct BlockHeader {
    BlockHeader *pPrev;
    unsigned __int64 Size;
};

struct BufferDesc : public BSTSingletonSDM<BufferDesc, BSTSingletonSDMOpStaticBuffer> {
    BufferDesc();
    void *AllocateAlign(unsigned int, unsigned int);
    void Deallocate(void *);
    ~BufferDesc();
    void *pBase;
    char *pCurr;
    char *pEnd;
    BlockHeader *pLastBlock;
    BSSpinLock Lock;
};

}  // namespace
