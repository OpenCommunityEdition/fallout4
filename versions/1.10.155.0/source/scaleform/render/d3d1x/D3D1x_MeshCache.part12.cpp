#include "f4_common.h"
#include <stdint.h>

// @f4 0x142336950
// Scaleform::Render::MeshCache::fillMaskEraseVertexBuffer<Scaleform::Render::VertexXY16fAlpha>   render_meshcache.h:697
namespace f4m_142336960 {
namespace Scaleform { namespace Render {

struct VertexXY16fAlpha
{
    float x, y;
    unsigned char Alpha[4];
};

class MeshCache
{
protected:
    template <class VertexType>
    static void fillMaskEraseVertexBuffer(VertexType* pbuffer, unsigned int count);
};

// src: PC_PDB_2019 0x142336960
template <class VertexType>
void MeshCache::fillMaskEraseVertexBuffer(VertexType* pbuffer, unsigned int count)
{
    for (unsigned int i = 0; i < count; i++)
    {
        for (unsigned char j = 0; j < 6; j++)
        {
            VertexType& v = pbuffer[i * 6 + j];
            v.Alpha[0] = (unsigned char)i;
            v.Alpha[1] = (unsigned char)i;
            v.Alpha[2] = (unsigned char)i;
            v.Alpha[3] = (unsigned char)i;
        }
        unsigned int base = i * 6;
        pbuffer[base].x = 0; pbuffer[base].y = 1;
        pbuffer[base + 1].x = 0; pbuffer[base + 1].y = 0;
        pbuffer[base + 2].x = 1; pbuffer[base + 2].y = 0;
        pbuffer[base + 3].x = 0; pbuffer[base + 3].y = 1;
        pbuffer[base + 4].x = 1; pbuffer[base + 4].y = 0;
        pbuffer[base + 5].x = 1; pbuffer[base + 5].y = 1;
    }
}

template void MeshCache::fillMaskEraseVertexBuffer<VertexXY16fAlpha>(VertexXY16fAlpha*, unsigned int);

}}
}   // namespace f4m_142336960

// @f4 0x142337230
// Scaleform::Render::D3D1x::MeshCache::~MeshCache   d3d1x_meshcache.cpp:58
namespace f4m_142337240 {
struct Object;
class Type1_218;
class Type_146577eb0;
class Type3_a8;
class Type4_a0;

struct Member170_Object
{
	char data[0x28];
};

struct Member1b8_Object
{
	char data[0x60];
};

struct Object
{
	char* p0;
	char* p8;
	char pad10[0x90];
	Type4_a0* pa0;
	Type3_a8* pa8;
	char padb0[0xa0];
	char* p150;
	unsigned __int64 u158;
	char pad160[0x10];
	Member170_Object k170;
	char* p198;
	unsigned __int64 u1a0;
	char pad1a8[0x10];
	Member1b8_Object k1b8;
	Type1_218* p218;
};

class Type1_218
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(unsigned __int64);
};

class Type3_a8
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
};

class Type4_a0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
};

extern char DAT_142eeb6a0[];
extern char DAT_142eeb718[];
extern char DAT_142eeb5d0[];
extern Type_146577eb0* Scaleform_Memory_pGlobalHeap;
void D3D1x_MeshCache_Reset();
void Scaleform_AllocAddr_dtor(void*);
void Render_MeshCache_dtor(Object*);

void D3D1x_MeshCache_dtor(Object* apThis)
{
	apThis->p0 = DAT_142eeb6a0;
	apThis->p8 = DAT_142eeb718;
	D3D1x_MeshCache_Reset();
	Type1_218* v0 = (Type1_218*)apThis->p218;
	if (v0)
	{
	v0->V2();
	}
	apThis->p198 = DAT_142eeb5d0;
	Scaleform_AllocAddr_dtor(&apThis->k1b8);
	Scaleform_Memory_pGlobalHeap->V12(apThis->u1a0);
	apThis->p150 = DAT_142eeb5d0;
	Scaleform_AllocAddr_dtor(&apThis->k170);
	Scaleform_Memory_pGlobalHeap->V12(apThis->u158);
	Type3_a8* v1 = (Type3_a8*)apThis->pa8;
	if (v1)
	{
	v1->V2();
	}
	Type4_a0* v2 = (Type4_a0*)apThis->pa0;
	if (v2)
	{
	v2->V2();
	}
	Render_MeshCache_dtor(apThis);
}
}   // namespace f4m_142337240

// @f4 0x142337610
// Scaleform::Render::D3D1x::MeshCache::`scalar deleting destructor'
namespace f4m_142337620 {
void D3D1x_MeshCache_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* D3D1x_MeshCache_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    D3D1x_MeshCache_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142337620

// @f4 0x142337720
// Scaleform::Render::D3D1x::MeshCache::AllocCacheItem   d3d1x_meshcache.cpp:646
namespace f4m_142337730 {
// src: PC_PDB_2019 0x142337730 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enum and member names of the stand-in types; layouts, vtable slot order)
// Written after the Scaleform GFx 4.3 source (MeshCache::AllocCacheItem and allocBuffer), in our own words.
struct ID3D11Device;
struct ID3D11DeviceContext;

namespace Scaleform
{
    class MemoryHeap;

    // src: PDB 1.10.155 (class: the allocator of address ranges; only the release is used)
    class AllocAddr
    {
    public:
        unsigned __int64 Alloc(unsigned __int64 size);
        unsigned __int64 Free(unsigned __int64 addr, unsigned __int64 size);

        unsigned char unknownField000[0x18];
    };

    // src: PDB 1.10.155 (the intrusive list of the library: nodes carry their own links)
    template <class NodeT>
    struct ListNode
    {
        NodeT* pPrev;
        NodeT* pNext;
    };

    template <class NodeT>
    struct List
    {
        NodeT* GetNull() { return static_cast<NodeT*>(&Root); }
        NodeT* GetFirst() { return Root.pNext; }
        bool IsNull(const NodeT* pnode) { return pnode == GetNull(); }

        void PushBack(NodeT* pnode)
        {
            pnode->pPrev = Root.pPrev;
            pnode->pNext = GetNull();
            Root.pPrev->pNext = pnode;
            Root.pPrev = pnode;
        }

        ListNode<NodeT> Root;
    };

    namespace Render
    {
        class MeshBase;

        struct VertexFormat
        {
            unsigned Size;
            void* pElements;
            void* pSysFormat;
        };

        // src: PDB 1.10.155 (enum)
        enum FenceType
        {
            FenceType_Vertex = 0,
            FenceType_Fragment = 1
        };

        // src: PDB 1.10.155 (class; the two members of the fence this code calls)
        class FenceImpl
        {
        public:
            bool IsPending(FenceType waitType) const;
            void WaitFence(FenceType waitType) const;

            unsigned char unknownField000[0x20];
        };

        // src: PDB 1.10.155 (class)
        class Fence
        {
        public:
            bool IsPending(FenceType waitType) const { return (HasData && Data) ? Data->IsPending(waitType) : false; }
            void WaitFence(FenceType waitType) const
            {
                if (HasData && Data)
                    Data->WaitFence(waitType);
            }

            FenceImpl* Data;                            // +0x0
            unsigned short RefCount;                    // +0x8
            unsigned char HasData;                      // +0xa
        };

