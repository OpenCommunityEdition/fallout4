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
    bool IsMarkedFree() const;
    unsigned __int64 GetSize() const;
    unsigned __int64 GetTotalSize() const;
    char * GetMem(unsigned __int64 aiOffset);
    void SetSize(unsigned __int64 aSize);
    HeapBlock * Prev() { return pPrevious; }
    HeapBlock * Next();
    void SetPrev(HeapBlock * apBlock) { pPrevious = apBlock; }
    HeapBlock * PrevFree();
    HeapBlock * NextFree() { return pNextFree; }
    void SetNextFree(HeapBlock * apBlock) { pNextFree = apBlock; }
    void SetPrevFree(HeapBlock * apBlock);
    bool ListInsertBefore(HeapBlock * apBefore);
    bool ListInsertAfter(HeapBlock * apAfter);
    void ListRemove();
    void SetMemory(bool);
    void MarkDecommitted(bool abTF);
    void SetAsDecommitted();
    void SetAsNotDecommitted();
    void InheritDecommitted(unsigned __int64 apBlock);
    void InheritDecommitted(const HeapBlock * apBlock);
    bool IsDecommitted() const;
    unsigned __int64 QDecomittedMarker() const;
    void SetMemContext(MEM_CONTEXT memContext);
    MEM_CONTEXT GetMemContext() const;
    void SetStackTrace(unsigned int auiStackTrace);
    unsigned int GetStackTrace() const;
    void SetCheckPoint(unsigned int auiCheckPoint);
    unsigned int GetCheckPoint() const;
    static HeapBlock * MemToBlock(const void * apPtr);
    static unsigned __int64 TotalSize(unsigned __int64 aSize);
    void InitGuard();
    bool GuardInTact() { return true; }
    const HeapBlockFreeHead * GetFreeHead() const;
    HeapBlockFreeHead * GetFreeHead();
    void SetFreeHead(bool abFreeHead);
    bool IsFreeHead() const;
    static unsigned int VerifyMemoryCommitted(const HeapBlock * apBlock, unsigned __int64 auiExpectedSize, unsigned int auiPageSize);
    static const unsigned __int64 uiMarkerShift;
    static const unsigned __int64 DECOMMIT_MARKER;
    static const unsigned __int64 FREE_MARKER;
    static const unsigned __int64 FREE_HEAD_MARKER;
    static const unsigned __int64 SIZE_MASK;
    static const unsigned __int64 MAX_SIZE;
    static const unsigned int CONTEXT_BITS;
    static const unsigned int STACK_TRACE_BITS;
    static const unsigned int CHECK_POINT_BITS;
protected:
    unsigned __int64 uiMemSize;  // 0x0
    HeapBlock * pPrevious;  // 0x8
    union {
        struct {
            HeapBlock * pPrevFree;
        } Free;
        struct {
            unsigned int uiMemContext : 8;
            unsigned int uiStackTrace : 22;
            unsigned int uiCheckPoint : 2;
        } Used;
    } FreeOrUsed;
    HeapBlock * pNextFree;  // 0x18
};

class FreeHeapBlockList {
public:
    HeapBlock * pHead;  // 0x0
    HeapBlock * pTail;  // 0x8
};

class HeapBlockFreeHead : public HeapBlock {
public:
    bool IsBlack() const;
    void SetBlack(bool abBlack);
    bool IsRed() const;
    void SetRed(bool abRed);
    HeapBlockFreeHead * QParent() const;
    void SetParent(HeapBlockFreeHead * apNewParent);
    HeapBlockFreeHead * QLeftChild() const { return pLeftChild; }
    void SetLeftChild(HeapBlockFreeHead * apNewLeftChild) { pLeftChild = apNewLeftChild; }
    HeapBlockFreeHead * QRightChild() const { return pRightChild; }
    void SetRightChild(HeapBlockFreeHead * apNewRightChild) { pRightChild = apNewRightChild; }
    void SetRootPtr(HeapBlockFreeHead ** appRootPtr) { ppRoot = appRootPtr; }
    HeapBlockFreeHead ** QRootPtr() const;
    static void TreeInsert(HeapBlockFreeHead *& arpTreeRoot, HeapBlock * apInsertBlock);
    static void TreeRemove(HeapBlock * apRemoveBlock);
    static HeapBlockFreeHead * TreeSearch(HeapBlockFreeHead * apTreeRoot, unsigned __int64 auiMinimumSize);
    static HeapBlockFreeHead * GetPredecessor(HeapBlockFreeHead * apNode);
    static HeapBlockFreeHead * GetSuccessor(HeapBlockFreeHead * apNode);
private:
    static const unsigned __int64 uiBlackBitMaskC;
    unsigned __int64 uiParentPtrAndBlackBit;  // 0x20
    HeapBlockFreeHead * pLeftChild;  // 0x28
    HeapBlockFreeHead * pRightChild;  // 0x30
    HeapBlockFreeHead ** ppRoot;  // 0x38
};
