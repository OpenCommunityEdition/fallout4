#include "f4_common.h"
#include <random>
#include <string.h>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x141b13d80
// ScrapHeap::AllocateAlignImpl   scrapheap.cpp:677
namespace f4m_141b13d90 {
void ScrapHeap_Allocate(void* a, void* b, uint64_t value);

// Forwards with the value widened.
void ScrapHeap_AllocateAlignImpl(void* a, void* b, uint32_t value)
{
    ScrapHeap_Allocate(a, b, value);
}
}   // namespace f4m_141b13d90

// @f4 0x141b13d90
// ScrapHeap::DeallocateAlignImpl   scrapheap.cpp:684
namespace f4m_141b13da0 {
void ScrapHeap_Deallocate(void* heap, void* memory);

// src: modding community (ScrapHeap::Deallocate is ScrapHeap_Deallocate); frees *pointer from the heap and clears it.
void ScrapHeap_DeallocateAlignImpl(void* heap, void** pointer)
{
    ScrapHeap_Deallocate(heap, *pointer);
    *pointer = 0;
}
}   // namespace f4m_141b13da0

// @f4 0x141b13dc0
// ScrapHeap::ContainsBlockImpl   scrapheap.cpp:669
namespace f4m_141b13dd0 {
struct TargetStruct
{
    uint8_t unk00[0x48];
    uint64_t min;
    uint64_t max;
};

extern "C" bool ScrapHeap_ContainsBlockImpl(TargetStruct* self, uint64_t value)
{
    if (value >= self->min && value <= self->max)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_141b13dd0

// @f4 0x141b13de0
// ScrapHeap::ScrapHeap   scrapheap.cpp:193
namespace f4m_141b13df0 {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* address, size_t size, uint32_t type, uint32_t protect);

// The memory-store interface ScrapHeap derives from (constructor at 0x141b1dfc0).
class IMemoryStore_FUN_141b1dfc0
{
public:
    IMemoryStore_FUN_141b1dfc0() throw();
    virtual void Unknown00();
};

struct ScrapBlock
{
    uint64_t size;          // 0x00
    ScrapBlock* next;       // 0x08
};

// src: RTTI
class ScrapHeap : public IMemoryStore_FUN_141b1dfc0
{
public:
    ScrapHeap(size_t maxSize, size_t minCommit);

    virtual void Unknown00();

    void ScrapHeap_InsertFreeBlock(ScrapBlock* block) throw();

    void* smallBlocks[6];       // 0x08
    void* freeList;             // 0x38
    ScrapBlock* lastBlock;      // 0x40
    char* baseAddress;          // 0x48
    char* endAddress;           // 0x50
    char* commitEnd;            // 0x58
    size_t reserveSize;         // 0x60
    size_t minCommit;           // 0x68
    size_t totalAllocated;      // 0x70
    uint64_t freeBlocks;        // 0x78
    uint64_t activeBlocks;      // 0x80
    uint32_t keepPages;         // 0x88
};

ScrapHeap::ScrapHeap(size_t maxSize, size_t minCommitSize)
    : freeList(0), lastBlock(0), baseAddress(0), endAddress(0), commitEnd(0),
      totalAllocated(0), freeBlocks(0), activeBlocks(0), keepPages(0)
{
    reserveSize = (maxSize + 0xffff) & 0xffffffffffff0000ULL;
    size_t commit = ((minCommitSize > 0x10000 ? minCommitSize : 0x10000) + 0xffff) & 0xffffffffffff0000ULL;
    minCommit = reserveSize < commit ? reserveSize : commit;
    memset(smallBlocks, 0, sizeof(smallBlocks));
    baseAddress = (char*)VirtualAlloc(0, reserveSize, 0x2000, 4);
    if (VirtualAlloc(baseAddress, minCommit, 0x1000, 4))
    {
        lastBlock = (ScrapBlock*)baseAddress;
        commitEnd = baseAddress + minCommit;
        endAddress = baseAddress + maxSize;
        lastBlock->size = minCommit - 0x10;
        lastBlock->next = 0;
        ScrapHeap_InsertFreeBlock(lastBlock);
    }
}
}   // namespace f4m_141b13df0

// @f4 0x141b13f20
// ScrapHeap::~ScrapHeap   scrapheap.cpp:216
namespace f4m_141b13f30 {
extern "C" void* DAT_142e0ae28;
extern "C" void* imp_VirtualFree;
extern "C" void IMemoryStore_dtor(void* self);

extern "C" void ScrapHeap_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142e0ae28;
    void* block = *reinterpret_cast<void**>(p + 0x48);
    reinterpret_cast<void(__stdcall*)(void*, uint32_t, uint32_t)>(imp_VirtualFree)(block, 0, 0x8000);
    IMemoryStore_dtor(self);
}
}   // namespace f4m_141b13f30

// @f4 0x141b13f60
// ScrapHeap::Allocate   scrapheap.cpp:406
namespace f4m_141b13f70 {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* lpAddress, size_t dwSize, unsigned long flAllocationType, unsigned long flProtect);

class IMemoryHeap;

// MemoryManager::ProcessMemoryProblem; not yet declared in MemoryManager.h.
unsigned int MemoryManager_ProcessMemoryProblem(MemoryManager* apManager, IMemoryHeap* apHeap, int aState, bool* apRetry, unsigned __int64 aSize);

// src: PC_PDB_2019 (base of ScrapHeap)
class IMemoryStore {
public:
    virtual ~IMemoryStore();
};

// src: PC_PDB_2019 (ScrapHeap layout, 144 bytes)
class ScrapHeap : public IMemoryStore {
public:
    struct Block {
        static const unsigned __int64 kAllocated = 0x8000000000000000ui64;
        static const unsigned __int64 kInTree = 0x4000000000000000ui64;
        static const unsigned __int64 kSizeMask = 0x3FFFFFFFFFFFFFFFui64;

        unsigned __int64 uiSizeAndFlags;
        Block* pPrevBlock;
    };

    struct FreeBlock : Block {
        FreeBlock* pPrevFree;
        FreeBlock* pNextFree;
    };

    struct FreeTreeNode : FreeBlock {
        FreeTreeNode** ppRoot;
        FreeTreeNode* pLeft;
        FreeTreeNode* pRight;
        uintptr_t uiParentAndColor;
    };

    void* Allocate(unsigned __int64 aSize, unsigned __int64 aAlignment);

private:
    void InsertFreeBlock(FreeBlock* apBlock);
    void RemoveFreeBlock(FreeBlock* apBlock);

    inline Block* GetNextBlock(Block* apBlock) const
    {
        return apBlock == pLastBlock ? 0 : reinterpret_cast<Block*>(reinterpret_cast<char*>(apBlock + 1) + (apBlock->uiSizeAndFlags & Block::kSizeMask));
    }

