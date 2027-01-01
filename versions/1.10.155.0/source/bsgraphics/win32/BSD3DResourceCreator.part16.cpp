#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <d3d11.h>
#include "MemoryManager.h"
#include <string.h>

// @f4 0x141d4acd0
// BSD3DResourceCreator::CreateUAVRequested   bsd3dresourcecreator.cpp:1747
namespace f4m_141d4ace0 {
// src: PC_PDB_2019 0x141d4ace0

// Cross-thread spin flag (reloaded each iteration).
extern volatile int BSGraphics_PresentBarrier;
extern void** DAT_146542b90;

namespace BSGraphics {

class Buffer {
public:
    void* pBuffer;             // +0x00  ID3D11Buffer*
    void* pData;               // +0x08
    void* pNext;               // +0x10
    void* pShaderResource;     // +0x18
    void* pUnorderedAccess;    // +0x20
    void* pRequestEventToWait; // +0x28
    unsigned int uiMaxDataSize;    // +0x30
    unsigned int uiDataSize;       // +0x34
    unsigned int uiRefCount;       // +0x38
    volatile long SRAcquire;       // +0x3c
    volatile long UAVAcquire;      // +0x40
    volatile long PendingRequests; // +0x44
    unsigned int DataOffset;       // +0x48
};

}

struct D3D11_BUFFER_UAV_DESC_LOCAL {
    unsigned int FirstElement;
    unsigned int NumElements;
    unsigned int Flags;
};

struct D3D11_UAV_DESC_LOCAL {
    unsigned int Format;
    unsigned int ViewDimension;
    D3D11_BUFFER_UAV_DESC_LOCAL Buffer;
};

class BSD3DResourceCreator {
private:
    void CreateUAVRequested(BSGraphics::Buffer* __restrict apBuffer);
};

void BSD3DResourceCreator::CreateUAVRequested(BSGraphics::Buffer* __restrict apBuffer) {
    InterlockedIncrement(&apBuffer->UAVAcquire);
    if (!apBuffer->pUnorderedAccess) {
        D3D11_UAV_DESC_LOCAL desc = {};
        desc.ViewDimension = 1;
        desc.Format = 0x27;
        desc.Buffer.Flags = 1;
        desc.Buffer.FirstElement = apBuffer->DataOffset >> 2;
        desc.Buffer.NumElements = apBuffer->uiMaxDataSize >> 2;

        int flag = BSGraphics_PresentBarrier;
        while (flag) {
            Sleep(1);
            flag = BSGraphics_PresentBarrier;
        }

        void** proxy = DAT_146542b90;
        void** vtbl = (void**)proxy[0];
        ((void (*)(void*, void*, void*, void*))vtbl[8])(
            proxy, apBuffer->pBuffer, &desc, &apBuffer->pUnorderedAccess);
    }
    InterlockedDecrement(&apBuffer->PendingRequests);
}
}   // namespace f4m_141d4ace0

// @f4 0x141d4ad90
// BSD3DResourceCreator::CreateSRVRequested   bsd3dresourcecreator.cpp:1773
namespace f4m_141d4ada0 {
namespace BSGraphics
{
class Texture;
class Renderer
{
public:
    void DecRef(Texture* texture);
};
}

struct Request_141d4ada0
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint8_t unk2c;
    uint8_t unk2d;
    uint8_t unk2e;
    uint8_t unk2f;
    long refCount;
    uint32_t unk34;
    uint32_t unk38;
    uint8_t unk3c;
    uint8_t unk3d;
};

struct SRVDesc_141d4ada0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

struct Dispatcher_141d4ada0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void process(void* arg, SRVDesc_141d4ada0* desc, Request_141d4ada0* request);
};

extern volatile int BSGraphics_PresentBarrier;
extern Dispatcher_141d4ada0* DAT_146542b90;
extern uint8_t BSGraphics_gRenderer;
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

void BSGraphics_Renderer_DecRef(void* context, BSGraphics::Texture* texture);

class BSD3DResourceCreator
{
public:
    // src: PC_PDB_2019 0x141d4ada0
    void CreateSRVRequested(BSGraphics::Texture* apTexture);
};

