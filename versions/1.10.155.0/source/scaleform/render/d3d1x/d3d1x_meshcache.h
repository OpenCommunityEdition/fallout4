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

class MeshCacheItem : public Scaleform::Render::MeshCacheItem {
public:
    static Scaleform::Render::D3D1x::MeshCacheItem * Create(Scaleform::Render::MeshCacheItem::MeshType, Scaleform::Render::MeshCacheListSet *, Scaleform::Render::MeshCacheItem::MeshBaseContent &, Scaleform::Render::D3D1x::VertexBuffer *, Scaleform::Render::D3D1x::IndexBuffer *, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned int);
private:
    Scaleform::Render::D3D1x::VertexBuffer * pVertexBuffer;  // 0x58
    Scaleform::Render::D3D1x::IndexBuffer * pIndexBuffer;  // 0x60
    unsigned __int64 VBAllocOffset;  // 0x68
    unsigned __int64 VBAllocSize;  // 0x70
    unsigned __int64 IBAllocOffset;  // 0x78
    unsigned __int64 IBAllocSize;  // 0x80
};

class MeshBuffer : public Scaleform::Render::MeshBuffer {
public:
    enum BufferType {
        Buffer_Vertex,
        Buffer_Index,
    };
    struct LockList {
        LockList() : pFirst(0) {}
        void Add(Scaleform::Render::D3D1x::MeshBuffer *apMeshBuffer) {
            apMeshBuffer->pNextLock = pFirst;
            pFirst = apMeshBuffer;
        }
        void UnlockAll(ID3D11DeviceContext *apID3D11DeviceContext) {
            if (pFirst) {
                Scaleform::Render::D3D1x::MeshBuffer *pFirst2 = pFirst;
                do {
                    pFirst2->Unlock(apID3D11DeviceContext);
                    pFirst2 = pFirst2->pNextLock;
                } while (pFirst2);
                pFirst = pFirst2;
            } else {
                pFirst = 0;
            }
        }
        Scaleform::Render::D3D1x::MeshBuffer * pFirst;  // 0x0
    };
    virtual bool allocBuffer(ID3D11Device *) = 0;
    virtual bool DoLock(ID3D11DeviceContext *) = 0;
    virtual void Unlock(ID3D11DeviceContext *) = 0;
    virtual Scaleform::Render::D3D1x::MeshBuffer::BufferType GetBufferType() const = 0;
    MeshBuffer(unsigned __int64, Scaleform::Render::MeshBuffer::AllocType, unsigned int);
    virtual ~MeshBuffer();
    unsigned __int64 GetIndex() const { return Index; }
    unsigned char * Lock(Scaleform::Render::D3D1x::MeshBuffer::LockList &, ID3D11DeviceContext *);
protected:
    unsigned __int64 Index;  // 0x30
    Scaleform::Render::D3D1x::MeshBuffer * pNextLock;  // 0x38
};

class MeshBufferSet {
public:
    virtual ~MeshBufferSet() {}
    virtual Scaleform::Render::D3D1x::MeshBuffer * CreateBuffer(unsigned __int64, Scaleform::Render::MeshBuffer::AllocType, unsigned int, Scaleform::MemoryHeap *, ID3D11Device *) = 0;
    MeshBufferSet(Scaleform::MemoryHeap *apMemoryHeap, unsigned __int64 aiValue) :
        Allocator(apMemoryHeap),
        Granularity(aiValue),
        TotalSize(0) {
    }
    void SetGranularity(unsigned __int64 aiValue) { Granularity = aiValue; }
    Scaleform::AllocAddr & GetAllocator() { return Allocator; }
    unsigned __int64 GetGranularity() const { return Granularity; }
    unsigned __int64 GetTotalSize() const { return TotalSize; }
    void DestroyBuffers(Scaleform::Render::MeshBuffer::AllocType);
    static unsigned __int64 SizeToAllocatorUnit(unsigned __int64 aiValue) { return aiValue + 15 >> 4; }
    void DestroyBuffer(Scaleform::Render::D3D1x::MeshBuffer *, bool);
    bool Alloc(unsigned __int64, Scaleform::Render::D3D1x::MeshBuffer **, unsigned __int64 *);
    unsigned __int64 Free(unsigned __int64 aiValue, Scaleform::Render::D3D1x::MeshBuffer *apMeshBuffer, unsigned __int64 aiValue2) {
        return Allocator.Free(apMeshBuffer->GetIndex() << 24 | aiValue2 >> 4, aiValue + 15 >> 4) << 4;
    }
    Scaleform::ArrayLH<Scaleform::Render::D3D1x::MeshBuffer *, 2, Scaleform::ArrayDefaultPolicy> Buffers;  // 0x8
    Scaleform::AllocAddr Allocator;  // 0x20
    unsigned __int64 Granularity;  // 0x38
    unsigned __int64 TotalSize;  // 0x40
};

template <class T>
class MeshBufferSetImpl : public Scaleform::Render::D3D1x::MeshBufferSet {
public:
    MeshBufferSetImpl(Scaleform::MemoryHeap *, unsigned __int64);
    virtual Scaleform::Render::D3D1x::MeshBuffer * CreateBuffer(unsigned __int64, Scaleform::Render::MeshBuffer::AllocType, unsigned int, Scaleform::MemoryHeap *, ID3D11Device *);
};

template <class T, class U>
class MeshBufferImpl : public Scaleform::Render::D3D1x::MeshBuffer {
public:
    typedef Scaleform::Render::D3D1x::MeshBufferImpl<ID3D11Buffer, U> Base;
    MeshBufferImpl(unsigned __int64, Scaleform::Render::MeshBuffer::AllocType, unsigned int);
    ID3D11Buffer * GetHWBuffer() const;
    virtual bool DoLock(ID3D11DeviceContext *);
    virtual void Unlock(ID3D11DeviceContext *);
    static U * Create(unsigned __int64, Scaleform::Render::MeshBuffer::AllocType, unsigned int, Scaleform::MemoryHeap *, ID3D11Device *, Scaleform::Render::D3D1x::MeshBufferSet &);
protected:
    Scaleform::Ptr<ID3D11Buffer> pBuffer;
    D3D11_MAPPED_SUBRESOURCE MappedBuffer;
};

class VertexBuffer : public Scaleform::Render::D3D1x::MeshBufferImpl<ID3D11Buffer, Scaleform::Render::D3D1x::VertexBuffer> {
public:
    VertexBuffer(unsigned __int64, Scaleform::Render::MeshBuffer::AllocType, unsigned int);
    virtual bool allocBuffer(ID3D11Device *);
    virtual Scaleform::Render::D3D1x::MeshBuffer::BufferType GetBufferType() const {
        return Scaleform::Render::D3D1x::MeshBuffer::Buffer_Vertex;
    }
};

class IndexBuffer : public Scaleform::Render::D3D1x::MeshBufferImpl<ID3D11Buffer, Scaleform::Render::D3D1x::IndexBuffer> {
public:
    IndexBuffer(unsigned __int64, Scaleform::Render::MeshBuffer::AllocType, unsigned int);
    virtual bool allocBuffer(ID3D11Device *);
    virtual Scaleform::Render::D3D1x::MeshBuffer::BufferType GetBufferType() const {
        return Scaleform::Render::D3D1x::MeshBuffer::Buffer_Index;
    }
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