    FreeBlock* pSmallBlockA[6];
    FreeTreeNode* pFreeList;
    Block* pLastBlock;
    void* pBaseAddress;
    char* pEndAddress;
    char* pCommitEnd;
    unsigned __int64 ReserveSize;
    unsigned __int64 MinCommit;
    unsigned __int64 TotalAllocated;
    unsigned int KeepPagesRequest;
    unsigned int TotalFreeBlocks;
    unsigned int FreeSmallBlocks;
    unsigned int TotalAllocatedBlocks;
    unsigned int PMPBarrier;
};

namespace {
    struct FreeTreeNodeAccess;

    // src: PC_PDB_2019 0x141b14b50
    inline bool GetCanService(ScrapHeap::FreeBlock* apBlock, unsigned __int64 aSize, unsigned __int64 aAlignment, char*& arpData)
    {
        char* pStart = reinterpret_cast<char*>(static_cast<ScrapHeap::Block*>(apBlock) + 1);
        char* pData = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pStart) + aAlignment - 1) & ~(aAlignment - 1));
        unsigned __int64 uiPadding = pData - pStart;
        if (uiPadding)
            pData = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pStart + sizeof(ScrapHeap::FreeBlock)) + aAlignment - 1) & ~(aAlignment - 1));
        if (pData + aSize <= reinterpret_cast<char*>(static_cast<ScrapHeap::Block*>(apBlock) + 1) + (apBlock->uiSizeAndFlags & ScrapHeap::Block::kSizeMask)) {
            arpData = pData;
            return true;
        }
        return false;
    }
}

// src: PC_PDB_2019 (BSTIntrusiveRBTree<ScrapHeap::FreeTreeNode, unsigned __int64, FreeTreeNodeAccess>)
template <class T, class Key, class Access>
class BSTIntrusiveRBTree {
public:
    struct LeftRight;
    template <class Direction>
    static T* Iterate(T* apNode);
};

typedef BSTIntrusiveRBTree<ScrapHeap::FreeTreeNode, unsigned __int64, FreeTreeNodeAccess> FreeTree;

// src: PC_PDB_2019 0x141b14be0
template <>
template <>
inline ScrapHeap::FreeTreeNode* FreeTree::Iterate<FreeTree::LeftRight>(ScrapHeap::FreeTreeNode* apNode)
{
    ScrapHeap::FreeTreeNode* pNext = 0;
    if (apNode) {
        if (apNode->pRight) {
            pNext = apNode->pRight;
            while (pNext->pLeft)
                pNext = pNext->pLeft;
        } else {
            ScrapHeap::FreeTreeNode* pParent = reinterpret_cast<ScrapHeap::FreeTreeNode*>(apNode->uiParentAndColor & ~uintptr_t(1));
            while (pParent && !pNext) {
                if (pParent->pLeft == apNode) {
                    pNext = pParent;
                } else {
                    apNode = pParent;
                    pParent = reinterpret_cast<ScrapHeap::FreeTreeNode*>(apNode->uiParentAndColor & ~uintptr_t(1));
                }
            }
        }
    }
    return pNext;
}

// src: PC_PDB_2019 0x141b13f70
void* ScrapHeap::Allocate(unsigned __int64 aSize, unsigned __int64 aAlignment)
{
    FreeBlock* pBlock = 0;
    char* pData = 0;
    unsigned int uiProblemState = 0;
    bool bRetry = false;
    unsigned __int64 uiAlign = ((aAlignment > 8 ? aAlignment : 8) + 7) & ~7ui64;
    unsigned __int64 uiSize = ((aSize > 16 ? aSize : 16) + 7) & ~7ui64;

    do {
        if (FreeSmallBlocks) {
            unsigned int uiIndex = static_cast<unsigned int>((uiSize + 7) / 8) - 1;
            for (; uiIndex < 6 && !pBlock; ++uiIndex) {
                FreeBlock* pHead = pSmallBlockA[uiIndex];
                if (pHead) {
                    FreeBlock* pCurrent = pHead;
                    do {
                        if (!(reinterpret_cast<uintptr_t>(static_cast<Block*>(pCurrent) + 1) & (uiAlign - 1))) {
                            pBlock = pCurrent;
                            pData = reinterpret_cast<char*>(static_cast<Block*>(pCurrent) + 1);
                        } else {
                            pCurrent = pCurrent->pNextFree;
                        }
                    } while (!pBlock && pCurrent != pHead);
                }
            }
        }

        if (!pBlock) {
            if (!(pLastBlock->uiSizeAndFlags & Block::kAllocated) &&
                GetCanService(static_cast<FreeBlock*>(pLastBlock), uiSize, uiAlign, pData))
                pBlock = static_cast<FreeBlock*>(pLastBlock);

            if (!pBlock && pFreeList) {
                FreeTreeNode* pNode = pFreeList;
                FreeTreeNode* pBest = 0;
                unsigned __int64 uiBestSize = ~0ui64;
                while (pNode && uiBestSize != uiSize) {
                    unsigned __int64 uiNodeSize = pNode->uiSizeAndFlags & Block::kSizeMask;
                    if (uiSize <= uiNodeSize && uiNodeSize < uiBestSize) {
                        pBest = pNode;
                        uiBestSize = uiNodeSize;
                    }
                    if (uiSize < uiNodeSize)
                        pNode = pNode->pLeft;
                    else if (uiSize > uiNodeSize)
                        pNode = pNode->pRight;
                }
                pNode = pBest;
                while (pNode && !pBlock) {
                    unsigned __int64 uiBestCost = 0xFFFFFFFF;
                    FreeBlock* pCurrent = pNode;
                    do {
                        char* pCandidate;
                        if (GetCanService(pCurrent, uiSize, uiAlign, pCandidate)) {
                            unsigned __int64 uiCost = pCandidate - reinterpret_cast<char*>(static_cast<Block*>(pCurrent) + 1) +
                                                      ((pCurrent->uiSizeAndFlags & Block::kInTree) != 0);
                            if (uiCost < uiBestCost) {
                                pBlock = pCurrent;
                                pData = pCandidate;
                                uiBestCost = uiCost;
                            }
                        }
                        pCurrent = pCurrent->pNextFree;
                    } while (pCurrent != pNode);
                    pNode = FreeTree::Iterate<FreeTree::LeftRight>(pNode);
                }
            }
        }

        if (!pBlock) {
            if (pLastBlock->uiSizeAndFlags & Block::kAllocated) {
                Block* pLast = pLastBlock;
                char* pEnd = reinterpret_cast<char*>(pLast + 1) + (pLast->uiSizeAndFlags & Block::kSizeMask);
                char* pNewData = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pEnd + sizeof(Block)) + uiAlign - 1) & ~(uiAlign - 1));
                if (static_cast<unsigned __int64>(pNewData - pEnd) > 0 && static_cast<unsigned __int64>(pNewData - pEnd) < sizeof(FreeBlock) + sizeof(Block))
                    pNewData = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pEnd + sizeof(FreeBlock) + sizeof(Block)) + uiAlign - 1) & ~(uiAlign - 1));
                char* pNewEnd = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pNewData + uiSize) + 0xFFFF) & ~0xFFFFui64);
                if (pNewEnd <= pEndAddress && VirtualAlloc(pCommitEnd, pNewEnd - pCommitEnd, 0x1000, 4)) {
                    pBlock = reinterpret_cast<FreeBlock*>(reinterpret_cast<char*>(pLastBlock + 1) + (pLastBlock->uiSizeAndFlags & Block::kSizeMask));
                    pBlock->uiSizeAndFlags = pNewEnd - reinterpret_cast<char*>(static_cast<Block*>(pBlock) + 1);
                    pBlock->pPrevBlock = pLastBlock;
                    pLastBlock = pBlock;
                    pCommitEnd = pNewEnd;
                    pData = pNewData;
                }
            } else {
                char* pStart = reinterpret_cast<char*>(pLastBlock + 1);
                char* pNewData = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pStart) + uiAlign - 1) & ~(uiAlign - 1));
                if (pNewData != pStart)
                    pNewData = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pStart + sizeof(FreeBlock)) + aAlignment - 1) & ~(aAlignment - 1));
                char* pNewEnd = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pNewData + uiSize) + 0xFFFF) & ~0xFFFFui64);
                if (pNewEnd <= pEndAddress && VirtualAlloc(pCommitEnd, pNewEnd - pCommitEnd, 0x1000, 4)) {
                    pBlock = static_cast<FreeBlock*>(pLastBlock);
                    RemoveFreeBlock(pBlock);
                    pBlock->uiSizeAndFlags = pNewEnd - reinterpret_cast<char*>(static_cast<Block*>(pBlock) + 1);
                    pCommitEnd = pNewEnd;
                    pData = pNewData;
                }
            }
        } else {
            RemoveFreeBlock(pBlock);
        }

        if (!pBlock) {
            if (++PMPBarrier == 1) {
                bool bscratch = false;
                uiProblemState = MemoryManager_ProcessMemoryProblem(&MemoryManager::Instance(), 0, uiProblemState, &bscratch, aSize);
                --PMPBarrier;
                bRetry = true;
            }
        } else {
            bRetry = false;
        }
    } while (bRetry);

    if (pBlock) {
        unsigned __int64 uiBlockSize = pBlock->uiSizeAndFlags & Block::kSizeMask;
        Block* pAllocated = reinterpret_cast<Block*>(pData) - 1;
        if (pAllocated != pBlock) {
            uiBlockSize = reinterpret_cast<char*>(static_cast<Block*>(pBlock) + 1) + (pBlock->uiSizeAndFlags & Block::kSizeMask) - pData;
            pAllocated->pPrevBlock = pBlock;
            pAllocated->uiSizeAndFlags = uiBlockSize;
            pBlock->uiSizeAndFlags = reinterpret_cast<char*>(pAllocated) - reinterpret_cast<char*>(static_cast<Block*>(pBlock) + 1);
            InsertFreeBlock(pBlock);
            if (pBlock == pLastBlock)
                pLastBlock = pAllocated;
            else
                GetNextBlock(pAllocated)->pPrevBlock = pAllocated;
        }

        if (uiBlockSize - uiSize > sizeof(FreeBlock)) {
            FreeBlock* pRemainder = reinterpret_cast<FreeBlock*>(pData + uiSize);
            pRemainder->uiSizeAndFlags = uiBlockSize - uiSize - sizeof(Block);
            pRemainder->pPrevBlock = pAllocated;
            InsertFreeBlock(pRemainder);
            if (pAllocated == pLastBlock)
                pLastBlock = pRemainder;
            else
                GetNextBlock(pRemainder)->pPrevBlock = pRemainder;
            uiBlockSize = uiSize;
        }

        pAllocated->uiSizeAndFlags = uiBlockSize | Block::kAllocated;
        TotalAllocated += uiBlockSize;
        ++TotalAllocatedBlocks;
    } else {
        pData = 0;
    }
    return pData;
}
}   // namespace f4m_141b13f70

