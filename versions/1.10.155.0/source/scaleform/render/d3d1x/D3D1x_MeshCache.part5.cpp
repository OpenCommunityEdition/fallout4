#include "f4_common.h"
#include <stdint.h>
#include <d3d11.h>

// @f4 0x142338760
// Scaleform::Render::MeshCacheListSet::GetSlotSize   render_meshcache.h:280
namespace f4m_142338770 {
// A 24-byte record whose first member is a pointer.
struct Record24_142338770
{
	void* m_object;  // 00
	void* m_unk08;   // 08
	void* m_unk10;   // 10
};

// The object of the record after the one at the index.
void* Render_MeshCacheListSet_GetSlotSize(Record24_142338770* a_records, int a_index)
{
	return a_records[a_index + 1].m_object;
}
}   // namespace f4m_142338770

// @f4 0x142338770
// Scaleform::Render::MeshCacheListSet::GetSlots   render_meshcache.h:279
namespace f4m_142338780 {
struct Self142338780 {
    void* f00;
    char value08;
};

void* Render_MeshCacheListSet_GetSlots(Self142338780* self) {
    return &self->value08;
}
}   // namespace f4m_142338780

// @f4 0x142338900
// Scaleform::Render::D3D1x::MeshCache::Initialize   d3d1x_meshcache.cpp:65
namespace f4m_142338910 {
// src: PC_PDB_2019 0x142338910
namespace Scaleform {
class MemoryHeap;

template <class T>
class Ptr {
public:
    T* pObject;
    Ptr& operator=(T* p) {
        if (p)
            p->AddRef();
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }
};

namespace Render {

struct MeshCacheParams {
    unsigned __int64 StagingBufferSize;
    unsigned __int64 StagingBufferPrepSize;
    unsigned int MaxDrawCalls;
    unsigned int InstancingThreshold;
    unsigned int f58;
    unsigned int MaxVerticesSizeInBatch;
    unsigned int MaxIndicesSizeInBatch;
};

class MeshStagingBuffer {
public:
    bool Initialize(MemoryHeap*, unsigned __int64);
    char pad[0x38];
};

class MeshBuffer {
public:
    enum AllocType { AllocDefault = 0 };
};

class MeshCache {
public:
    char pad00[0x10];
    MemoryHeap* pHeap;
    char pad18[8];
    unsigned __int64 p20;
    char pad28[0x18];
    MeshCacheParams Params;
    MeshStagingBuffer StagingBuffer;
};

namespace D3D1x {
class ShaderManager {
public:
    bool HasInstancingSupport() const;
};

class MeshCache : public Render::MeshCache {
    Ptr<ID3D11Device> pDevice;
    Ptr<ID3D11DeviceContext> pDeviceContext;
    ShaderManager* pShaderManager;
public:
    void Reset();
private:
    bool createMaskEraseBatchVertexBuffer(ID3D11Device*);
    bool allocCacheBuffers(unsigned __int64, MeshBuffer::AllocType, unsigned int);
public:
    bool Initialize(ID3D11Device*, ID3D11DeviceContext*, ShaderManager*);
    static void fixParams(MeshCacheParams* p);
};


inline void MeshCache::fixParams(MeshCacheParams* p) {
    p->StagingBufferPrepSize = 0x40000;
    p->MaxDrawCalls = (p->MaxDrawCalls < 0x18) ? p->MaxDrawCalls : 0x18;
    if (p->MaxDrawCalls < 1)
        p->MaxDrawCalls = 1;

    unsigned __int64 bytes = ((unsigned __int64)p->MaxVerticesSizeInBatch + (unsigned __int64)p->MaxIndicesSizeInBatch * 2) * 2;
    if (bytes > p->StagingBufferSize)
        p->StagingBufferSize = bytes;
}

bool MeshCache::Initialize(ID3D11Device* pdevice,
                           ID3D11DeviceContext* pcontext,
                           ShaderManager* psm)
{
    pDevice = pdevice;
    pDeviceContext = pcontext;
    pShaderManager = psm;
    fixParams(&Params);

    if (!pShaderManager->HasInstancingSupport())
        Params.InstancingThreshold = 0;

    bool ok = true;
    if (!StagingBuffer.Initialize(pHeap, Params.StagingBufferSize))
        ok = false;
    else if (!createMaskEraseBatchVertexBuffer(pdevice)) {
        Reset();
        ok = false;
    } else if (p20 && !allocCacheBuffers(p20, static_cast<MeshBuffer::AllocType>(ok), 0)) {
        Reset();
        ok = false;
    }
    return ok;
}
} } }
}   // namespace f4m_142338910

