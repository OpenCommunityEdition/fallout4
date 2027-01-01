#pragma once
#ifndef D3D11_IGNORE_SDK_LAYERS
#define D3D11_IGNORE_SDK_LAYERS // only the debug layer; the compiler stops in it under wibo
#endif
#include <d3d11.h>
#include "bscore/bscoremath.h"
#include "bscore/bseventflags.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bssemaphore.h"
#include "bscore/bsthread.h"
#include "bscore/bstlocklessqueue.h"
#include "bsgraphics/bsgraphicsresourcecache.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"

struct DeferredRequestQueue;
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
        void Setup(const BSD3DResourceCreator::BufferCreationRequest & arRequest) {
            TypeToCreate = arRequest.TypeToCreate;
            DataSize = arRequest.DataSize;
            bBypassHeap = arRequest.bBypassHeap;
        }
        void Setup(BSD3DResourceCreator::ResourceType aTypeToCreate, unsigned int aDataSize) {
            TypeToCreate = aTypeToCreate;
            DataSize = aDataSize;
            bBypassHeap = bCreateBypassHeap;
        }
        union {
            BSGraphics::Buffer * pBufferToProcess;  // 0x0
            BSGraphics::ImmutableConstantBuffer * pImmutableConstantBufferToProcess;  // 0x0
        };
        BSD3DResourceCreator::ResourceType TypeToCreate;  // 0x8
        unsigned int DataSize;  // 0xc
        bool bBypassHeap;  // 0x10
    };
    struct StructuredBufferCreationRequest {
        void Setup(const BSD3DResourceCreator::StructuredBufferCreationRequest & arRequest) {
            pBufferToProcess = 0;
            pSrcData = 0;
            ElementSize = arRequest.ElementSize;
            ElementCount = arRequest.ElementCount;
            CreateUAV = arRequest.CreateUAV;
            CPUReadback = arRequest.CPUReadback;
            Dynamic = arRequest.Dynamic;
        }
        void Setup(unsigned int aElementSize, unsigned int aElementCount, bool aCreateUAV, bool aCPUReadback, bool aDynamic) {
            ElementSize = aElementSize;
            ElementCount = aElementCount;
            pBufferToProcess = 0;
            pSrcData = 0;
            CPUReadback = aCPUReadback;
            CreateUAV = aCreateUAV;
            Dynamic = aDynamic;
        }
        BSGraphics::StructuredBuffer * pBufferToProcess;  // 0x0
        void * pSrcData;  // 0x8
        unsigned int ElementSize;  // 0x10
        unsigned int ElementCount;  // 0x14
        bool CreateUAV;  // 0x18
        bool CPUReadback;  // 0x19
        bool Dynamic;  // 0x1a
    };
    struct TextureCreationRequest {
        void Setup(const BSD3DResourceCreator::TextureCreationRequest & arRequest) {
            pTexture = arRequest.pTexture;
            pSubResourceData = arRequest.pSubResourceData;
            pDesc = arRequest.pDesc;
        }
        void Setup(BSGraphics::Texture * apTexture, D3D11_SUBRESOURCE_DATA * apSubResourceData, D3D11_TEXTURE2D_DESC * apDesc) {
            pTexture = apTexture;
            pSubResourceData = apSubResourceData;
            pDesc = apDesc;
        }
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
    class BufferAllocator;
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
    void AddSRVToCreate(BSGraphics::Texture * __restrict apBuffer);
    void AddSRVToCreate(BSGraphics::Buffer * __restrict apBuffer);
    void AddUAVToCreate(BSGraphics::Texture * __restrict apBuffer);
    void AddUAVToCreate(BSGraphics::Buffer * __restrict apBuffer);
    void AddBufferToRelease(BSGraphics::Buffer * __restrict apBuffer);
    void AddImmutableConstantBufferToRelease(BSGraphics::ImmutableConstantBuffer * __restrict apBuffer);
    void AddStructuredBufferToRelease(BSGraphics::StructuredBuffer * __restrict apBuffer);
    void AddTextureToRelease(BSGraphics::Texture * __restrict apTexture);
    void AddDeferredTextureCopyToRelease(BSGraphics::DeferredTextureCopyInfo * __restrict apDeferredTextureCopyInfo);
    void AddSRVToRelease(BSGraphics::Texture * __restrict apBuffer);
    void AddSRVToRelease(BSGraphics::Buffer * __restrict apBuffer);
    void AddUAVToRelease(BSGraphics::Texture * __restrict apBuffer);
    void AddUAVToRelease(BSGraphics::Buffer * __restrict apBuffer);
    void FrameUpdate(ID3D11DeviceContext * apContext);
    void Flush(ID3D11DeviceContext * apContext);
private:
    virtual unsigned int ThreadProc();
    BSD3DResourceCreator::Request * GetRequest();
    template <class T> void AddRequestToObject(T * __restrict apObject);
    template <class T> void FinishRequestToObject(T * __restrict apObject);
    void ConsumeRequestQueue(DeferredRequestQueue & apDeferredRequestQueue);
    void AddRequestToQueue(BSD3DResourceCreator::Request * apRequest);
    void CreateBufferRequested(BSD3DResourceCreator::BufferCreationRequest & arRequestData);
    void CreateImmutableConstantBufferRequested(BSD3DResourceCreator::BufferCreationRequest & arRequestData);
    void CreateStructuredBufferRequested(BSD3DResourceCreator::StructuredBufferCreationRequest & arRequestData);
    void CreateTextureRequested(BSD3DResourceCreator::TextureCreationRequest & arRequestData);
    void CreateDeferredTextureCopyRequested(BSGraphics::DeferredTextureCopyInfo * __restrict apDeferredTextureCopyInfo);
    void CreateSRVRequested(BSGraphics::Texture * __restrict apBuffer);
    void CreateSRVRequested(BSGraphics::Buffer * __restrict apBuffer);
    void CreateUAVRequested(BSGraphics::Texture * __restrict apBuffer);
    void CreateUAVRequested(BSGraphics::Buffer * __restrict apBuffer);
    void ReleaseBufferRequested(BSGraphics::Buffer * __restrict apBuffer);
    void ReleaseImmutableConstantBufferRequested(BSGraphics::ImmutableConstantBuffer * __restrict apBuffer);
    void ReleaseStructuredBufferRequested(BSGraphics::StructuredBuffer * __restrict apBuffer);
    void ReleaseTextureRequested(BSGraphics::Texture * __restrict apTexture);
    void ReleaseDeferredTextureCopy(BSGraphics::DeferredTextureCopyInfo * __restrict apDeferredTextureCopyInfo);
    void FlushCommands(BSGraphics::Buffer * apHead, ID3D11DeviceContext * apContext);
    void ProcessDeferredTextureCopies(ID3D11DeviceContext * apContext);
    static void ReleaseSRVRequested(BSGraphics::Texture * __restrict apBuffer);
    static void ReleaseSRVRequested(BSGraphics::Buffer * __restrict apBuffer);
    static void ReleaseUAVRequested(BSGraphics::Texture * __restrict apBuffer);
    static void ReleaseUAVRequested(BSGraphics::Buffer * __restrict apBuffer);
public:
    static __declspec(thread) bool bCreateBypassHeap;
private:
    static const unsigned __int64 MAX_RESOURCE_CREATION_REQUEST_QUEUE_SIZE = 4096;
    static const unsigned int MAX_DEFERRED_TEXTURE_COPY_QUEUE_SIZE = 32768;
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