void BSD3DResourceCreator::CreateSRVRequested(BSGraphics::Texture* apTexture)
{
    Request_141d4ada0* request = (Request_141d4ada0*)apTexture;
    if (request->unk00 == 0 && request->unk34 > 1)
    {
        SRVDesc_141d4ada0 SRVDesc = {};
        SRVDesc.unk00 = request->unk2d;
        SRVDesc.unk04 = (request->unk2e & 1) ? 9 : 4;
        SRVDesc.unk0c = (uint32_t)((int)request->unk2c - (int)request->unk3d);

        int spin = BSGraphics_PresentBarrier;
        while (spin != 0)
        {
            Sleep(1);
            spin = BSGraphics_PresentBarrier;
        }

        DAT_146542b90->process(request->unk08, &SRVDesc, request);
    }
    _InterlockedDecrement(&request->refCount);
    BSGraphics_Renderer_DecRef(&BSGraphics_gRenderer, apTexture);
}
}   // namespace f4m_141d4ada0

// @f4 0x141d4ae40
// BSD3DResourceCreator::CreateUAVRequested   bsd3dresourcecreator.cpp:1793
namespace f4m_141d4ae50 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    void* m10;
    uint8_t pad18[0x18];
    int m30;
    uint32_t m34;
};

struct Object2
{
    virtual void vf2();
    virtual void vf0();
    virtual void vf3();
    virtual void vf1();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8(void*, unsigned int, void*);
};

extern Object2* DAT_146542b90;
extern volatile int BSGraphics_PresentBarrier;
extern unsigned char BSGraphics_gRenderer[];
void BSGraphics_Renderer_DecRef(void*, Object*);
extern "C" __declspec(dllimport) void __stdcall Sleep(int);

void BSD3DResourceCreator_CreateUAVRequested(void* apArg1, Object* apArg2)
{
    if (apArg2->m10 == 0 && apArg2->m34 > 1)
    {
        int spin = BSGraphics_PresentBarrier;
        while (spin != 0)
        {
            Sleep(1);
            spin = BSGraphics_PresentBarrier;
        }
        DAT_146542b90->vf8(apArg2->m8, 0, &apArg2->m10);
    }
    _InterlockedDecrement((long*)&apArg2->m30);
    BSGraphics_Renderer_DecRef(BSGraphics_gRenderer, apArg2);
}
}   // namespace f4m_141d4ae50

// @f4 0x141d4aec0
// BSD3DResourceCreator::ReleaseBufferRequested   bsd3dresourcecreator.cpp:1810
namespace f4m_141d4aed0 {
extern volatile int BSGraphics_PresentBarrier;   // nonzero while D3D objects must not be released

// Waits until releasing D3D objects is allowed, then releases and clears the pointer.
template <class T>
inline void SafeRelease(T*& object)
{
    if (object) {
        while (BSGraphics_PresentBarrier) {
            Sleep(1);
        }
        object->Release();
        object = nullptr;
    }
}

extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* memory, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

class BSEventFlag;

namespace BSGraphics {
    // src: PC_PDB_2019
    class Buffer {
    public:
        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize;
        unsigned int uiDataSize;
        unsigned int uiRefCount;
        unsigned int SRAcquire;
        unsigned int UAVAcquire;
        unsigned int PendingRequests;
        unsigned int DataOffset;
        bool InvalidCpuData;
        bool HeapAllocated;
        volatile bool PendingCopy;
    };

    struct ResourceCacheAllocator;
}

class BSNonReentrantSpinLock;

namespace BSSmallBlockAllocatorUtil {
    // src: PC_PDB_2019 (class name)
    template <unsigned int Size, class Allocator, class Lock>
    class TLockingUserPool {
    public:
        void Deallocate(void* block);
    };
}

// src: PC_PDB_2019 (field offsets of the members used here)
class BSD3DResourceCreator {
public:
    class BufferAllocator {
    public:
        void DeallocateFor(BSGraphics::Buffer* __restrict buffer);
    };

private:
    void ReleaseBufferRequested(BSGraphics::Buffer* __restrict apBuffer);

    uint8_t unk00000[0x99040];
    // BufferCache (+0x99000) block pool
    BSSmallBlockAllocatorUtil::TLockingUserPool<80, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>* pBufferPool;
    uint8_t unk99048[0x99120 - 0x99048];
    BufferAllocator* pBufferAllocator;
};

// src: PC_PDB_2019 0x141d4aed0
void BSD3DResourceCreator::ReleaseBufferRequested(BSGraphics::Buffer* __restrict apBuffer)
{
    SafeRelease(apBuffer->pShaderResource);
    SafeRelease(apBuffer->pUnorderedAccess);
    if (void* data = apBuffer->pData) {
        MemoryManager::GetSingleton().Deallocate(data, false);
        apBuffer->pData = nullptr;
    }
    if (apBuffer->HeapAllocated) {
        pBufferAllocator->DeallocateFor(apBuffer);
    } else {
        SafeRelease(apBuffer->pBuffer);
    }
    pBufferPool->Deallocate(apBuffer);
}
}   // namespace f4m_141d4aed0
