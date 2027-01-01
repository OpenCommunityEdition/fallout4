#include "f4_common.h"
#include <d3d11.h>
#include <intrin.h>
#include <cstdint>
#include <windows.h>

// @f4 0x141d4b000
// BSD3DResourceCreator::ReleaseImmutableConstantBufferRequested   bsd3dresourcecreator.cpp:1846
namespace f4m_141d4b010 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern volatile uint32_t BSGraphics_PresentBarrier; // non-zero while the resource is busy

struct Resource_141d4b010
{
    virtual void unk00();
    virtual void unk01();
    virtual void Release(); // slot 2
};

struct Queue_141d4b010;

void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate(Queue_141d4b010* queue, Resource_141d4b010** resource); // queues the slot

struct Owner_141d4b010
{
    void BSD3DResourceCreator_ReleaseImmutableConstantBufferRequested(Resource_141d4b010** resource);

    uint8_t          unk00000[0x99088];
    Queue_141d4b010* queue; // 0x99088
};

// Releases the resource once it is no longer busy, then hands the empty slot to the queue.
void Owner_141d4b010::BSD3DResourceCreator_ReleaseImmutableConstantBufferRequested(Resource_141d4b010** resource)
{
    if (*resource)
    {
        while (BSGraphics_PresentBarrier)
        {
            Sleep(1);
        }
        (*resource)->Release();
        *resource = NULL;
    }
    BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate(queue, resource);
}
}   // namespace f4m_141d4b010

// @f4 0x141d4b070
// BSD3DResourceCreator::ReleaseStructuredBufferRequested   bsd3dresourcecreator.cpp:1862
namespace f4m_141d4b080 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern volatile uint32_t BSGraphics_PresentBarrier;

struct IUnknown
{
    virtual long QueryInterface(const void* riid, void** ppvObject) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct ID3D11Buffer : IUnknown {};
struct ID3D11ShaderResourceView : IUnknown {};
struct ID3D11UnorderedAccessView : IUnknown {};
struct ID3D11Query : IUnknown {};
struct BSEventFlag;

class BSNonReentrantSpinLock
{
    volatile uint32_t lock;
};

namespace BSSmallBlockAllocatorUtil
{
    template <unsigned int BlockSize, class Allocator, class Lock>
    class TLockingUserPool
    {
    public:
        void Deallocate(void* ptr);
    };
}

namespace BSGraphics
{
    struct ResourceCacheAllocator;

    class StructuredBuffer
    {
    public:
        ID3D11Buffer* pBuffer;                       // 0x00
        ID3D11ShaderResourceView* pShaderResource;   // 0x08
        ID3D11UnorderedAccessView* pUnorderedAccess; // 0x10
        ID3D11Buffer* pReadBackBuffer;               // 0x18
        ID3D11Query* pQuery;                         // 0x20
        BSEventFlag* pRequestEventToWait;            // 0x28
        uint32_t PendingRequests;                    // 0x30
        uint32_t uiElements;                         // 0x34
        uint32_t uiRefCount;                         // 0x38
    };

    template <class T>
    struct ResourceCache
    {
        uint64_t field00;
        uint64_t field08;
        uint64_t field10;
        uint64_t field18;
        uint64_t field20;
        uint64_t field28;
        uint64_t field30;
        uint64_t field38;
        BSSmallBlockAllocatorUtil::TLockingUserPool<64, ResourceCacheAllocator, BSNonReentrantSpinLock>* pPool; // 0x40
    };

    struct TextureCacheStorage
    {
        uint64_t slots[22];
    };
}

struct BSThreadBase
{
    uint64_t fields[10];
};

struct ResourceRequestItem
{
    uint64_t words[11];
};

struct ResourceRequestQueueStorage
{
    ResourceRequestItem items[4096];
    uint64_t metadata[128];
};

struct EscalatedResourceItem
{
    uint64_t words[10];
};

struct EscalatedResourceQueueStorage
{
    EscalatedResourceItem items[32];
};

struct DeferredTextureCopyQueueStorage
{
    void* items[32768];
    uint64_t metadata[32];
};

class BSD3DResourceCreator : public BSThreadBase
{
    BSGraphics::TextureCacheStorage TextureCache;                       // 0x00050
    ResourceRequestQueueStorage ResourceRequestQueue;                   // 0x00100
    EscalatedResourceQueueStorage EscalatedResourceQueue;               // 0x58500
    DeferredTextureCopyQueueStorage DeferredTextureCopyQueue;           // 0x58f00
    BSGraphics::ResourceCache<void> BufferCache;                        // 0x99000
    BSGraphics::ResourceCache<void> ImmutableConstantBufferCache;       // 0x99048
    BSGraphics::ResourceCache<BSGraphics::StructuredBuffer> StructuredBufferCache; // 0x99090