        // src: PDB 1.10.155 (enum)
        enum MeshCacheListType
        {
            MCL_Uncached = 0,
            MCL_InFlight = 1,
            MCL_ThisFrame = 2,
            MCL_PrevFrame = 3,
            MCL_LRUTail = 4,
            MCL_PendingFree = 5,
            MCL_ItemCount = 6
        };

        // src: PDB 1.10.155 (class; the batch of cache items stays in the library)
        class MeshCacheItem : public ListNode<MeshCacheItem>
        {
        public:
            // src: PDB 1.10.155 (enum)
            enum MeshType
            {
                Mesh_Regular = 0,
                Mesh_Complex = 1,
                Mesh_Destroyed = 2
            };

            // src: PDB 1.10.155 (struct)
            struct MeshBaseContent
            {
                void* pData;
                unsigned __int64 Size;
                unsigned __int64 StrideSize;
                unsigned HashKey;
            };

            unsigned char unknownField010[0x40];
            Fence* GPUFence;                            // +0x50
        };

        // src: PDB 1.10.155 (class: the lists of cache items)
        class MeshCacheListSet
        {
        public:
            // src: PDB 1.10.155 (struct)
            struct ListSlot : public List<MeshCacheItem>
            {
                unsigned __int64 Size;
            };

            bool EvictPendingFree(AllocAddr& a, bool force = false);
            bool EvictLRU(ListSlot& list, AllocAddr& a, unsigned __int64 size);
            bool EvictLRUTillLimit(ListSlot& list, AllocAddr& a, unsigned __int64 size, unsigned __int64 limit);

            ListSlot& GetSlot(MeshCacheListType type) { return Slots[type]; }

            void* pCache;                               // +0x0
            ListSlot Slots[MCL_ItemCount];              // +0x8
        };

        // src: PDB 1.10.155 (class: a buffer of the cache; the links and the allocation type are the library's)
        class MeshBuffer : public ListNode<MeshBuffer>
        {
        public:
            // src: PDB 1.10.155 (enum)
            enum AllocType
            {
                AT_None = 0,
                AT_Reserve = 1,
                AT_Chunk = 2,
                AT_Direct = 3
            };

            virtual ~MeshBuffer();

            unsigned Arena;                             // +0x18
            AllocType Type;                             // +0x1c
            unsigned __int64 Size;                      // +0x20
            void* pData;                                // +0x28
        };

        // src: PDB 1.10.155 (struct: the limits the cache runs with)
        struct MeshCacheParams
        {
            unsigned __int64 MemReserve;
            unsigned __int64 MemLimit;
            unsigned __int64 MemGranularity;
            unsigned __int64 LRUTailSize;
            unsigned __int64 StagingBufferSize;
            unsigned __int64 VBLockEvictSizeLimit;
            unsigned MaxBatchInstances;
            unsigned InstancingThreshold;
            unsigned NoBatchVerticesSizeThreshold;
            unsigned MaxVerticesSizeInBatch;
            unsigned MaxIndicesInBatch;
        };

        namespace D3D1x
        {
            class VertexBuffer;
            class IndexBuffer;
            class MeshBuffer;

            // src: PDB 1.10.155 (struct: the singly linked list of buffers locked this frame)
            struct LockList
            {
                inline void Add(MeshBuffer* pbuffer);

                MeshBuffer* pFirst;
            };

            // src: PDB 1.10.155 (class: a mappable vertex or index buffer; the slots are named by offset except the lock)
            class MeshBuffer : public Render::MeshBuffer
            {
            public:
                virtual bool unknown008(void* pdevice);
                virtual bool DoLock(ID3D11DeviceContext* pcontext) = 0;

                unsigned char* Lock(LockList& list, ID3D11DeviceContext* pcontext)
                {
                    if (!pData)
                    {
                        if (!DoLock(pcontext))
                            return 0;
                        list.Add(this);
                    }
                    return (unsigned char*)pData;
                }

                unsigned __int64 Index;                 // +0x30
                MeshBuffer* pNextLock;                  // +0x38
            };

            void LockList::Add(MeshBuffer* pbuffer)
            {
                pbuffer->pNextLock = pFirst;
                pFirst = pbuffer;
            }

            // src: PDB 1.10.155 (class: the cache item of this renderer)
            class MeshCacheItem : public Render::MeshCacheItem
            {
            public:
                static MeshCacheItem* Create(MeshType type, MeshCacheListSet* plist, MeshBaseContent& content,
                                             VertexBuffer* pvb, IndexBuffer* pib, unsigned __int64 vbOffset,
                                             unsigned __int64 vbSize, unsigned vertexCount, unsigned __int64 ibOffset,
                                             unsigned __int64 ibSize, unsigned indexCount);
            };

            // src: PDB 1.10.155 (class: a set of buffers with one address allocator)
            class MeshBufferSet
            {
            public:
                virtual ~MeshBufferSet();
                virtual MeshBuffer* CreateBuffer(unsigned __int64 size, Render::MeshBuffer::AllocType type,
                                                 unsigned arena, MemoryHeap* pheap, ID3D11Device* pdevice);

                bool Alloc(unsigned __int64 size, MeshBuffer** pbuffer, unsigned __int64* poffset);

                // src: PDB 1.10.155 (static: bytes to allocator units of 16 bytes)
                static unsigned __int64 SizeToAllocatorUnit(unsigned __int64 size) { return (size + 15) >> 4; }

                MeshBuffer** pBufferData;               // +0x8 (the data pointer of the buffer array)
                unsigned char unknownField010[0x10];
                AllocAddr Allocator;                    // +0x20
                unsigned __int64 Granularity;           // +0x38
                unsigned __int64 TotalSize;             // +0x40
            };
        }

        // src: PDB 1.10.155 (class; the virtual slots not called here are named by offset)
        class MeshCache
        {
        public:
            // src: PDB 1.10.155 (enum)
            enum AllocResult
            {
                Alloc_Fail = 0,
                Alloc_Fail_TooBig = 1,
                Alloc_Fail_ThisFrame = 2,
                Alloc_Success = 3,
                Alloc_StateError = 4
            };

            virtual ~MeshCache();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual bool LockBuffers();
            virtual bool AreBuffersLocked() const;
            virtual void unknown038();
            // src: PDB 1.10.155 (slot name)
            virtual unsigned __int64 Evict(Render::MeshCacheItem* pitem, AllocAddr* pallocator = 0, MeshBase* pskipMesh = 0);
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual AllocResult AllocCacheItem(MeshCacheItem** pdata, unsigned char** pvertexDataStart,
                                               unsigned short** pindexDataStart, MeshCacheItem::MeshType meshType,
                                               MeshCacheItem::MeshBaseContent& mc, unsigned __int64 vertexBufferSize,
                                               unsigned vertexCount, unsigned indexCount, bool waitForCache,
                                               const VertexFormat* pformat);

            unsigned char unknownField008[0x8];
            MemoryHeap* pHeap;                          // +0x10
            void* pRQCaches;                            // +0x18
            MeshCacheParams Params;                     // +0x20
            unsigned char unknownField068[0xa0 - 0x68];
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (class)
            class MeshCache : public Render::MeshCache
            {
            public:
                virtual AllocResult AllocCacheItem(Render::MeshCacheItem** pdata, unsigned char** pvertexDataStart,
                                                   unsigned short** pindexDataStart, Render::MeshCacheItem::MeshType meshType,
                                                   Render::MeshCacheItem::MeshBaseContent& mc,
                                                   unsigned __int64 vertexBufferSize, unsigned vertexCount,
                                                   unsigned indexCount, bool waitForCache, const VertexFormat* pformat);

