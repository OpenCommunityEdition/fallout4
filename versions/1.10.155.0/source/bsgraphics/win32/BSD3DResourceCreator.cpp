#include "bscore/bsautolock.h"
#include "bscore/bstintrusiverbtree.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bscore/win32/bsmemoryutility_win32.inl"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicsresourcecache.h"
#include "bsgraphics/win32/bsd3dresourcecreator.local.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"

namespace BSGraphics {
extern Renderer gRenderer;
extern ID3D11Device *pDevice;
extern volatile unsigned int PresentBarrier;
void RegisterD3DTexture(ID3D11Texture2D *apTexture);
void UnregisterD3DTexture(ID3D11Texture2D *apTexture);
}
void EscalateRequest(BSD3DResourceCreator::ResourceToEscalatePriority *apResourceToEscalate, DeferredRequestQueue &apDeferredRequestQueue);
namespace {
const unsigned int BLOCKS_PER_PAGE = 93;
const unsigned int HEAP_SIZE = 0x8000000;

// The size of a block has flags in its upper bits.
const unsigned int BLOCK_DECOMMITTED = 0x20000000;
const unsigned int BLOCK_IN_TREE = 0x40000000;
const unsigned int BLOCK_ALLOCATED = 0x80000000;
const unsigned int BLOCK_SIZE_MASK = ~(BLOCK_DECOMMITTED | BLOCK_IN_TREE | BLOCK_ALLOCATED);
const unsigned int EVENT_FLAG_COUNT = 4096;
const unsigned int CopyBufferSizeC = 0x400000;
const unsigned char BUSY_UPGRADING_OR_DEGRADING = 2;
}
#undef BS_FILE
#define BS_FILE "Win32\\BSD3DResourceCreator.cpp"

SettingT<INISettingCollection> iMaxNumberOfCopiesPerFrame("iMaxNumberOfCopiesPerFrame:Display", 32);

namespace {

// The device must not be used while the renderer presents.
void WaitPresentBarrier() {
    while (BSGraphics::PresentBarrier)
        BSSleep(1);
}

DeviceProxy::DeviceProxy() : pDevice(nullptr) {}

DeviceProxy::~DeviceProxy() {}

void DeviceProxy::SetDevice() { pDevice = BSGraphics::pDevice; }

ID3D11Device *DeviceProxy::operator->() const {
    WaitPresentBarrier();
    return pDevice;
}

DeviceProxy pDeviceProxy;

bool RBTNode::IsBlack() const { return (uiParentAndBlack & uiBlackBitMaskC) != 0; }

bool RBTNode::IsRed() const { return (~uiParentAndBlack & uiBlackBitMaskC) != 0; }

void RBTNode::SetBlack(bool abBlack) {
    uiParentAndBlack = abBlack ? (uiParentAndBlack | uiBlackBitMaskC) : (uiParentAndBlack & ~uiBlackBitMaskC);
}

void RBTNode::SetRed(bool abRed) {
    uiParentAndBlack = abRed ? (uiParentAndBlack & ~uiBlackBitMaskC) : (uiParentAndBlack | uiBlackBitMaskC);
}

StoreBlock *RBTNode::QParent() const { return reinterpret_cast<StoreBlock *>(uiParentAndBlack & ~uiBlackBitMaskC); }

void RBTNode::SetParent(StoreBlock *apParent) {
    BSASSERT(92, (reinterpret_cast<unsigned __int64>(apParent) & uiBlackBitMaskC) == 0, "Parent address must not be odd.");
    uiParentAndBlack &= uiBlackBitMaskC;
    uiParentAndBlack |= reinterpret_cast<unsigned __int64>(apParent);
}

StoreBlock *RBTNode::QLeftChild() const { return pLeft; }

StoreBlock *RBTNode::QRightChild() const { return pRight; }

void RBTNode::SetLeftChild(StoreBlock *apChild) { pLeft = apChild; }

void RBTNode::SetRightChild(StoreBlock *apChild) { pRight = apChild; }

StoreBlock **RBTNode::QRootPtr() const { return ppRoot; }

void RBTNode::SetRootPtr(StoreBlock **appRoot) { ppRoot = appRoot; }

template <class T>
bool TAccess<T>::IsBlack(const StoreBlock *apBlock) { return T::QNode(apBlock).IsBlack(); }

template <class T>
bool TAccess<T>::IsRed(const StoreBlock *apBlock) { return T::QNode(apBlock).IsRed(); }

template <class T>
void TAccess<T>::SetBlack(StoreBlock *apBlock, bool abBlack) { T::QNode(apBlock).SetBlack(abBlack); }

template <class T>
void TAccess<T>::SetRed(StoreBlock *apBlock, bool abRed) { T::QNode(apBlock).SetRed(abRed); }

template <class T>
StoreBlock *TAccess<T>::QParent(const StoreBlock *apBlock) { return T::QNode(apBlock).QParent(); }

template <class T>
void TAccess<T>::SetParent(StoreBlock *apBlock, StoreBlock *apParent) { T::QNode(apBlock).SetParent(apParent); }

template <class T>
StoreBlock *TAccess<T>::QLeftChild(const StoreBlock *apBlock) { return T::QNode(apBlock).QLeftChild(); }

template <class T>
void TAccess<T>::SetLeftChild(StoreBlock *apBlock, StoreBlock *apChild) { T::QNode(apBlock).SetLeftChild(apChild); }

template <class T>
StoreBlock *TAccess<T>::QRightChild(const StoreBlock *apBlock) { return T::QNode(apBlock).QRightChild(); }

template <class T>
void TAccess<T>::SetRightChild(StoreBlock *apBlock, StoreBlock *apChild) { T::QNode(apBlock).SetRightChild(apChild); }

template <class T>
StoreBlock **TAccess<T>::QRootPtr(const StoreBlock *apBlock) { return T::QNode(apBlock).QRootPtr(); }

template <class T>
void TAccess<T>::SetRootPtr(StoreBlock *apBlock, StoreBlock **appRoot) { T::QNode(apBlock).SetRootPtr(appRoot); }

const RBTNode &AddrAccessNode::QNode(const StoreBlock *apBlock) { return apBlock->Addr; }

RBTNode &AddrAccessNode::QNode(StoreBlock *apBlock) { return apBlock->Addr; }

unsigned int AddrAccess::QKey(const StoreBlock *apBlock) { return apBlock->Address; }

unsigned int AddrAccess::QMaxKeyValue() { return 0xFFFFFFFF; }

const RBTNode &FreeAccessNode::QNode(const StoreBlock *apBlock) { return apBlock->Free; }

RBTNode &FreeAccessNode::QNode(StoreBlock *apBlock) { return apBlock->Free; }

unsigned int FreeAccess::QKey(const StoreBlock *apBlock) { return apBlock->Size & BLOCK_SIZE_MASK; }

unsigned int FreeAccess::QMaxKeyValue() { return 0xFFFFFFFF; }

StoreBlockAlloc::StoreBlockAlloc() : Alloc(MemoryManager::Instance().QSmallBlockAllocator(), BLOCKS_PER_PAGE) {}

StoreBlock *StoreBlockAlloc::Allocate() { return static_cast<StoreBlock *>(Alloc.Allocate()); }

void StoreBlockAlloc::Deallocate(StoreBlock *apBlock) { Alloc.Deallocate(apBlock); }

}  // namespace

StoreBlock *BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::NewStoreBlock() const { return pStoreBlockAllocator->Allocate(); }

void BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::DeleteStoreBlock(StoreBlock *apBlock) { pStoreBlockAllocator->Deallocate(apBlock); }

void BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::InsertActiveStoreBlock(StoreBlock *apBlock) {
    StoreBlock *pscratch;
    AddrTree::Insert(pActiveList, apBlock, pscratch);
    BSASSERT(254, pscratch == apBlock, "Insertion failed.");
    if (apBlock->Address > pLastBlock->Address) {
        pLastBlock = apBlock;
        BSASSERT(258, (apBlock->Size & BLOCK_SIZE_MASK) + apBlock->Address == HEAP_SIZE, "Last block incorrect.");
    }
}

void BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::DeleteActiveStoreBlock(StoreBlock *apBlock) {
    if (apBlock == pLastBlock)
        pLastBlock = AddrTree::GetPredecessor(apBlock);
    AddrTree::Remove(apBlock);
    DeleteStoreBlock(apBlock);
}

void BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::InsertFreeBlock(StoreBlock *apBlock) {
    const unsigned int list = ((apBlock->Size & BLOCK_SIZE_MASK) >> SmallBlockMinAlignShiftC) - 1;
    if (list < SmallBlockListTotalC) {
        if (!pSmallBlockA[list]) {
            apBlock->pLeft = apBlock->pRight = apBlock;
        } else {
            apBlock->pRight = pSmallBlockA[list];
            apBlock->pLeft = pSmallBlockA[list]->pLeft;
            pSmallBlockA[list]->pLeft->pRight = apBlock;
            pSmallBlockA[list]->pLeft = apBlock;
        }
        pSmallBlockA[list] = apBlock;
        ++SmallBlockFreeeCountA[list];
    } else {
        StoreBlock *pcurrent = nullptr;
        FreeTree::Insert(pFreeList, apBlock, pcurrent);
        if (pcurrent == apBlock) {
            apBlock->Size |= BLOCK_IN_TREE;
            apBlock->pLeft = apBlock->pRight = apBlock;
        } else {
            // There is a block of this size in the tree: the others hang on it.
            BSASSERT(308, pcurrent->Size & BLOCK_IN_TREE, "Should be marked as node");
            apBlock->pRight = pcurrent;
            apBlock->pLeft = pcurrent->pLeft;
            pcurrent->pLeft->pRight = apBlock;
            pcurrent->pLeft = apBlock;
        }
    }
}

void BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::RemoveFreeBlock(StoreBlock *apFreeBlock) {
    BSASSERT(320, !(apFreeBlock->Size & BLOCK_ALLOCATED), "Not a free block.");
    const unsigned int list = ((apFreeBlock->Size & BLOCK_SIZE_MASK) >> SmallBlockMinAlignShiftC) - 1;
    if (list < SmallBlockListTotalC) {
        StoreBlock *pright = apFreeBlock->pRight;
        if (pright == apFreeBlock) {
            pSmallBlockA[list] = nullptr;
        } else {
            pright->pLeft = apFreeBlock->pLeft;
            apFreeBlock->pLeft->pRight = apFreeBlock->pRight;
            if (pSmallBlockA[list] == apFreeBlock)
                pSmallBlockA[list] = pright;
        }
        --SmallBlockFreeeCountA[list];
    } else if (apFreeBlock->Size & BLOCK_IN_TREE) {
        StoreBlock *pright = apFreeBlock->pRight;
        if (pright != apFreeBlock) {
            FreeTree::ReplaceTreeNode(pFreeList, apFreeBlock, pright);
            pright->Size |= BLOCK_IN_TREE;
            pright->pLeft = apFreeBlock->pLeft;
            apFreeBlock->pLeft->pRight = pright;
        } else {
            FreeTree::Remove(apFreeBlock);
        }
        apFreeBlock->Size &= ~BLOCK_IN_TREE;
    } else {
        BSASSERT(363, apFreeBlock->pRight != apFreeBlock, "Free list trashed");
        apFreeBlock->pRight->pLeft = apFreeBlock->pLeft;
        apFreeBlock->pLeft->pRight = apFreeBlock->pRight;
    }
}

StoreBlock *BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::FindAllocatedBlock(unsigned int aAddress) const {
    StoreBlock *pblock = AddrTree::Search(pActiveList, aAddress);
    BSASSERT(376, !pblock || pblock->Address == aAddress, "Block for address trashed");
    BSASSERT(377, !pblock || (pblock->Size & BLOCK_ALLOCATED), "Block is free.");
    return pblock;
}

StoreBlock *BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::FindBestBlock(unsigned int aAlignMask, unsigned int aAlignPadMask, unsigned int aSize) {
    StoreBlock *pblockToUse = nullptr;
    for (unsigned int list = (aSize >> SmallBlockMinAlignShiftC) - 1; list < SmallBlockListTotalC && !pblockToUse; ++list) {
        if (pSmallBlockA[list]) {
            StoreBlock *pcurr = pSmallBlockA[list];
            do {
                const unsigned int addr = pcurr->Address;
                const unsigned int alignPad = ((addr + aAlignPadMask) & aAlignMask) - addr;
                if ((alignPad & (SmallBlockMinAlignC - 1)) == 0) {
                    const unsigned int uitotalSize = alignPad + aSize;
                    const unsigned int currSize = pcurr->Size & BLOCK_SIZE_MASK;
                    if (currSize >= uitotalSize)
                        pblockToUse = pcurr;
                }
                pcurr = pcurr->pRight;
            } while (!pblockToUse && pcurr != pSmallBlockA[list]);
        }
    }

    if (!pblockToUse) {
        for (StoreBlock *pbestNode = FreeTree::Search(pFreeList, aSize); pbestNode && !pblockToUse; pbestNode = FreeTree::GetSuccessor(pbestNode)) {
            StoreBlock *pcurr = pbestNode;
            unsigned int uibestScore = 0xFFFFFFFF;
            do {
                const unsigned int addr = pcurr->Address;
                const unsigned int alignPad = ((addr + aAlignPadMask) & aAlignMask) - addr;
                if ((alignPad & (SmallBlockMinAlignC - 1)) == 0) {
                    const unsigned int uitotalSize = alignPad + aSize;
                    const unsigned int currSize = pcurr->Size & BLOCK_SIZE_MASK;
                    if (currSize >= uitotalSize) {
                        // The block in the tree is the worst to take, as another one must replace it there.
                        const unsigned int uiscore = (pbestNode->Size & BLOCK_DECOMMITTED) ? 0xFFFFFFFE : alignPad + (pbestNode == pcurr);
                        if (uiscore < uibestScore) {
                            pblockToUse = pcurr;
                            uibestScore = uiscore;
                        }
                    }
                }
                pcurr = pcurr->pRight;
            } while (pcurr != pbestNode);
        }
    }
    return pblockToUse;
}

StoreBlock *BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::AllocateBlock(unsigned __int64 aSize, unsigned int aAlignment) {
    BSASSERT(449, aAlignment && (aAlignment & (aAlignment - 1)) == 0, "alignment not a power of two");
    aAlignment = (aAlignment + SmallBlockMinAlignC - 1) & ~(SmallBlockMinAlignC - 1);
    const unsigned int alignMask = 0 - aAlignment;
    const unsigned int alignPadMask = aAlignment - 1;
    const unsigned int size = (static_cast<unsigned int>(aSize) + SmallBlockMinAlignC - 1) & ~(SmallBlockMinAlignC - 1);
    StoreBlock *pblockToUse = FindBestBlock(alignMask, alignPadMask, size);
    if (pblockToUse) {
        const unsigned int addr = pblockToUse->Address;
        const unsigned int alignAddr = (addr + alignPadMask) & alignMask;
        const unsigned int alignPad = alignAddr - addr;
        const unsigned int decommited = pblockToUse->Size & BLOCK_DECOMMITTED;
        unsigned int currSize = pblockToUse->Size & BLOCK_SIZE_MASK;
        RemoveFreeBlock(pblockToUse);
        if (alignPad) {
            // What is before the aligned address stays free.
            StoreBlock *pnewBlock = NewStoreBlock();
            pblockToUse->Size = alignPad;
            InsertFreeBlock(pblockToUse);
            currSize -= alignPad;
            pnewBlock->Address = alignAddr;
            pnewBlock->Size = currSize | decommited;
            InsertActiveStoreBlock(pnewBlock);
            pblockToUse = pnewBlock;
        }
        if (currSize > size) {
            // And what is behind the end.
            StoreBlock *pnewBlock = NewStoreBlock();
            pnewBlock->Size = (currSize - size) | decommited;
            pnewBlock->Address = alignAddr + size;
            InsertActiveStoreBlock(pnewBlock);
            InsertFreeBlock(pnewBlock);
        }
        pblockToUse->Size = size | BLOCK_ALLOCATED;
        TotalAllocated += size;
        TotalFree -= size;
        BSASSERT(489, (pLastBlock->Size & BLOCK_SIZE_MASK) + pLastBlock->Address == HEAP_SIZE, "Last block incorrect.");
    }
    return pblockToUse;
}