    void ReleaseStructuredBufferRequested(BSGraphics::StructuredBuffer* __restrict apBuffer);
};

// src: PC_PDB_2019 0x141d4b080
void BSD3DResourceCreator::ReleaseStructuredBufferRequested(BSGraphics::StructuredBuffer* __restrict apBuffer)
{
    if (apBuffer->pShaderResource)
    {
        while (BSGraphics_PresentBarrier != 0)
        {
            Sleep(1);
        }
        apBuffer->pShaderResource->Release();
        apBuffer->pShaderResource = 0;
    }
    if (apBuffer->pUnorderedAccess)
    {
        while (BSGraphics_PresentBarrier != 0)
        {
            Sleep(1);
        }
        apBuffer->pUnorderedAccess->Release();
        apBuffer->pUnorderedAccess = 0;
    }
    if (apBuffer->pReadBackBuffer)
    {
        while (BSGraphics_PresentBarrier != 0)
        {
            Sleep(1);
        }
        apBuffer->pReadBackBuffer->Release();
        apBuffer->pReadBackBuffer = 0;
    }
    if (apBuffer->pBuffer)
    {
        while (BSGraphics_PresentBarrier != 0)
        {
            Sleep(1);
        }
        apBuffer->pBuffer->Release();
        apBuffer->pBuffer = 0;
    }
    StructuredBufferCache.pPool->Deallocate(apBuffer);
}
}   // namespace f4m_141d4b080

// @f4 0x141d4b190
// BSD3DResourceCreator::ReleaseTextureRequested   bsd3dresourcecreator.cpp:1894
namespace f4m_141d4b1a0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern volatile int BSGraphics_PresentBarrier;
extern char BSGraphics_gRenderer[];

class BSNonReentrantSpinLock;

// Minimal stand-in for the D3D11 device-child vtable: Release is the third entry.
struct D3D11DeviceChild {
    virtual void QueryInterface() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
};

struct ID3D11Texture2D : D3D11DeviceChild {};

namespace BSGraphics {

struct TextureStreamData;
struct ResourceCacheAllocator;

// Minimal stand-in for the texture header; only the leading field is used here.
struct TextureHeader {
    uint16_t usFormat;
};

class Texture {
public:
    D3D11DeviceChild* pSRView;       // +0x00
    ID3D11Texture2D* pTexture2D;     // +0x08
    D3D11DeviceChild* pUAView;       // +0x10
    TextureStreamData* pStreamData;  // +0x18
    uint8_t _pad0[0x08];             // +0x20
    TextureHeader Header;            // +0x28
};

void UnregisterD3DTexture(ID3D11Texture2D* pTexture);

class Renderer {
public:
    void DecRef(TextureStreamData* pStreamData);
};

} // namespace BSGraphics

namespace BSSmallBlockAllocatorUtil {

template <size_t Capacity, class Allocator, class Lock>
struct TLockingUserPool {
    void Deallocate(void* p);
};

} // namespace BSSmallBlockAllocatorUtil

class BSD3DResourceCreator {
    uint8_t _pad0[0x50];
    struct ResourceCacheTexture {
        uint8_t _pad1[0x40];
        BSSmallBlockAllocatorUtil::TLockingUserPool<64, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>* pPool;
    } TextureCache;

    void ReleaseTextureRequested(BSGraphics::Texture* __restrict apTexture);
};

// src: PC_PDB_2019 0x141d4b1a0
void BSD3DResourceCreator::ReleaseTextureRequested(BSGraphics::Texture* __restrict apTexture)
{
    if (apTexture->Header.usFormat != 0 && apTexture->pTexture2D != nullptr)
        BSGraphics::UnregisterD3DTexture(apTexture->pTexture2D);

    if (apTexture->pSRView != nullptr) {
        while (BSGraphics_PresentBarrier != 0)
            Sleep(1);
        apTexture->pSRView->Release();
        apTexture->pSRView = nullptr;
    }

    if (apTexture->pUAView != nullptr) {
        while (BSGraphics_PresentBarrier != 0)
            Sleep(1);
        apTexture->pUAView->Release();
        apTexture->pUAView = nullptr;
    }

    if (apTexture->pTexture2D != nullptr) {
        while (BSGraphics_PresentBarrier != 0)
            Sleep(1);
        apTexture->pTexture2D->Release();
        apTexture->pTexture2D = nullptr;
    }

    if (apTexture->pStreamData != nullptr)
        reinterpret_cast<BSGraphics::Renderer*>(&BSGraphics_gRenderer)->DecRef(apTexture->pStreamData);

    TextureCache.pPool->Deallocate(apTexture);
}
}   // namespace f4m_141d4b1a0

