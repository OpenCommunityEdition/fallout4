#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <d3d11.h>
#include "MemoryManager.h"
#include <string.h>

// @f4 0x141d4a4e0
// BSD3DResourceCreator::CreateBufferRequested   bsd3dresourcecreator.cpp:1502
namespace f4m_141d4a4f0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x141d4a4f0 (function name, parameter and the local)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and layout of the stand-in types; untouched
// ranges are gaps named by their offset)

struct _GUID;
struct ID3D11Buffer;
struct ID3D11ShaderResourceView;
struct ID3D11UnorderedAccessView;
class BSEventFlag;

// src: PDB 1.10.155 (enumeration D3D11_USAGE)
enum D3D11_USAGE
{
    D3D11_USAGE_DEFAULT = 0,
    D3D11_USAGE_IMMUTABLE = 1,
    D3D11_USAGE_DYNAMIC = 2,
    D3D11_USAGE_STAGING = 3
};

// src: PDB 1.10.155 (enumeration D3D11_BIND_FLAG: the enumerators the code passes)
enum D3D11_BIND_FLAG
{
    D3D11_BIND_VERTEX_BUFFER = 1,
    D3D11_BIND_INDEX_BUFFER = 2,
    D3D11_BIND_SHADER_RESOURCE = 8,
    D3D11_BIND_UNORDERED_ACCESS = 0x80
};

// src: PDB 1.10.155 (enumerations D3D11_CPU_ACCESS_FLAG and D3D11_RESOURCE_MISC_FLAG: the enumerators the
// code passes)
enum D3D11_CPU_ACCESS_FLAG
{
    D3D11_CPU_ACCESS_WRITE = 0x10000
};
enum D3D11_RESOURCE_MISC_FLAG
{
    D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS = 0x20
};

// src: PDB 1.10.155 (struct D3D11_SUBRESOURCE_DATA, the size, 0x10)
struct D3D11_SUBRESOURCE_DATA
{
    const void* pSysMem;
    unsigned int SysMemPitch;
    unsigned int SysMemSlicePitch;
};

// src: PDB 1.10.155 (struct D3D11_BUFFER_DESC, the size, 0x18)
struct D3D11_BUFFER_DESC
{
    unsigned int ByteWidth;
    D3D11_USAGE Usage;
    unsigned int BindFlags;
    unsigned int CPUAccessFlags;
    unsigned int MiscFlags;
    unsigned int StructureByteStride;
};

// src: PDB 1.10.155 (struct ID3D11Device: virtual slots 0 to 3, the size, 0x8)
struct ID3D11Device
{
    virtual long QueryInterface(const _GUID& arGuid, void** apObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual long CreateBuffer(const D3D11_BUFFER_DESC* apDesc, const D3D11_SUBRESOURCE_DATA* apInitialData,
                              ID3D11Buffer** appBufferCreated);
};

// src: PDB 1.10.155 (the class template, from its instance BSTAtomicValue<unsigned int>, the constructor,
// Decrement and its parameter names; the size, 0x4)
template <class T0>
class BSTAtomicValue
{
public:
    BSTAtomicValue(T0 aValue) : Value(aValue) {}

    unsigned int Decrement();

    T0 Value;
};

// src: PDB 1.10.155 (kept copy 0x140369d90)
template <>
inline unsigned int BSTAtomicValue<unsigned int>::Decrement()
{
    return _InterlockedDecrement((long*)&Value);
}

// src: PDB 1.10.155 (the constructor, Sleep and its member at its offset, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (member, Lock and Unlock): a private stand-in because the shared header declares
// only the lock word (flag-only header)
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        BSSafeSleep sleeper;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&uiLock), 1, 0) != 0)
        {
            sleeper.Sleep();
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&uiLock), 0);
    }

    unsigned int uiLock;
};

// src: PDB 1.10.155 (base, the size, 0x50; virtual slots 0 and 1)
class BSThread
{
public:
    BSThread(const BSThread&);
    BSThread();
    BSThread& operator=(const BSThread&);

    virtual ~BSThread();
    virtual unsigned int ThreadProc();

    unsigned char unknown008[0x48];
};

namespace BSGraphics
{
    struct ImmutableConstantBuffer;