// @f4 0x141b14570
// ScrapHeap::Deallocate   scrapheap.cpp:611
namespace f4m_141b14580 {
extern "C" void ScrapHeap_RemoveFreeBlock(void* self, void* node);
extern "C" void* ScrapHeap_GetSuccessor(void* self, void* node);
extern "C" void ScrapHeap_InsertFreeBlock(void* self, void* node);
extern "C" void ScrapHeap_Clean(void* self);

struct Cls_141b14580 {
    uint8_t unk00[0x40];
    void* unk40;
    void* unk48;
    void* unk50;
    uint8_t unk58[0x18];
    uint64_t unk70;
    uint8_t unk78[0xc];
    uint32_t unk84;
};

extern "C" void ScrapHeap_Deallocate(Cls_141b14580* self, void* ptr)
{
    if (ptr == nullptr) {
        return;
    }
    if (ptr < self->unk48 || ptr > self->unk50) {
        return;
    }
    self->unk84--;
    uint8_t* node = static_cast<uint8_t*>(ptr) - 0x10;
    uint64_t header = *reinterpret_cast<uint64_t*>(node);
    self->unk70 -= header & 0x3fffffffffffffffULL;
    void* next = *reinterpret_cast<void**>(node + 8);
    while (next != nullptr) {
        if ((*reinterpret_cast<uint64_t*>(next) & 0x8000000000000000ULL) != 0) {
            break;
        }
        ScrapHeap_RemoveFreeBlock(self, next);
        uint64_t h = *reinterpret_cast<uint64_t*>(node) & 0x3fffffffffffffffULL;
        *reinterpret_cast<uint64_t*>(next) += h + 0x10;
        if (node == self->unk40) {
            self->unk40 = next;
        }
        node = static_cast<uint8_t*>(next);
        next = *reinterpret_cast<void**>(static_cast<uint8_t*>(next) + 8);
    }
    void* rbx;
    if (node == self->unk40) {
        rbx = nullptr;
    } else {
        uint64_t h = *reinterpret_cast<uint64_t*>(node) & 0x3fffffffffffffffULL;
        rbx = node + 0x10 + h;
        while (rbx != nullptr) {
            if ((*reinterpret_cast<uint64_t*>(rbx) & 0x8000000000000000ULL) != 0) {
                break;
            }
            ScrapHeap_RemoveFreeBlock(self, rbx);
            if (rbx == self->unk40) {
                self->unk40 = node;
            }
            uint64_t h2 = *reinterpret_cast<uint64_t*>(rbx) & 0x3fffffffffffffffULL;
            *reinterpret_cast<uint64_t*>(node) += h2 + 0x10;
            rbx = ScrapHeap_GetSuccessor(self, node);
        }
    }
    *reinterpret_cast<uint64_t*>(node) &= 0x7fffffffffffffffULL;
    ScrapHeap_InsertFreeBlock(self, node);
    if (rbx != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(rbx) + 8) = node;
    } else {
        self->unk40 = node;
    }
    ScrapHeap_Clean(self);
}
}   // namespace f4m_141b14580

