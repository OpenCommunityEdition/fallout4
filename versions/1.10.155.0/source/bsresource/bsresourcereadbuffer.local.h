#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstsingleton.h"

template <class T> struct BSTSingletonSDMOpStaticBuffer;

namespace `anonymous-namespace' {

struct BlockHeader {
    `anonymous-namespace'::BlockHeader * pPrev;  // 0x0
    unsigned __int64 Size;  // 0x8
};

struct BufferDesc : public BSTSingletonSDM<BufferDesc, BSTSingletonSDMOpStaticBuffer> {
    BufferDesc();
    void * AllocateAlign(unsigned int, unsigned int);
    void Deallocate(void *);
    ~BufferDesc();
    void * pBase;  // 0x8
    char * pCurr;  // 0x10
    char * pEnd;  // 0x18
    `anonymous-namespace'::BlockHeader * pLastBlock;  // 0x20
    BSSpinLock Lock;  // 0x28
};

}  // namespace `anonymous-namespace'
