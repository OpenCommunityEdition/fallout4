#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include <d3d11.h>
#include <string.h>

// @f4 0x141d4dcb0
// BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::AllocateD3DBuffer   bsd3dresourcecreator.cpp:581
namespace f4m_141d4dcc0 {
extern void (__stdcall *imp_Sleep)(unsigned long);

struct Desc_141d4dcc0 {
    uint64_t flags;
    uint64_t id;
    uint64_t size;
};

class Factory_141d4dcc0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void Create(const Desc_141d4dcc0* desc, void* a, void* b);
};

extern volatile int BSGraphics_PresentBarrier;
extern Factory_141d4dcc0* DAT_146542b90;

void BufferAllocator_D3DBufferHeap_AllocateD3DBuffer(char* self)
{
    Desc_141d4dcc0 desc;
    desc.flags = 0x8000000;
    desc.id = 0x8b;
    desc.size = 0x20;
    while (BSGraphics_PresentBarrier)
        imp_Sleep(1);
    DAT_146542b90->Create(&desc, 0, self + 0x120);
}
}   // namespace f4m_141d4dcc0

// @f4 0x141d4dd20
// BSD3DResourceCreator::BufferAllocator::AllocateFor   bsd3dresourcecreator.cpp:676
namespace f4m_141d4dd30 {
class BSEventFlag;

namespace BSGraphics {
    class Buffer {
    public:
        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize, uiDataSize, uiRefCount;
        unsigned int SRAcquire, UAVAcquire, PendingRequests, DataOffset;
        bool InvalidCpuData, HeapAllocated;
        volatile bool PendingCopy;
    };
}

class BSD3DResourceCreator {
public:
    class BufferAllocator {
    public:
        class D3DBufferHeap {
        public:
            bool TryAlloc(BSGraphics::Buffer* __restrict apBuffer);
            unsigned char unk000[0x120];
            ID3D11Buffer* backingBuffer;
            unsigned int freeBytes;
        };
        bool AllocateFor(BSGraphics::Buffer* __restrict apBuffer);
        D3DBufferHeap HeapA[8];
        unsigned char StoreBlockAllocator[0x40];
        unsigned int CurrAllocHeap, HeapsInUse;
    };
};

struct BufferBlock {
    unsigned char unk000[0x50];
    unsigned int offset;
    unsigned int size : 29;
    unsigned int flags : 3;
};

extern "C" BufferBlock* BufferAllocator_D3DBufferHeap_AllocateBlock(BSD3DResourceCreator::BufferAllocator::D3DBufferHeap*, unsigned int, unsigned int);
extern ID3D11Device* DAT_146542b90;
extern volatile unsigned int BSGraphics_PresentBarrier;

inline bool BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::TryAlloc(BSGraphics::Buffer* __restrict apBuffer)
{
    const unsigned int heapSize = 128 * 1024 * 1024;
    bool success = false;
    if (apBuffer->uiMaxDataSize < heapSize && freeBytes >= apBuffer->uiMaxDataSize) {
        if (!backingBuffer) {
            D3D11_BUFFER_DESC desc = {
                heapSize, D3D11_USAGE_DEFAULT,
                D3D11_BIND_VERTEX_BUFFER | D3D11_BIND_INDEX_BUFFER |
                D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS,
                0, D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS, 0
            };
            while (BSGraphics_PresentBarrier)
                Sleep(1);
            DAT_146542b90->CreateBuffer(&desc, 0, &backingBuffer);
        }
        BufferBlock* block = BufferAllocator_D3DBufferHeap_AllocateBlock(this, apBuffer->uiMaxDataSize, 16);
        if (block) {
            apBuffer->pBuffer = backingBuffer;
            apBuffer->HeapAllocated = true;
            apBuffer->uiMaxDataSize = block->size;
            apBuffer->DataOffset = block->offset;
            success = true;
        }
    }
    return success;
}

// src: PC_PDB_2019 0x141d4dd30
bool BSD3DResourceCreator::BufferAllocator::AllocateFor(BSGraphics::Buffer* __restrict apBuffer)
{
    unsigned int visited = 0;
    bool allocated = HeapA[CurrAllocHeap].TryAlloc(apBuffer);
    while (!allocated && ++visited < HeapsInUse) {
        if (++CurrAllocHeap == HeapsInUse)
            CurrAllocHeap = 0;
        D3DBufferHeap& heap = HeapA[CurrAllocHeap];
        allocated = heap.TryAlloc(apBuffer);
    }
    if (!allocated && HeapsInUse < 8) {
        CurrAllocHeap = HeapsInUse++;
        allocated = HeapA[CurrAllocHeap].TryAlloc(apBuffer);
    }
    return allocated;
}
}   // namespace f4m_141d4dd30