StoreBlock *BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::DeallocateBlock(StoreBlock *apStoreBlock) {
    BSASSERT(498, apStoreBlock->Size & BLOCK_ALLOCATED, "Double free");
    const unsigned int size = apStoreBlock->Size & BLOCK_SIZE_MASK;
    TotalFree += size;
    TotalAllocated -= size;
    const unsigned int list = (size >> SmallBlockMinAlignShiftC) - 1;
    if (list >= SmallBlockListTotalC || SmallBlockFreeeCountA[list] > SmallBlockMaxFreeCountA[list]) {
        // Becomes one with its free neighbours.
        for (StoreBlock *pprev = AddrTree::GetPredecessor(apStoreBlock); pprev && !(pprev->Size & BLOCK_ALLOCATED);
             pprev = AddrTree::GetPredecessor(apStoreBlock)) {
            RemoveFreeBlock(pprev);
            pprev->Size += apStoreBlock->Size & BLOCK_SIZE_MASK;
            pprev->Size |= apStoreBlock->Size & BLOCK_DECOMMITTED;
            DeleteActiveStoreBlock(apStoreBlock);
            apStoreBlock = pprev;
        }
        for (StoreBlock *pnext = AddrTree::GetSuccessor(apStoreBlock); pnext && !(pnext->Size & BLOCK_ALLOCATED);
             pnext = AddrTree::GetSuccessor(apStoreBlock)) {
            RemoveFreeBlock(pnext);
            apStoreBlock->Size += pnext->Size & BLOCK_SIZE_MASK;
            apStoreBlock->Size |= pnext->Size & BLOCK_DECOMMITTED;
            DeleteActiveStoreBlock(pnext);
        }
    }
    apStoreBlock->Size &= ~BLOCK_ALLOCATED;
    InsertFreeBlock(apStoreBlock);
    BSASSERT(525, (pLastBlock->Size & BLOCK_SIZE_MASK) + pLastBlock->Address == HEAP_SIZE, "Last block incorrect.");
    return apStoreBlock;
}

BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::D3DBufferHeap() :
    pStoreBlockAllocator(nullptr), pFreeList(nullptr), pActiveList(nullptr), pLastBlock(nullptr), pBuffer(nullptr), TotalFree(HEAP_SIZE), TotalAllocated(0) {
    BSmemset(pSmallBlockA, 0, sizeof(pSmallBlockA));
    BSmemset(SmallBlockFreeeCountA, 0, sizeof(SmallBlockFreeeCountA));
    for (unsigned int i = 0; i < SmallBlockListTotalC; ++i)
        SmallBlockMaxFreeCountA[i] = SmallBlockPageSizeC / ((i + 1) * SmallBlockMinSizeC);
}

BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::~D3DBufferHeap() {
    for (StoreBlock *pcurr = pLastBlock, *pnext; pcurr; pcurr = pnext) {
        pnext = AddrTree::GetPredecessor(pcurr);
        if (!(pcurr->Size & BLOCK_ALLOCATED))
            RemoveFreeBlock(pcurr);
        DeleteActiveStoreBlock(pcurr);
    }
    if (pBuffer)
        pBuffer->Release();
}

void BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::Init(StoreBlockAlloc *apAllocator) {
    pStoreBlockAllocator = apAllocator;
    // At first there is one free block.
    pLastBlock = NewStoreBlock();
    BSASSERT(573, pLastBlock, "Failed allocating store block.");
    pLastBlock->Size = HEAP_SIZE;
    pLastBlock->Address = 0;
    InsertActiveStoreBlock(pLastBlock);
    InsertFreeBlock(pLastBlock);
}

void BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::AllocateD3DBuffer() {
    BSASSERT(582, !pBuffer, "!pBuffer");
    D3D11_BUFFER_DESC bufferdesc;
    bufferdesc.ByteWidth = HEAP_SIZE;
    bufferdesc.Usage = D3D11_USAGE_DEFAULT;
    bufferdesc.BindFlags = D3D11_BIND_VERTEX_BUFFER | D3D11_BIND_INDEX_BUFFER | D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS;
    bufferdesc.CPUAccessFlags = 0;
    bufferdesc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS;
    bufferdesc.StructureByteStride = 0;
    HRESULT hr = pDeviceProxy->CreateBuffer(&bufferdesc, nullptr, &pBuffer);
    BSASSERT(591, hr == S_OK, "failed creating heap buffer 0x%8x.", hr);
}

bool BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::TryAlloc(BSGraphics::Buffer *__restrict apBuffer) {
    bool bresult = false;
    if (apBuffer->uiMaxDataSize < HEAP_SIZE && TotalFree >= apBuffer->uiMaxDataSize) {
        // The buffer of a heap is created with its first use.
        if (!pBuffer)
            AllocateD3DBuffer();
        StoreBlock *pblock = AllocateBlock(apBuffer->uiMaxDataSize, 16);
        if (pblock) {
            apBuffer->pBuffer = pBuffer;
            apBuffer->uiMaxDataSize = pblock->Size & BLOCK_SIZE_MASK;
            apBuffer->DataOffset = pblock->Address;
            apBuffer->HeapAllocated = true;
            bresult = true;
        }
    }
    return bresult;
}

bool BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::TryFree(BSGraphics::Buffer *__restrict apBuffer) {
    const bool bresult = apBuffer->pBuffer == pBuffer;
    if (bresult) {
        StoreBlock *pblock = FindAllocatedBlock(apBuffer->DataOffset);
        if (pblock)
            DeallocateBlock(pblock);
        else
            BSASSERT(634, false, "Address not found");
    }
    return bresult;
}

BSD3DResourceCreator::BufferAllocator::BufferAllocator() : CurrAllocHeap(0), HeapsInUse(1) {
    for (D3DBufferHeap &heap : HeapA)
        heap.Init(&StoreBlockAllocator);
    pDeviceProxy.SetDevice();
    HeapA[0].AllocateD3DBuffer();
}

BSD3DResourceCreator::BufferAllocator::~BufferAllocator() {}

bool BSD3DResourceCreator::BufferAllocator::AllocateFor(BSGraphics::Buffer *__restrict apBuffer) {
    unsigned int i = 0;
    bool bresult = HeapA[CurrAllocHeap].TryAlloc(apBuffer);
    while (!bresult && ++i < HeapsInUse) {
        ++CurrAllocHeap;
        if (CurrAllocHeap == HeapsInUse)
            CurrAllocHeap = 0;
        bresult = HeapA[CurrAllocHeap].TryAlloc(apBuffer);
    }
    if (!bresult && HeapsInUse < MaxHeapC) {
        // All are full: uses one more.
        CurrAllocHeap = HeapsInUse++;
        bresult = HeapA[CurrAllocHeap].TryAlloc(apBuffer);
    }
    return bresult;
}

void BSD3DResourceCreator::BufferAllocator::DeallocateFor(BSGraphics::Buffer *__restrict apBuffer) {
    unsigned int i = 0;
    bool bdeallocated = HeapA[i].TryFree(apBuffer);
    while (!bdeallocated && ++i < MaxHeapC)
        bdeallocated = HeapA[i].TryFree(apBuffer);
    BSASSERT(708, bdeallocated, "Failed to deallocate D3D heap data for buffer.");
}

BSD3DResourceCreator::BSD3DResourceCreator() :
    pBufferAllocator(new BufferAllocator),
    pEventFlagsA(nullptr),
    pIssueCopyHead(nullptr),
    ppIssueCopyTail(&pIssueCopyHead),
    pCopyBuffer(nullptr),
    RequestAvailable(MAX_RESOURCE_CREATION_REQUEST_QUEUE_SIZE, MAX_RESOURCE_CREATION_REQUEST_QUEUE_SIZE),
    RequestAdded(false, false, nullptr),
    CurrentEventFlagIndex(0),
    CopyBufferPos(0),
    bRunThread(true),
    bActive(true) {
    Initialize(SS_32K, "BSD3DResourceCreator");
    SetThreadPriority(0);
    BufferCache.Init(0x6000);
    ImmutableConstantBufferCache.Init(0x3000);
    StructuredBufferCache.Init(0x3000);
    TextureCache.Init(0x1000);
    DeferredTextureCopyCache.Init(0x1000);
    pEventFlagsA = static_cast<BSEventFlag *>(ourMalloc(sizeof(BSEventFlag) * EVENT_FLAG_COUNT));
    for (unsigned int i = 0; i < EVENT_FLAG_COUNT; ++i)
        new (&pEventFlagsA[i]) BSEventFlag(true, false, nullptr);

    D3D11_BUFFER_DESC desc;
    desc.ByteWidth = CopyBufferSizeC;
    desc.Usage = D3D11_USAGE_DYNAMIC;
    desc.BindFlags = D3D11_BIND_VERTEX_BUFFER | D3D11_BIND_INDEX_BUFFER;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    desc.MiscFlags = 0;
    desc.StructureByteStride = 0;
    HRESULT hr = BSGraphics::pDevice->CreateBuffer(&desc, nullptr, &pCopyBuffer);
    BSASSERT(756, hr == S_OK, "failed creating copy buffer 0x%8x.", hr);
}

BSD3DResourceCreator::~BSD3DResourceCreator() {
    bRunThread = false;
    RequestAdded.Signal();
    while (bActive)
        BSSleep(16);

    BufferCache.Shutdown();
    ImmutableConstantBufferCache.Shutdown();
    StructuredBufferCache.Shutdown();
    TextureCache.Shutdown();
    DeferredTextureCopyCache.Shutdown();
    for (unsigned int i = 0; i < EVENT_FLAG_COUNT; ++i)
        pEventFlagsA[i].~BSEventFlag();
    ourFree(pEventFlagsA);
    Close();
    delete pBufferAllocator;
}