// @f4 0x142338ab0
// Scaleform::Render::D3D1x::MeshBuffer::Lock   d3d1x_meshcache.h:145
namespace f4m_142338ac0 {
struct ChainHandler_142338ac0 {
    virtual void unk00();
    virtual void unk08();
    virtual bool unk10(void* ctx);
};

struct ChainNode_142338ac0 {
    char unk00[0x28];
    void* target;
    char unk30[0x08];
    ChainNode_142338ac0* next;
};

struct ChainHead_142338ac0 {
    ChainNode_142338ac0* head;
};

void* D3D1x_MeshBuffer_Lock(ChainNode_142338ac0* owner, ChainHead_142338ac0* list, void* ctx)
{
    if (owner->target == 0) {
        ChainHandler_142338ac0* handler = (ChainHandler_142338ac0*)owner;
        if (!handler->unk10(ctx)) {
            return 0;
        }
        owner->next = list->head;
        list->head = owner;
    }
    return owner->target;
}
}   // namespace f4m_142338ac0

// @f4 0x142338b00
// Scaleform::Render::D3D1x::MeshCache::LockBuffers   d3d1x_meshcache.cpp:353
namespace f4m_142338b10 {
uint8_t D3D1x_MeshCache_LockBuffers(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1e0) = 1;
    *reinterpret_cast<uint64_t*>(arg1 + 0x1e8) = 0;
    if (value1 == 0) {
        return 1;
    }
    *reinterpret_cast<uint32_t*>(value1 + 0x10) = (*reinterpret_cast<const uint32_t*>(value1 + 0x10) | 1);
    return 1;
}
}   // namespace f4m_142338b10

// @f4 0x142338b30
// Scaleform::Render::MeshCache::PostUpdateMesh   render_meshcache.h:654
namespace f4m_142338b40 {
// Does nothing (an empty override or callback).
void Render_MeshCache_PostUpdateMesh()
{
}
}   // namespace f4m_142338b40

// @f4 0x142338dc0
// Scaleform::ArrayData<Scaleform::Render::D3D1x::MeshBuffer *,Scaleform::AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer *,2>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_142338dd0 {
void Scaleform_ArrayDataBase_Reserve(void* obj, void* array, uint64_t newCapacity);

struct GrowableArray {
    void** data;        // +0x00
    uint64_t count;     // +0x08
    uint64_t capacity;  // +0x10
};

static inline void Resize(GrowableArray* array, uint64_t newCount)
{
    if (newCount < array->count) {
        if (newCount < (array->capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve(array, array, newCount);
        }
    } else if (newCount > array->capacity) {
        Scaleform_ArrayDataBase_Reserve(array, array, newCount + (newCount >> 2));
    }
    array->count = newCount;
}

void Scaleform_ArrayData_PushBack(GrowableArray* array, void** value)
{
    Resize(array, array->count + 1);
    void** slot = &array->data[array->count - 1];
    if (slot != 0) {
        *slot = *value;
    }
}
}   // namespace f4m_142338dd0

