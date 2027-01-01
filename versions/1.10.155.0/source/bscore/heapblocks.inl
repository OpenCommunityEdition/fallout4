#pragma once
#include "bscore/bsassert.h"
#include "bscore/heapblocks.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\bscore\\HeapBlocks.inl"

inline void HeapBlock::SetAsFree() {
    BSASSERT(32, !(uiMemSize & FREE_HEAD_MARKER), "Cannot change the free status of a block that's a free head.");
    uiMemSize |= FREE_MARKER;
}

inline void HeapBlock::SetAsAllocated() {
    BSASSERT(37, !(uiMemSize & FREE_HEAD_MARKER), "Cannot change the free status of a block that's a free head.");
    uiMemSize &= ~FREE_MARKER;
}

inline char *HeapBlock::GetMem(unsigned __int64 aiOffset) { return reinterpret_cast<char *>(this + 1) + aiOffset; }

inline HeapBlock *HeapBlock::MemToBlock(const void *apPtr) {
    return const_cast<HeapBlock *>(static_cast<const HeapBlock *>(apPtr)) - 1;
}

// Puts this block in the list of the free ones. Both return whether it is now at the end on that side.
inline bool HeapBlock::ListInsertBefore(HeapBlock *apBefore) {
    pNextFree = apBefore;
    HeapBlock *pPrevFree = apBefore->FreeOrUsed.Free.pPrevFree;
    FreeOrUsed.Free.pPrevFree = pPrevFree;
    if (pPrevFree)
        pPrevFree->pNextFree = this;
    apBefore->FreeOrUsed.Free.pPrevFree = this;
    return pPrevFree == nullptr;
}

inline bool HeapBlock::ListInsertAfter(HeapBlock *apAfter) {
    FreeOrUsed.Free.pPrevFree = apAfter;
    HeapBlock *pNext = apAfter->pNextFree;
    pNextFree = pNext;
    if (pNext)
        pNext->FreeOrUsed.Free.pPrevFree = this;
    apAfter->pNextFree = this;
    return pNext == nullptr;
}

inline void HeapBlock::ListRemove() {
    HeapBlock *pPrev = FreeOrUsed.Free.pPrevFree;
    HeapBlock *pNext = pNextFree;
    if (pPrev)
        pPrev->pNextFree = pNext;
    if (pNext)
        pNext->FreeOrUsed.Free.pPrevFree = pPrev;
    FreeOrUsed.Free.pPrevFree = nullptr;
    pNextFree = nullptr;
}

inline HeapBlockFreeHead *HeapBlock::GetFreeHead() {
    BSASSERT(224, IsFreeHead(), "Block is not a free list head");
    return static_cast<HeapBlockFreeHead *>(this);
}

inline const HeapBlockFreeHead *HeapBlock::GetFreeHead() const { return static_cast<const HeapBlockFreeHead *>(this); }

inline void HeapBlock::SetFreeHead(bool abFreeHead) {
    BSASSERT(241, (uiMemSize & FREE_MARKER) != 0, "Block is not free!");
    BSASSERT(242, (uiMemSize & SIZE_MASK) >= sizeof(HeapBlockFreeHead) - sizeof(HeapBlock),
             "Block is not big enough to be a free list head. Use a simple linked list.");
    if (abFreeHead)
        uiMemSize |= FREE_HEAD_MARKER;
    else
        uiMemSize &= ~FREE_HEAD_MARKER;
}

inline bool HeapBlock::IsFreeHead() const { return (uiMemSize & (FREE_HEAD_MARKER | FREE_MARKER)) == (FREE_HEAD_MARKER | FREE_MARKER); }

inline bool HeapBlockFreeHead::IsBlack() const {
    BSASSERT(261, IsFreeHead(), "Not free head");
    return (uiParentPtrAndBlackBit & uiBlackBitMaskC) != 0;
}

inline bool HeapBlockFreeHead::IsRed() const {
    BSASSERT(268, IsFreeHead(), "Not free head");
    return (~uiParentPtrAndBlackBit & uiBlackBitMaskC) != 0;
}

inline void HeapBlockFreeHead::SetBlack(bool abBlack) {
    BSASSERT(275, IsFreeHead(), "Not free head");
    if (abBlack)
        uiParentPtrAndBlackBit |= uiBlackBitMaskC;
    else
        uiParentPtrAndBlackBit &= ~uiBlackBitMaskC;
}

inline void HeapBlockFreeHead::SetRed(bool abRed) {
    BSASSERT(281, IsFreeHead(), "Not free head");
    if (abRed)
        uiParentPtrAndBlackBit &= ~uiBlackBitMaskC;
    else
        uiParentPtrAndBlackBit |= uiBlackBitMaskC;
}

inline HeapBlockFreeHead *HeapBlockFreeHead::QParent() const {
    BSASSERT(287, IsFreeHead(), "Not free head");
    return reinterpret_cast<HeapBlockFreeHead *>(uiParentPtrAndBlackBit & ~uiBlackBitMaskC);
}

inline void HeapBlockFreeHead::SetParent(HeapBlockFreeHead *apNewParent) {
    BSASSERT(293, IsFreeHead(), "Not free head");
    BSASSERT(294, !(reinterpret_cast<unsigned __int64>(apNewParent) & uiBlackBitMaskC), "Parent pointer must not be odd");
    uiParentPtrAndBlackBit &= uiBlackBitMaskC;
    uiParentPtrAndBlackBit |= reinterpret_cast<unsigned __int64>(apNewParent);
}

inline HeapBlockFreeHead *HeapBlockFreeHead::QLeftChild() const {
    BSASSERT(300, IsFreeHead(), "Not free head");
    return pLeftChild;
}

inline HeapBlockFreeHead *HeapBlockFreeHead::QRightChild() const {
    BSASSERT(307, IsFreeHead(), "Not free head");
    return pRightChild;
}

// The tree is in the order of the sizes.
inline void HeapBlockFreeHead::SetLeftChild(HeapBlockFreeHead *apNewLeftChild) {
    BSASSERT(314, IsFreeHead(), "Not free head");
    BSASSERT(315, !apNewLeftChild || (apNewLeftChild->uiMemSize & SIZE_MASK) < (uiMemSize & SIZE_MASK), "Invalid left child");
    pLeftChild = apNewLeftChild;
}

inline void HeapBlockFreeHead::SetRightChild(HeapBlockFreeHead *apNewRightChild) {
    BSASSERT(321, IsFreeHead(), "Not free head");
    BSASSERT(322, !apNewRightChild || (apNewRightChild->uiMemSize & SIZE_MASK) > (uiMemSize & SIZE_MASK), "Invalid right child");
    pRightChild = apNewRightChild;
}
