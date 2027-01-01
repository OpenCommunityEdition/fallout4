#pragma once
#include <d3d11.h>
#include "bscore/bscoremath.h"
#include "bscore/bseventflags.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bssemaphore.h"
#include "bscore/bsthread.h"
#include "bscore/bstlocklessqueue.h"
#include "bsgraphics/bsgraphicsresourcecache.h"
#include "bsgraphics/win32/bsd3dresourcecreator.local.h"

struct DeferredRequestQueue;
template <class T, class U, class V> class BSTIntrusiveRBTree;
namespace A0xae24bf95 { class AddrAccess; class FreeAccess; }
namespace BSGraphics { class Buffer; class StructuredBuffer; class Texture; struct DeferredTextureCopyInfo; struct ImmutableConstantBuffer; }

class BSD3DResourceCreator : public BSThread {
public:
    enum EscalationResourceId : unsigned int {
        Buffer,
        StructuredBuffer,
    };
    enum RequestType : unsigned int {
        BufferCreation,
        ImmutableConstantBufferCreation,
        StructuredBufferCreation,
        TextureCreation,
        DeferredTextureCopy,
        BufferSRVCreation,
        BufferUAVCreation,
        TextureSRVCreation,
        TextureUAVCreation,
        BufferRelease,
        ImmutableConstantBufferRelease,
        StructuredBufferRelease,
        TextureRelease,
        DeferredTextureCopyRelease,
        BufferSRVRelease,
        BufferUAVRelease,
        TextureSRVRelease,
        TextureUAVRelease,
    };
    enum ResourceType : unsigned int {
        VertexBuffer,
        IndexBuffer,
        ByteBuffer,
        ImmutableConstantBuffer,
        DynamicVertexBuffer,
    };
    struct BufferCreationRequest {
        void Setup(const BSD3DResourceCreator::BufferCreationRequest & arRequest);
        void Setup(BSD3DResourceCreator::ResourceType aTypeToCreate, unsigned int aDataSize);
        union {
            BSGraphics::Buffer * pBufferToProcess;  // 0x0
            BSGraphics::ImmutableConstantBuffer * pImmutableConstantBufferToProcess;  // 0x0
        };
        BSD3DResourceCreator::ResourceType TypeToCreate;  // 0x8
        unsigned int DataSize;  // 0xc
        bool bBypassHeap;  // 0x10
    };
    struct StructuredBufferCreationRequest {
        void Setup(const BSD3DResourceCreator::StructuredBufferCreationRequest & arRequest);
        void Setup(unsigned int aElementSize, unsigned int aElementCount, bool aCreateUAV, bool aCPUReadback, bool aDynamic);
        BSGraphics::StructuredBuffer * pBufferToProcess;  // 0x0
        void * pSrcData;  // 0x8
        unsigned int ElementSize;  // 0x10
        unsigned int ElementCount;  // 0x14
        bool CreateUAV;  // 0x18
        bool CPUReadback;  // 0x19
        bool Dynamic;  // 0x1a
    };
    struct TextureCreationRequest {
        void Setup(const BSD3DResourceCreator::TextureCreationRequest & arRequest);
        void Setup(BSGraphics::Texture * apTexture, D3D11_SUBRESOURCE_DATA * apSubResourceData, D3D11_TEXTURE2D_DESC * apDesc);
        BSGraphics::Texture * pTexture;  // 0x0
        D3D11_SUBRESOURCE_DATA * pSubResourceData;  // 0x8
        D3D11_TEXTURE2D_DESC * pDesc;  // 0x10
    };
    struct Request {
        BSD3DResourceCreator::RequestType RequestId;  // 0x0
        BSEventFlag * pEventToSignal;  // 0x8
        BSD3DResourceCreator::Request * pNext;  // 0x10
        union {
            BSD3DResourceCreator::BufferCreationRequest BufferCreationRequestToProcess;  // 0x18
            BSD3DResourceCreator::TextureCreationRequest TextureCreationRequestToProcess;  // 0x18
            BSGraphics::ImmutableConstantBuffer * pImmutableConstantBufferToProcess;  // 0x18
            BSD3DResourceCreator::StructuredBufferCreationRequest StructuredBufferCreationRequestToProcess;  // 0x18
            BSGraphics::Buffer * pBufferToProcess;  // 0x18
            BSGraphics::StructuredBuffer * pStructuredBufferToProcess;  // 0x18
            BSGraphics::Texture * pTextureToProcess;  // 0x18
            BSGraphics::DeferredTextureCopyInfo * pDeferredTextureCopyInfo;  // 0x18
        };
    };
    class BufferAllocator {
    public:
        class D3DBufferHeap {
        public:
            typedef BSTIntrusiveRBTree<StoreBlock, unsigned int, A0xae24bf95::AddrAccess> AddrTree;
            typedef BSTIntrusiveRBTree<StoreBlock, unsigned int, A0xae24bf95::FreeAccess> FreeTree;
        private:
            `anonymous-namespace'::StoreBlock * NewStoreBlock() const;
            void DeleteStoreBlock(`anonymous-namespace'::StoreBlock * apBlock);
            void InsertActiveStoreBlock(`anonymous-namespace'::StoreBlock * apBlock);
            void DeleteActiveStoreBlock(`anonymous-namespace'::StoreBlock * apBlock);
            void InsertFreeBlock(`anonymous-namespace'::StoreBlock * apBlock);
            void RemoveFreeBlock(`anonymous-namespace'::StoreBlock * apFreeBlock);
            `anonymous-namespace'::StoreBlock * FindAllocatedBlock(unsigned int aAddress) const;
            `anonymous-namespace'::StoreBlock * FindBestBlock(unsigned int aAlignMask, unsigned int aAlignPadMask, unsigned int aSize);
            `anonymous-namespace'::StoreBlock * AllocateBlock(unsigned __int64 aSize, unsigned int aAlignment);
            `anonymous-namespace'::StoreBlock * DeallocateBlock(`anonymous-namespace'::StoreBlock * apStoreBlock);
            D3DBufferHeap(const BSD3DResourceCreator::BufferAllocator::D3DBufferHeap &);
        public:
            D3DBufferHeap();
            ~D3DBufferHeap();
            void Init(`anonymous-namespace'::StoreBlockAlloc * apAllocator);
            void AllocateD3DBuffer();
            bool TryAlloc(BSGraphics::Buffer * apBuffer);
            bool TryFree(BSGraphics::Buffer * apBuffer);
        private:
            BSD3DResourceCreator::BufferAllocator::D3DBufferHeap & operator=(const BSD3DResourceCreator::BufferAllocator::D3DBufferHeap &);
            static const unsigned int SmallBlockMinSizeC;
            static const unsigned int SmallBlockMaxSizeC;
            static const unsigned int SmallBlockMinAlignShiftC;
            static const unsigned int SmallBlockMinAlignC;
            static const unsigned int SmallBlockListTotalC;
            static const unsigned int SmallBlockPageSizeC;
            `anonymous-namespace'::StoreBlock * pSmallBlockA[16];  // 0x0
            unsigned int SmallBlockFreeeCountA[16];  // 0x80
            unsigned int SmallBlockMaxFreeCountA[16];  // 0xc0
            `anonymous-namespace'::StoreBlockAlloc * pStoreBlockAllocator;  // 0x100
            `anonymous-namespace'::StoreBlock * pFreeList;  // 0x108
            `anonymous-namespace'::StoreBlock * pActiveList;  // 0x110
            `anonymous-namespace'::StoreBlock * pLastBlock;  // 0x118
            ID3D11Buffer * pBuffer;  // 0x120
            unsigned int TotalFree;  // 0x128
            unsigned int TotalAllocated;  // 0x12c
        };
        BufferAllocator();
        ~BufferAllocator();
        bool AllocateFor(BSGraphics::Buffer * apBuffer);
        void DeallocateFor(BSGraphics::Buffer * apBuffer);
    private:
        static const unsigned int MaxHeapC;
        BSD3DResourceCreator::BufferAllocator::D3DBufferHeap HeapA[8];  // 0x0
        `anonymous-namespace'::StoreBlockAlloc StoreBlockAllocator;  // 0x980
        unsigned int CurrAllocHeap;  // 0x9c0
        unsigned int HeapsInUse;  // 0x9c4
    };
    struct ResourceToEscalatePriority {
        BSD3DResourceCreator::EscalationResourceId ResourceId;  // 0x0
        union {
            const BSGraphics::Buffer * pBuffer;  // 0x8
            const BSGraphics::StructuredBuffer * pStructuredBuffer;  // 0x8
        };
    };
    BSD3DResourceCreator();
    virtual ~BSD3DResourceCreator();
    void EscalatePriorityForResource(const void * apResourcePtr, BSD3DResourceCreator::EscalationResourceId aResourceId);
    BSGraphics::Buffer * AddBufferToCreate(const BSD3DResourceCreator::BufferCreationRequest & arRequest, const void * apSrcData);
    BSGraphics::ImmutableConstantBuffer * AddImmutableConstantBufferToCreate(const BSD3DResourceCreator::BufferCreationRequest & arRequest, const void * apSrcData);
    BSGraphics::StructuredBuffer * AddStructuredBufferToCreate(const BSD3DResourceCreator::StructuredBufferCreationRequest & arRequest, const void * apSrcData);
    void AddTextureToCreate(const BSD3DResourceCreator::TextureCreationRequest & arRequest);
    void AddDeferredTextureCopy(BSGraphics::Texture * apTexture, unsigned int aDegradeLevel, D3D11_SUBRESOURCE_DATA * apSubResourceData);
    void AddSRVToCreate(BSGraphics::Texture * apBuffer);
    void AddSRVToCreate(BSGraphics::Buffer * apBuffer);
    void AddUAVToCreate(BSGraphics::Texture * apBuffer);
    void AddUAVToCreate(BSGraphics::Buffer * apBuffer);
    void AddBufferToRelease(BSGraphics::Buffer * apBuffer);
    void AddImmutableConstantBufferToRelease(BSGraphics::ImmutableConstantBuffer * apBuffer);
    void AddStructuredBufferToRelease(BSGraphics::StructuredBuffer * apBuffer);
    void AddTextureToRelease(BSGraphics::Texture * apTexture);
    void AddDeferredTextureCopyToRelease(BSGraphics::DeferredTextureCopyInfo * apDeferredTextureCopyInfo);
    void AddSRVToRelease(BSGraphics::Texture * apBuffer);
    void AddSRVToRelease(BSGraphics::Buffer * apBuffer);
    void AddUAVToRelease(BSGraphics::Texture * apBuffer);
    void AddUAVToRelease(BSGraphics::Buffer * apBuffer);
    void FrameUpdate(ID3D11DeviceContext * apContext);
    void Flush(ID3D11DeviceContext * apContext);
private:
    virtual unsigned int ThreadProc();
    BSD3DResourceCreator::Request * GetRequest();
    void ConsumeRequestQueue(DeferredRequestQueue & apDeferredRequestQueue);
    void AddRequestToQueue(BSD3DResourceCreator::Request * apRequest);
    void CreateBufferRequested(BSD3DResourceCreator::BufferCreationRequest & arRequestData);
    void CreateImmutableConstantBufferRequested(BSD3DResourceCreator::BufferCreationRequest & arRequestData);
    void CreateStructuredBufferRequested(BSD3DResourceCreator::StructuredBufferCreationRequest & arRequestData);
    void CreateTextureRequested(BSD3DResourceCreator::TextureCreationRequest & arRequestData);
    void CreateDeferredTextureCopyRequested(BSGraphics::DeferredTextureCopyInfo * apDeferredTextureCopyInfo);
    void CreateSRVRequested(BSGraphics::Texture * apBuffer);
    void CreateSRVRequested(BSGraphics::Buffer * apBuffer);
    void CreateUAVRequested(BSGraphics::Texture * apBuffer);
    void CreateUAVRequested(BSGraphics::Buffer * apBuffer);
    void ReleaseBufferRequested(BSGraphics::Buffer * apBuffer);
    void ReleaseImmutableConstantBufferRequested(BSGraphics::ImmutableConstantBuffer * apBuffer);
    void ReleaseStructuredBufferRequested(BSGraphics::StructuredBuffer * apBuffer);
    void ReleaseTextureRequested(BSGraphics::Texture * apTexture);
    void ReleaseDeferredTextureCopy(BSGraphics::DeferredTextureCopyInfo * apDeferredTextureCopyInfo);
    void FlushCommands(BSGraphics::Buffer * apHead, ID3D11DeviceContext * apContext);
    void ProcessDeferredTextureCopies(ID3D11DeviceContext * apContext);
    static void ReleaseSRVRequested(BSGraphics::Texture * apBuffer);
    static void ReleaseSRVRequested(BSGraphics::Buffer * apBuffer);
    static void ReleaseUAVRequested(BSGraphics::Texture * apBuffer);
    static void ReleaseUAVRequested(BSGraphics::Buffer * apBuffer);
public:
    static bool bCreateBypassHeap;
private:
    static const unsigned __int64 MAX_RESOURCE_CREATION_REQUEST_QUEUE_SIZE;
    static const unsigned int MAX_DEFERRED_TEXTURE_COPY_QUEUE_SIZE;
public:
    BSGraphics::ResourceCache<BSGraphics::Texture> TextureCache;  // 0x50
private:
    BSTLocklessQueue::ObjMultiProdCons<BSD3DResourceCreator::Request, 4096, 1> ResourceRequestQueue;  // 0x100
    BSTLocklessQueue::ObjMultiProdCons<BSD3DResourceCreator::ResourceToEscalatePriority, 32, 1> EscalatedResourceQueue;  // 0x58500
    BSTLocklessQueue::PtrSingleProdCons<BSGraphics::DeferredTextureCopyInfo, 32768> DeferredTextureCopyQueue;  // 0x58f00
    BSGraphics::ResourceCache<BSGraphics::Buffer> BufferCache;  // 0x99000
    BSGraphics::ResourceCache<BSGraphics::ImmutableConstantBuffer> ImmutableConstantBufferCache;  // 0x99048
    BSGraphics::ResourceCache<BSGraphics::StructuredBuffer> StructuredBufferCache;  // 0x99090
    BSGraphics::ResourceCache<BSGraphics::DeferredTextureCopyInfo> DeferredTextureCopyCache;  // 0x990d8
    BSD3DResourceCreator::BufferAllocator * pBufferAllocator;  // 0x99120
    BSEventFlag * pEventFlagsA;  // 0x99128
    BSGraphics::Buffer * pIssueCopyHead;  // 0x99130
    BSGraphics::Buffer ** ppIssueCopyTail;  // 0x99138
    ID3D11Buffer * pCopyBuffer;  // 0x99140
    BSSemaphore RequestAvailable;  // 0x99148
    BSEventFlag RequestAdded;  // 0x99150
    BSTAtomicValue<unsigned __int64> CurrentEventFlagIndex;  // 0x99158
    BSNonReentrantSpinLock IssueCopyLock;  // 0x99160
    unsigned int CopyBufferPos;  // 0x99164
    volatile bool bRunThread;  // 0x99168
    volatile bool bActive;  // 0x99169
};
