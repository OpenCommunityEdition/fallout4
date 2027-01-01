#pragma once
#ifndef D3D11_IGNORE_SDK_LAYERS
#define D3D11_IGNORE_SDK_LAYERS // only the debug layer; the compiler stops in it under wibo
#endif
#include <d3d11.h>
#include "scaleform/kernel/sf_allocaddr.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_meshcache.h"

namespace Scaleform { class AllocAddr; class MemoryHeap; struct ArrayDefaultPolicy; }
namespace Scaleform { namespace Render { class MeshBase; class MeshCacheListSet; class PrimitiveBatch; struct MeshCacheParams; struct VertexFormat; }}
namespace Scaleform { namespace Render { namespace D3D1x { class IndexBuffer; class MeshBuffer; class MeshBufferSet; class MeshCache; class MeshCacheItem; class ShaderManager; class VertexBuffer; template <class T, class U> class MeshBufferImpl; }}}

namespace Scaleform {

namespace Render {

namespace D3D1x {

class MeshCacheItem : public Render::MeshCacheItem {
public:
    static MeshCacheItem *Create(MeshType type, MeshCacheListSet *pcacheList, MeshBaseContent &mc, VertexBuffer *pvb, IndexBuffer *pib,
                                 UPInt vbAllocOffset, UPInt vbAllocSize, unsigned vertexCount, UPInt ibAllocOffset, UPInt ibAllocSize,
                                 unsigned indexCount) {
        MeshCacheItem *pitem = (MeshCacheItem *)Render::MeshCacheItem::Create(type, pcacheList, sizeof(MeshCacheItem), mc,
                                                                              vbAllocSize + ibAllocSize, vertexCount, indexCount);
        if (pitem) {
            pitem->pVertexBuffer = pvb;
            pitem->pIndexBuffer = pib;
            pitem->VBAllocOffset = vbAllocOffset;
            pitem->VBAllocSize = vbAllocSize;
            pitem->IBAllocOffset = ibAllocOffset;
            pitem->IBAllocSize = ibAllocSize;
        }
        return pitem;
    }

private:
    friend class MeshCache;

    VertexBuffer *pVertexBuffer;
    IndexBuffer *pIndexBuffer;
    UPInt VBAllocOffset;
    UPInt VBAllocSize;
    UPInt IBAllocOffset;
    UPInt IBAllocSize;
};

// A hardware buffer that holds the vertices or the indices of many meshes.
class MeshBuffer : public Render::MeshBuffer {
public:
    enum BufferType {
        Buffer_Vertex,
        Buffer_Index,
    };

    // The buffers that are mapped at the moment.
    struct LockList {
        LockList() : pFirst(0) { }

        void Add(MeshBuffer *pbuffer) {
            pbuffer->pNextLock = pFirst;
            pFirst = pbuffer;
        }
        void UnlockAll(ID3D11DeviceContext *pcontext) {
            MeshBuffer *p = pFirst;
            while (p) {
                p->Unlock(pcontext);
                p = p->pNextLock;
            }
            pFirst = 0;
        }

        MeshBuffer *pFirst;
    };

    virtual bool allocBuffer(ID3D11Device *pdevice) = 0;
    virtual bool DoLock(ID3D11DeviceContext *pcontext) = 0;
    virtual void Unlock(ID3D11DeviceContext *pcontext) = 0;
    virtual BufferType GetBufferType() const = 0;

    MeshBuffer(UPInt size, AllocType type, unsigned arena) : Render::MeshBuffer(size, type, arena) { }
    virtual ~MeshBuffer() { }

    UPInt GetIndex() const { return Index; }

    UByte *Lock(LockList &lockedBuffers, ID3D11DeviceContext *pcontext) {
        if (!pData) {
            if (!DoLock(pcontext))
                return 0;
            lockedBuffers.Add(this);
        }
        return (UByte *)pData;
    }

protected:
    UPInt Index;
    MeshBuffer *pNextLock;
};

// All vertex or all index buffers. An address of the allocator is the index of the buffer and the offset in it, in units of 16 bytes.
class MeshBufferSet {
public:
    virtual ~MeshBufferSet() { }
    virtual MeshBuffer *CreateBuffer(UPInt size, Render::MeshBuffer::AllocType type, unsigned arena, MemoryHeap *pheap,
                                     ID3D11Device *pdevice) = 0;

    MeshBufferSet(MemoryHeap *pheap, UPInt granularity) : Allocator(pheap), Granularity(granularity), TotalSize(0) { }

    void SetGranularity(UPInt granularity) { Granularity = granularity; }
    AllocAddr &GetAllocator() { return Allocator; }
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetTotalSize() const { return TotalSize; }