            private:
                // src: PDB 1.10.155 (smallest buffer granularity the library supports)
                enum
                {
                    MinSupportedGranularity = 0x4000
                };

                bool allocBuffer(unsigned __int64* poffset, Render::D3D1x::MeshBuffer** pbuffer, MeshBufferSet& mbs,
                                 unsigned __int64 size, bool waitForCache);

                unsigned __int64 getTotalSize() const { return VertexBuffers.TotalSize + IndexBuffers.TotalSize; }

                ID3D11Device* pDevice;                  // +0xa0
                ID3D11DeviceContext* pDeviceContext;    // +0xa8
                void* pShaderManager;                   // +0xb0
                MeshCacheListSet CacheList;             // +0xb8
                MeshBufferSet VertexBuffers;            // +0x150
                MeshBufferSet IndexBuffers;             // +0x198
                bool Locked;                            // +0x1e0
                unsigned __int64 VBSizeEvictedInLock;   // +0x1e8
                LockList LockedBuffers;                 // +0x1f0
                List<Render::MeshBuffer> ChunkBuffers;  // +0x1f8
                List<Render::MeshBuffer> PendingDestructionBuffers; // +0x208
                void* pMaskEraseBatchVertexBuffer;      // +0x218
            };

            // @f4-second-body 0x1423376b0
            // src: PC_PDB_2019 0x1423376b0 (function name, parameter names; written after the Scaleform GFx 4.3 source)
            bool MeshBufferSet::Alloc(unsigned __int64 size, MeshBuffer** pbuffer, unsigned __int64* poffset)
            {
                unsigned __int64 addr = Allocator.Alloc(SizeToAllocatorUnit(size));
                if (addr == (unsigned __int64)-1)
                    return false;

                *pbuffer = pBufferData[addr >> 24];
                *poffset = (addr & 0xffffff) << 4;
                return true;
            }

            // @f4-second-body 0x1423395f0
            // src: PC_PDB_2019 0x1423395f0 (function name, parameter names; written after the Scaleform GFx 4.3 source)
            bool MeshCache::allocBuffer(unsigned __int64* poffset, Render::D3D1x::MeshBuffer** pbuffer, MeshBufferSet& mbs,
                                        unsigned __int64 size, bool waitForCache)
            {
                if (mbs.Alloc(size, pbuffer, poffset))
                    return true;

                // Make room: first from items already destroyed but not freed, then by LRU swapping, growth,
                // MRU swapping of the previous frame and finally by waiting for the current frame's items.
                if (CacheList.EvictPendingFree(mbs.Allocator))
                    goto roomFound;

                if (getTotalSize() + MinSupportedGranularity <= Params.MemLimit)
                {
                    if (CacheList.EvictLRUTillLimit(CacheList.GetSlot(MCL_LRUTail), mbs.Allocator, size,
                                                    Params.LRUTailSize))
                        goto roomFound;

                    if (size > mbs.Granularity)
                        return false;

                    unsigned __int64 room = Params.MemLimit - getTotalSize();
                    unsigned __int64 growSize = room < mbs.Granularity ? room : mbs.Granularity;
                    if (size <= growSize)
                    {
                        Render::D3D1x::MeshBuffer* pnew =
                            mbs.CreateBuffer(growSize, Render::MeshBuffer::AT_Chunk, 0, pHeap, pDevice);
                        if (pnew)
                        {
                            ChunkBuffers.PushBack(pnew);
                            goto roomFound;
                        }
                    }
                }

                if (CacheList.EvictLRU(CacheList.GetSlot(MCL_LRUTail), mbs.Allocator, size))
                    goto roomFound;

                if (VBSizeEvictedInLock > Params.VBLockEvictSizeLimit)
                    return false;

                {
                    MeshCacheListSet::ListSlot& prevFrameList = CacheList.GetSlot(MCL_PrevFrame);
                    Render::MeshCacheItem* pitem = prevFrameList.GetFirst();
                    while (!prevFrameList.IsNull(pitem))
                    {
                        if (!pitem->GPUFence || !pitem->GPUFence->IsPending(FenceType_Vertex))
                        {
                            if (Evict(pitem, &mbs.Allocator) >= size)
                                goto roomFound;
                            pitem = prevFrameList.GetFirst();
                        }
                        else
                        {
                            pitem = pitem->pNext;
                        }
                    }

                    MeshCacheListSet::ListSlot& thisFrameList = CacheList.GetSlot(MCL_ThisFrame);
                    pitem = thisFrameList.GetFirst();
                    while (waitForCache && !thisFrameList.IsNull(pitem))
                    {
                        if (pitem->GPUFence)
                            pitem->GPUFence->WaitFence(FenceType_Vertex);
                        if (Evict(pitem, &mbs.Allocator) >= size)
                            goto roomFound;
                        pitem = thisFrameList.GetFirst();
                    }
                }
                return false;

            roomFound:
                return mbs.Alloc(size, pbuffer, poffset) != 0;
            }

            MeshCache::AllocResult MeshCache::AllocCacheItem(Render::MeshCacheItem** pdata, unsigned char** pvertexDataStart,
                                                             unsigned short** pindexDataStart,
                                                             Render::MeshCacheItem::MeshType meshType,
                                                             Render::MeshCacheItem::MeshBaseContent& mc,
                                                             unsigned __int64 vertexBufferSize, unsigned vertexCount,
                                                             unsigned indexCount, bool waitForCache,
                                                             const VertexFormat* pformat)
            {
                if (!AreBuffersLocked() && !LockBuffers())
                    return Alloc_StateError;

                unsigned __int64 vbOffset = 0;
                unsigned __int64 ibOffset = 0;
                MeshBuffer* pvb = 0;
                MeshBuffer* pib = 0;
                AllocResult failType = Alloc_Fail;

                if (!allocBuffer(&vbOffset, &pvb, VertexBuffers, vertexBufferSize, waitForCache))
                    goto handleAllocFail;
                if (!allocBuffer(&ibOffset, &pib, IndexBuffers, indexCount * sizeof(unsigned short), waitForCache))
                    goto handleAllocFail;

                {
                    unsigned char* pvbData = pvb->Lock(LockedBuffers, pDeviceContext);
                    unsigned char* pibData = pib->Lock(LockedBuffers, pDeviceContext);
                    if (!pvbData || !pibData)
                        goto handleAllocFail;

                    *pdata = MeshCacheItem::Create(meshType, &CacheList, mc, (VertexBuffer*)pvb, (IndexBuffer*)pib,
                                                   (unsigned)vbOffset, vertexBufferSize, vertexCount,
                                                   (unsigned)ibOffset, indexCount * sizeof(unsigned short), indexCount);
                    if (!*pdata)
                    {
                        failType = Alloc_StateError;
                        goto handleAllocFail;
                    }

                    *pvertexDataStart = pvbData + vbOffset;
                    *pindexDataStart = (unsigned short*)(pibData + ibOffset);
                    return Alloc_Success;
                }

            handleAllocFail:
                if (pvb)
                    VertexBuffers.Allocator.Free((pvb->Index << 24) | (vbOffset >> 4), (vertexBufferSize + 15) >> 4);
                if (pib)
                    IndexBuffers.Allocator.Free((pib->Index << 24) | (ibOffset >> 4),
                                                (indexCount * sizeof(unsigned short) + 15) >> 4);
                return failType;
            }
        }
    }
}
}   // namespace f4m_142337730

// @f4 0x142337af0
// Scaleform::Render::D3D1x::MeshCache::ClearCache   d3d1x_meshcache.cpp:106
namespace f4m_142337b00 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap;