    // src: PDB 1.10.155 (members, the size, 0x50)
    class Buffer
    {
    public:
        Buffer();

        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize;
        unsigned int uiDataSize;
        unsigned int uiRefCount;
        BSTAtomicValue<unsigned int> SRAcquire;
        BSTAtomicValue<unsigned int> UAVAcquire;
        BSTAtomicValue<unsigned int> PendingRequests;
        unsigned int DataOffset;
        bool InvalidCpuData;
        bool HeapAllocated;
        volatile bool PendingCopy;
        unsigned char unknown04f;
    };

    // src: PDB 1.10.155 (base class BSGraphics::Buffer; the copies are for DecRef's call site)
    class VertexBuffer : public Buffer
    {
    };
    // src: PDB 1.10.155 (base class BSGraphics::Buffer)
    class IndexBuffer : public Buffer
    {
    };
    // src: PDB 1.10.155 (base class BSGraphics::Buffer)
    class ByteBuffer : public Buffer
    {
    };

    // src: PDB 1.10.155 (members used, DecRef with its parameters, the size, 0x25d0)
    class Renderer
    {
    public:
        void DecRef(VertexBuffer* apVB);
        void DecRef(IndexBuffer* apIB);
        void DecRef(ByteBuffer* apBuffer);

        unsigned char unknown000[0x25d0];
    };
}

extern volatile unsigned int BSGraphics_PresentBarrier;  // BSGraphics::PresentBarrier (src: PDB 1.10.155)

// src: PDB 1.10.155 (the anonymous-namespace class DeviceProxy, operator-> and member pDevice, size 0x8; the
// global is read through its placeholder because the shared map does not name it)
namespace
{
    // src: PDB 1.10.155 (class DeviceProxy)
    class DeviceProxy
    {
    public:
        ID3D11Device* operator->() const
        {
            while (BSGraphics_PresentBarrier != 0)
            {
                Sleep(1);
            }
            return pDevice;
        }

        ID3D11Device* pDevice;
    };
}
extern DeviceProxy DAT_146542b90;  // pDeviceProxy (src: PDB 1.10.155)
extern BSGraphics::Renderer BSGraphics_gRenderer;    // BSGraphics::gRenderer (src: PDB 1.10.155)

// src: PDB 1.10.155 (base, the nested BufferAllocator with AllocateFor and its parameter, the nested
// BufferCreationRequest and the enumeration ResourceType, virtual slots 0 and 1, the members used at
// their offsets, the size, 0x99180; untouched ranges are gaps named by their offset)
class BSD3DResourceCreator : public BSThread
{
public:
    enum ResourceType
    {
        VertexBuffer = 0,
        IndexBuffer = 1,
        ByteBuffer = 2,
        ImmutableConstantBuffer = 3,
        DynamicVertexBuffer = 4
    };

    struct BufferCreationRequest
    {
        // src: PDB 1.10.155 (the overlay of pBufferToProcess and pImmutableConstantBufferToProcess, size 8: the member this function uses and a gap at the overlay's size)
        union
        {
            BSGraphics::Buffer* pBufferToProcess;
            unsigned char unknown000[0x8];
        };
        ResourceType TypeToCreate;
        unsigned int DataSize;
        bool bBypassHeap;
        unsigned char unknown011[0x7];
    };

    class BufferAllocator
    {
    public:
        bool AllocateFor(BSGraphics::Buffer* __restrict apBuffer);

        unsigned char unknown000[0x9c8];
    };

    BSD3DResourceCreator();

    virtual ~BSD3DResourceCreator();

    void CreateBufferRequested(BufferCreationRequest& arRequestData);

    unsigned char unknown050[0x990d0];
    BufferAllocator* pBufferAllocator;     // 99120
    BSEventFlag* pEventFlagsA;             // 99128
    BSGraphics::Buffer* pIssueCopyHead;    // 99130
    BSGraphics::Buffer** ppIssueCopyTail;  // 99138
    unsigned char unknown99140[0x20];
    BSNonReentrantSpinLock IssueCopyLock;  // 99160
    unsigned char unknown99164[0x1c];
};