// @f4 0x141d4b2a0
// BSD3DResourceCreator::ReleaseDeferredTextureCopy   bsd3dresourcecreator.cpp:1928
namespace f4m_141d4b2b0 {
extern "C" void BSGraphics_UnregisterD3DTexture(void* self);
extern "C" void BSGraphics_Renderer_DecRef(void* self, void* arg);
extern "C" void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_2(void* self, void* arg);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
extern "C" volatile uint32_t BSGraphics_PresentBarrier;
extern "C" uint8_t BSGraphics_gRenderer;

struct Cls_141d4b2b0 {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct Cls_141d4b2b0_owner {
    uint8_t unk00[0x99118];
    void* unk_99118;
};

extern "C" void BSD3DResourceCreator_ReleaseDeferredTextureCopy(Cls_141d4b2b0_owner* self, Cls_141d4b2b0* obj)
{
    if (obj->unk10 != nullptr) {
        while (BSGraphics_PresentBarrier != 0) {
            Sleep(1);
        }
        void** vtbl = *reinterpret_cast<void***>(obj->unk10);
        reinterpret_cast<void(*)(void*)>(vtbl[2])(obj->unk10);
        obj->unk10 = nullptr;
    }
    if (obj->unk08 != nullptr) {
        BSGraphics_UnregisterD3DTexture(obj->unk08);
        while (BSGraphics_PresentBarrier != 0) {
            Sleep(1);
        }
        void** vtbl = *reinterpret_cast<void***>(obj->unk08);
        reinterpret_cast<void(*)(void*)>(vtbl[2])(obj->unk08);
        obj->unk08 = nullptr;
    }
    BSGraphics_Renderer_DecRef(&BSGraphics_gRenderer, obj->unk00);
    BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_2(self->unk_99118, obj);
}
}   // namespace f4m_141d4b2b0

// @f4 0x141d4b360
// BSD3DResourceCreator::FlushCommands   bsd3dresourcecreator.cpp:2007
namespace f4m_141d4b370 {

class BSEventFlag;
template<class T> struct BSTAtomicValue { volatile T value; };

namespace BSGraphics
{
    class Buffer
    {
    public:
        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize, uiDataSize, uiRefCount;
        BSTAtomicValue<unsigned int> SRAcquire, UAVAcquire, PendingRequests;
        unsigned int DataOffset;
        bool InvalidCpuData, HeapAllocated;
        volatile bool PendingCopy;
    };
}

namespace BSTLocklessQueue
{
    template<class T, int Capacity, int Flags> class PtrMultiProdCons
    {
    public:
        T* Next();
        void Add(T*);
        unsigned char queueStorage[0x10200];
    };
}

class BSD3DResourceCreator
{
    struct Request
    {
        unsigned int type;
        BSEventFlag* event;
        void* auxiliary;
        BSGraphics::Buffer* buffer;
    };
    unsigned char threadState[0x40];
    DWORD threadId;
    unsigned char resources[0x38100 - 0x44];
    BSTLocklessQueue::PtrMultiProdCons<Request, 8192, 1> queuedRequests, freeRequests;
    unsigned char caches[0x99140 - 0x58500];
    ID3D11Buffer* pCopyBuffer;
    HANDLE RequestAvailable, RequestAdded;
    unsigned __int64 CurrentEventFlagIndex;
    LONG IssueCopyLock;
    unsigned int CopyBufferPos;

    void ReleaseBufferRequested(BSGraphics::Buffer* __restrict);
    void FlushCommands(BSGraphics::Buffer* apHead, ID3D11DeviceContext* apContext);
};

// src: PC_PDB_2019 0x141d4b370
void BSD3DResourceCreator::FlushCommands(BSGraphics::Buffer* apHead, ID3D11DeviceContext* apContext)
{
    if (!apHead)
        return;

    BSGraphics::Buffer* __restrict copy = apHead;
    D3D11_BOX box;
    box.top = 0;
    box.front = 0;
    box.bottom = 1;
    box.back = 1;

    while (copy) {
        unsigned int end = CopyBufferPos + apHead->uiDataSize;
        if (end >= 0x400000) {
            end = apHead->uiDataSize;
            CopyBufferPos = 0;
        }
        unsigned int start = CopyBufferPos;
        D3D11_MAPPED_SUBRESOURCE mappedData;
        apContext->Map(pCopyBuffer, 0, start ? D3D11_MAP_WRITE_NO_OVERWRITE : D3D11_MAP_WRITE_DISCARD, 0, &mappedData);
        do {
            memcpy_s(static_cast<char*>(mappedData.pData) + CopyBufferPos, apHead->uiDataSize, apHead->pData, apHead->uiDataSize);
            CopyBufferPos = end;
            apHead = apHead->pNext;
        } while (apHead && (end += apHead->uiDataSize) < 0x400000);
        apContext->Unmap(pCopyBuffer, 0);
        while (copy != apHead) {
            BSGraphics::Buffer* next = copy->pNext;

            box.left = start;
            start += copy->uiDataSize;
            copy->pNext = 0;
            box.right = start;
            apContext->CopySubresourceRegion(copy->pBuffer, 0, copy->DataOffset, 0, 0, pCopyBuffer, 0, &box);
            copy->PendingCopy = false;
            if (InterlockedDecrement(reinterpret_cast<LONG*>(&copy->uiRefCount)) == 0) {
                if (GetCurrentThreadId() != threadId) {
                    WaitForSingleObject(RequestAvailable, INFINITE);
                    Request* request = freeRequests.Next();
                    request->type = 9;
                    request->event = 0;
                    request->buffer = copy;
                    queuedRequests.Add(request);
                    SetEvent(RequestAdded);
                } else {
                    ReleaseBufferRequested(copy);
                }
            }
            copy = next;
        }
    }
}




}   // namespace f4m_141d4b370