    void DestroyBuffers(Render::MeshBuffer::AllocType type = Render::MeshBuffer::AT_None) {
        for (UPInt i = 0; i < Buffers.GetSize(); i++) {
            if (Buffers[i] && (type == Render::MeshBuffer::AT_None || Buffers[i]->GetType() == type)) {
                MeshBuffer *pbuffer = Buffers[i];
                Allocator.RemoveSegment(pbuffer->GetIndex() << 24, SizeToAllocatorUnit(pbuffer->GetSize()));
                TotalSize -= pbuffer->GetSize();
                Buffers[pbuffer->GetIndex()] = 0;
                delete pbuffer;
            }
        }
    }

    static UPInt SizeToAllocatorUnit(UPInt size) { return (size + 15) >> 4; }

    void DestroyBuffer(MeshBuffer *pbuffer, bool deleteBuffer) {
        Allocator.RemoveSegment(pbuffer->GetIndex() << 24, SizeToAllocatorUnit(pbuffer->GetSize()));
        TotalSize -= pbuffer->GetSize();
        Buffers[pbuffer->GetIndex()] = 0;
        if (deleteBuffer)
            delete pbuffer;
    }

    bool Alloc(UPInt size, MeshBuffer **ppbuffer, UPInt *poffset) {
        UPInt address = Allocator.Alloc(SizeToAllocatorUnit(size));
        if (address == ~(UPInt)0)
            return false;
        *ppbuffer = Buffers[address >> 24];
        *poffset = (address & 0xFFFFFF) << 4;
        return true;
    }
    UPInt Free(UPInt size, MeshBuffer *pbuffer, UPInt offset) {
        return Allocator.Free((pbuffer->GetIndex() << 24) | (offset >> 4), SizeToAllocatorUnit(size)) << 4;
    }

    ArrayLH<MeshBuffer *> Buffers;
    AllocAddr Allocator;
    UPInt Granularity;
    UPInt TotalSize;
};

template <class BufferClass>
class MeshBufferSetImpl : public MeshBufferSet {
public:
    MeshBufferSetImpl(MemoryHeap *pheap, UPInt granularity) : MeshBufferSet(pheap, granularity) { }
    virtual MeshBuffer *CreateBuffer(UPInt size, Render::MeshBuffer::AllocType type, unsigned arena, MemoryHeap *pheap,
                                     ID3D11Device *pdevice) {
        return BufferClass::Create(size, type, arena, pheap, pdevice, *this);
    }
};

template <class HWBuffer, class Derived>
class MeshBufferImpl : public MeshBuffer {
public:
    typedef MeshBufferImpl<HWBuffer, Derived> Base;

    MeshBufferImpl(UPInt size, AllocType type, unsigned arena) : MeshBuffer(size, type, arena) { }

    HWBuffer *GetHWBuffer() const { return pBuffer; }

    virtual bool DoLock(ID3D11DeviceContext *pcontext) {
        if (SUCCEEDED(pcontext->Map(pBuffer, 0, D3D11_MAP_WRITE_NO_OVERWRITE, 0, &MappedBuffer))) {
            pData = MappedBuffer.pData;
            return true;
        }
        return false;
    }
    virtual void Unlock(ID3D11DeviceContext *pcontext) {
        pcontext->Unmap(pBuffer, 0);
        pData = 0;
    }

    static Derived *Create(UPInt size, AllocType type, unsigned arena, MemoryHeap *pheap, ID3D11Device *pdevice, MeshBufferSet &bset) {
        UPInt index = 0;
        for (; index < bset.Buffers.GetSize(); index++) {
            if (!bset.Buffers[index])
                break;
        }
        if (index == 256)
            return 0;

        size = (size + 15) & ~(UPInt)15;
        Derived *pbuffer = SF_HEAP_NEW(pheap) Derived(size, type, arena);
        if (!pbuffer)
            return 0;
        if (!pbuffer->allocBuffer(pdevice)) {
            delete pbuffer;
            return 0;
        }

        pbuffer->Index = index;
        bset.Allocator.AddSegment(index << 24, size >> 4);
        bset.TotalSize += size;
        if (index == bset.Buffers.GetSize())
            bset.Buffers.PushBack(pbuffer);
        else
            bset.Buffers[index] = pbuffer;
        return pbuffer;
    }

protected:
    Ptr<HWBuffer> pBuffer;
    D3D11_MAPPED_SUBRESOURCE MappedBuffer;
};

class VertexBuffer : public MeshBufferImpl<ID3D11Buffer, VertexBuffer> {
public:
    VertexBuffer(UPInt size, AllocType type, unsigned arena) : Base(size, type, arena) { }

    virtual bool allocBuffer(ID3D11Device *pdevice) {
        D3D11_BUFFER_DESC desc;
        desc.ByteWidth = (UINT)Size;
        desc.Usage = D3D11_USAGE_DYNAMIC;
        desc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        desc.MiscFlags = 0;
        desc.StructureByteStride = 0;
        return SUCCEEDED(pdevice->CreateBuffer(&desc, 0, &pBuffer.GetRawRef()));
    }
    virtual BufferType GetBufferType() const { return Buffer_Vertex; }
};

class IndexBuffer : public MeshBufferImpl<ID3D11Buffer, IndexBuffer> {
public:
    IndexBuffer(UPInt size, AllocType type, unsigned arena) : Base(size, type, arena) { }