// @f4 0x141d4ded0
// BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::Request,8192,1>::Clear   bstlocklessqueue.h:202
namespace f4m_141d4dee0 {
// BSTLocklessQueue_PtrMultiProdCons_Clear: clears the object's 0x10000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_141d4dee0 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_141d4dee0 {
    void BSTLocklessQueue_PtrMultiProdCons_Clear();

    uint64_t       table[0x2000];  // 0
    Bucket_141d4dee0 buckets[4];    // 10000
};

void Object_141d4dee0::BSTLocklessQueue_PtrMultiProdCons_Clear()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_141d4dee0

// @f4 0x141d4df10
// BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::ResourceToEscalatePriority,64,1>::Clear   bstlocklessqueue.h:202
namespace f4m_141d4df20 {
// BSTLocklessQueue_PtrMultiProdCons_Clear_2: clears the object's 0x200-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_141d4df20 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_141d4df20 {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_2();

    uint64_t       table[0x40];  // 0
    Bucket_141d4df20 buckets[4];    // 200
};

void Object_141d4df20::BSTLocklessQueue_PtrMultiProdCons_Clear_2()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_141d4df20

// @f4 0x141d4df50
// BSTLocklessQueue::PtrSingleProdCons<BSGraphics::DeferredTextureCopyInfo,32768>::Clear   bstlocklessqueue.h:101
namespace f4m_141d4df60 {
// src: REASONED clears the ring storage and resets its indices.
void ClearRingStorage40000And2Indices(uint32_t* fields) {
    memset(fields, 0, 0x40000);
    fields[65536] = 0;
    fields[65568] = 0;
}
}   // namespace f4m_141d4df60

// @f4 0x141d4dfa0
// BSSmallBlockAllocatorUtil::TLockingUserPool<64,BSGraphics::ResourceCacheAllocator,BSNonReentrantSpinLock>::Deallocate   bssmallblockallocator.h:419
namespace f4m_141d4dfb0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSmallBlockAllocator;

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    union {
        uint32_t uiLock;
        long lLock;
    };

    __forceinline void Lock()
    {
        SpinBackoff spin;
        if (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            do {
                spin.Wait();
            } while (_InterlockedCompareExchange(&lLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    __forceinline void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

namespace BSSmallBlockAllocatorUtil {

struct BlockPage;

struct Pool {
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    uint32_t TotalFreeBlocks;
    uint32_t TotalAllocatedBlocks;
    uint32_t TotalBytes;
    uint32_t ElementSize;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase();

protected:
    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    uint32_t InitialReserve;
    uint32_t BatchModeEnableCount;

    void* BaseAllocate();
    void BaseDeallocate(void* apPtr);
};

template <class TAlloc>
class ExternalAllocHelper {
public:
    void* ExternalAlloc(Pool& arPool);
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

template <int N, class TAlloc, class TLock>
class TLockingUserPool : public UserPoolBase, public ExternalAllocHelper<TAlloc> {
public:
    TLock MyLock;

    void* Allocate();
    void Deallocate(void* apPtr);
};

// src: PC_PDB_2019 0x141d4dfb0
template <>
void TLockingUserPool<64, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Deallocate(void* apPtr)
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        BaseDeallocate(apPtr);
    } else {
        this->ExternalDealloc(apPtr, MyPool);
    }
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace f4m_141d4dfb0
