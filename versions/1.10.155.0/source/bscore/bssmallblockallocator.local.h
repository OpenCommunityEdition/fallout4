#pragma once

namespace BSSmallBlockAllocatorUtil { struct FreeBlock; }

namespace {

struct BlockPageInternal {
    BlockPageInternal * pLeft;
    BlockPageInternal * pRight;
    BSSmallBlockAllocatorUtil::FreeBlock * pBlocks;
    unsigned short TotalElem;
    unsigned short FreeElem;
    unsigned short ElemSize;
    unsigned short Check;
};

}  // namespace