// src: PC_PDB_2019 0x141d4a4f0
void BSD3DResourceCreator::CreateBufferRequested(BufferCreationRequest& arRequestData)
{
    BSGraphics::Buffer* pBuffer = arRequestData.pBufferToProcess;  // Q14: the buffer pointer, kept for the bytes (the PDB lists no such local; reading the member at each use the target DIFFERS, 475 B against 479)

    if (pBuffer->uiRefCount > 1)
    {
        if (arRequestData.TypeToCreate == DynamicVertexBuffer || arRequestData.bBypassHeap ||
            !pBufferAllocator->AllocateFor(pBuffer))
        {
            D3D11_BUFFER_DESC bufferdesc = {};
            bufferdesc.ByteWidth = pBuffer->uiMaxDataSize;
            switch (arRequestData.TypeToCreate)
            {
            case VertexBuffer:
                bufferdesc.BindFlags = D3D11_BIND_VERTEX_BUFFER | D3D11_BIND_SHADER_RESOURCE |
                                       D3D11_BIND_UNORDERED_ACCESS;
                bufferdesc.Usage = D3D11_USAGE_DEFAULT;
                bufferdesc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS;
                break;
            case IndexBuffer:
                bufferdesc.BindFlags = D3D11_BIND_INDEX_BUFFER | D3D11_BIND_SHADER_RESOURCE |
                                       D3D11_BIND_UNORDERED_ACCESS;
                bufferdesc.Usage = D3D11_USAGE_DEFAULT;
                bufferdesc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS;
                break;
            case ByteBuffer:
                bufferdesc.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS;
                bufferdesc.Usage = D3D11_USAGE_DEFAULT;
                bufferdesc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS;
                break;
            case DynamicVertexBuffer:
                bufferdesc.Usage = D3D11_USAGE_DYNAMIC;
                bufferdesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
                bufferdesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
                break;
            }

            DAT_146542b90->CreateBuffer(&bufferdesc, 0, &pBuffer->pBuffer);
        }

        if (pBuffer->pData)
        {
            _InterlockedIncrement(reinterpret_cast<long*>(&pBuffer->uiRefCount));
            {
                BSAutoLock<BSNonReentrantSpinLock> autoLock(IssueCopyLock);
                *ppIssueCopyTail = pBuffer;
                ppIssueCopyTail = &pBuffer->pNext;
                pBuffer->pNext = 0;
            }
        }
    }

    pBuffer->PendingRequests.Decrement();
    switch (arRequestData.TypeToCreate)
    {
    case VertexBuffer:
    case DynamicVertexBuffer:
        return BSGraphics_gRenderer.DecRef(static_cast<BSGraphics::VertexBuffer*>(pBuffer));
    case IndexBuffer:
        return BSGraphics_gRenderer.DecRef(static_cast<BSGraphics::IndexBuffer*>(pBuffer));
    case ByteBuffer:
        return BSGraphics_gRenderer.DecRef(static_cast<BSGraphics::ByteBuffer*>(pBuffer));
    }
}
}   // namespace f4m_141d4a4f0

// @f4 0x141d4a6d0
// BSD3DResourceCreator::CreateImmutableConstantBufferRequested   bsd3dresourcecreator.cpp:1586
namespace f4m_141d4a6e0 {
extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence
extern ID3D11Device* DAT_146542b90;   // pDeviceProxy (anonymous namespace)
extern volatile int BSGraphics_PresentBarrier;             // meaning unknown: device calls wait while it is set


class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

class BSThread
{
public:
    virtual ~BSThread();

protected:
    virtual unsigned int ThreadProc() = 0;

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
};

class BSSemaphore
{
public:
    HANDLE hSemaphore;   // name is a guess
};

class BSEventFlag
{
public:
    HANDLE hEvent;
};

template <class T> struct BSTAtomicValue;

template <> struct BSTAtomicValue<unsigned int>
{
    BSTAtomicValue() : value(0) {}

    unsigned int value;   // name is a guess
};

template <> struct BSTAtomicValue<unsigned __int64>
{
    BSTAtomicValue() : value(0) {}

    unsigned __int64 value;   // name is a guess
};

class BSNonReentrantSpinLock
{
public:
    unsigned int uiLockCount;   // name is a guess
};

namespace BSGraphics
{
    class Texture;
    class Buffer;
    struct DeferredTextureCopyInfo;
    struct ResourceCacheAllocator;

    class StructuredBuffer;

