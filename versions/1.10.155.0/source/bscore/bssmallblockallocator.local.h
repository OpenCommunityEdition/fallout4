#pragma once

namespace BSSmallBlockAllocatorUtil { struct FreeBlock; }

namespace `anonymous-namespace' {

struct BlockPageInternal {
    `anonymous-namespace'::BlockPageInternal * pLeft;  // 0x0
    `anonymous-namespace'::BlockPageInternal * pRight;  // 0x8
    BSSmallBlockAllocatorUtil::FreeBlock * pBlocks;  // 0x10
    unsigned short TotalElem;  // 0x18
    unsigned short FreeElem;  // 0x1a
    unsigned short ElemSize;  // 0x1c
    unsigned short Check;  // 0x1e
};

}  // namespace `anonymous-namespace'