// Gives the object an event that tells when the request is done.
template <class T>
void BSD3DResourceCreator::AddRequestToObject(T *__restrict apObject) {
    unsigned __int64 eventIndexToUse = CurrentEventFlagIndex.Increment();
    BSEventFlag *pNewEventFlagToWait = &pEventFlagsA[eventIndexToUse % EVENT_FLAG_COUNT];
    pNewEventFlagToWait->Reset();
    apObject->pRequestEventToWait = pNewEventFlagToWait;
    apObject->PendingRequests.Increment();
}

template <class T>
void BSD3DResourceCreator::FinishRequestToObject(T *__restrict apObject) {
    apObject->PendingRequests.Decrement();
}

void BSD3DResourceCreator::EscalatePriorityForResource(const void *apResourcePtr, EscalationResourceId aResourceId) {
    ResourceToEscalatePriority *pResourceToEscalate = EscalatedResourceQueue.AllocObject();
    if (pResourceToEscalate) {
        pResourceToEscalate->ResourceId = aResourceId;
        switch (aResourceId) {
        case Buffer:
            pResourceToEscalate->pBuffer = static_cast<const BSGraphics::Buffer *>(apResourcePtr);
            break;
        case StructuredBuffer:
            pResourceToEscalate->pStructuredBuffer = static_cast<const BSGraphics::StructuredBuffer *>(apResourcePtr);
            break;
        }
        EscalatedResourceQueue.Produce(pResourceToEscalate);
    }
}

BSGraphics::Buffer *BSD3DResourceCreator::AddBufferToCreate(const BufferCreationRequest &arRequest, const void *apSrcData) {
    Request *prequest = GetRequest();
    prequest->RequestId = BufferCreation;
    prequest->BufferCreationRequestToProcess.Setup(arRequest);

    BSGraphics::Buffer *pbuffer = BufferCache.Get();
    pbuffer->uiRefCount = 2;
    const unsigned int dataSize = arRequest.DataSize;
    const unsigned int alignedDataSize = (dataSize + 3) & ~3;
    pbuffer->uiDataSize = alignedDataSize;
    pbuffer->uiMaxDataSize = alignedDataSize;
    if (apSrcData) {
        pbuffer->pData = new char[alignedDataSize];
        BSmemcpy(pbuffer->pData, alignedDataSize, apSrcData, dataSize);
        pbuffer->PendingCopy = true;
    }
    prequest->BufferCreationRequestToProcess.pBufferToProcess = pbuffer;

    AddRequestToObject(pbuffer);
    prequest->pEventToSignal = pbuffer->pRequestEventToWait;
    AddRequestToQueue(prequest);
    return pbuffer;
}

BSGraphics::ImmutableConstantBuffer *BSD3DResourceCreator::AddImmutableConstantBufferToCreate(const BufferCreationRequest &arRequest, const void *apSrcData) {
    BSGraphics::ImmutableConstantBuffer *pbuffer = ImmutableConstantBufferCache.Get();

    Request *prequest = GetRequest();
    prequest->RequestId = ImmutableConstantBufferCreation;
    prequest->BufferCreationRequestToProcess.Setup(arRequest);
    pbuffer->pBuffer = nullptr;
    pbuffer->RefCount = 2;
    BSASSERT(892, apSrcData, "impossible to create an immutable buffer without initial source data");
    pbuffer->pSrcData = new char[arRequest.DataSize];
    BSmemcpy(pbuffer->pSrcData, arRequest.DataSize, apSrcData, arRequest.DataSize);
    prequest->BufferCreationRequestToProcess.pImmutableConstantBufferToProcess = pbuffer;

    AddRequestToObject(pbuffer);
    prequest->pEventToSignal = pbuffer->pRequestEventToWait;
    AddRequestToQueue(prequest);
    return pbuffer;
}

BSGraphics::StructuredBuffer *BSD3DResourceCreator::AddStructuredBufferToCreate(const StructuredBufferCreationRequest &arRequest, const void *apSrcData) {
    Request *prequest = GetRequest();
    prequest->RequestId = StructuredBufferCreation;
    prequest->StructuredBufferCreationRequestToProcess.Setup(arRequest);

    BSGraphics::StructuredBuffer *pbuffer = StructuredBufferCache.Get();
    pbuffer->uiRefCount = 2;
    pbuffer->uiElements = arRequest.ElementCount;
    pbuffer->pBuffer = nullptr;
    pbuffer->pShaderResource = nullptr;
    pbuffer->pUnorderedAccess = nullptr;
    pbuffer->pReadBackBuffer = nullptr;
    if (apSrcData) {
        const unsigned int dataSize = arRequest.ElementSize * arRequest.ElementCount;
        prequest->StructuredBufferCreationRequestToProcess.pSrcData = new char[dataSize];
        BSmemcpy(prequest->StructuredBufferCreationRequestToProcess.pSrcData, dataSize, apSrcData, dataSize);
    } else {
        prequest->StructuredBufferCreationRequestToProcess.pSrcData = nullptr;
    }
    prequest->StructuredBufferCreationRequestToProcess.pBufferToProcess = pbuffer;

    AddRequestToObject(pbuffer);
    prequest->pEventToSignal = pbuffer->pRequestEventToWait;
    AddRequestToQueue(prequest);
    return pbuffer;
}

void BSD3DResourceCreator::AddTextureToCreate(const TextureCreationRequest &arRequest) {
    BSASSERT(952, arRequest.pTexture->uiRefCount > 0, "arRequest.pTexture->uiRefCount > 0");
    Request *prequest = GetRequest();
    prequest->RequestId = TextureCreation;
    prequest->TextureCreationRequestToProcess.Setup(arRequest);
    BSGraphics::gRenderer.IncRef(arRequest.pTexture);

    AddRequestToObject(arRequest.pTexture);
    prequest->pEventToSignal = arRequest.pTexture->pRequestEventToWait;
    AddRequestToQueue(prequest);
}

void BSD3DResourceCreator::AddDeferredTextureCopy(BSGraphics::Texture *apTexture, unsigned int aDegradeLevel, D3D11_SUBRESOURCE_DATA *apSubResourceData) {
    Request *prequest = GetRequest();
    prequest->RequestId = DeferredTextureCopy;

    BSGraphics::DeferredTextureCopyInfo *__restrict pDeferredTextureCopyInfo = DeferredTextureCopyCache.Get();
    BSGraphics::gRenderer.IncRef(apTexture);
    pDeferredTextureCopyInfo->pOriginalTexture = apTexture;
    pDeferredTextureCopyInfo->DegradeLevel = aDegradeLevel;
    pDeferredTextureCopyInfo->pSubResourceData = apSubResourceData;
    pDeferredTextureCopyInfo->pNewTexture2D = nullptr;
    pDeferredTextureCopyInfo->pNewSRView = nullptr;
    prequest->pDeferredTextureCopyInfo = pDeferredTextureCopyInfo;

    AddRequestToObject(apTexture);
    prequest->pEventToSignal = apTexture->pRequestEventToWait;
    AddRequestToQueue(prequest);
}

void BSD3DResourceCreator::AddSRVToCreate(BSGraphics::Buffer *__restrict apBuffer) {
    Request *prequest = GetRequest();
    prequest->RequestId = BufferSRVCreation;
    prequest->pBufferToProcess = apBuffer;

    AddRequestToObject(apBuffer);
    prequest->pEventToSignal = apBuffer->pRequestEventToWait;
    AddRequestToQueue(prequest);
}

void BSD3DResourceCreator::AddUAVToCreate(BSGraphics::Buffer *__restrict apBuffer) {
    Request *prequest = GetRequest();
    prequest->RequestId = BufferUAVCreation;
    prequest->pBufferToProcess = apBuffer;

    AddRequestToObject(apBuffer);
    prequest->pEventToSignal = apBuffer->pRequestEventToWait;
    AddRequestToQueue(prequest);
}

void BSD3DResourceCreator::AddSRVToCreate(BSGraphics::Texture *__restrict apTexture) {
    BSGraphics::gRenderer.IncRef(apTexture);
    Request *prequest = GetRequest();
    prequest->RequestId = TextureSRVCreation;
    prequest->pTextureToProcess = apTexture;

    AddRequestToObject(apTexture);
    prequest->pEventToSignal = apTexture->pRequestEventToWait;
    AddRequestToQueue(prequest);
}

void BSD3DResourceCreator::AddUAVToCreate(BSGraphics::Texture *__restrict apTexture) {
    BSGraphics::gRenderer.IncRef(apTexture);
    Request *prequest = GetRequest();
    prequest->RequestId = TextureUAVCreation;
    prequest->pTextureToProcess = apTexture;

    AddRequestToObject(apTexture);
    prequest->pEventToSignal = apTexture->pRequestEventToWait;
    AddRequestToQueue(prequest);
}