    struct ImmutableConstantBuffer
    {
        ID3D11Buffer* pBuffer;
        void* pSrcData;
        BSEventFlag* pRequestEventToWait;
        BSTAtomicValue<unsigned int> PendingRequests;
        unsigned int RefCount;
    };
}

namespace BSSmallBlockAllocatorUtil
{
    template <unsigned int SIZE, class Allocator, class Lock> class TLockingUserPool
    {
    public:
        void Deallocate(void* pMemory);
    };
}

namespace BSGraphics
{
    template <class T> class ResourceCache
    {
    public:
        // Storage for the pool object that Init builds in place.
        uint64_t uiUnknown00;   // meaning unknown
        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        uint64_t uiUnknown20;   // meaning unknown
        uint64_t uiUnknown28;   // meaning unknown
        uint64_t uiUnknown30;   // meaning unknown
        uint64_t uiUnknown38;   // meaning unknown
        void* pPool;            // name is a guess: the pool built in the storage above
    };
}

namespace BSTLocklessQueue
{
    template <class T, unsigned int N, unsigned int M> class PtrMultiProdCons
    {
    public:
        void Add(T* apItem);
        T* Next();

        T* apTable[N];
        __declspec(align(128)) unsigned int uiUnknown0;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown1;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown2;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown3;   // meaning unknown
    };

    template <class Ptr, class T, unsigned int N, unsigned int M> class ObjQueueBase
    {
    public:
        T aEntries[N];
        Ptr kUnknownA;   // meaning unknown: queue of filled entries
        Ptr kUnknownB;   // meaning unknown: queue of free entries
    };

    template <class T, unsigned int N, unsigned int M>
    class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, 2 * N, M>, T, N, M>
    {
    };

    template <class T, unsigned int N> class PtrSingleProdCons
    {
    public:
        T* apTable[N];
        __declspec(align(128)) volatile unsigned int uiHead;   // name is a guess
        __declspec(align(128)) volatile unsigned int uiTail;   // name is a guess
    };
}

class BSD3DResourceCreator : public BSThread
{
public:
    enum ResourceType
    {
    };

    struct BufferCreationRequest
    {
        union
        {
            BSGraphics::Buffer* pBufferToProcess;
            BSGraphics::ImmutableConstantBuffer* pImmutableConstantBufferToProcess;
        };
        ResourceType TypeToCreate;
        unsigned int DataSize;
        bool bBypassHeap;
    };

    struct StructuredBufferCreationRequest
    {
        BSGraphics::StructuredBuffer* pBufferToProcess;
        void* pSrcData;
        unsigned int ElementSize;
        unsigned int ElementCount;
        bool CreateUAV;
        bool CPUReadback;
        bool Dynamic;
    };

    struct Request
    {
        unsigned int uiRequestKind;             // name is a guess: 1 constant buffer, 2 structured buffer
        BSEventFlag* pEventToSignal;            // name is a guess
        uint64_t uiUnknown10;                   // meaning unknown
        union
        {
            BufferCreationRequest kBufferRequest;                       // name is a guess
            StructuredBufferCreationRequest kStructuredBufferRequest;   // name is a guess
        };
    };

    struct ResourceToEscalatePriority
    {
        uint64_t uiUnknown00;   // meaning unknown
        uint64_t uiUnknown08;   // meaning unknown
    };

