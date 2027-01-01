#pragma once
#include "bscore/memorydefs.h"

class HeapBlock;
class HeapBlockFreeHead;

class HeapBlock {
public:
    void Init(unsigned __int64 aiSize);
    void InitAsFree(unsigned __int64 aiSize);
    void MarkAsFree(bool);
    void SetAsFree();
    void SetAsAllocated();
    void SetAsAllocatedWithSize(unsigned __int64 auiSize) { uiMemSize = auiSize; }
    bool IsMarkedFree() const { return (uiMemSize & FREE_MARKER) ? true : false; }
    unsigned __int64 GetSize() const { return uiMemSize & SIZE_MASK; }
    unsigned __int64 GetTotalSize() const { return TotalSize(GetSize()); }
    char *GetMem(unsigned __int64 aiOffset);
    void SetSize(unsigned __int64 aSize) { uiMemSize = (uiMemSize & ~SIZE_MASK) | aSize; }
    HeapBlock *Prev() { return pPrevious; }
    HeapBlock *Next() { return reinterpret_cast<HeapBlock *>(reinterpret_cast<char *>(this) + (GetSize() + sizeof(HeapBlock))); }
    void SetPrev(HeapBlock *apBlock) { pPrevious = apBlock; }
    HeapBlock *PrevFree() { return FreeOrUsed.Free.pPrevFree; }
    HeapBlock *NextFree() { return pNextFree; }
    void SetNextFree(HeapBlock *apBlock) { pNextFree = apBlock; }
    void SetPrevFree(HeapBlock *apBlock) { FreeOrUsed.Free.pPrevFree = apBlock; }
    bool ListInsertBefore(HeapBlock *apBefore);
    bool ListInsertAfter(HeapBlock *apAfter);
    void ListRemove();
    void SetMemory(bool);
    void MarkDecommitted(bool abTF) {
        if (abTF)
            SetAsDecommitted();
        else
            SetAsNotDecommitted();
    }
    void SetAsDecommitted() { uiMemSize |= DECOMMIT_MARKER; }
    void SetAsNotDecommitted() { uiMemSize &= ~DECOMMIT_MARKER; }
    void InheritDecommitted(unsigned __int64 apBlock) { uiMemSize |= apBlock & DECOMMIT_MARKER; }
    void InheritDecommitted(const HeapBlock *apBlock) { uiMemSize |= apBlock->QDecomittedMarker(); }
    bool IsDecommitted() const { return (uiMemSize & DECOMMIT_MARKER) ? true : false; }
    unsigned __int64 QDecomittedMarker() const { return uiMemSize & DECOMMIT_MARKER; }
    void SetMemContext(MEM_CONTEXT memContext);
    MEM_CONTEXT GetMemContext() const;
    void SetStackTrace(unsigned int auiStackTrace);
    unsigned int GetStackTrace() const;
    void SetCheckPoint(unsigned int auiCheckPoint);
    unsigned int GetCheckPoint() const;
    static HeapBlock *MemToBlock(const void *apPtr);
    static unsigned __int64 TotalSize(unsigned __int64 aSize) {
        return ((aSize + 15) & ~static_cast<unsigned __int64>(15)) + sizeof(HeapBlock);
    }
    void InitGuard();
    bool GuardInTact() { return true; }
    const HeapBlockFreeHead *GetFreeHead() const;
    HeapBlockFreeHead *GetFreeHead();
    void SetFreeHead(bool abFreeHead);
    bool IsFreeHead() const;
    static unsigned int VerifyMemoryCommitted(const HeapBlock *apBlock, unsigned __int64 auiExpectedSize, unsigned int auiPageSize);
    static const unsigned __int64 uiMarkerShift;
    static const unsigned __int64 DECOMMIT_MARKER = 0x2000000000000000;
    static const unsigned __int64 FREE_MARKER = 0x4000000000000000;
    static const unsigned __int64 FREE_HEAD_MARKER = 0x8000000000000000;
    static const unsigned __int64 SIZE_MASK = 0x1FFFFFFFFFFFFFFF;
    static const unsigned __int64 MAX_SIZE;
    static const unsigned int CONTEXT_BITS;
    static const unsigned int STACK_TRACE_BITS;
    static const unsigned int CHECK_POINT_BITS;
protected:
    unsigned __int64 uiMemSize;
    HeapBlock *pPrevious;
    union {
        struct {
            HeapBlock *pPrevFree;
        } Free;
        struct {
            unsigned int uiMemContext : 8;
            unsigned int uiStackTrace : 22;
            unsigned int uiCheckPoint : 2;
        } Used;
    } FreeOrUsed;
    HeapBlock *pNextFree;
};

class FreeHeapBlockList {
public:
    HeapBlock *pHead;
    HeapBlock *pTail;
};

class HeapBlockFreeHead : public HeapBlock {
public:
    bool IsBlack() const;
    void SetBlack(bool abBlack);
    bool IsRed() const;
    void SetRed(bool abRed);
    HeapBlockFreeHead *QParent() const;
    void SetParent(HeapBlockFreeHead *apNewParent);
    HeapBlockFreeHead *QLeftChild() const;
    void SetLeftChild(HeapBlockFreeHead *apNewLeftChild);
    HeapBlockFreeHead *QRightChild() const;
    void SetRightChild(HeapBlockFreeHead *apNewRightChild);
    void SetRootPtr(HeapBlockFreeHead **appRootPtr) { ppRoot = appRootPtr; }
    HeapBlockFreeHead **QRootPtr() const;
    static void TreeInsert(HeapBlockFreeHead *&arpTreeRoot, HeapBlock *apInsertBlock);
    static void TreeRemove(HeapBlock *apRemoveBlock);
    static HeapBlockFreeHead *TreeSearch(HeapBlockFreeHead *apTreeRoot, unsigned __int64 auiMinimumSize);
    static HeapBlockFreeHead *GetPredecessor(HeapBlockFreeHead *apNode);
    static HeapBlockFreeHead *GetSuccessor(HeapBlockFreeHead *apNode);
private:
    static const unsigned __int64 uiBlackBitMaskC = 1;
    unsigned __int64 uiParentPtrAndBlackBit;
    HeapBlockFreeHead *pLeftChild;
    HeapBlockFreeHead *pRightChild;
    HeapBlockFreeHead **ppRoot;
};

#include "bscore/heapblocks.inl"