void BSD3DResourceCreator::AddBufferToRelease(BSGraphics::Buffer *__restrict apBuffer) {
    if (BSGetCurrentThreadID() != GetThreadID()) {
        Request *prequest = GetRequest();
        prequest->RequestId = BufferRelease;
        prequest->pEventToSignal = nullptr;
        prequest->pBufferToProcess = apBuffer;
        AddRequestToQueue(prequest);
    } else {
        ReleaseBufferRequested(apBuffer);
    }
}

void BSD3DResourceCreator::AddImmutableConstantBufferToRelease(BSGraphics::ImmutableConstantBuffer *__restrict apBuffer) {
    if (BSGetCurrentThreadID() != GetThreadID()) {
        Request *prequest = GetRequest();
        prequest->RequestId = ImmutableConstantBufferRelease;
        prequest->pEventToSignal = nullptr;
        prequest->pImmutableConstantBufferToProcess = apBuffer;
        AddRequestToQueue(prequest);
    } else {
        ReleaseImmutableConstantBufferRequested(apBuffer);
    }
}

void BSD3DResourceCreator::AddStructuredBufferToRelease(BSGraphics::StructuredBuffer *__restrict apBuffer) {
    if (BSGetCurrentThreadID() != GetThreadID()) {
        Request *prequest = GetRequest();
        prequest->RequestId = StructuredBufferRelease;
        prequest->pEventToSignal = nullptr;
        prequest->pStructuredBufferToProcess = apBuffer;
        AddRequestToQueue(prequest);
    } else {
        ReleaseStructuredBufferRequested(apBuffer);
    }
}

void BSD3DResourceCreator::AddTextureToRelease(BSGraphics::Texture *__restrict apTexture) {
    if (BSGetCurrentThreadID() != GetThreadID()) {
        Request *prequest = GetRequest();
        prequest->RequestId = TextureRelease;
        prequest->pEventToSignal = nullptr;
        prequest->pTextureToProcess = apTexture;
        AddRequestToQueue(prequest);
    } else {
        ReleaseTextureRequested(apTexture);
    }
}

void BSD3DResourceCreator::AddDeferredTextureCopyToRelease(BSGraphics::DeferredTextureCopyInfo *__restrict apDeferredTextureCopyInfo) {
    Request *prequest = GetRequest();
    prequest->RequestId = DeferredTextureCopyRelease;
    prequest->pEventToSignal = nullptr;
    prequest->pDeferredTextureCopyInfo = apDeferredTextureCopyInfo;
    AddRequestToQueue(prequest);
}

void BSD3DResourceCreator::AddSRVToRelease(BSGraphics::Buffer *__restrict apBuffer) {
    Request *prequest = GetRequest();
    prequest->RequestId = BufferSRVRelease;
    prequest->pEventToSignal = nullptr;
    prequest->pBufferToProcess = apBuffer;
    AddRequestToQueue(prequest);
}

void BSD3DResourceCreator::AddUAVToRelease(BSGraphics::Buffer *__restrict apBuffer) {
    Request *prequest = GetRequest();
    prequest->RequestId = BufferUAVRelease;
    prequest->pEventToSignal = nullptr;
    prequest->pBufferToProcess = apBuffer;
    AddRequestToQueue(prequest);
}

void BSD3DResourceCreator::AddSRVToRelease(BSGraphics::Texture *__restrict apTexture) {
    Request *prequest = GetRequest();
    prequest->RequestId = TextureSRVRelease;
    prequest->pEventToSignal = nullptr;
    prequest->pTextureToProcess = apTexture;
    BSGraphics::gRenderer.IncRef(apTexture);
    AddRequestToQueue(prequest);
}

void BSD3DResourceCreator::AddUAVToRelease(BSGraphics::Texture *__restrict apTexture) {
    Request *prequest = GetRequest();
    prequest->RequestId = TextureUAVRelease;
    prequest->pEventToSignal = nullptr;
    prequest->pTextureToProcess = apTexture;
    BSGraphics::gRenderer.IncRef(apTexture);
    AddRequestToQueue(prequest);
}

// Puts the requests for a resource before the others.
void EscalateRequest(BSD3DResourceCreator::ResourceToEscalatePriority *apResourceToEscalate, DeferredRequestQueue &apDeferredRequestQueue) {
    BSD3DResourceCreator::Request *prequest = apDeferredRequestQueue.pdeferredRequestHead;
    BSD3DResourceCreator::Request *pdeferredRequestHead = prequest;
    BSD3DResourceCreator::Request *ppreviousRequest = nullptr;
    BSD3DResourceCreator::Request *pnewDeferredRequestHead = nullptr;
    BSD3DResourceCreator::Request *pnewDeferredRequestTail = nullptr;

    while (prequest) {
        bool bescalate = false;
        switch (apResourceToEscalate->ResourceId) {
        case BSD3DResourceCreator::Buffer:
            if ((prequest->RequestId == BSD3DResourceCreator::BufferCreation || prequest->RequestId == BSD3DResourceCreator::BufferSRVCreation ||
                 prequest->RequestId == BSD3DResourceCreator::BufferUAVCreation) &&
                prequest->pBufferToProcess == apResourceToEscalate->pBuffer)
                bescalate = true;
            break;
        case BSD3DResourceCreator::StructuredBuffer:
            if (prequest->RequestId == BSD3DResourceCreator::StructuredBufferCreation && prequest->pStructuredBufferToProcess == apResourceToEscalate->pStructuredBuffer)
                bescalate = true;
            break;
        }

        if (bescalate) {
            if (prequest == pdeferredRequestHead)
                pdeferredRequestHead = prequest->pNext;
            if (ppreviousRequest)
                ppreviousRequest->pNext = prequest->pNext;
            if (pnewDeferredRequestTail)
                pnewDeferredRequestTail->pNext = prequest;
            else
                pnewDeferredRequestHead = prequest;
            pnewDeferredRequestTail = prequest;
        } else {
            ppreviousRequest = prequest;
        }
        prequest = prequest->pNext;
    }

    if (pnewDeferredRequestHead) {
        pnewDeferredRequestTail->pNext = pdeferredRequestHead;
        apDeferredRequestQueue.pdeferredRequestHead = pnewDeferredRequestHead;
        if (ppreviousRequest) {
            while (ppreviousRequest->pNext)
                ppreviousRequest = ppreviousRequest->pNext;
            apDeferredRequestQueue.ppdeferredRequestTail = &ppreviousRequest->pNext;
        } else {
            while (pnewDeferredRequestTail->pNext)
                pnewDeferredRequestTail = pnewDeferredRequestTail->pNext;
            apDeferredRequestQueue.ppdeferredRequestTail = &pnewDeferredRequestTail->pNext;
        }
    }
}

void BSD3DResourceCreator::ConsumeRequestQueue(DeferredRequestQueue &apDeferredRequestQueue) {
    for (Request *prequest = ResourceRequestQueue.Consume(); prequest; prequest = ResourceRequestQueue.Consume()) {
        switch (prequest->RequestId) {
        case BufferCreation:
        case StructuredBufferCreation:
        case TextureCreation:
        case DeferredTextureCopy:
        case BufferSRVCreation:
        case BufferUAVCreation:
        case TextureSRVCreation:
        case TextureUAVCreation:
            // Later, in the order of their priority.
            *apDeferredRequestQueue.ppdeferredRequestTail = prequest;
            apDeferredRequestQueue.ppdeferredRequestTail = &prequest->pNext;
            prequest->pNext = nullptr;
            continue;
        case ImmutableConstantBufferCreation:
            CreateImmutableConstantBufferRequested(prequest->BufferCreationRequestToProcess);
            break;
        case BufferRelease:
            ReleaseBufferRequested(prequest->pBufferToProcess);
            break;
        case ImmutableConstantBufferRelease:
            ReleaseImmutableConstantBufferRequested(prequest->pImmutableConstantBufferToProcess);
            break;
        case StructuredBufferRelease:
            ReleaseStructuredBufferRequested(prequest->pStructuredBufferToProcess);
            break;
        case TextureRelease:
            ReleaseTextureRequested(prequest->pTextureToProcess);
            break;
        case DeferredTextureCopyRelease:
            ReleaseDeferredTextureCopy(prequest->pDeferredTextureCopyInfo);
            break;
        case BufferSRVRelease:
            ReleaseSRVRequested(prequest->pBufferToProcess);
            break;
        case BufferUAVRelease:
            ReleaseUAVRequested(prequest->pBufferToProcess);
            break;
        case TextureSRVRelease:
            ReleaseSRVRequested(prequest->pTextureToProcess);
            break;
        case TextureUAVRelease:
            ReleaseUAVRequested(prequest->pTextureToProcess);
            break;
        default:
            BSASSERT(1384, false, "Unknown request");
            break;
        }

        if (prequest->pEventToSignal)
            prequest->pEventToSignal->Signal();
        ResourceRequestQueue.FreeObject(prequest);
        RequestAvailable.Signal();
    }
}