    template <class T>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Size; }
        T& operator[](UPInt index) { return Data[index]; }

        T* Data;
        UPInt Size;
        UPInt Policy;
    };

    class AllocAddr
    {
    public:
        void RemoveSegment(UPInt addr, UPInt size);

        void* pNodes[4];
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        void Clear()
        {
            Root.pNext = Root.pPrev = static_cast<T*>(&Root);
        }

        ListNode<B> Root;
    };

    namespace Render
    {
        class MeshBuffer : public ListNode<MeshBuffer>
        {
        public:
            enum AllocType
            {
                AT_None,
                AT_Reserve,
                AT_Chunk
            };

            virtual ~MeshBuffer();

            AllocType GetType() const { return Type; }
            UPInt GetSize() const { return Size; }
            UPInt GetIndex() const { return Index; }

            unsigned Arena;
            AllocType Type;
            UPInt Size;
            void* pData;
            UPInt Index;
        };

        class MeshCacheListSet
        {
        public:
            void EvictAll();

            char pad[0x98];
        };

        class MeshStagingBuffer
        {
        public:
            bool Initialize(MemoryHeap* pheap, UPInt size);
            void Reset();

            char pad[0x50];
        };

        namespace D3D1x
        {
            template <class Buffer>
            class MeshBufferSetImpl
            {
            public:
                virtual ~MeshBufferSetImpl();

                __forceinline void DestroyBuffer(MeshBuffer* pbuffer)
                {
                    Allocator.RemoveSegment(pbuffer->GetIndex() << 24, (pbuffer->GetSize() + 15) >> 4);
                    TotalSize -= pbuffer->GetSize();
                    Buffers[pbuffer->GetIndex()] = 0;
                    delete pbuffer;
                }
                __forceinline void DestroyBuffers(MeshBuffer::AllocType type)
                {
                    for (UPInt i = 0; i < Buffers.GetSize(); i++)
                    {
                        if (Buffers[i] && Buffers[i]->GetType() == type)
                            DestroyBuffer(Buffers[i]);
                    }
                }

                ArrayLH<MeshBuffer*> Buffers;
                AllocAddr Allocator;
                UPInt TotalSize;
            };

            class VertexBuffer : public MeshBuffer
            {
            };

            class IndexBuffer : public MeshBuffer
            {
            };

            class MeshCache
            {
            public:
                virtual ~MeshCache();
                virtual void ClearCache();

                __forceinline void destroyBuffers(MeshBuffer::AllocType type)
                {
                    VertexBuffers.DestroyBuffers(type);
                    IndexBuffers.DestroyBuffers(type);
                }

                MemoryHeap* pHeap;
                char pad10[0x38 - 0x10];
                UPInt StagingBufferSize;
                char pad40[0x60 - 0x40];
                MeshStagingBuffer StagingBuffer;
                MeshCacheListSet CacheList;
                MeshBufferSetImpl<VertexBuffer> VertexBuffers;
                MeshBufferSetImpl<IndexBuffer> IndexBuffers;
                bool Locked;
                UPInt VBSizeEvictedInLock;
                void* LockedBuffers;
                List<MeshBuffer> ChunkBuffers;
            };

            // src: PC_PDB_2019 0x142337b00
            void MeshCache::ClearCache()
            {
                CacheList.EvictAll();
                destroyBuffers(MeshBuffer::AT_Chunk);
                ChunkBuffers.Clear();
                StagingBuffer.Reset();
                StagingBuffer.Initialize(pHeap, StagingBufferSize);
            }
        }
    }
}
}   // namespace f4m_142337b00

// @f4 0x1423391e0
// Scaleform::Render::D3D1x::MeshCache::SetParams   d3d1x_meshcache.cpp:123
namespace f4m_1423391f0 {
// src: Scaleform GFx 4.3.28 Src/Render/D3D1x/D3D1x_MeshCache.cpp:122 (MeshCache::SetParams), :34 (calcVBGranularity),
//      :38 (calcIBGranularity), :178 (adjustMeshCacheParams); Src/Render/Render_MeshCacheConfig.h:31 (MeshCacheParams),
//      Src/Render/Render_MeshCache.h:327,421; Src/Render/D3D1x/D3D1x_MeshCache.h:152,367; Src/Kernel/SF_Alg.h:37-44
// src: PC_PDB_2019 0x1423391f0

namespace Scaleform {
typedef unsigned __int64 UPInt;
typedef unsigned short   UInt16;

class MemoryHeap;

namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
template <typename T> inline const T Max(const T a, const T b)
    { return (b < a) ? a : b; }
template <typename T> inline const T Clamp(const T v, const T minVal, const T maxVal)
    { return Max<T>(minVal, Min<T>(v, maxVal)); }
}

namespace Render {

enum { SF_RENDER_MAX_BATCHES = 24 };

struct MeshCacheParams
{
    UPInt    MemReserve;
    UPInt    MemLimit;
    UPInt    MemGranularity;
    UPInt    LRUTailSize;
    UPInt    StagingBufferSize;
    UPInt    VBLockEvictSizeLimit;
    unsigned MaxBatchInstances;
    unsigned InstancingThreshold;
    unsigned NoBatchVerticesSizeThreshold;
    unsigned MaxVerticesSizeInBatch;
    unsigned MaxIndicesInBatch;

    MeshCacheParams(const MeshCacheParams& src)
      : MemReserve(src.MemReserve),
        MemLimit(src.MemLimit),
        MemGranularity(src.MemGranularity),
        LRUTailSize(src.LRUTailSize),
        StagingBufferSize(src.StagingBufferSize),
        VBLockEvictSizeLimit(src.VBLockEvictSizeLimit),
        MaxBatchInstances(src.MaxBatchInstances),
        InstancingThreshold(src.InstancingThreshold),
        NoBatchVerticesSizeThreshold(src.NoBatchVerticesSizeThreshold),
        MaxVerticesSizeInBatch(src.MaxVerticesSizeInBatch),
        MaxIndicesInBatch(src.MaxIndicesInBatch)
    { }
};

class MeshCacheConfig
{
public:
    virtual ~MeshCacheConfig() {}
    virtual bool    SetParams(const MeshCacheParams& params) = 0;
};

class CacheBase
{
public:
    virtual ~CacheBase();
};

class MeshStagingBuffer
{
    unsigned char* pBuffer;
    UPInt   BufferSize;
    UPInt   TotalPinnedSize;
    UPInt   PinSizeLimit;
    void*   MeshListRoot[2];    // List<MeshStagingNode> MeshList
public:
    bool    Initialize(MemoryHeap* pheap, UPInt size);
};

class MeshBuffer
{
public:
    enum AllocType
    {
        AT_None,
        AT_Reserve,
        AT_Chunk,
        AT_Direct
    };
};

class MeshCache : public CacheBase, public MeshCacheConfig
{
public:
    MemoryHeap*         pHeap;
    void*               pRQCaches;
    MeshCacheParams     Params;
    MeshStagingBuffer   StagingBuffer;
    void*               BatchCacheItemHash;     // HashSetLH<MeshCacheItem*,...>: one pointer
};

namespace D3D1x {

class ShaderManager
{
public:
    bool HasInstancingSupport() const;
};

inline UPInt calcVBGranularity(UPInt granularity)
{
    return (((granularity >> 4) * 5) / 9) << 4;
}
inline UPInt calcIBGranularity(UPInt granularity, UPInt vbGranularity)
{
    return (((granularity >> 4) - (vbGranularity >> 4)) << 4);
}

class MeshBufferSet
{
public:
    char    BuffersAndAllocator[0x30];  // ArrayLH<MeshBuffer*> Buffers; AllocAddr Allocator
    UPInt   Granularity;
    UPInt   TotalSize;

