#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <d3d11.h>
#include "MemoryManager.h"
#include <string.h>

// @f4 0x141d4a260
// BSD3DResourceCreator::GetRequest   bsd3dresourcecreator.cpp:1481
namespace f4m_141d4a270 {
uint64_t BSTLocklessQueue_PtrMultiProdCons_Next(uint64_t);

uint64_t BSD3DResourceCreator_GetRequest(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x99148);
    static_cast<uint32_t>(WaitForSingleObject(reinterpret_cast<void*>(value1), static_cast<DWORD>((static_cast<uint32_t>(arg2) | 0xffffffffu))));
    return BSTLocklessQueue_PtrMultiProdCons_Next(arg1 + 0x48300);
}
}   // namespace f4m_141d4a270

// @f4 0x141d4a290
// BSD3DResourceCreator::ConsumeRequestQueue   bsd3dresourcecreator.cpp:1332
namespace f4m_141d4a2a0 {
// src: PC_PDB_2019 0x141d4a2a0

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall ReleaseSemaphore(void* handle, long releaseCount, long* previousCount);
extern "C" __declspec(dllimport) unsigned long __stdcall SetEvent(void* handle);

extern "C" volatile int BSGraphics_PresentBarrier;

namespace BSGraphics
{
    class Buffer;
    class Texture;
    struct ImmutableConstantBuffer;
    class StructuredBuffer;
    struct DeferredTextureCopyInfo;
}

namespace BSTLocklessQueue
{
    template <class T, unsigned N, unsigned M>
    struct PtrMultiProdCons
    {
        T* Next();
        void Add(T* item);
    };
}

struct DeferredRequestQueue;

struct BSD3DResourceCreator
{
    struct RefCounted
    {
        virtual void first() = 0;
        virtual void second() = 0;
        virtual void Release() = 0;
    };

    struct ViewPair
    {
        RefCounted* srv;
        unsigned char reserved0[8];
        RefCounted* uav;
    };

    struct EventFlag
    {
        void* handle;
    };

    struct BufferCreationRequest
    {
        unsigned char reserved[0x18];
    };

    struct Request
    {
        unsigned int type;
        unsigned char reserved0[4];
        EventFlag* eventFlag;
        Request* next;
        union
        {
            void* resource;
            ViewPair* views;
            BufferCreationRequest creation;
        } data;
    };

private:
    void CreateImmutableConstantBufferRequested(BufferCreationRequest& request);
    void ReleaseBufferRequested(BSGraphics::Buffer* __restrict pBuffer);
    void ReleaseImmutableConstantBufferRequested(BSGraphics::ImmutableConstantBuffer* __restrict pBuffer);
    void ReleaseStructuredBufferRequested(BSGraphics::StructuredBuffer* __restrict pBuffer);
    void ReleaseTextureRequested(BSGraphics::Texture* __restrict pTexture);
    void ReleaseDeferredTextureCopy(BSGraphics::DeferredTextureCopyInfo* __restrict pCopy);
    static void ReleaseSRVRequested(BSGraphics::Buffer* __restrict pBuffer);
    static void ReleaseUAVRequested(BSGraphics::Buffer* __restrict pBuffer);
    void ConsumeRequestQueue(DeferredRequestQueue& apDeferredRequestQueue);

public:
    char reserved0[0x38100];
    BSTLocklessQueue::PtrMultiProdCons<Request, 8192, 1> requestQueue;
    char reserved1[0x48300 - 0x38100 - sizeof(BSTLocklessQueue::PtrMultiProdCons<Request, 8192, 1>)];
    BSTLocklessQueue::PtrMultiProdCons<Request, 8192, 1> requestPool;
    char reserved2[0x99148 - 0x48300 - sizeof(BSTLocklessQueue::PtrMultiProdCons<Request, 8192, 1>)];
    void* requestAvailable;
    char reserved3[0x400];
};

struct DeferredRequestQueue
{
    BSD3DResourceCreator::Request* pdeferredRequestHead;
    BSD3DResourceCreator::Request** ppdeferredRequestTail;
};

static_assert(offsetof(BSD3DResourceCreator, requestQueue) == 0x38100, "request queue offset");
static_assert(offsetof(BSD3DResourceCreator, requestPool) == 0x48300, "request pool offset");
static_assert(offsetof(BSD3DResourceCreator, requestAvailable) == 0x99148, "semaphore offset");
static_assert(offsetof(BSD3DResourceCreator::Request, eventFlag) == 8, "event flag offset");
static_assert(offsetof(BSD3DResourceCreator::Request, next) == 0x10, "next offset");
static_assert(offsetof(BSD3DResourceCreator::Request, data) == 0x18, "data offset");

void BSD3DResourceCreator::ConsumeRequestQueue(DeferredRequestQueue& apDeferredRequestQueue)
{
    while (Request* request = requestQueue.Next())
    {
        switch (request->type)
        {
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            *apDeferredRequestQueue.ppdeferredRequestTail = request;
            apDeferredRequestQueue.ppdeferredRequestTail = &request->next;
            request->next = 0;
            continue;
        case 1:
            CreateImmutableConstantBufferRequested(request->data.creation);
            break;
        case 9:
            ReleaseBufferRequested(static_cast<BSGraphics::Buffer*>(request->data.resource));
            break;
        case 10:
            ReleaseImmutableConstantBufferRequested(static_cast<BSGraphics::ImmutableConstantBuffer*>(request->data.resource));
            break;
        case 11:
            ReleaseStructuredBufferRequested(static_cast<BSGraphics::StructuredBuffer*>(request->data.resource));
            break;
        case 12:
            ReleaseTextureRequested(static_cast<BSGraphics::Texture*>(request->data.resource));
            break;
        case 13:
            ReleaseDeferredTextureCopy(static_cast<BSGraphics::DeferredTextureCopyInfo*>(request->data.resource));
            break;
        case 14:
            ReleaseSRVRequested(static_cast<BSGraphics::Buffer*>(request->data.resource));
            break;
        case 15:
            ReleaseUAVRequested(static_cast<BSGraphics::Buffer*>(request->data.resource));
            break;
        case 16:
        {
            ViewPair* views = request->data.views;
            while (BSGraphics_PresentBarrier)
                Sleep(1);
            views->srv->Release();
            views->srv = 0;
            break;
        }
        case 17:
        {
            ViewPair* views = request->data.views;
            while (BSGraphics_PresentBarrier)
                Sleep(1);
            views->uav->Release();
            views->uav = 0;
            break;
        }
        default:
            break;
        }

        if (request->eventFlag)
            SetEvent(request->eventFlag->handle);
        requestPool.Add(request);
        ReleaseSemaphore(requestAvailable, 1, 0);
    }
}
}   // namespace f4m_141d4a2a0

// @f4 0x141d4a4b0
// BSD3DResourceCreator::AddRequestToQueue   bsd3dresourcecreator.cpp:1492
namespace f4m_141d4a4c0 {
uint64_t BSTLocklessQueue_PtrMultiProdCons_Add(uint64_t);

uint32_t BSD3DResourceCreator_AddRequestToQueue(uint64_t arg1)
{
    BSTLocklessQueue_PtrMultiProdCons_Add((arg1 + 0x38100));
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x99150);
    return static_cast<uint32_t>(SetEvent(reinterpret_cast<void*>(value2)));
}
}   // namespace f4m_141d4a4c0
