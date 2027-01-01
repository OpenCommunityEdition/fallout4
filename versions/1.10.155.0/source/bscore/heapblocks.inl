#pragma once
#include "bscore/heapblocks.h"

inline void HeapBlock::SetAsFree() { uiMemSize |= FREE_MARKER; }
inline void HeapBlock::SetAsAllocated() { uiMemSize &= ~FREE_MARKER; }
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

inline HeapBlockFreeHead *HeapBlock::GetFreeHead() { return static_cast<HeapBlockFreeHead *>(this); }
inline const HeapBlockFreeHead *HeapBlock::GetFreeHead() const { return static_cast<const HeapBlockFreeHead *>(this); }

inline void HeapBlock::SetFreeHead(bool abFreeHead) {
    if (abFreeHead)
        uiMemSize |= FREE_HEAD_MARKER;
    else
        uiMemSize &= ~FREE_HEAD_MARKER;
}

inline bool HeapBlock::IsFreeHead() const { return (uiMemSize & (FREE_HEAD_MARKER | FREE_MARKER)) == (FREE_HEAD_MARKER | FREE_MARKER); }

inline bool HeapBlockFreeHead::IsBlack() const { return (uiParentPtrAndBlackBit & uiBlackBitMaskC) != 0; }
inline bool HeapBlockFreeHead::IsRed() const { return (~uiParentPtrAndBlackBit & uiBlackBitMaskC) != 0; }

inline void HeapBlockFreeHead::SetBlack(bool abBlack) {
    if (abBlack)
        uiParentPtrAndBlackBit |= uiBlackBitMaskC;
    else
        uiParentPtrAndBlackBit &= ~uiBlackBitMaskC;
}

inline void HeapBlockFreeHead::SetRed(bool abRed) {
    if (abRed)
        uiParentPtrAndBlackBit &= ~uiBlackBitMaskC;
    else
        uiParentPtrAndBlackBit |= uiBlackBitMaskC;
}

inline HeapBlockFreeHead *HeapBlockFreeHead::QParent() const {
    return reinterpret_cast<HeapBlockFreeHead *>(uiParentPtrAndBlackBit & ~uiBlackBitMaskC);
}

inline void HeapBlockFreeHead::SetParent(HeapBlockFreeHead *apNewParent) {
    uiParentPtrAndBlackBit &= uiBlackBitMaskC;
    uiParentPtrAndBlackBit |= reinterpret_cast<unsigned __int64>(apNewParent);
}