    virtual ~MeshBufferSet();

    inline void         SetGranularity(UPInt granularity)
    { Granularity = granularity; }
    inline UPInt        GetGranularity() const  { return Granularity; }
};

class MeshCache : public Render::MeshCache
{
    void*               pDevice;            // Ptr<ID3D11Device>
    void*               pDeviceContext;     // Ptr<ID3D11DeviceContext>
    ShaderManager*      pShaderManager;
    char                CacheList[0x98];    // MeshCacheListSet
    MeshBufferSet       VertexBuffers;
    MeshBufferSet       IndexBuffers;

    bool            allocCacheBuffers(UPInt size, MeshBuffer::AllocType type, unsigned arena = 0);
    void            destroyBuffers(MeshBuffer::AllocType at = MeshBuffer::AT_None);
    void            adjustMeshCacheParams(MeshCacheParams* p);

public:
    virtual bool    SetParams(const MeshCacheParams& params);
};

// Inlined into SetParams in the game (no call in the listing).
inline void MeshCache::adjustMeshCacheParams(MeshCacheParams* p)
{
    p->MaxBatchInstances    = Alg::Clamp<unsigned>(p->MaxBatchInstances, 1, SF_RENDER_MAX_BATCHES);
    p->VBLockEvictSizeLimit = Alg::Clamp<UPInt>(p->VBLockEvictSizeLimit, 0, p->VBLockEvictSizeLimit = 1024 * 256);

    UPInt maxStagingItemSize = p->MaxVerticesSizeInBatch +
                               sizeof(UInt16) * p->MaxIndicesInBatch;
    if (maxStagingItemSize * 2 > p->StagingBufferSize)
        p->StagingBufferSize = maxStagingItemSize * 2;

    if (!pShaderManager->HasInstancingSupport())
        p->InstancingThreshold = 0;
}

bool MeshCache::SetParams(const MeshCacheParams& argParams)
{
    MeshCacheParams params(argParams);
    adjustMeshCacheParams(&params);

    if (pDevice)
    {
        // Q14: the game's build has no CacheList.EvictAll() call here (the listing goes straight to the
        // StagingBufferSize test); 4.3.28 has one.

        if (Params.StagingBufferSize != params.StagingBufferSize)
        {
            if (!StagingBuffer.Initialize(pHeap, params.StagingBufferSize))
            {
                if (!StagingBuffer.Initialize(pHeap, Params.StagingBufferSize))
                {
                    // SF_DEBUG_ERROR: empty in the shipping build
                }
                return false;
            }
        }

        if ((Params.MemReserve != params.MemReserve) ||
            (Params.MemGranularity != params.MemGranularity))
        {
            destroyBuffers();

            if (params.MemReserve &&
                !allocCacheBuffers(params.MemReserve, MeshBuffer::AT_Reserve))
            {
                if (Params.MemReserve &&
                    !allocCacheBuffers(Params.MemReserve, MeshBuffer::AT_Reserve))
                {
                    // SF_DEBUG_ERROR: empty in the shipping build
                }
                return false;
            }

            VertexBuffers.SetGranularity(calcVBGranularity(params.MemGranularity));
            IndexBuffers.SetGranularity(calcIBGranularity(params.MemGranularity,
                                        VertexBuffers.GetGranularity()));
        }
    }
    Params = params;
    return true;
}

}}}
}   // namespace f4m_1423391f0

// @f4 0x142339480
// Scaleform::Render::D3D1x::MeshCache::UnlockBuffers   d3d1x_meshcache.cpp:363
namespace f4m_142339490 {
struct ID3D11DeviceContext;

namespace Scaleform { namespace Render {

struct RenderQueueCaches_142339490
{
    char pad00[0x10];
    unsigned CacheLocked;           // 0x10

    void ClearCacheLocked() { CacheLocked &= ~1u; }
};

struct MeshBuffer_142339490
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Unlock(ID3D11DeviceContext* context);
    char pad08[0x30];
    MeshBuffer_142339490* pNextLock; // 0x38
};

struct LockList_142339490
{
    MeshBuffer_142339490* pFirst;

    void UnlockAll(ID3D11DeviceContext* context)
    {
        MeshBuffer_142339490* p = pFirst;
        while (p)
        {
            p->Unlock(context);
            p = p->pNextLock;
        }
        pFirst = 0;
    }
};

namespace D3D1x {

class MeshCache
{
public:
    char pad08[0x10];
    RenderQueueCaches_142339490* pRQCaches;     // 0x18
    char pad20[0x88];
    ID3D11DeviceContext* pDeviceContext;        // 0xa8
    char padb0[0x130];
    bool Locked;                                // 0x1e0
    char pad1e1[0x0f];
    LockList_142339490 LockedBuffers;           // 0x1f0

    virtual void UnlockBuffers();
};

// src: PC_PDB_2019 0x142339490
void MeshCache::UnlockBuffers()
{
    LockedBuffers.UnlockAll(pDeviceContext);
    Locked = false;
    if (pRQCaches)
        pRQCaches->ClearCacheLocked();
}

} } }
}   // namespace f4m_142339490

// @f4 0x1423395e0
// Scaleform::Render::D3D1x::MeshCache::allocBuffer   d3d1x_meshcache.cpp:447
namespace f4m_1423395f0 {
// Allocating mesh buffer space: when the buffer set is full, the cache frees pending items, evicts least recently
// used ones, grows by a new chunk while under its memory limit, evicts finished items of the previous frame and,
// if allowed, waits for the GPU to release items of this frame.

struct ID3D11Device;

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

class MemoryHeap;

class AllocAddr
{
public:
    void* unk00;
    void* unk08;
    void* unk10;
};

template <class T, class B = T>
class List
{
public:
    T* GetRoot() const { return (T*)((UByte*)&Root - ((UByte*)&((B*)8)->pPrev - (UByte*)8)); }
    T* GetFirst() const { return Root.pNext; }
    bool IsNull(const T* p) const { return p == GetRoot(); }
    void PushBack(T* p)
    {
        p->pPrev = Root.pPrev;
        p->pNext = GetRoot();
        Root.pPrev->pNext = p;
        Root.pPrev = p;
    }