// @f4 0x141b146c0
// ScrapHeap::GetMemoryStats   scrapheap.cpp:733
namespace f4m_141b146d0 {
class ScrapHeap;

void ScrapHeap_GetMemoryStats(ScrapHeap*)
{
}
}   // namespace f4m_141b146d0

// @f4 0x141b146d0
// ScrapHeap::Size   scrapheap.cpp:160
namespace f4m_141b146e0 {
// src: reasoned; the 62-bit value of the word (the two top bits are flags). Name unknown.
unsigned long long ScrapHeap_Size(void* unused, const unsigned long long* word)
{
    return *word & 0x3fffffffffffffff;
}
}   // namespace f4m_141b146e0

// @f4 0x141b146f0
// ScrapHeap::IsHeapOf   scrapheap.cpp:167
namespace f4m_141b14700 {
struct TargetStruct
{
    uint8_t unk00[0x48];
    uint64_t min;
    uint64_t max;
};

extern "C" bool ScrapHeap_IsHeapOf(TargetStruct* self, uint64_t value)
{
    if (value >= self->min && value <= self->max)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_141b14700

// @f4 0x141b14710
// ScrapHeap::SetKeepPages   scrapheap.cpp:236
namespace f4m_141b14720 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
};
void ScrapHeap_SetKeepPages(UnknownRecord* record)
{
    ++record->unk78;
}
}   // namespace f4m_141b14720

// @f4 0x141b14720
// ScrapHeap::ClearKeepPages   scrapheap.cpp:396
namespace f4m_141b14730 {
// A memory region whose release work is held off while the counter at +0x78 is not zero (its earlier fields are not
// known here).
struct DeferredRegion
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	int m_holdCount;  // 78

	void ScrapHeap_Clean();
	void ScrapHeap_ClearKeepPages();
};

// Drops one hold, then lets the region do the work that was held off (it checks the counter itself).
void DeferredRegion::ScrapHeap_ClearKeepPages()
{
	--m_holdCount;
	ScrapHeap_Clean();
}
}   // namespace f4m_141b14730

// @f4 0x141b14730
// ScrapHeap::Clean   scrapheap.cpp:349
namespace f4m_141b14740 {
extern "C" __declspec(dllimport) int VirtualFree(void* address, size_t size, uint32_t type);

struct Block_141b14740
{
    uint64_t size;              // 0x00 (top bit = in use)
    Block_141b14740* next;      // 0x08
};

struct Pool_141b14740
{
    char pad00[0x40];
    Block_141b14740* freeList;  // 0x40
    uint64_t base;              // 0x48
    char pad50[8];
    uint64_t top;               // 0x58
    char pad60[8];
    uint64_t minSize;           // 0x68
    char pad70[8];
    int32_t busy;               // 0x78

    void ScrapHeap_InsertFreeBlock(Block_141b14740* block);
    void ScrapHeap_RemoveFreeBlock(Block_141b14740* block);
    void ScrapHeap_Clean();
};

void Pool_141b14740::ScrapHeap_Clean()
{
    if (busy != 0)
        return;
    Block_141b14740* block = freeList;
    if (block->size & 0x8000000000000000ULL)
        return;
    uint64_t end = ((uint64_t)block + 0xffff) & 0xffffffffffff0000ULL;
    if (end >= top)
        return;
    if (end - base <= minSize)
        return;
    uint64_t gap = end - (uint64_t)block;
    if (gap == 0)
    {
        freeList = block->next;
        ScrapHeap_RemoveFreeBlock(block);
    }
    else if (gap >= 0x20)
    {
        ScrapHeap_RemoveFreeBlock(block);
        block->size = gap - 0x10;
        ScrapHeap_InsertFreeBlock(block);
    }
    else
        return;
    VirtualFree((void*)end, top - end, 0x4000);
    top = end;
}
}   // namespace f4m_141b14740

// @f4 0x141b14800
// ScrapHeap::SetMaxMemory   scrapheap.cpp:690
namespace f4m_141b14810 {
// Does nothing (an empty override or callback).
void ScrapHeap_SetMaxMemory()
{
}
}   // namespace f4m_141b14810

// @f4 0x141b14810
// ScrapHeap::GetSmallBlockIndex   scrapheap.cpp:223
namespace f4m_141b14820 {
// src: reasoned; the number of 8-byte units needed for the size, minus one. Name unknown.
unsigned long long ScrapHeap_GetSmallBlockIndex(unsigned long long size)
{
    return ((size + 7) >> 3) - 1;
}
}   // namespace f4m_141b14820

// @f4 0x141b14830
// ScrapHeap::GetSuccessor   scrapheap.cpp:231
namespace f4m_141b14840 {
struct Pool_141b14840 {
    char pad[0x40];
    char* sentinel;     // 0x40
};

// Returns the block following the one at the given address (header holds the size in its low 62 bits), or null at the end.
char* ScrapHeap_GetSuccessor(Pool_141b14840* pool, char* block) {
    if (block == pool->sentinel)
        return 0;
    return block + 0x10 + (*(uint64_t*)block & 0x3fffffffffffffffULL);
}
}   // namespace f4m_141b14840

// @f4 0x141b14860
// ScrapHeap::InsertFreeBlock   scrapheap.cpp:242
namespace f4m_141b14870 {
struct FreeBlock
{
    uint64_t sizeAndFlags;  // 00
    uint64_t unk08;         // 08
    FreeBlock* prev;        // 10
    FreeBlock* next;        // 18

    void InsertBefore(FreeBlock* pos)
    {
        next = pos;
        prev = pos->prev;
        pos->prev->next = this;
        pos->prev = this;
    }
};

struct FreeBlockTree
{
    uint64_t unk00;  // 00
};

void BSTIntrusiveRBTree_Insert(FreeBlockTree* tree, FreeBlock* block, FreeBlock** found);

struct BlockHeap
{
    uint64_t unk00;           // 00
    FreeBlock* smallBins[6];  // 08
    FreeBlockTree largeTree;  // 38
    uint64_t unk40;           // 40
    uint64_t unk48;           // 48
    uint64_t unk50;           // 50
    uint64_t unk58;           // 58
    uint64_t unk60;           // 60
    uint64_t unk68;           // 68
    uint64_t unk70;           // 70
    uint32_t unk78;           // 78
    uint32_t freeCount;       // 7C
    uint32_t smallFreeCount;  // 80

    void ScrapHeap_InsertFreeBlock(FreeBlock* block);
};

void BlockHeap::ScrapHeap_InsertFreeBlock(FreeBlock* block)
{
    uint32_t bin = (uint32_t)((block->sizeAndFlags + 7) >> 3) - 1;
    if (bin < 6) {
        FreeBlock** head = &smallBins[bin];
        if (*head) {
            block->next = *head;
            block->prev = (*head)->prev;
            (*head)->prev->next = block;
            (*head)->prev = block;
        } else {
            block->next = block;
            block->prev = block;
        }
        *head = block;
        ++smallFreeCount;
    } else {
        FreeBlock* found = 0;
        BSTIntrusiveRBTree_Insert(&largeTree, block, &found);
        if (found == block) {
            block->next = block;
            block->prev = block;
            block->sizeAndFlags |= 0x4000000000000000ull;
        } else {
            block->InsertBefore(found);
        }
    }
    ++freeCount;
}
}   // namespace f4m_141b14870