unsigned int BSD3DResourceCreator::ThreadProc() {
    while (bRunThread) {
        RequestAdded.Wait();
        pDeviceProxy.SetDevice();

        DeferredRequestQueue pdeferredRequestQueue;
        pdeferredRequestQueue.pdeferredRequestHead = nullptr;
        pdeferredRequestQueue.ppdeferredRequestTail = &pdeferredRequestQueue.pdeferredRequestHead;
        ConsumeRequestQueue(pdeferredRequestQueue);

        while (pdeferredRequestQueue.pdeferredRequestHead) {
            ResourceToEscalatePriority *pResourceToEscalate = EscalatedResourceQueue.Consume();
            if (pResourceToEscalate) {
                // The requests for it may have come in the meantime.
                ConsumeRequestQueue(pdeferredRequestQueue);
                EscalateRequest(pResourceToEscalate, pdeferredRequestQueue);
                EscalatedResourceQueue.FreeObject(pResourceToEscalate);
            }

            Request *prequest = pdeferredRequestQueue.pdeferredRequestHead;
            pdeferredRequestQueue.pdeferredRequestHead = prequest->pNext;
            switch (prequest->RequestId) {
            case BufferCreation:
                CreateBufferRequested(prequest->BufferCreationRequestToProcess);
                break;
            case TextureCreation:
                CreateTextureRequested(prequest->TextureCreationRequestToProcess);
                break;
            case StructuredBufferCreation:
                CreateStructuredBufferRequested(prequest->StructuredBufferCreationRequestToProcess);
                break;
            case DeferredTextureCopy:
                CreateDeferredTextureCopyRequested(prequest->pDeferredTextureCopyInfo);
                break;
            case BufferSRVCreation:
                CreateSRVRequested(prequest->pBufferToProcess);
                break;
            case BufferUAVCreation:
                CreateUAVRequested(prequest->pBufferToProcess);
                break;
            case TextureSRVCreation:
                CreateSRVRequested(prequest->pTextureToProcess);
                break;
            case TextureUAVCreation:
                CreateUAVRequested(prequest->pTextureToProcess);
                break;
            default:
                BSASSERT(1463, false, "Unknown request");
                break;
            }

            if (prequest->pEventToSignal)
                prequest->pEventToSignal->Signal();
            ResourceRequestQueue.FreeObject(prequest);
            RequestAvailable.Signal();
        }
    }
    bActive = false;
    return 0;
}

BSD3DResourceCreator::Request *BSD3DResourceCreator::GetRequest() {
    RequestAvailable.Wait();
    Request *presult = ResourceRequestQueue.AllocObject();
    BSASSERT(1484, presult, "presult");
    return presult;
}

void BSD3DResourceCreator::AddRequestToQueue(Request *apRequest) {
    ResourceRequestQueue.Produce(apRequest);
    RequestAdded.Signal();
}

void BSD3DResourceCreator::CreateBufferRequested(BufferCreationRequest &arRequestData) {
    BSGraphics::Buffer *pbuffer = arRequestData.pBufferToProcess;
    // Nothing to do if nobody but the request has it.
    if (pbuffer->uiRefCount > 1) {
        if (arRequestData.TypeToCreate == DynamicVertexBuffer || arRequestData.bBypassHeap || !pBufferAllocator->AllocateFor(pbuffer)) {
            D3D11_BUFFER_DESC bufferdesc;
            BSmemset(&bufferdesc, 0, sizeof(bufferdesc));
            bufferdesc.ByteWidth = pbuffer->uiMaxDataSize;
            switch (arRequestData.TypeToCreate) {
            case IndexBuffer:
                bufferdesc.Usage = D3D11_USAGE_DEFAULT;
                bufferdesc.BindFlags = D3D11_BIND_INDEX_BUFFER | D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS;
                bufferdesc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS;
                break;
            case VertexBuffer:
                bufferdesc.Usage = D3D11_USAGE_DEFAULT;
                bufferdesc.BindFlags = D3D11_BIND_VERTEX_BUFFER | D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS;
                bufferdesc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS;
                break;
            case ByteBuffer:
                bufferdesc.Usage = D3D11_USAGE_DEFAULT;
                bufferdesc.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS;
                bufferdesc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS;
                break;
            case DynamicVertexBuffer:
                bufferdesc.Usage = D3D11_USAGE_DYNAMIC;
                bufferdesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
                bufferdesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
                break;
            default:
                BSASSERT(1538, false, "false");
                break;
            }
            HRESULT hr = pDeviceProxy->CreateBuffer(&bufferdesc, nullptr, &pbuffer->pBuffer);
            BSASSERT(1543, hr == S_OK, "failed creating vertex buffer.");
        }

        if (pbuffer->pData) {
            // The main thread copies the data.
            BSAtomicIncrement(pbuffer->uiRefCount);
            BSAutoLock<BSNonReentrantSpinLock> l(IssueCopyLock);
            *ppIssueCopyTail = pbuffer;
            ppIssueCopyTail = &pbuffer->pNext;
            pbuffer->pNext = nullptr;
        }
    }
    FinishRequestToObject(pbuffer);

    switch (arRequestData.TypeToCreate) {
    case IndexBuffer:
        BSGraphics::gRenderer.DecRef(static_cast<BSGraphics::IndexBuffer *>(pbuffer));
        break;
    case VertexBuffer:
    case DynamicVertexBuffer:
        BSGraphics::gRenderer.DecRef(static_cast<BSGraphics::VertexBuffer *>(pbuffer));
        break;
    case ByteBuffer:
        BSGraphics::gRenderer.DecRef(static_cast<BSGraphics::ByteBuffer *>(pbuffer));
        break;
    }
}

void BSD3DResourceCreator::CreateImmutableConstantBufferRequested(BufferCreationRequest &arRequestData) {
    BSGraphics::ImmutableConstantBuffer *__restrict pbuffer = arRequestData.pImmutableConstantBufferToProcess;
    if (pbuffer->RefCount > 1) {
        D3D11_BUFFER_DESC desc;
        D3D11_SUBRESOURCE_DATA srd;
        desc.Usage = D3D11_USAGE_IMMUTABLE;
        desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        desc.CPUAccessFlags = 0;
        desc.MiscFlags = 0;
        desc.StructureByteStride = 0;
        desc.ByteWidth = arRequestData.DataSize;
        srd.pSysMem = pbuffer->pSrcData;
        srd.SysMemPitch = arRequestData.DataSize;
        HRESULT hr = pDeviceProxy->CreateBuffer(&desc, &srd, &pbuffer->pBuffer);
        BSASSERT(1603, hr == S_OK, "failed creating immutable constant buffer.");
    }
    delete[] static_cast<char *>(pbuffer->pSrcData);
    pbuffer->pSrcData = nullptr;
    FinishRequestToObject(pbuffer);
    if (BSAtomicDecrement(pbuffer->RefCount) == 0)
        ReleaseImmutableConstantBufferRequested(pbuffer);
}

void BSD3DResourceCreator::CreateStructuredBufferRequested(StructuredBufferCreationRequest &arRequestData) {
    BSGraphics::StructuredBuffer *pbuffer = arRequestData.pBufferToProcess;
    if (pbuffer->uiRefCount > 1) {
        CD3D11_BUFFER_DESC desc(arRequestData.ElementSize * arRequestData.ElementCount, D3D11_BIND_SHADER_RESOURCE | (arRequestData.CreateUAV ? D3D11_BIND_UNORDERED_ACCESS : 0),
                                arRequestData.Dynamic ? D3D11_USAGE_DYNAMIC : D3D11_USAGE_DEFAULT, arRequestData.Dynamic ? D3D11_CPU_ACCESS_WRITE : 0,
                                D3D11_RESOURCE_MISC_BUFFER_STRUCTURED, arRequestData.ElementSize);
        D3D11_SUBRESOURCE_DATA srd;
        srd.pSysMem = arRequestData.pSrcData;
        pDeviceProxy->CreateBuffer(&desc, arRequestData.pSrcData ? &srd : nullptr, &pbuffer->pBuffer);
        if (arRequestData.CreateUAV)
            pDeviceProxy->CreateUnorderedAccessView(pbuffer->pBuffer, nullptr, &pbuffer->pUnorderedAccess);
        pDeviceProxy->CreateShaderResourceView(pbuffer->pBuffer, nullptr, &pbuffer->pShaderResource);
        if (arRequestData.CPUReadback) {
            CD3D11_BUFFER_DESC readbackdesc(arRequestData.ElementSize * arRequestData.ElementCount, 0, D3D11_USAGE_STAGING, D3D11_CPU_ACCESS_READ | D3D11_CPU_ACCESS_WRITE,
                                            D3D11_RESOURCE_MISC_BUFFER_STRUCTURED, arRequestData.ElementSize);
            pDeviceProxy->CreateBuffer(&readbackdesc, nullptr, &pbuffer->pReadBackBuffer);
        }
    }
    delete[] static_cast<char *>(arRequestData.pSrcData);
    FinishRequestToObject(pbuffer);
    BSGraphics::gRenderer.DecRef(pbuffer);
}

