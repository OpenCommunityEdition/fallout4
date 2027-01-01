#include "f4_common.h"
#include <algorithm>
#include <windows.h>

// @f4 0x141d48dc0
// BSD3DResourceCreator::~BSD3DResourceCreator   bsd3dresourcecreator.cpp:765
namespace f4m_141d48dd0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

struct LockedHandle;
void LockedHandle_Close(LockedHandle* apHandle);

class BSThread
{
public:
    virtual ~BSThread();
    char pad08[0x48];
};

class BSEventFlag
{
public:
    ~BSEventFlag() { CloseHandle(hEvent); }
    void Set() { SetEvent(hEvent); }

    HANDLE hEvent;
};

class BSSemaphore
{
public:
    ~BSSemaphore() { CloseHandle(hSemaphore); }

    HANDLE hSemaphore;
};

namespace BSGraphics
{
    class Texture;
    class Buffer;
    class ImmutableConstantBuffer;
    class StructuredBuffer;
    class DeferredTextureCopyInfo;

    class IResourcePool
    {
    public:
        virtual ~IResourcePool();
    };

    template <class T>
    class ResourceCache
    {
    public:
        void Shutdown()
        {
            pPool->~IResourcePool();
            pPool = 0;
        }

        char pad00[0x40];
        IResourcePool* pPool;
    };
}

namespace BSSmallBlockAllocatorUtil
{
    class UserPoolBase
    {
    public:
        virtual ~UserPoolBase();
        char pad08[0x38];
    };
}

class BSD3DResourceCreator : public BSThread
{
public:
    virtual ~BSD3DResourceCreator();

    class BufferAllocator
    {
    public:
        class D3DBufferHeap
        {
        public:
            D3DBufferHeap();
            ~D3DBufferHeap();
            char pad00[0x130];
        };

        void operator delete(void* apMemory)
        {
            MemoryManager::GetSingleton().Deallocate(apMemory, false);
        }

        D3DBufferHeap Heaps[8];
        BSSmallBlockAllocatorUtil::UserPoolBase Pool;
    };

    BSGraphics::ResourceCache<BSGraphics::Texture> TextureCache;   // 50
    char pad098[0x68];
    char ResourceRequestQueue[0x58400];                             // 100
    char EscalatedResourceQueue[0xa00];                             // 58500
    char DeferredTextureCopyQueue[0x40100];                         // 58f00
    BSGraphics::ResourceCache<BSGraphics::Buffer> BufferCache;      // 99000
    BSGraphics::ResourceCache<BSGraphics::ImmutableConstantBuffer> ImmutableConstantBufferCache;  // 99048
    BSGraphics::ResourceCache<BSGraphics::StructuredBuffer> StructuredBufferCache;  // 99090
    BSGraphics::ResourceCache<BSGraphics::DeferredTextureCopyInfo> DeferredTextureCopyCache;  // 990d8
    BufferAllocator* pBufferAllocator;          // 99120
    BSEventFlag* pEventFlagsA;                  // 99128
    BSGraphics::Buffer* pIssueCopyHead;         // 99130
    BSGraphics::Buffer** ppIssueCopyTail;       // 99138
    void* pCopyBuffer;                          // 99140
    BSSemaphore RequestAvailable;               // 99148
    BSEventFlag RequestAdded;                   // 99150
    unsigned __int64 CurrentEventFlagIndex;     // 99158
    unsigned int IssueCopyLock;                 // 99160
    unsigned int CopyBufferPos;                 // 99164
    volatile bool bRunThread;                   // 99168
    volatile bool bActive;                      // 99169
};

// src: PC_PDB_2019 0x141d48dd0
BSD3DResourceCreator::~BSD3DResourceCreator()
{
    bRunThread = false;
    RequestAdded.Set();
    while (bActive)
    {
        Sleep(16);
    }

    BufferCache.Shutdown();
    ImmutableConstantBufferCache.Shutdown();
    StructuredBufferCache.Shutdown();
    TextureCache.Shutdown();
    DeferredTextureCopyCache.Shutdown();

    for (unsigned int i = 0; i < 4096; ++i)
    {
        pEventFlagsA[i].~BSEventFlag();
    }
    BSEventFlag* pEventFlags = pEventFlagsA;
    MemoryManager::GetSingleton().Deallocate(pEventFlags, false);

    LockedHandle_Close((LockedHandle*)this);

    delete pBufferAllocator;
}
}   // namespace f4m_141d48dd0

// @f4 0x141d48fa0
// BSD3DResourceCreator::EscalatePriorityForResource   bsd3dresourcecreator.cpp:821
namespace f4m_141d48fb0 {
namespace BSGraphics {
class Buffer;
class StructuredBuffer;
}

namespace BSTLocklessQueue {
template <class T, unsigned int Capacity, bool MultiConsumer> class PtrMultiProdCons {
public:
    void Add(T* value);
    T* Next();

private:
    T* entries[Capacity];
    unsigned char cursorStorage[0x200];
};
}

class BSD3DResourceCreator {
public:
    enum EscalationResourceId { kBuffer, kStructuredBuffer };

    struct ResourceToEscalatePriority {
        EscalationResourceId resourceId;
        union {
            const BSGraphics::Buffer* buffer;
            const BSGraphics::StructuredBuffer* structuredBuffer;
        };
    };

    void EscalatePriorityForResource(const void* resource, EscalationResourceId resourceId);

private:
    typedef BSTLocklessQueue::PtrMultiProdCons<ResourceToEscalatePriority, 64, true> EscalationQueue;
    unsigned char precedingState[0x58700];
    EscalationQueue pendingEscalations;
    EscalationQueue freeEscalations;
};

// src: PC_PDB_2019 0x141d48fb0
void BSD3DResourceCreator::EscalatePriorityForResource(const void* resource, EscalationResourceId resourceId)
{
    ResourceToEscalatePriority* request = freeEscalations.Next();
    if (request) {
        request->resourceId = resourceId;
        switch (resourceId) {
        case kBuffer:
            request->buffer = static_cast<const BSGraphics::Buffer*>(resource);
            break;
        case kStructuredBuffer:
            request->structuredBuffer = static_cast<const BSGraphics::StructuredBuffer*>(resource);
            break;
        }
        pendingEscalations.Add(request);
    }
}
}   // namespace f4m_141d48fb0