    struct Node
    {
        T* pPrev;
        T* pNext;
    } Root;
};

namespace Render {

enum FenceType
{
    FenceType_Vertex,
    FenceType_Fragment
};

class FenceImpl
{
public:
    bool IsPending(FenceType waitType) const;
    void WaitFence(FenceType waitType) const;
};

class Fence
{
public:
    bool IsPending(FenceType waitType) const
    {
        if (HasData && Data)
            return Data->IsPending(waitType);
        return false;
    }
    void WaitFence(FenceType waitType) const
    {
        if (HasData && Data)
            Data->WaitFence(waitType);
    }

    FenceImpl* Data;
    short RefCount;
    bool HasData;
};

template <class C>
class Ptr
{
public:
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }

    C* pObject;
};

class MeshBase;

class MeshCacheItem
{
public:
    MeshCacheItem* pPrev;
    MeshCacheItem* pNext;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    Ptr<Fence> GPUFence;
};

enum MeshCacheListType
{
    MCL_Uncached,
    MCL_InCreation,
    MCL_ThisFrame,
    MCL_PrevFrame,
    MCL_LRUTail,
    MCL_PendingFree,
    MCL_ItemCount
};

class MeshCache;

class MeshCacheListSet
{
public:
    struct ListSlot
    {
        List<MeshCacheItem> Items;
        UPInt Size;
    };

    ListSlot& GetSlot(MeshCacheListType type) { return Slots[type]; }

    bool EvictPendingFree(AllocAddr& a, bool waitForGPU = false);
    bool EvictLRUTillLimit(ListSlot& slot, AllocAddr& a, UPInt size, UPInt limit);

    MeshCache* pCache;
    ListSlot Slots[MCL_ItemCount];
};

bool Render_MeshCacheListSet_EvictLRU(MeshCacheListSet* listSet, MeshCacheListSet::ListSlot& slot, AllocAddr& a, UPInt size);

class MeshBuffer
{
public:
    enum AllocType
    {
        AT_None,
        AT_Reserve,
        AT_Chunk
    };

    virtual ~MeshBuffer();

    MeshBuffer* pPrev;
    MeshBuffer* pNext;
};

struct MeshCacheParams
{
    UPInt MemReserve;
    UPInt MemLimit;
    UPInt MemGranularity;
    UPInt LRUTailSize;
    UPInt StagingBufferSize;
    UPInt VBLockEvictSizeLimit;
};

class MeshCache
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual UPInt Evict(MeshCacheItem* p, AllocAddr* pallocator = 0, MeshBase* pskipMesh = 0);

    enum
    {
        MinSupportedGranularity = 16 * 1024
    };

    void* unk08;
    MemoryHeap* pHeap;
    void* unk18;
    MeshCacheParams Params;
    unsigned char unk050[0x50];
};

namespace D3D1x {

class MeshBuffer : public Render::MeshBuffer
{
public:
    void* unk18;
    void* unk20;
    void* unk28;
    UPInt Index;
    MeshBuffer* pNextLock;
};

class MeshBufferSet
{
public:
    virtual ~MeshBufferSet();
    virtual MeshBuffer* CreateBuffer(UPInt size, Render::MeshBuffer::AllocType type, unsigned arena, MemoryHeap* pheap,
                                     ID3D11Device* pdevice);

    bool Alloc(UPInt size, MeshBuffer** pbuffer, UPInt* poffset);
    AllocAddr& GetAllocator() { return Allocator; }
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetTotalSize() const { return TotalSize; }

    void* Buffers[3];
    AllocAddr Allocator;
    UPInt Granularity;
    UPInt TotalSize;
};

class MeshCache : public Render::MeshCache
{
public:
    bool allocBuffer(UPInt* poffset, MeshBuffer** pbuffer, MeshBufferSet& mbs, UPInt size, bool waitForCache);

    ID3D11Device* pDevice;
    void* pDeviceContext;
    void* pShaderManager;
    MeshCacheListSet CacheList;
    MeshBufferSet VertexBuffers;
    MeshBufferSet IndexBuffers;
    bool Locked;
    UPInt VBSizeEvictedInLock;
    void* LockedBuffers;
    List<Render::MeshBuffer> ChunkBuffers;
    List<Render::MeshBuffer> PendingDestructionBuffers;
    void* pMaskEraseBatchVertexBuffer;
};

// src: PC_PDB_2019 0x1423395f0
bool MeshCache::allocBuffer(UPInt* poffset, MeshBuffer** pbuffer, MeshBufferSet& mbs, UPInt size, bool waitForCache)
{
    if (mbs.Alloc(size, pbuffer, poffset))
        return true;

    if (CacheList.EvictPendingFree(mbs.GetAllocator()))
        goto alloc_size_available;

    if ((VertexBuffers.GetTotalSize() + MinSupportedGranularity + IndexBuffers.GetTotalSize()) <= Params.MemLimit)
    {
        if (CacheList.EvictLRUTillLimit(CacheList.GetSlot(MCL_LRUTail), mbs.GetAllocator(), size, Params.LRUTailSize))
            goto alloc_size_available;

        if (size > mbs.GetGranularity())
            return false;
        UPInt allocSize = mbs.GetGranularity();
        UPInt available = Params.MemLimit - VertexBuffers.GetTotalSize() - IndexBuffers.GetTotalSize();
        if (available < allocSize)
            allocSize = available;
        if (size <= allocSize)
        {
            MeshBuffer* pbuff = mbs.CreateBuffer(allocSize, Render::MeshBuffer::AT_Chunk, 0, pHeap, pDevice);
            if (pbuff)
            {
                ChunkBuffers.PushBack(pbuff);
                goto alloc_size_available;
            }
        }
    }

    if (Render_MeshCacheListSet_EvictLRU(&CacheList, CacheList.GetSlot(MCL_LRUTail), mbs.GetAllocator(), size))
        goto alloc_size_available;

    if (VBSizeEvictedInLock > Params.VBLockEvictSizeLimit)
        return false;

    {
        MeshCacheListSet::ListSlot& prevFrame = CacheList.GetSlot(MCL_PrevFrame);
        MeshCacheItem* pitem = prevFrame.Items.GetFirst();
        while (!prevFrame.Items.IsNull(pitem))
        {
            if (pitem->GPUFence && pitem->GPUFence->IsPending(FenceType_Vertex))
            {
                pitem = pitem->pNext;
                continue;
            }
            if (Evict(pitem, &mbs.GetAllocator()) >= size)
                goto alloc_size_available;
            pitem = prevFrame.Items.GetFirst();
        }
    }

    {
        MeshCacheListSet::ListSlot& thisFrame = CacheList.GetSlot(MCL_ThisFrame);
        MeshCacheItem* pitem = thisFrame.Items.GetFirst();
        while (waitForCache && !thisFrame.Items.IsNull(pitem))
        {
            if (pitem->GPUFence)
                pitem->GPUFence->WaitFence(FenceType_Vertex);
            if (Evict(pitem, &mbs.GetAllocator()) >= size)
                goto alloc_size_available;
            pitem = thisFrame.Items.GetFirst();
        }
    }
    return false;

alloc_size_available:
    return mbs.Alloc(size, pbuffer, poffset) != 0;
}

}
}
}
}   // namespace f4m_1423395f0