void BSD3DResourceCreator::CreateTextureRequested(TextureCreationRequest &arRequestData) {
    BSGraphics::Texture *pTexture = arRequestData.pTexture;
    if (pTexture->uiRefCount > 1) {
        pDeviceProxy->CreateTexture2D(arRequestData.pDesc, arRequestData.pSubResourceData, &pTexture->pTexture2D);
        BSGraphics::RegisterD3DTexture(pTexture->pTexture2D);
    }
    FinishRequestToObject(pTexture);
    BSGraphics::gRenderer.DecRef(pTexture);
}

void BSD3DResourceCreator::CreateDeferredTextureCopyRequested(BSGraphics::DeferredTextureCopyInfo *__restrict apDeferredTextureCopyInfo) {
    if (apDeferredTextureCopyInfo->pOriginalTexture->uiRefCount > 1) {
        D3D11_TEXTURE2D_DESC desc;
        desc.Width = apDeferredTextureCopyInfo->pOriginalTexture->Header.uiWidth >> static_cast<unsigned short>(apDeferredTextureCopyInfo->DegradeLevel);
        desc.Height = apDeferredTextureCopyInfo->pOriginalTexture->Header.uiHeight >> static_cast<unsigned short>(apDeferredTextureCopyInfo->DegradeLevel);
        desc.MipLevels = apDeferredTextureCopyInfo->pOriginalTexture->Header.uiMipCount - apDeferredTextureCopyInfo->DegradeLevel;
        desc.ArraySize = 1;
        desc.Format = static_cast<DXGI_FORMAT>(apDeferredTextureCopyInfo->pOriginalTexture->Header.uiFormat);
        desc.SampleDesc.Count = 1;
        desc.SampleDesc.Quality = 0;
        desc.Usage = D3D11_USAGE_DEFAULT;
        desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        desc.CPUAccessFlags = 0;
        desc.MiscFlags = 0;
        HRESULT hr = pDeviceProxy->CreateTexture2D(&desc, apDeferredTextureCopyInfo->pSubResourceData, &apDeferredTextureCopyInfo->pNewTexture2D);
        BSASSERT(1693, hr == S_OK, "failed creating texture.");
        apDeferredTextureCopyInfo->pSubResourceData = nullptr;
        BSGraphics::RegisterD3DTexture(apDeferredTextureCopyInfo->pNewTexture2D);

        D3D11_SHADER_RESOURCE_VIEW_DESC SRVDesc;
        memset(&SRVDesc, 0, sizeof(SRVDesc));
        SRVDesc.Format = static_cast<DXGI_FORMAT>(apDeferredTextureCopyInfo->pOriginalTexture->Header.uiFormat);
        SRVDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
        SRVDesc.Texture2D.MipLevels = apDeferredTextureCopyInfo->pOriginalTexture->Header.uiMipCount - apDeferredTextureCopyInfo->DegradeLevel;
        hr = pDeviceProxy->CreateShaderResourceView(apDeferredTextureCopyInfo->pNewTexture2D, &SRVDesc, &apDeferredTextureCopyInfo->pNewSRView);
        BSASSERT(1703, hr == S_OK, "failed creating shader resource.");

        // The main thread copies what the old texture has.
        DeferredTextureCopyQueue.Add(apDeferredTextureCopyInfo);
        FinishRequestToObject(apDeferredTextureCopyInfo->pOriginalTexture);
    } else {
        ReleaseDeferredTextureCopy(apDeferredTextureCopyInfo);
    }
}

void BSD3DResourceCreator::CreateSRVRequested(BSGraphics::Buffer *__restrict apBuffer) {
    BSASSERT(1722, !apBuffer->SRAcquire || apBuffer->pShaderResource, "SRV exists but nobody asked for it");
    apBuffer->SRAcquire.Increment();
    if (!apBuffer->pShaderResource) {
        D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc;
        BSmemset(&srvDesc, 0, sizeof(srvDesc));
        srvDesc.ViewDimension = D3D11_SRV_DIMENSION_BUFFEREX;
        srvDesc.Format = DXGI_FORMAT_R32_TYPELESS;
        srvDesc.BufferEx.FirstElement = apBuffer->DataOffset / 4;
        srvDesc.BufferEx.NumElements = apBuffer->uiMaxDataSize / 4;
        srvDesc.BufferEx.Flags = D3D11_BUFFEREX_SRV_FLAG_RAW;
        HRESULT hr = pDeviceProxy->CreateShaderResourceView(apBuffer->pBuffer, &srvDesc, &apBuffer->pShaderResource);
        BSASSERT(1735, hr == S_OK, "failed creating shader resource.");
    }
    FinishRequestToObject(apBuffer);
}

void BSD3DResourceCreator::CreateUAVRequested(BSGraphics::Buffer *__restrict apBuffer) {
    BSASSERT(1748, !apBuffer->UAVAcquire || apBuffer->pUnorderedAccess, "UAV exists but nobody asked for it");
    apBuffer->UAVAcquire.Increment();
    if (!apBuffer->pUnorderedAccess) {
        D3D11_UNORDERED_ACCESS_VIEW_DESC desc;
        BSmemset(&desc, 0, sizeof(desc));
        desc.ViewDimension = D3D11_UAV_DIMENSION_BUFFER;
        desc.Format = DXGI_FORMAT_R32_TYPELESS;
        desc.Buffer.FirstElement = apBuffer->DataOffset / 4;
        desc.Buffer.NumElements = apBuffer->uiMaxDataSize / 4;
        desc.Buffer.Flags = D3D11_BUFFER_UAV_FLAG_RAW;
        HRESULT hr = pDeviceProxy->CreateUnorderedAccessView(apBuffer->pBuffer, &desc, &apBuffer->pUnorderedAccess);
        BSASSERT(1761, hr == S_OK, "failed creating unordered access view.");
    }
    FinishRequestToObject(apBuffer);
}

void BSD3DResourceCreator::CreateSRVRequested(BSGraphics::Texture *__restrict apTexture) {
    if (!apTexture->pSRView && apTexture->uiRefCount > 1) {
        D3D11_SHADER_RESOURCE_VIEW_DESC SRVDesc;
        memset(&SRVDesc, 0, sizeof(SRVDesc));
        SRVDesc.Format = static_cast<DXGI_FORMAT>(apTexture->Header.uiFormat);
        SRVDesc.ViewDimension = (apTexture->Header.uiFlags & 1) ? D3D11_SRV_DIMENSION_TEXTURECUBE : D3D11_SRV_DIMENSION_TEXTURE2D;
        SRVDesc.Texture2D.MipLevels = apTexture->Header.uiMipCount - apTexture->uiDegradeLevel;
        HRESULT hr = pDeviceProxy->CreateShaderResourceView(apTexture->pTexture2D, &SRVDesc, &apTexture->pSRView);
        BSASSERT(1782, hr == S_OK, "failed creating shader resource.");
    }
    FinishRequestToObject(apTexture);
    BSGraphics::gRenderer.DecRef(apTexture);
}

void BSD3DResourceCreator::CreateUAVRequested(BSGraphics::Texture *__restrict apTexture) {
    if (!apTexture->pUAView && apTexture->uiRefCount > 1) {
        HRESULT hr = pDeviceProxy->CreateUnorderedAccessView(apTexture->pTexture2D, nullptr, &apTexture->pUAView);
        BSASSERT(1797, hr == S_OK, "failed creating unordered access view.");
    }
    FinishRequestToObject(apTexture);
    BSGraphics::gRenderer.DecRef(apTexture);
}