    class BufferAllocator;


private:
    virtual unsigned int ThreadProc();
    void CreateImmutableConstantBufferRequested(BufferCreationRequest& arRequestData);

public:
    BSGraphics::ResourceCache<BSGraphics::Texture> TextureCache;
    BSTLocklessQueue::ObjMultiProdCons<Request, 4096, 1> ResourceRequestQueue;
    BSTLocklessQueue::ObjMultiProdCons<ResourceToEscalatePriority, 32, 1> EscalatedResourceQueue;
    BSTLocklessQueue::PtrSingleProdCons<BSGraphics::DeferredTextureCopyInfo, 32768> DeferredTextureCopyQueue;
    BSGraphics::ResourceCache<BSGraphics::Buffer> BufferCache;
    BSGraphics::ResourceCache<BSGraphics::ImmutableConstantBuffer> ImmutableConstantBufferCache;
    BSGraphics::ResourceCache<BSGraphics::StructuredBuffer> StructuredBufferCache;
    BSGraphics::ResourceCache<BSGraphics::DeferredTextureCopyInfo> DeferredTextureCopyCache;
    BufferAllocator* pBufferAllocator;
    BSEventFlag* pEventFlagsA;
    BSGraphics::Buffer* pIssueCopyHead;
    BSGraphics::Buffer** ppIssueCopyTail;
    ID3D11Buffer* pCopyBuffer;
    BSSemaphore RequestAvailable;
    BSEventFlag RequestAdded;
    BSTAtomicValue<unsigned __int64> CurrentEventFlagIndex;
    BSNonReentrantSpinLock IssueCopyLock;
    unsigned int CopyBufferPos;
    volatile bool bRunThread;
    volatile bool bActive;
};

// src: PC_PDB_2019 0x141d4a6e0
void BSD3DResourceCreator::CreateImmutableConstantBufferRequested(BufferCreationRequest& arRequestData)
{
    BSGraphics::ImmutableConstantBuffer* pBuffer = arRequestData.pImmutableConstantBufferToProcess;
    if (pBuffer->RefCount > 1)
    {
        D3D11_BUFFER_DESC desc;
        desc.Usage = D3D11_USAGE_IMMUTABLE;
        desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        desc.CPUAccessFlags = 0;
        desc.MiscFlags = 0;
        desc.StructureByteStride = 0;
        desc.ByteWidth = arRequestData.DataSize;

        D3D11_SUBRESOURCE_DATA srd;
        srd.pSysMem = pBuffer->pSrcData;
        srd.SysMemPitch = arRequestData.DataSize;

        while (BSGraphics_PresentBarrier)
            Sleep(1);
        DAT_146542b90->CreateBuffer(&desc, &srd, &pBuffer->pBuffer);
    }

    MemoryManager::GetSingleton().Deallocate(pBuffer->pSrcData, false);
    _InterlockedDecrement(reinterpret_cast<long*>(&pBuffer->PendingRequests.value));
    if (_InterlockedDecrement(reinterpret_cast<long*>(&pBuffer->RefCount)) == 0)
    {
        pBuffer->pSrcData = NULL;
        ID3D11Buffer* pD3DBuffer = pBuffer->pBuffer;
        if (pD3DBuffer)
        {
            while (BSGraphics_PresentBarrier)
                Sleep(1);
            pD3DBuffer->Release();
            pBuffer->pBuffer = NULL;
        }
        typedef BSSmallBlockAllocatorUtil::TLockingUserPool<sizeof(BSGraphics::ImmutableConstantBuffer), BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock> Pool;
        static_cast<Pool*>(ImmutableConstantBufferCache.pPool)->Deallocate(pBuffer);
    }
    else
    {
        pBuffer->pSrcData = NULL;
    }
}

static_assert(offsetof(BSD3DResourceCreator, ImmutableConstantBufferCache) == 626760, "ImmutableConstantBufferCache offset");
static_assert(sizeof(BSGraphics::ImmutableConstantBuffer) == 32, "ImmutableConstantBuffer size");
}   // namespace f4m_141d4a6e0

// @f4 0x141d4a7f0
// BSD3DResourceCreator::CreateStructuredBufferRequested   bsd3dresourcecreator.cpp:1622
namespace f4m_141d4a800 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

enum D3D11_USAGE {
    D3D11_USAGE_DEFAULT = 0,
    D3D11_USAGE_DYNAMIC = 2,
    D3D11_USAGE_STAGING = 3
};

enum D3D11_BIND_FLAG {
    D3D11_BIND_SHADER_RESOURCE = 0x8,
    D3D11_BIND_UNORDERED_ACCESS = 0x80
};

enum D3D11_CPU_ACCESS_FLAG {
    D3D11_CPU_ACCESS_WRITE = 0x10000,
    D3D11_CPU_ACCESS_READ = 0x20000
};

enum D3D11_RESOURCE_MISC_FLAG {
    D3D11_RESOURCE_MISC_BUFFER_STRUCTURED = 0x40
};

struct D3D11_BUFFER_DESC {
    uint32_t ByteWidth;
    uint32_t Usage;
    uint32_t BindFlags;
    uint32_t CPUAccessFlags;
    uint32_t MiscFlags;
    uint32_t StructureByteStride;
};

struct D3D11_SUBRESOURCE_DATA {
    const void* pSysMem;
    uint32_t SysMemPitch;
    uint32_t SysMemSlicePitch;
};

struct D3D11_SHADER_RESOURCE_VIEW_DESC;
struct D3D11_UNORDERED_ACCESS_VIEW_DESC;
struct ID3D11Buffer;
struct ID3D11ShaderResourceView;
struct ID3D11UnorderedAccessView;