// @f4 0x141b14960
// ScrapHeap::RemoveFreeBlock   scrapheap.cpp:289
namespace f4m_141b14970 {
// src: PC_PDB_2019 0x141b14970

struct TaggedRBNode_141b15580;
void UnlinkTaggedRBNode_141b15580(TaggedRBNode_141b15580* node);

struct FreeBlock {
    uint64_t sizeAndFlags;
    uint8_t unk08[8];
    FreeBlock* prev;
    FreeBlock* next;
    FreeBlock** rootPtr;
    FreeBlock* left;
    FreeBlock* right;
    uint64_t parentAndColor;

    inline FreeBlock* parent() const {
        return (FreeBlock*)(parentAndColor & ~1ULL);
    }
    inline void setParent(FreeBlock* p) {
        parentAndColor = (parentAndColor & 1ULL) | (uint64_t)p;
    }
};

struct ScrapHeap {
    uint8_t unk00[8];
    FreeBlock* smallBins[6];
    FreeBlock* largeRoot;
    uint8_t unk40[0x3c];
    uint32_t numFreeBlocks;
    uint32_t numSmallBlocks;
};

void target_141b14970(ScrapHeap* self, FreeBlock* block) {
    uint64_t sz = block->sizeAndFlags;
    uint32_t idx = (uint32_t)((sz + 7) >> 3) - 1;
    if (idx < 6) {
        FreeBlock* n = block->next;
        if (n == block) {
            self->smallBins[idx] = 0;
        } else {
            if (self->smallBins[idx] == block) {
                self->smallBins[idx] = n;
            }
            n->prev = block->prev;
            block->prev->next = n;
        }
        --self->numSmallBlocks;
        --self->numFreeBlocks;
        return;
    }

    if (sz & 0x4000000000000000ULL) {
        FreeBlock* n = block->next;
        if (n != block) {
            FreeBlock** rootPtr = &self->largeRoot;
            n->parentAndColor = (block->parentAndColor & 1) ? (n->parentAndColor | 1ULL) : (n->parentAndColor & ~1ULL);
            FreeBlock* p = block->parent();
            n->setParent(p);
            if (!p) {
                *rootPtr = n;
            } else if (p->left == block) {
                p->left = n;
            } else {
                p->right = n;
            }
            FreeBlock* l = block->left;
            n->left = l;
            if (l) {
                l->setParent(n);
            }
            FreeBlock* r = block->right;
            n->right = r;
            if (r) {
                r->setParent(n);
            }
            n->sizeAndFlags |= 0x4000000000000000ULL;
            n->rootPtr = rootPtr;
            n->prev = block->prev;
            block->prev->next = n;
            block->sizeAndFlags &= ~0x4000000000000000ULL;
            --self->numFreeBlocks;
            return;
        }
        UnlinkTaggedRBNode_141b15580((TaggedRBNode_141b15580*)block);
        block->sizeAndFlags &= ~0x4000000000000000ULL;
        --self->numFreeBlocks;
        return;
    }

    block->next->prev = block->prev;
    block->prev->next = block->next;
    --self->numFreeBlocks;
}
}   // namespace f4m_141b14970

// @f4 0x141b14b40
// `anonymous namespace'::GetCanService   scrapheap.cpp:114
namespace f4m_141b14b50 {
// src: PC_PDB_2019 (ScrapHeap::Block / ScrapHeap::FreeBlock; Block's members are reasoned: a 16-byte header whose
// first word is the block size with two flag bits on top, then the previous block)
class ScrapHeap
{
public:
    struct Block
    {
        unsigned __int64 GetSize() const { return uiSizeFlags & 0x3FFFFFFFFFFFFFFFull; }
        char* GetData() { return reinterpret_cast<char*>(this + 1); }

        unsigned __int64 uiSizeFlags;  // +0x00
        Block* pPrev;                  // +0x08
    };

    struct FreeBlock : public Block
    {
        FreeBlock* pLeft;   // +0x10
        FreeBlock* pRight;  // +0x18
    };
};

namespace {
// src: PC_PDB_2019 0x141b14b50
bool GetCanService(ScrapHeap::FreeBlock* apBlock, unsigned __int64 aSize, unsigned __int64 aAlignment, char*& arpOutAlignedAddress)
{
    char* pStart = apBlock->GetData();
    char* pAligned = reinterpret_cast<char*>((reinterpret_cast<unsigned __int64>(pStart) + aAlignment - 1) & ~(aAlignment - 1));
    // A padded start leaves room for a free block in front of the aligned address.
    // Q14: the padding is tested as a difference (pAligned != pStart compiles with other registers).
    const unsigned __int64 uiPadding = pAligned - pStart;
    if (uiPadding != 0)
        pAligned = reinterpret_cast<char*>((reinterpret_cast<unsigned __int64>(pStart) + sizeof(ScrapHeap::FreeBlock) + aAlignment - 1) & ~(aAlignment - 1));
    if (pAligned + aSize <= apBlock->GetData() + apBlock->GetSize()) {
        arpOutAlignedAddress = pAligned;
        return true;
    }
    return false;
}
}
}   // namespace f4m_141b14b50

// @f4 0x141b14bd0
// BSTIntrusiveRBTree<ScrapHeap::FreeTreeNode,unsigned __int64,`anonymous namespace'::FreeTreeNodeAccess>::Iterate<BSTIntrusiveRBTree<ScrapHeap::FreeTreeNode,unsigned __int64,`anonymous namespace'::FreeT   bstintrusiverbtree.h:45
namespace f4m_141b14be0 {
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt38(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[6]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[5]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[5]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[7] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[5] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[7] & ~uintptr_t(1));
            }
        }
    }
    return result;
}
}   // namespace f4m_141b14be0

// @f4 0x141b14c40
// BSTIntrusiveRBTree<ScrapHeap::FreeTreeNode,unsigned __int64,`anonymous namespace'::FreeTreeNodeAccess>::RebalanceAfterRemove<BSTIntrusiveRBTree<ScrapHeap::FreeTreeNode,unsigned __int64,`anonymous name   bstintrusiverbtree.h:547
namespace f4m_141b14c50 {
struct TaggedRBNode_141b14c50 {
    TaggedRBNode_141b14c50** rootPtr;
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    uint64_t entryField3;
    TaggedRBNode_141b14c50* left;
    TaggedRBNode_141b14c50* right;
    uintptr_t parentAndColor;