// @f4 0x1423398b0
// Scaleform::Render::D3D1x::MeshCache::allocCacheBuffers   d3d1x_meshcache.cpp:298
namespace f4m_1423398c0 {
struct ID3D11Device;

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap;

    template <class C>
    class Ptr
    {
    public:
        operator C*() const { return pObject; }

        C* pObject;
    };

    template <class T>
    class ArrayLH
    {
    public:
        T& operator[](UPInt index) { return Data[index]; }

        T* Data;
        UPInt Size;
        UPInt Policy;
    };

    class AllocAddr
    {
    public:
        void RemoveSegment(UPInt addr, UPInt size);

        void* pNodes[4];
    };

    namespace Render
    {
        class MeshBuffer
        {
        public:
            enum AllocType
            {
                AT_None,
                AT_Reserve,
                AT_Chunk
            };

            virtual ~MeshBuffer();

            UPInt GetSize() const { return Size; }
            UPInt GetIndex() const { return Index; }

            void* pPrev;
            void* pNext;
            void* unk18;
            UPInt Size;
            void* unk28;
            UPInt Index;
        };

        namespace D3D1x
        {
            template <class Buffer>
            class MeshBufferSetImpl
            {
            public:
                virtual ~MeshBufferSetImpl();
                virtual Buffer* CreateBuffer(UPInt size, MeshBuffer::AllocType type, unsigned arena, MemoryHeap* pheap, ID3D11Device* pdevice);

                __forceinline void DestroyBuffer(MeshBuffer* pbuffer)
                {
                    Allocator.RemoveSegment(pbuffer->GetIndex() << 24, (pbuffer->GetSize() + 15) >> 4);
                    TotalSize -= pbuffer->GetSize();
                    Buffers[pbuffer->GetIndex()] = 0;
                    delete pbuffer;
                }

                ArrayLH<MeshBuffer*> Buffers;
                AllocAddr Allocator;
                UPInt TotalSize;
            };

            class VertexBuffer : public MeshBuffer
            {
            };

            class IndexBuffer : public MeshBuffer
            {
            };

            class MeshCache
            {
            public:
                virtual ~MeshCache();

                bool allocCacheBuffers(UPInt size, MeshBuffer::AllocType type, unsigned arena);

                void* unk08;
                MemoryHeap* pHeap;
                char pad18[0xa0 - 0x18];
                Ptr<ID3D11Device> pDevice;
                char padA8[0x150 - 0xa8];
                MeshBufferSetImpl<VertexBuffer> VertexBuffers;
                MeshBufferSetImpl<IndexBuffer> IndexBuffers;
            };

            // src: PC_PDB_2019 0x1423398c0
            bool MeshCache::allocCacheBuffers(UPInt size, MeshBuffer::AllocType type, unsigned arena)
            {
                UPInt vbSize = ((size >> 4) * 5 / 9) << 4;
                UPInt ibSize = ((size >> 4) - (vbSize >> 4)) << 4;
                VertexBuffer* pvb = VertexBuffers.CreateBuffer(vbSize, type, arena, pHeap, pDevice);
                if (!pvb)
                    return false;
                IndexBuffer* pib = IndexBuffers.CreateBuffer(ibSize, type, arena, pHeap, pDevice);
                if (!pib)
                {
                    VertexBuffers.DestroyBuffer(pvb);
                    return false;
                }
                return true;
            }
        }
    }
}
}   // namespace f4m_1423398c0

// @f4 0x142339b60
// Scaleform::Render::D3D1x::MeshCache::destroyBuffers   d3d1x_meshcache.cpp:114
namespace f4m_142339b70 {
namespace Scaleform {

template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

template <class T>
class List {
public:
    ListNode<T> Root;

    void Clear() {
        Root.pNext = Root.pPrev = static_cast<T*>(&Root);
    }
};

namespace Render {

class MeshBuffer {
public:
    enum AllocType {
        AT_None = 0
    };
};

class MeshCacheListSet {
public:
    void EvictAll();
    uint8_t pad[0x98];
};

namespace D3D1x {

class MeshBuffer : public Scaleform::Render::MeshBuffer, public Scaleform::ListNode<MeshBuffer> {
public:
    virtual ~MeshBuffer();
};

class MeshBufferSet {
public:
    void DestroyBuffers(Scaleform::Render::MeshBuffer::AllocType at);
    uint8_t pad[0x48];
};

class MeshCache {
public:
    uint8_t pad00[0xb8];
    MeshCacheListSet CacheList;          // 0xb8
    MeshBufferSet VertexBuffers;         // 0x150
    MeshBufferSet IndexBuffers;          // 0x198
    uint8_t pad1e0[0x18];
    Scaleform::List<MeshBuffer> ChunkBuffers; // 0x1f8

private:
    void destroyBuffers(Scaleform::Render::MeshBuffer::AllocType at);
};

// src: PC_PDB_2019 0x142339b70
void MeshCache::destroyBuffers(Scaleform::Render::MeshBuffer::AllocType at)
{
    CacheList.EvictAll();
    VertexBuffers.DestroyBuffers(at);
    IndexBuffers.DestroyBuffers(at);
    ChunkBuffers.Clear();
}

}
}
}
}   // namespace f4m_142339b70

// @f4 0x142339bd0
// Scaleform::Render::D3D1x::MeshCache::destroyPendingBuffers   d3d1x_meshcache.cpp:189
namespace f4m_142339be0 {
// src: PC_PDB_2019 0x142339be0 (function name, class names)
// src: PDB 1.10.155 (members, local and helper names, layouts, base classes, template arguments, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, RemoveNode)
    template <class Elem>
    struct ListNode
    {
        void RemoveNode()
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
            // mark the node as unlinked
            pPrev = reinterpret_cast<Elem*>(~unsigned __int64(0));
            pNext = reinterpret_cast<Elem*>(~unsigned __int64(0));
        }