void BSD3DResourceCreator::ReleaseBufferRequested(BSGraphics::Buffer *__restrict apBuffer) {
    if (apBuffer->pShaderResource) {
        WaitPresentBarrier();
        apBuffer->pShaderResource->Release();
        apBuffer->pShaderResource = nullptr;
    }
    if (apBuffer->pUnorderedAccess) {
        WaitPresentBarrier();
        apBuffer->pUnorderedAccess->Release();
        apBuffer->pUnorderedAccess = nullptr;
    }
    if (apBuffer->pData) {
        delete[] static_cast<char *>(apBuffer->pData);
        apBuffer->pData = nullptr;
    }
    if (apBuffer->HeapAllocated) {
        pBufferAllocator->DeallocateFor(apBuffer);
    } else if (apBuffer->pBuffer) {
        WaitPresentBarrier();
        apBuffer->pBuffer->Release();
        apBuffer->pBuffer = nullptr;
    }
    BufferCache.Free(apBuffer);
}

void BSD3DResourceCreator::ReleaseImmutableConstantBufferRequested(BSGraphics::ImmutableConstantBuffer *__restrict apBuffer) {
    BSASSERT(1847, apBuffer->PendingRequests.Get() == 0, "apBuffer->PendingRequests.Get() == 0");
    if (apBuffer->pBuffer) {
        WaitPresentBarrier();
        apBuffer->pBuffer->Release();
        apBuffer->pBuffer = nullptr;
    }
    ImmutableConstantBufferCache.Free(apBuffer);
}

void BSD3DResourceCreator::ReleaseStructuredBufferRequested(BSGraphics::StructuredBuffer *__restrict apBuffer) {
    if (apBuffer->pShaderResource) {
        WaitPresentBarrier();
        apBuffer->pShaderResource->Release();
        apBuffer->pShaderResource = nullptr;
    }
    if (apBuffer->pUnorderedAccess) {
        WaitPresentBarrier();
        apBuffer->pUnorderedAccess->Release();
        apBuffer->pUnorderedAccess = nullptr;
    }
    if (apBuffer->pReadBackBuffer) {
        WaitPresentBarrier();
        apBuffer->pReadBackBuffer->Release();
        apBuffer->pReadBackBuffer = nullptr;
    }
    if (apBuffer->pBuffer) {
        WaitPresentBarrier();
        apBuffer->pBuffer->Release();
        apBuffer->pBuffer = nullptr;
    }
    StructuredBufferCache.Free(apBuffer);
}

void BSD3DResourceCreator::ReleaseTextureRequested(BSGraphics::Texture *__restrict apTexture) {
    if (apTexture->Header.uiHeight && apTexture->pTexture2D)
        BSGraphics::UnregisterD3DTexture(apTexture->pTexture2D);
    if (apTexture->pSRView) {
        WaitPresentBarrier();
        apTexture->pSRView->Release();
        apTexture->pSRView = nullptr;
    }
    if (apTexture->pUAView) {
        WaitPresentBarrier();
        apTexture->pUAView->Release();
        apTexture->pUAView = nullptr;
    }
    if (apTexture->pTexture2D) {
        WaitPresentBarrier();
        apTexture->pTexture2D->Release();
        apTexture->pTexture2D = nullptr;
    }
    if (apTexture->pStreamData)
        BSGraphics::gRenderer.DecRef(apTexture->pStreamData);
    TextureCache.Free(apTexture);
}

void BSD3DResourceCreator::ReleaseDeferredTextureCopy(BSGraphics::DeferredTextureCopyInfo *__restrict apDeferredTextureCopyInfo) {
    if (apDeferredTextureCopyInfo->pNewSRView) {
        WaitPresentBarrier();
        apDeferredTextureCopyInfo->pNewSRView->Release();
        apDeferredTextureCopyInfo->pNewSRView = nullptr;
    }
    if (apDeferredTextureCopyInfo->pNewTexture2D) {
        BSGraphics::UnregisterD3DTexture(apDeferredTextureCopyInfo->pNewTexture2D);
        WaitPresentBarrier();
        apDeferredTextureCopyInfo->pNewTexture2D->Release();
        apDeferredTextureCopyInfo->pNewTexture2D = nullptr;
    }
    BSGraphics::gRenderer.DecRef(apDeferredTextureCopyInfo->pOriginalTexture);
    DeferredTextureCopyCache.Free(apDeferredTextureCopyInfo);
}

void BSD3DResourceCreator::ReleaseSRVRequested(BSGraphics::Buffer *__restrict apBuffer) {
    BSASSERT(1952, apBuffer->pShaderResource, "Trying to release an SRV that was never acquired");
    if (apBuffer->SRAcquire.Decrement() == 0) {
        WaitPresentBarrier();
        apBuffer->pShaderResource->Release();
        apBuffer->pShaderResource = nullptr;
    }
}

void BSD3DResourceCreator::ReleaseUAVRequested(BSGraphics::Buffer *__restrict apBuffer) {
    BSASSERT(1967, apBuffer->pUnorderedAccess, "Trying to release an UAV that was never acquired");
    if (apBuffer->UAVAcquire.Decrement() == 0) {
        WaitPresentBarrier();
        apBuffer->pUnorderedAccess->Release();
        apBuffer->pUnorderedAccess = nullptr;
    }
}

void BSD3DResourceCreator::ReleaseSRVRequested(BSGraphics::Texture *__restrict apTexture) {
    BSASSERT(1981, apTexture->pSRView, "Trying to release a SRV that was never created");
    WaitPresentBarrier();
    apTexture->pSRView->Release();
    apTexture->pSRView = nullptr;
}

void BSD3DResourceCreator::ReleaseUAVRequested(BSGraphics::Texture *__restrict apTexture) {
    BSASSERT(1993, apTexture->pUAView, "Trying to release an UAV that was never created");
    WaitPresentBarrier();
    apTexture->pUAView->Release();
    apTexture->pUAView = nullptr;
}

// Copies the data of the buffers: several at a time go into the buffer for the copies.
void BSD3DResourceCreator::FlushCommands(BSGraphics::Buffer *apHead, ID3D11DeviceContext *apContext) {
    if (!apHead)
        return;

    const BSGraphics::Buffer *pmapCurr = apHead;
    BSGraphics::Buffer *__restrict pcopyCurr = apHead;
    D3D11_BOX box;
    box.top = 0;
    box.front = 0;
    box.bottom = 1;
    box.back = 1;

    while (pcopyCurr) {
        unsigned int next = CopyBufferPos + pmapCurr->uiDataSize;
        if (next >= CopyBufferSizeC) {
            next = pmapCurr->uiDataSize;
            CopyBufferPos = 0;
        }
        unsigned int copyCurr = CopyBufferPos;
        D3D11_MAPPED_SUBRESOURCE mappedData;
        apContext->Map(pCopyBuffer, 0, copyCurr ? D3D11_MAP_WRITE_NO_OVERWRITE : D3D11_MAP_WRITE_DISCARD, 0, &mappedData);
        do {
            BSASSERT(2035, pmapCurr->uiDataSize < CopyBufferSizeC, "pmapCurr->uiDataSize < CopyBufferSizeC");
            BSmemcpy(static_cast<char *>(mappedData.pData) + CopyBufferPos, pmapCurr->uiDataSize, pmapCurr->pData, pmapCurr->uiDataSize);
            CopyBufferPos = next;
            pmapCurr = pmapCurr->pNext;
        } while (pmapCurr && (next += pmapCurr->uiDataSize) < CopyBufferSizeC);
        apContext->Unmap(pCopyBuffer, 0);

        while (pcopyCurr != pmapCurr) {
            BSGraphics::Buffer *pnext = pcopyCurr->pNext;
            pcopyCurr->pNext = nullptr;
            box.left = copyCurr;
            copyCurr += pcopyCurr->uiDataSize;
            box.right = copyCurr;
            apContext->CopySubresourceRegion(pcopyCurr->pBuffer, 0, pcopyCurr->DataOffset, 0, 0, pCopyBuffer, 0, &box);
            pcopyCurr->PendingCopy = false;
            if (BSAtomicDecrement(pcopyCurr->uiRefCount) == 0)
                AddBufferToRelease(pcopyCurr);
            pcopyCurr = pnext;
        }
    }
}

void BSD3DResourceCreator::FrameUpdate(ID3D11DeviceContext *apContext) {
    BSGraphics::Buffer *phead;
    {
        BSAutoLock<BSNonReentrantSpinLock> l(IssueCopyLock);
        phead = pIssueCopyHead;
        pIssueCopyHead = nullptr;
        ppIssueCopyTail = &pIssueCopyHead;
    }
    FlushCommands(phead, apContext);
    ProcessDeferredTextureCopies(apContext);
}

void BSD3DResourceCreator::Flush(ID3D11DeviceContext *apContext) {
    if (pIssueCopyHead && IssueCopyLock.TryLock()) {
        BSGraphics::Buffer *phead = pIssueCopyHead;
        pIssueCopyHead = nullptr;
        ppIssueCopyTail = &pIssueCopyHead;
        IssueCopyLock.Unlock();
        FlushCommands(phead, apContext);
    }
}