    TaggedRBNode_141b14c50* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141b14c50*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141b14c50* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern void BSTIntrusiveRBTree_Rotate(TaggedRBNode_141b14c50*& root, TaggedRBNode_141b14c50* node);
extern void BSTIntrusiveRBTree_Rotate_2(TaggedRBNode_141b14c50*& root, TaggedRBNode_141b14c50* node);

static inline void RotateInline(TaggedRBNode_141b14c50*& root, TaggedRBNode_141b14c50* node) {
    TaggedRBNode_141b14c50* y = node->right;
    TaggedRBNode_141b14c50* p = node->GetParent();
    TaggedRBNode_141b14c50* yl = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, left case)
bool FixupTaggedRBDeleteLeft_141b14c50(TaggedRBNode_141b14c50*& root, TaggedRBNode_141b14c50*& x, TaggedRBNode_141b14c50*& xParent) {
    TaggedRBNode_141b14c50* w = xParent->right;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        xParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(root, xParent);
        w = xParent->right;
    }
    TaggedRBNode_141b14c50* wl = w->left;
    TaggedRBNode_141b14c50* wr = w->right;
    bool done = false;
    if ((wl == 0 || wl->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        w->parentAndColor &= ~static_cast<uintptr_t>(1);
        x = xParent;
        xParent = xParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            wl->parentAndColor |= 1;
            w->parentAndColor &= ~static_cast<uintptr_t>(1);
            BSTIntrusiveRBTree_Rotate(root, w);
            w = xParent->right;
        }
        w->SetBlackMasked(xParent->IsBlack());
        xParent->parentAndColor |= 1;
        if (w->right != 0) {
            w->right->parentAndColor |= 1;
        }
        BSTIntrusiveRBTree_Rotate_2(root, xParent);
        done = true;
    }
    return done;
}
}   // namespace f4m_141b14c50

// @f4 0x141b14d80
// BSTIntrusiveRBTree<ScrapHeap::FreeTreeNode,unsigned __int64,`anonymous namespace'::FreeTreeNodeAccess>::RebalanceAfterRemove<BSTIntrusiveRBTree<ScrapHeap::FreeTreeNode,unsigned __int64,`anonymous name   bstintrusiverbtree.h:547
namespace f4m_141b14d90 {
struct TaggedRBNode_141b14d90 {
    TaggedRBNode_141b14d90** rootPtr;
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    uint64_t entryField3;
    TaggedRBNode_141b14d90* left;
    TaggedRBNode_141b14d90* right;
    uintptr_t parentAndColor;

    TaggedRBNode_141b14d90* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141b14d90*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141b14d90* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern void BSTIntrusiveRBTree_Rotate_2(TaggedRBNode_141b14d90*& root, TaggedRBNode_141b14d90* node);
extern void BSTIntrusiveRBTree_Rotate(TaggedRBNode_141b14d90*& root, TaggedRBNode_141b14d90* node);

static inline void RotateInline(TaggedRBNode_141b14d90*& root, TaggedRBNode_141b14d90* node) {
    TaggedRBNode_141b14d90* y = node->left;
    TaggedRBNode_141b14d90* p = node->GetParent();
    TaggedRBNode_141b14d90* yl = y->right;
    y->right = node;
    node->SetParent(y);
    node->left = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->right == node) {
        p->right = y;
    } else {
        p->left = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, right case)
bool FixupTaggedRBDeleteRight_141b14d90(TaggedRBNode_141b14d90*& root, TaggedRBNode_141b14d90*& x, TaggedRBNode_141b14d90*& xParent) {
    TaggedRBNode_141b14d90* w = xParent->left;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        xParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(root, xParent);
        w = xParent->left;
    }
    TaggedRBNode_141b14d90* wl = w->right;
    TaggedRBNode_141b14d90* wr = w->left;
    bool done = false;
    if ((wl == 0 || wl->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        w->parentAndColor &= ~static_cast<uintptr_t>(1);
        x = xParent;
        xParent = xParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            wl->parentAndColor |= 1;
            w->parentAndColor &= ~static_cast<uintptr_t>(1);
            BSTIntrusiveRBTree_Rotate_2(root, w);
            w = xParent->left;
        }
        w->SetBlackMasked(xParent->IsBlack());
        xParent->parentAndColor |= 1;
        if (w->left != 0) {
            w->left->parentAndColor |= 1;
        }
        BSTIntrusiveRBTree_Rotate(root, xParent);
        done = true;
    }
    return done;
}
}   // namespace f4m_141b14d90

// @f4 0x141b14ec0
// BSTIntrusiveRBTree<ScrapHeap::FreeTreeNode,unsigned __int64,`anonymous namespace'::FreeTreeNodeAccess>::ResolveInsertUpwards<BSTIntrusiveRBTree<ScrapHeap::FreeTreeNode,unsigned __int64,`anonymous name   bstintrusiverbtree.h:491
namespace f4m_141b14ed0 {
struct TaggedRBNode_141b14ed0 {
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    uint64_t entryField3;
    uint64_t entryField4;
    TaggedRBNode_141b14ed0* left;
    TaggedRBNode_141b14ed0* right;
    uintptr_t parentAndColor;