struct ID3D11Device {
    virtual long QueryInterface(const void* riid, void** ppvObject) = 0;
    virtual uint32_t AddRef() = 0;
    virtual uint32_t Release() = 0;
    virtual long CreateBuffer(const D3D11_BUFFER_DESC* pDesc, const D3D11_SUBRESOURCE_DATA* pInitialData, ID3D11Buffer** ppBuffer) = 0;
    virtual void CreateTexture1D() = 0;
    virtual void CreateTexture2D() = 0;
    virtual void CreateTexture3D() = 0;
    virtual long CreateShaderResourceView(ID3D11Buffer* pResource, const D3D11_SHADER_RESOURCE_VIEW_DESC* pDesc, ID3D11ShaderResourceView** ppSRView) = 0;
    virtual long CreateUnorderedAccessView(ID3D11Buffer* pResource, const D3D11_UNORDERED_ACCESS_VIEW_DESC* pDesc, ID3D11UnorderedAccessView** ppUAView) = 0;
};

struct ComputeBuffer {
    ID3D11Buffer* d3dBuffer;
    ID3D11ShaderResourceView* srv;
    ID3D11UnorderedAccessView* uav;
    ID3D11Buffer* stagingBuffer;
    uint8_t pad20[0x10];
    long pendingCount;
    uint32_t pad34;
    uint32_t refCount;
};

struct CreateComputeBufferData {
    ComputeBuffer* buffer;
    void* initialData;
    uint32_t elementSize;
    uint32_t elementCount;
    bool createUAV;
    bool createStaging;
    bool isDynamic;
};

extern volatile uint32_t BSGraphics_PresentBarrier;
extern ID3D11Device* DAT_146542b90;
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern uint8_t BSGraphics_gRenderer;

extern void MemoryManager_UpdateInitState(MemoryManager* mgr, uint32_t* state);
extern void BSGraphics_Renderer_DecRef(void* mgr, ComputeBuffer* buffer);

static ID3D11Device* GetD3DDevice() {
    while (BSGraphics_PresentBarrier != 0) {
        Sleep(1);
    }
    return DAT_146542b90;
}

static MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

namespace BSGraphics {

// Creates a D3D11 structured buffer, optional UAV, SRV, and optional staging buffer, then frees initial data and
// releases the creation reference.  // src: reasoned name
void CreateStructuredBuffer(void*, CreateComputeBufferData* request) {
    ComputeBuffer* buffer = request->buffer;
    if (buffer->refCount > 1) {
        D3D11_BUFFER_DESC desc;
        desc.ByteWidth = request->elementCount * request->elementSize;
        desc.Usage = request->isDynamic ? D3D11_USAGE_DYNAMIC : D3D11_USAGE_DEFAULT;
        desc.BindFlags = (request->createUAV ? D3D11_BIND_UNORDERED_ACCESS : 0u) | D3D11_BIND_SHADER_RESOURCE;
        desc.CPUAccessFlags = request->isDynamic ? D3D11_CPU_ACCESS_WRITE : 0u;
        desc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_STRUCTURED;
        desc.StructureByteStride = request->elementSize;

        D3D11_SUBRESOURCE_DATA initData;
        initData.pSysMem = request->initialData;

        GetD3DDevice()->CreateBuffer(&desc, request->initialData ? &initData : 0, &buffer->d3dBuffer);

        if (request->createUAV) {
            GetD3DDevice()->CreateUnorderedAccessView(buffer->d3dBuffer, 0, &buffer->uav);
        }

        GetD3DDevice()->CreateShaderResourceView(buffer->d3dBuffer, 0, &buffer->srv);

        if (request->createStaging) {
            D3D11_BUFFER_DESC stagingDesc;
            stagingDesc.ByteWidth = request->elementCount * request->elementSize;
            stagingDesc.Usage = D3D11_USAGE_STAGING;
            stagingDesc.BindFlags = 0u;
            stagingDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE | D3D11_CPU_ACCESS_READ;
            stagingDesc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_STRUCTURED;
            stagingDesc.StructureByteStride = request->elementSize;
            GetD3DDevice()->CreateBuffer(&stagingDesc, 0, &buffer->stagingBuffer);
        }
    }

    void* initialData = request->initialData;
    GetMemoryManager()->Deallocate(initialData, false);
    _InterlockedDecrement(&buffer->pendingCount);
    BSGraphics_Renderer_DecRef(&BSGraphics_gRenderer, buffer);
}

}
}   // namespace f4m_141d4a800