// @f4 0x142338f00
// Scaleform::ArrayDataBase<Scaleform::Render::D3D1x::MeshBuffer *,Scaleform::AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer *,2>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_142338f10 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace Render {
namespace D3D1x {
class MeshBuffer;
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142338f10
template <>
void ArrayDataBase<Scaleform::Render::D3D1x::MeshBuffer*, AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::D3D1x::MeshBuffer**)Allocator::Realloc(Data, sizeof(Scaleform::Render::D3D1x::MeshBuffer*) * newCapacity);
        } else {
            Data = (Scaleform::Render::D3D1x::MeshBuffer**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::D3D1x::MeshBuffer*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142338f10

// @f4 0x142338fa0
// Scaleform::Render::D3D1x::MeshCache::Reset   d3d1x_meshcache.cpp:94
namespace f4m_142338fb0 {
// Scaleform::Render::D3D1x::MeshCache::Reset
// Frees every cached vertex and index buffer, drops the chunk list and releases the
// D3D objects the cache created.

extern "C" void Render_MeshCacheListSet_EvictAll(void* cacheList);                                  // MeshCacheListSet::EvictAll
extern "C" void Scaleform_AllocAddr_RemoveSegment(void* allocator, uint64_t address, uint64_t size); // AllocAddr::RemoveSegment
extern "C" void Render_MeshStagingBuffer_Reset(void* stagingBuffer);                              // MeshStagingBuffer::Reset

// Minimal COM interface of the objects the cache keeps; only Release (third slot) is used here.
struct D3D11Unknown {
    virtual int32_t QueryInterface(const void* iid, void** object) = 0;
    virtual uint32_t AddRef() = 0;
    virtual uint32_t Release() = 0;
};

// Owning pointer to a COM object; dropping the pointer releases it.  src: PDB 1.10.155 (Scaleform::Ptr)
template <class T>
struct Ptr {
    T* pObject;

    void SetNull()
    {
        if (pObject != nullptr)
            pObject->Release();
        pObject = nullptr;
    }
};

struct MeshBuffer;

// Doubly linked list node.  src: PDB 1.10.155
struct ListNode {
    MeshBuffer* pPrev;
    MeshBuffer* pNext;
};

// A cached D3D buffer; the node it is linked by sits eight bytes into the object.  src: PDB 1.10.155
struct MeshBuffer : ListNode {
    virtual ~MeshBuffer();

    uint32_t Arena;          // +0x18
    uint32_t Type;           // +0x1c
    uint64_t Size;           // +0x20
    void* pData;             // +0x28
    uint64_t Index;          // +0x30
    MeshBuffer* pNextLock;   // +0x38
};

// Intrusive list of buffers; the root's links point at the root node's owner.  src: PDB 1.10.155
struct MeshBufferList {
    ListNode Root;
};

// Element store of a buffer set.  src: PDB 1.10.155
struct MeshBufferArrayData {
    MeshBuffer** Data;       // +0x00
    uint64_t Size;           // +0x08
    uint64_t Capacity;       // +0x10
};

// Address allocator of a buffer set.  src: PDB 1.10.155
struct AllocAddr {
    uint64_t fields[3];
};

// One buffer set: the live buffers, their allocator and the bytes reserved.  src: PDB 1.10.155
struct MeshBufferSet {
    void* __vftable;             // +0x00
    MeshBufferArrayData Buffers; // +0x08
    AllocAddr Allocator;         // +0x20
    uint64_t Granularity;        // +0x38
    uint64_t TotalSize;          // +0x40
};

// Staging buffer the cache copies batch data through.  src: PDB 1.10.155
struct MeshStagingBuffer {
    unsigned char* pBuffer;   // +0x00
    uint64_t BufferSize;      // +0x08
    uint64_t TotalPinnedSize; // +0x10
    uint64_t PinSizeLimit;    // +0x18
    char MeshList[0x10];      // +0x20 staging node list root
};

// List set of the cache items.  src: PDB 1.10.155
struct MeshCacheListSet {
    char data[0x98];
};

struct MeshCache {
    void Reset();

    char Base[0x68];                            // +0x000 Render::MeshCache up to the staging buffer
    MeshStagingBuffer StagingBuffer;            // +0x068
    char pad98[8];                              // +0x098
    Ptr<D3D11Unknown> pDevice;                  // +0x0a0
    Ptr<D3D11Unknown> pDeviceContext;           // +0x0a8
    char padB0[8];                              // +0x0b0 pShaderManager
    MeshCacheListSet CacheList;                 // +0x0b8
    MeshBufferSet VertexBuffers;                // +0x150
    MeshBufferSet IndexBuffers;                 // +0x198
    bool Locked;                                // +0x1e0
    char pad1e1[7];                             // +0x1e1
    uint64_t VBSizeEvictedInLock;               // +0x1e8
    MeshBuffer* pLockedBufferFirst;             // +0x1f0
    MeshBufferList ChunkBuffers;                // +0x1f8
    MeshBufferList PendingDestructionBuffers;   // +0x208
    Ptr<D3D11Unknown> pMaskEraseBatchVertexBuffer; // +0x218
};

// The owner of a list node: the object holding it starts eight bytes before the node.
inline MeshBuffer* ListNodeOwner(ListNode* pNode)
{
    return pNode != nullptr ? (MeshBuffer*)((char*)pNode - 8) : nullptr;
}

void MeshCache::Reset()
{
    if (this->pDevice.pObject != nullptr)
    {
        Render_MeshCacheListSet_EvictAll(&this->CacheList);

        for (uint64_t i = 0; i < this->VertexBuffers.Buffers.Size; ++i)
        {
            MeshBuffer* pBuffer = this->VertexBuffers.Buffers.Data[i];
            if (pBuffer != nullptr)
            {
                Scaleform_AllocAddr_RemoveSegment(&this->VertexBuffers.Allocator, pBuffer->Index << 24, (pBuffer->Size + 15) >> 4);
                this->VertexBuffers.TotalSize -= pBuffer->Size;
                this->VertexBuffers.Buffers.Data[pBuffer->Index] = nullptr;
                delete pBuffer;
            }
        }
        for (uint64_t i = 0; i < this->IndexBuffers.Buffers.Size; ++i)
        {
            MeshBuffer* pBuffer = this->IndexBuffers.Buffers.Data[i];
            if (pBuffer != nullptr)
            {
                Scaleform_AllocAddr_RemoveSegment(&this->IndexBuffers.Allocator, pBuffer->Index << 24, (pBuffer->Size + 15) >> 4);
                this->IndexBuffers.TotalSize -= pBuffer->Size;
                this->IndexBuffers.Buffers.Data[pBuffer->Index] = nullptr;
                delete pBuffer;
            }
        }

        ListNode* pRoot = &this->ChunkBuffers.Root;
        MeshBuffer* pChunkOwner = ListNodeOwner(pRoot);
        pRoot->pPrev = pChunkOwner;
        pRoot->pNext = pChunkOwner;
    }

    this->pMaskEraseBatchVertexBuffer.SetNull();
    this->pDevice.SetNull();
    this->pDeviceContext.SetNull();

    return Render_MeshStagingBuffer_Reset(&this->StagingBuffer);
}
}   // namespace f4m_142338fb0