    TaggedRBNode_141b14ed0* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141b14ed0*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141b14ed0* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

static inline void RotateInner(TaggedRBNode_141b14ed0*& root, TaggedRBNode_141b14ed0* node) {
    TaggedRBNode_141b14ed0* y = node->right;
    TaggedRBNode_141b14ed0* p = node->GetParent();
    TaggedRBNode_141b14ed0* yl = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

static inline void RotateOuter(TaggedRBNode_141b14ed0*& root, TaggedRBNode_141b14ed0* node) {
    TaggedRBNode_141b14ed0* y = node->left;
    TaggedRBNode_141b14ed0* p = node->GetParent();
    TaggedRBNode_141b14ed0* yr = y->right;
    y->right = node;
    node->SetParent(y);
    node->left = yr;
    if (yr != 0) {
        yr->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->right == node) {
        p->right = y;
    } else {
        p->left = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree insert fixup, left case)
bool FixupTaggedRBInsertLeft_141b14ed0(TaggedRBNode_141b14ed0*& root, TaggedRBNode_141b14ed0*& x, TaggedRBNode_141b14ed0*& xParent, TaggedRBNode_141b14ed0* grandParent) {
    TaggedRBNode_141b14ed0* uncle = grandParent->right;
    if (uncle != 0 && uncle->IsRed()) {
        xParent->parentAndColor |= 1;
        uncle->parentAndColor |= 1;
        xParent = grandParent->GetParent();
        if (xParent == 0) {
            return true;
        }
        x = grandParent;
        grandParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        return (xParent->parentAndColor & 1) ? true : false;
    } else {
        if (x == xParent->right) {
            RotateInner(root, xParent);
            TaggedRBNode_141b14ed0* tmp = xParent;
            xParent = x;
            x = tmp;
        }
        xParent->parentAndColor |= 1;
        grandParent->SetBlackMasked(false);
        RotateOuter(root, grandParent);
        return true;
    }
}
}   // namespace f4m_141b14ed0

// @f4 0x141b15010
// BSTIntrusiveRBTree<ScrapHeap::FreeTreeNode,unsigned __int64,`anonymous namespace'::FreeTreeNodeAccess>::ResolveInsertUpwards<BSTIntrusiveRBTree<ScrapHeap::FreeTreeNode,unsigned __int64,`anonymous name   bstintrusiverbtree.h:491
namespace f4m_141b15020 {
struct TaggedRBNode_141b15020 {
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    uint64_t entryField3;
    uint64_t entryField4;
    TaggedRBNode_141b15020* left;
    TaggedRBNode_141b15020* right;
    uintptr_t parentAndColor;

    TaggedRBNode_141b15020* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141b15020*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141b15020* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

static inline void RotateInner(TaggedRBNode_141b15020*& root, TaggedRBNode_141b15020* node) {
    TaggedRBNode_141b15020* y = node->left;
    TaggedRBNode_141b15020* p = node->GetParent();
    TaggedRBNode_141b15020* yl = y->right;
    y->right = node;
    node->SetParent(y);
    node->left = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->right == node) {
        p->right = y;
    } else {
        p->left = y;
    }
    y->SetParent(p);
}

static inline void RotateOuter(TaggedRBNode_141b15020*& root, TaggedRBNode_141b15020* node) {
    TaggedRBNode_141b15020* y = node->right;
    TaggedRBNode_141b15020* p = node->GetParent();
    TaggedRBNode_141b15020* yr = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yr;
    if (yr != 0) {
        yr->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree insert fixup, right case)
bool FixupTaggedRBInsertRight_141b15020(TaggedRBNode_141b15020*& root, TaggedRBNode_141b15020*& x, TaggedRBNode_141b15020*& xParent, TaggedRBNode_141b15020* grandParent) {
    TaggedRBNode_141b15020* uncle = grandParent->left;
    if (uncle != 0 && uncle->IsRed()) {
        xParent->parentAndColor |= 1;
        uncle->parentAndColor |= 1;
        xParent = grandParent->GetParent();
        if (xParent == 0) {
            return true;
        }
        x = grandParent;
        grandParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        return (xParent->parentAndColor & 1) ? true : false;
    } else {
        if (x == xParent->left) {
            RotateInner(root, xParent);
            TaggedRBNode_141b15020* tmp = xParent;
            xParent = x;
            x = tmp;
        }
        xParent->parentAndColor |= 1;
        grandParent->SetBlackMasked(false);
        RotateOuter(root, grandParent);
        return true;
    }
}
}   // namespace f4m_141b15020

// @f4 0x141b15160
// BSTIntrusiveRBTree<ScrapHeap::FreeTreeNode,unsigned __int64,`anonymous namespace'::FreeTreeNodeAccess>::Rotate<BSTIntrusiveRBTree<ScrapHeap::FreeTreeNode,unsigned __int64,`anonymous namespace'::FreeTr   bstintrusiverbtree.h:436
namespace f4m_141b15170 {
// Left rotation of a red-black tree about a_node: the parent pointer shares its word with the colour bit (bit 0).
struct TreeNode
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	TreeNode* left;
	TreeNode* right;
	uintptr_t parentAndColor;

	TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~static_cast<uintptr_t>(1)); }
	void SetParent(TreeNode* a_parent)
	{
		parentAndColor &= 1;
		parentAndColor |= reinterpret_cast<uintptr_t>(a_parent);
	}
};

struct Tree
{
	TreeNode* root;

	void BSTIntrusiveRBTree_Rotate_2(TreeNode* a_node);
};

void Tree::BSTIntrusiveRBTree_Rotate_2(TreeNode* a_node)
{
	TreeNode* pivot = a_node->right;
	TreeNode* parent = a_node->GetParent();
	TreeNode* inner = pivot->left;
	pivot->left = a_node;
	a_node->SetParent(pivot);
	a_node->right = inner;
	if (inner)
		inner->SetParent(a_node);
	if (!parent)
		root = pivot;
	else if (parent->left == a_node)
		parent->left = pivot;
	else
		parent->right = pivot;
	pivot->SetParent(parent);
}
}   // namespace f4m_141b15170

// @f4 0x141b151d0
// BSTIntrusiveRBTree<ScrapHeap::FreeTreeNode,unsigned __int64,`anonymous namespace'::FreeTreeNodeAccess>::Rotate<BSTIntrusiveRBTree<ScrapHeap::FreeTreeNode,unsigned __int64,`anonymous namespace'::FreeTr   bstintrusiverbtree.h:436
namespace f4m_141b151e0 {
// A red-black tree node.  src: reasoned name
// (the link block starts at +0x28: left, right, parent; the parent pointer's
// low bit carries the node colour)
struct TreeNode {
    uint8_t pad000[0x28];  // 0x00
    TreeNode* left;        // 0x28
    TreeNode* right;       // 0x30
    TreeNode* parent;      // 0x38 (low bit: colour)
};

// Stores a parent pointer while keeping the node's colour bit.
// src: reasoned name (tagged parent update)
static inline void SetParent(TreeNode* node, TreeNode* parent)
{
    node->parent = reinterpret_cast<TreeNode*>(
        reinterpret_cast<uintptr_t>(parent) |
        (reinterpret_cast<uintptr_t>(node->parent) & static_cast<uintptr_t>(1)));
}

// Rotates the subtree rooted at x to the right, relinking x's left child in its
// place and keeping every parent pointer's colour bit.  src: reasoned name
// (red-black tree right rotation; the first argument is the tree's root slot)
void BSTIntrusiveRBTree_Rotate(TreeNode** root, TreeNode* x)
{
    TreeNode* y = x->left;
    TreeNode* parent = x->parent;
    TreeNode* moved = y->right;

    y->right = x;
    SetParent(x, y);

    parent = reinterpret_cast<TreeNode*>(
        reinterpret_cast<uintptr_t>(parent) & ~static_cast<uintptr_t>(1));

    x->left = moved;
    if (moved)
        SetParent(moved, x);

    if (parent == 0)
        *root = y;
    else if (parent->right == x)
        parent->right = y;
    else
        parent->left = y;

    SetParent(y, parent);
}
}   // namespace f4m_141b151e0

// @f4 0x141b15240
// std::move<ScrapHeap::FreeTreeNode * &>   type_traits:1790
namespace f4m_141b15250 {
void* std_move(void* value)
{
    return value;
}
}   // namespace f4m_141b15250

// @f4 0x141b15250
// ScrapHeap::`scalar deleting destructor'
namespace f4m_141b15260 {
extern "C" __declspec(dllimport) int VirtualFree(void* address, size_t size, uint32_t type);

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class HeapBase_FUN_141b1dfe0
{
public:
    virtual ~HeapBase_FUN_141b1dfe0() throw();

    char pad[0x40];
};

class Region_141b15260
{
public:
    ~Region_141b15260() throw() { VirtualFree(block, 0, 0x8000); }

    void* block;
};

class ScrapHeap : public HeapBase_FUN_141b1dfe0
{
public:
    virtual ~ScrapHeap() throw() {}

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    void* ScrapHeap_scalar_deleting_destructor(uint32_t flags);