        union { Elem* pPrev; uint8_t unknown000[0x8]; };
        union { Elem* pNext; uint8_t unknown008[0x8]; };
    };

    // src: PDB 1.10.155 (member, constructor, Clear, GetFirst, GetLast, IsEmpty, IsNull, PushFront, PushListToFront)
    template <class Elem, class Link = Elem>
    class List
    {
    public:
        List() { Root.pNext = Root.pPrev = static_cast<Elem*>(&Root); }

        void Clear() { Root.pNext = Root.pPrev = static_cast<Elem*>(&Root); }

        Elem* GetFirst() { return Root.pNext; }
        Elem* GetLast() { return Root.pPrev; }

        bool IsEmpty() const { return Root.pNext == static_cast<const Elem*>(&Root); }
        bool IsNull(const Elem* item) const { return item == static_cast<const Elem*>(&Root); }

        void PushFront(Elem* item)
        {
            item->pNext = Root.pNext;
            item->pPrev = static_cast<Elem*>(&Root);
            Root.pNext->pPrev = item;
            Root.pNext = item;
        }

        // moves the other list's items, in order, to the front of this one
        void PushListToFront(List<Elem>& other)
        {
            if (!other.IsEmpty())
            {
                Elem* head = other.GetFirst();
                Elem* tail = other.GetLast();
                other.Clear();
                tail->pNext = Root.pNext;
                head->pPrev = static_cast<Elem*>(&Root);
                Root.pNext->pPrev = tail;
                Root.pNext = head;
            }
        }

        ListNode<Elem> Root;
    };

    // src: PDB 1.10.155 (member, conversion, arrow access)
    template <class Elem>
    class Ptr
    {
    public:
        operator Elem*() const { return pObject; }
        Elem* operator->() const { return pObject; }

        Elem* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enum values)
        enum FenceType
        {
            FenceType_Vertex = 0,
            FenceType_Fragment = 1
        };

        // src: PDB 1.10.155 (enum values)
        enum MeshCacheListType
        {
            MCL_Uncached = 0,
            MCL_InFlight = 1,
            MCL_ThisFrame = 2,
            MCL_PrevFrame = 3,
            MCL_LRUTail = 4,
            MCL_PendingFree = 5,
            MCL_ItemCount = 6
        };

        // src: PDB 1.10.155 (IsPending)
        class FenceImpl
        {
        public:
            bool IsPending(FenceType kind) const;
        };

        // src: PDB 1.10.155 (members, IsPending)
        class Fence
        {
        public:
            bool IsPending(FenceType kind) const { return (HasData && Data) ? Data->IsPending(kind) : false; }

            union { FenceImpl* Data; uint8_t unknown000[0x8]; };
            unsigned short RefCount;
            unsigned char HasData;
        };

        // src: PDB 1.10.155 (base class, virtual destructor, size)
        class MeshBuffer : public ListNode<MeshBuffer>
        {
        public:
            virtual ~MeshBuffer();

            uint8_t unknown018[0x18];
        };

        // src: PDB 1.10.155 (base class, members)
        class MeshCacheItem : public ListNode<MeshCacheItem>
        {
        public:
            uint8_t unknown010[0x40];
            Ptr<Fence> GPUFence;
        };

        // src: PDB 1.10.155 (members, ListSlot, GetSlot)
        class MeshCacheListSet
        {
        public:
            struct ListSlot : public List<MeshCacheItem>
            {
                unsigned __int64 Size;
            };

            ListSlot& GetSlot(MeshCacheListType slot) { return Slots[slot]; }

            void* pCache;
            ListSlot Slots[MCL_ItemCount];
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (base class, member)
            class MeshBuffer : public Render::MeshBuffer
            {
            public:
                unsigned __int64 Index;
            };

            // src: PDB 1.10.155 (base class)
            class VertexBuffer : public MeshBuffer
            {
            };

            // src: PDB 1.10.155 (base class)
            class IndexBuffer : public MeshBuffer
            {
            };

            // src: PDB 1.10.155 (base class, members)
            class MeshCacheItem : public Render::MeshCacheItem
            {
            public:
                VertexBuffer* pVertexBuffer;
                IndexBuffer* pIndexBuffer;
            };

            // src: PDB 1.10.155 (members, destroyPendingBuffers)
            class MeshCache
            {
            private:
                void destroyPendingBuffers();

                uint8_t unknown000[0xb8];
                MeshCacheListSet CacheList;
                uint8_t unknown150[0xb8];
                List<Render::MeshBuffer, Render::MeshBuffer> PendingDestructionBuffers;
            };

            void MeshCache::destroyPendingBuffers()
            {
                // Buffers still used by an item whose fence has not passed go back on the list.
                List<Render::MeshBuffer, Render::MeshBuffer> remainingBuffers;
                MeshBuffer* buffer = static_cast<MeshBuffer*>(PendingDestructionBuffers.GetFirst());
                while (!PendingDestructionBuffers.IsNull(buffer))
                {
                    MeshCacheListSet::ListSlot& freeList = CacheList.GetSlot(MCL_PendingFree);
                    MeshCacheItem* item = static_cast<MeshCacheItem*>(freeList.GetFirst());
                    bool stillUsed = false;
                    MeshBuffer* following = static_cast<MeshBuffer*>(buffer->pNext);
                    buffer->RemoveNode();
                    while (!freeList.IsNull(item))
                    {
                        if (item->pVertexBuffer == buffer || item->pIndexBuffer == buffer)
                        {
                            if (item->GPUFence && item->GPUFence->IsPending(FenceType_Vertex))
                            {
                                stillUsed = true;
                                remainingBuffers.PushFront(buffer);
                                break;
                            }
                        }
                        item = static_cast<MeshCacheItem*>(item->pNext);
                    }
                    if (!stillUsed)
                    {
                        delete buffer;
                    }
                    buffer = following;
                }
                PendingDestructionBuffers.PushListToFront(remainingBuffers);
            }
        }
    }
}
}   // namespace f4m_142339be0

// @f4 0x142339d30
// Scaleform::Render::D3D1x::MeshCache::evictMeshesInBuffer   d3d1x_meshcache.cpp:374
namespace f4m_142339d40 {
struct Target_142339d40
{
    char pad00[0x30];
    uint64_t id;                 // 0x30
};

// A node of an intrusive circular list; the list head is the sentinel.
struct Node_142339d40
{
    Node_142339d40* prev;        // 0x00
    Node_142339d40* next;        // 0x08
    char pad10[0x48];
    Target_142339d40* first;     // 0x58
    Target_142339d40* second;    // 0x60
    uint64_t firstOffset;        // 0x68
    uint64_t firstSize;          // 0x70
    uint64_t secondOffset;       // 0x78
    uint64_t secondSize;         // 0x80
};

// 0x18-byte list head.
struct List_142339d40
{
    Node_142339d40* prev;        // 0x00
    Node_142339d40* next;        // 0x08
    void* unk10;                 // 0x10
};

struct Pool_142339d40;
void Scaleform_AllocAddr_Free(Pool_142339d40* pool, uint64_t key, uint64_t blocks);

class Owner_142339d40
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void* Unk08(Node_142339d40* node, void* arg2, void* arg3);

    bool D3D1x_MeshCache_evictMeshesInBuffer(List_142339d40* lists, uint64_t listCount, Target_142339d40* target);

    char pad08[0x168];
    char firstPool[0x48];        // 0x170
    char secondPool[0x48];       // 0x1b8
};

// Releases every block of every node that refers to target; returns true when no node had to be released.
bool Owner_142339d40::D3D1x_MeshCache_evictMeshesInBuffer(List_142339d40* lists, uint64_t listCount, Target_142339d40* target)
{
    bool released = false;
    for (uint32_t i = 0; i < listCount; ++i)
    {
        Node_142339d40* head = (Node_142339d40*)&lists[i];
        Node_142339d40* node = head->next;
        while (node != head)
        {
            if (node->first != target && node->second != target)
            {
                node = node->next;
                continue;
            }
            if (!Unk08(node, 0, 0))
            {
                released = true;
                if (node->first == target)
                {
                    Scaleform_AllocAddr_Free((Pool_142339d40*)firstPool, (node->first->id << 24) | (node->firstOffset >> 4), (node->firstSize + 15) >> 4);
                    node->first = 0;
                }
                if (node->second == target)
                {
                    Scaleform_AllocAddr_Free((Pool_142339d40*)secondPool, (node->second->id << 24) | (node->secondOffset >> 4), (node->secondSize + 15) >> 4);
                    node->second = 0;
                }
            }
            node = head->next;
        }
    }
    return !released;
}
}   // namespace f4m_142339d40