    virtual bool allocBuffer(ID3D11Device *pdevice) {
        D3D11_BUFFER_DESC desc;
        desc.ByteWidth = (UINT)Size;
        desc.Usage = D3D11_USAGE_DYNAMIC;
        desc.BindFlags = D3D11_BIND_INDEX_BUFFER;
        desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        desc.MiscFlags = 0;
        desc.StructureByteStride = 0;
        return SUCCEEDED(pdevice->CreateBuffer(&desc, 0, &pBuffer.GetRawRef()));
    }
    virtual BufferType GetBufferType() const { return Buffer_Index; }
};

class MeshCache : public Scaleform::Render::MeshCache {
    Scaleform::Render::D3D1x::MeshCache * getThis() { return this; }
    unsigned __int64 getTotalSize() const { return IndexBuffers.TotalSize + VertexBuffers.TotalSize; }
    bool createStaticVertexBuffers(ID3D11Device *);
    bool createMaskEraseBatchVertexBuffer(ID3D11Device *);
    bool allocCacheBuffers(unsigned __int64, Scaleform::Render::MeshBuffer::AllocType, unsigned int);
    bool evictMeshesInBuffer(Scaleform::Render::MeshCacheListSet::ListSlot *, unsigned __int64, Scaleform::Render::D3D1x::MeshBuffer *);
    bool allocBuffer(unsigned __int64 *, Scaleform::Render::D3D1x::MeshBuffer **, Scaleform::Render::D3D1x::MeshBufferSet &, unsigned __int64, bool);
    void destroyBuffers(Scaleform::Render::MeshBuffer::AllocType);
    void adjustMeshCacheParams(Scaleform::Render::MeshCacheParams *);
    void destroyPendingBuffers();
public:
    MeshCache(Scaleform::MemoryHeap *, const Scaleform::Render::MeshCacheParams &);
    virtual ~MeshCache();
    bool Initialize(ID3D11Device *, ID3D11DeviceContext *, Scaleform::Render::D3D1x::ShaderManager *);
    void Reset();
    virtual Scaleform::Render::MeshCache::QueueMode GetQueueMode() const { return Scaleform::Render::MeshCache::QM_ExtendLocks; }
    virtual void ClearCache();
    virtual bool SetParams(const Scaleform::Render::MeshCacheParams &);
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual bool LockBuffers();
    virtual void UnlockBuffers();
    virtual bool AreBuffersLocked() const { return Locked; }
    virtual unsigned __int64 Evict(Scaleform::Render::MeshCacheItem *, Scaleform::AllocAddr *, Scaleform::Render::MeshBase *);
    virtual bool PreparePrimitive(Scaleform::Render::PrimitiveBatch *, Scaleform::Render::MeshCacheItem::MeshContent &, bool);
    virtual Scaleform::Render::MeshCache::AllocResult AllocCacheItem(Scaleform::Render::MeshCacheItem **, unsigned char **, unsigned short **, Scaleform::Render::MeshCacheItem::MeshType, Scaleform::Render::MeshCacheItem::MeshBaseContent &, unsigned __int64, unsigned int, unsigned int, bool, const Scaleform::Render::VertexFormat *);
    virtual void GetStats(Scaleform::Render::MeshCache::Stats *);
    void SetDeviceContext(ID3D11DeviceContext *);
private:
    Scaleform::Ptr<ID3D11Device> pDevice;  // 0xa0
    Scaleform::Ptr<ID3D11DeviceContext> pDeviceContext;  // 0xa8
    Scaleform::Render::D3D1x::ShaderManager * pShaderManager;  // 0xb0
    Scaleform::Render::MeshCacheListSet CacheList;  // 0xb8
    Scaleform::Render::D3D1x::MeshBufferSetImpl<Scaleform::Render::D3D1x::VertexBuffer> VertexBuffers;  // 0x150
    Scaleform::Render::D3D1x::MeshBufferSetImpl<Scaleform::Render::D3D1x::IndexBuffer> IndexBuffers;  // 0x198
    bool Locked;  // 0x1e0
    unsigned __int64 VBSizeEvictedInLock;  // 0x1e8
    Scaleform::Render::D3D1x::MeshBuffer::LockList LockedBuffers;  // 0x1f0
    Scaleform::List<Scaleform::Render::MeshBuffer, Scaleform::Render::MeshBuffer> ChunkBuffers;  // 0x1f8
    Scaleform::List<Scaleform::Render::MeshBuffer, Scaleform::Render::MeshBuffer> PendingDestructionBuffers;  // 0x208
    Scaleform::Ptr<ID3D11Buffer> pMaskEraseBatchVertexBuffer;  // 0x218
};

}  // namespace D3D1x

}  // namespace Render

}  // namespace Scaleform