    Region_141b15260 region;
};

void* ScrapHeap::ScrapHeap_scalar_deleting_destructor(uint32_t flags)
{
    this->ScrapHeap::~ScrapHeap();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141b15260

// @f4 0x141b152d0
// BSPlatformVirtualCommit   bscorememory_win32.inl:36
namespace f4m_141b152e0 {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* address, unsigned long long size, unsigned long allocationType, unsigned long protect);

// src: Windows import (VirtualAlloc with MEM_COMMIT, PAGE_READWRITE); true when the pages were committed. Name unknown.
bool BSPlatformVirtualCommit_f(void* unused, void* address, unsigned long long size)
{
    return VirtualAlloc(address, size, 0x1000, 4) != 0;
}
}   // namespace f4m_141b152e0

// @f4 0x141b15300
// BSPlatformVirtualDeCommit   bscorememory_win32.inl:44
namespace f4m_141b15310 {
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* address, unsigned long long size, unsigned long freeType);

// src: Windows import (VirtualFree with MEM_DECOMMIT); true when the pages were decommitted. Name unknown.
bool BSPlatformVirtualDeCommit(void* address, unsigned long long size)
{
    return VirtualFree(address, size, 0x4000) == 1;
}
}   // namespace f4m_141b15310

// @f4 0x141b15360
// BSTIntrusiveRBTree<ScrapHeap::FreeTreeNode,unsigned __int64,`anonymous namespace'::FreeTreeNodeAccess>::Insert   bstintrusiverbtree.h:94
namespace f4m_141b15370 {
struct ScrapHeap_FreeBlock {
    unsigned __int64 SizeFlags;
    char pad[24];
};

struct ScrapHeap_FreeTreeNode : public ScrapHeap_FreeBlock {
    ScrapHeap_FreeTreeNode **ppRoot;
    ScrapHeap_FreeTreeNode *pLeftNode;
    ScrapHeap_FreeTreeNode *pRightNode;
    unsigned __int64 ParentAndBlack;
};

inline bool IsRed(ScrapHeap_FreeTreeNode *node)
{
    return ~(unsigned int)node->ParentAndBlack & 1;
}

char BSTIntrusiveRBTree_ResolveInsertUpwards(ScrapHeap_FreeTreeNode **arpTreeRoot, ScrapHeap_FreeTreeNode **pcurrent, ScrapHeap_FreeTreeNode **pparent, ScrapHeap_FreeTreeNode *pnode);
char BSTIntrusiveRBTree_ResolveInsertUpwards_2(ScrapHeap_FreeTreeNode **arpTreeRoot, ScrapHeap_FreeTreeNode **pcurrent, ScrapHeap_FreeTreeNode **pparent, ScrapHeap_FreeTreeNode *pnode);

void BSTIntrusiveRBTree_Insert(ScrapHeap_FreeTreeNode **arpTreeRoot, ScrapHeap_FreeTreeNode *apInsertNode, ScrapHeap_FreeTreeNode **arpCurrent) {
    ScrapHeap_FreeTreeNode *pCurrent = *arpTreeRoot;
    if (pCurrent == nullptr) {
        apInsertNode->pLeftNode = nullptr;
        apInsertNode->pRightNode = nullptr;
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = arpTreeRoot;
        *arpTreeRoot = apInsertNode;
        *arpCurrent = apInsertNode;
        return;
    }

    unsigned __int64 insertKey = apInsertNode->SizeFlags & 0x3FFFFFFFFFFFFFFFULL;
    char found = 0;
    ScrapHeap_FreeTreeNode *pParent;
    ScrapHeap_FreeTreeNode *pparent;
    while (true) {
        unsigned __int64 sizeFlags = pCurrent->SizeFlags;
        pParent = pCurrent;
        pparent = pCurrent;
        unsigned __int64 currentKey = sizeFlags & 0x3FFFFFFFFFFFFFFFULL;
        if (insertKey < currentKey) {
            pCurrent = pCurrent->pLeftNode;
        } else if (insertKey > currentKey) {
            pCurrent = pCurrent->pRightNode;
        } else {
            *arpCurrent = pCurrent;
            found = 1;
        }
        if (pCurrent == nullptr) {
            break;
        }
        if (found) {
            return;
        }
    }

    if (!found) {
        ScrapHeap_FreeTreeNode *pcurrent = apInsertNode;
        apInsertNode->pLeftNode = nullptr;
        apInsertNode->pRightNode = nullptr;
        apInsertNode->ParentAndBlack = (unsigned __int64)pParent & 0xFFFFFFFFFFFFFFFEuLL;
        (&apInsertNode->ppRoot)[0] = arpTreeRoot;
        if (insertKey < (pParent->SizeFlags & 0x3FFFFFFFFFFFFFFFULL)) {
            pParent->pLeftNode = apInsertNode;
        } else {
            pParent->pRightNode = apInsertNode;
        }
        if (IsRed(pParent)) {
            while (true) {
                ScrapHeap_FreeTreeNode *pnode = (ScrapHeap_FreeTreeNode *)((unsigned __int64)pParent->ParentAndBlack & 0xFFFFFFFFFFFFFFFEuLL);
                char result;
                if (pParent == pnode->pLeftNode) {
                    result = BSTIntrusiveRBTree_ResolveInsertUpwards(arpTreeRoot, &pcurrent, &pparent, pnode);
                } else {
                    result = BSTIntrusiveRBTree_ResolveInsertUpwards_2(arpTreeRoot, &pcurrent, &pparent, pnode);
                }
                if (result) {
                    break;
                }
                pParent = pparent;
            }
        }
        *arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_141b15370

// @f4 0x141b15570
// BSTIntrusiveRBTree<ScrapHeap::FreeTreeNode,unsigned __int64,`anonymous namespace'::FreeTreeNodeAccess>::Remove   bstintrusiverbtree.h:204
namespace f4m_141b15580 {
struct TaggedRBNode_141b15580 {
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    uint64_t entryField3;
    TaggedRBNode_141b15580** rootPtr;
    TaggedRBNode_141b15580* left;
    TaggedRBNode_141b15580* right;
    uintptr_t parentAndColor;

    TaggedRBNode_141b15580* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141b15580*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141b15580* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove(TaggedRBNode_141b15580** rootPtr, TaggedRBNode_141b15580*& x, TaggedRBNode_141b15580*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_2(TaggedRBNode_141b15580** rootPtr, TaggedRBNode_141b15580*& x, TaggedRBNode_141b15580*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_141b15580(TaggedRBNode_141b15580* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_141b15580** rootPtr = node->rootPtr;
    TaggedRBNode_141b15580* x;
    TaggedRBNode_141b15580* xParent;
    TaggedRBNode_141b15580* y = node;
    TaggedRBNode_141b15580* cx;
    TaggedRBNode_141b15580* cp;

    TaggedRBNode_141b15580* left = node->left;
    TaggedRBNode_141b15580* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode_141b15580* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove(rootPtr, x, xParent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_2(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace f4m_141b15580
