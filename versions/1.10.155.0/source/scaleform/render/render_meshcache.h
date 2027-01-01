#pragma once
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_containers.h"
#include "scaleform/render/render_meshcacheconfig.h"
#include "scaleform/render/render_primitive.h"
#include "scaleform/render/render_sync.h"

namespace Scaleform { class AllocAddr; class MemoryHeap; template <class T, class U> class HashsetCachedEntry; }
namespace Scaleform { namespace Render { class ComplexMesh; class Fence; class Mesh; class MeshBase; class MeshBuffer; class MeshCache; class MeshCacheItem; class MeshCacheListSet; class PrimitiveBatch; class RQCacheInterface; struct MeshCacheItemUseNode; struct MeshStagingNode; struct VertexFormat; }}

namespace Scaleform {

namespace Render {

enum MeshCacheListType {
    MCL_Uncached,
    MCL_InFlight,
    MCL_ThisFrame,
    MCL_PrevFrame,
    MCL_LRUTail,
    MCL_PendingFree,
    MCL_ItemCount,
};

class MeshCacheItem : public Scaleform::ListNode<Scaleform::Render::MeshCacheItem> {
public:
    enum MeshType {
        Mesh_Regular,
        Mesh_Complex,
        Mesh_Destroyed,
    };
    struct MeshBaseContent {
        MeshBaseContent(const StrideArray<MeshBase *> &meshes) : Meshes(meshes), HashKey((unsigned)CalcHashKey(meshes)) { }
        MeshBaseContent(MeshBase **pmeshes, unsigned meshCount) : Meshes(pmeshes, meshCount), HashKey((unsigned)CalcHashKey(pmeshes, meshCount)) { }
        unsigned GetMeshCount() const { return (unsigned)Meshes.GetSize(); }
        MeshBase *operator[](unsigned i) const { return Meshes[i]; }
        Scaleform::Render::StrideArray<Scaleform::Render::MeshBase *> Meshes;  // 0x0
        unsigned int HashKey;  // 0x18
    };
    struct MeshContent : public Scaleform::Render::MeshCacheItem::MeshBaseContent {
        MeshContent(PrimitiveBatch *pbatch) : MeshBaseContent(pbatch->GetMeshes_InstanceAdjusted()) { }
        MeshContent(Mesh **pmeshes, unsigned meshCount) : MeshBaseContent((MeshBase **)pmeshes, meshCount) { }
        Mesh *operator[](unsigned i) const { return (Mesh *)Meshes[i]; }
        bool IsLargeMesh() const { return GetMeshCount() > 0 && operator[](0)->LargeMesh; }
    };
    class HashFunctor {
    public:
        unsigned __int64 operator()(const MeshBaseContent &data) const { return data.HashKey; }
        unsigned __int64 operator()(MeshCacheItem *data) const { return data->HashKey; }
    };
    typedef Scaleform::Render::MeshCacheItem::MeshBaseContent AltLookupKey;
friend class MeshCacheListSet;

private:
    MeshCache *GetCache() const;
public:
    static Scaleform::Render::MeshCacheItem * Create(Scaleform::Render::MeshCacheItem::MeshType, Scaleform::Render::MeshCacheListSet *, unsigned __int64, Scaleform::Render::MeshCacheItem::MeshBaseContent &, unsigned __int64, unsigned int, unsigned int);
    void Destroy(Scaleform::Render::MeshBase *, bool);
    static Scaleform::Render::MeshCacheItem * FindMeshSourceBatch(Scaleform::Render::Mesh *, unsigned int *, unsigned int *, Scaleform::Render::MeshCacheItem *);
    void NotifyMeshRelease(Scaleform::Render::MeshBase *);
    void MoveToCacheListFront(MeshCacheListType list);
    Scaleform::Render::MeshUseStatus GetUseStatus() const;
    MeshCacheListType GetListType() const { return ListType; }
    static UPInt CalcHashKey(const StrideArray<MeshBase *> &meshes) {
        UPInt key = 0;
        for (UPInt i = 0; i < meshes.GetSize(); i++)
            key ^= (UPInt)meshes[i] >> 5;
        return key;
    }
    static UPInt CalcHashKey(MeshBase **pmeshes, unsigned meshCount) {
        UPInt key = 0;
        for (UPInt i = 0; i < meshCount; i++)
            key ^= (UPInt)pmeshes[i] >> 5;
        return key;
    }
    bool Equals(const StrideArray<MeshBase *> &meshes) {
        if (MeshCount != (unsigned)meshes.GetSize())
            return false;
        for (unsigned i = 0; i < MeshCount; i++) {
            if (pMeshes[i] != meshes[i])
                return false;
        }
        return true;
    }
private:
    Scaleform::Render::MeshCacheListSet * pCacheList;  // 0x10
    Scaleform::Render::MeshCacheListType ListType;  // 0x18
public:
    Scaleform::Render::MeshCacheItem::MeshType Type;  // 0x1c
    Scaleform::List<Scaleform::Render::MeshCacheItemUseNode, Scaleform::Render::MeshCacheItemUseNode> PrimitiveBatches;  // 0x20
    unsigned int HashKey;  // 0x30
    unsigned int MeshCount;  // 0x34
    Scaleform::Render::MeshBase ** pMeshes;  // 0x38
    unsigned __int64 AllocSize;  // 0x40
    unsigned int VertexCount;  // 0x48
    unsigned int IndexCount;  // 0x4c
    Scaleform::Ptr<Scaleform::Render::Fence> GPUFence;  // 0x50
};

inline bool operator==(MeshCacheItem *pitem, const MeshCacheItem::MeshBaseContent &content) {
    if (pitem->MeshCount != (unsigned)content.Meshes.GetSize())
        return false;
    for (unsigned i = 0; i < pitem->MeshCount; i++) {
        if (pitem->pMeshes[i] != content.Meshes[i])
            return false;
    }
    return true;
}

class MeshCacheListSet {
public:
    struct ListSlot : public Scaleform::List<Scaleform::Render::MeshCacheItem, Scaleform::Render::MeshCacheItem> {
        ListSlot() : Size(0) { }
        unsigned __int64 Size;  // 0x10
    };
    MeshCacheListSet(MeshCache *pcache) : pCache(pcache) { }
    ~MeshCacheListSet() {}
    void PushFront(MeshCacheListType type, MeshCacheItem *p) {
        p->ListType = type;
        Slots[type].PushFront(p);
        Slots[type].Size += p->AllocSize;
    }
    void RemoveNode(MeshCacheItem *p) {
        p->RemoveNode();
        Slots[p->ListType].Size -= p->AllocSize;
    }
    void PushListToFront(MeshCacheListType listDest, MeshCacheListType listSrc) {
        ListSlot &src = Slots[listSrc];
        for (MeshCacheItem *p = src.GetFirst(); !src.IsNull(p); p = src.GetNext(p))
            p->ListType = listDest;
        Slots[listDest].PushListToFront(src);
        Slots[listDest].Size += src.Size;
        src.Size = 0;
    }
    Scaleform::Render::MeshCache * GetCache() const { return pCache; }
    Scaleform::Render::MeshCacheListSet::ListSlot &GetSlot(Scaleform::Render::MeshCacheListType aeMeshCacheListType) {
        return Slots[aeMeshCacheListType];
    }
    ListSlot *GetSlots() { return Slots; }
    unsigned __int64 GetSlotSize(Scaleform::Render::MeshCacheListType aeMeshCacheListType) const { return Slots[aeMeshCacheListType].Size; }
    bool EvictLRU(MeshCacheListType type, AllocAddr &allocator, UPInt size) { return EvictLRU(Slots[type], allocator, size); }
    bool EvictLRU(Scaleform::Render::MeshCacheListSet::ListSlot &, Scaleform::AllocAddr &, unsigned __int64);
    bool EvictLRUTillLimit(MeshCacheListType type, AllocAddr &allocator, UPInt size, UPInt limit) {
        return EvictLRUTillLimit(Slots[type], allocator, size, limit);
    }
    bool EvictLRUTillLimit(Scaleform::Render::MeshCacheListSet::ListSlot &, Scaleform::AllocAddr &, unsigned __int64, unsigned __int64);
    bool EvictPendingFree(Scaleform::AllocAddr &);
    void EvictAll();
    void EndFrame();
private:
    Scaleform::Render::MeshCache * pCache;  // 0x0
    Scaleform::Render::MeshCacheListSet::ListSlot Slots[6];  // 0x8
};


inline MeshCache *MeshCacheItem::GetCache() const { return pCacheList->GetCache(); }

inline void MeshCacheItem::MoveToCacheListFront(MeshCacheListType list) {
    pCacheList->RemoveNode(this);
    pCacheList->PushFront(list, this);
}
class MeshStagingBuffer {
    bool AllocateBufferSpace(unsigned __int64 *, unsigned __int64);
public:
    MeshStagingBuffer();
    ~MeshStagingBuffer();
    bool Initialize(Scaleform::MemoryHeap *, unsigned __int64);
    void Reset();
    unsigned char * GetBuffer() const { return pBuffer; }
    UPInt GetBufferSize() const { return BufferSize; }
    bool IsCached(Scaleform::Render::MeshBase *apMeshBase) { return apMeshBase->StagingBufferSize != 0; }
    void PinMesh(MeshBase *pmesh) {
        if (!pmesh->PinCount)
            TotalPinnedSize += pmesh->StagingBufferSize;
        pmesh->PinCount++;
    }
    void UnpinMesh(MeshBase *pmesh) {
        if (pmesh->PinCount) {
            pmesh->PinCount--;
            if (!pmesh->PinCount)
                TotalPinnedSize -= pmesh->StagingBufferSize;
        }
    }
    bool AllocateMesh(Scaleform::Render::Mesh *, unsigned __int64, unsigned __int64, unsigned __int64);
private:
    unsigned char * pBuffer;  // 0x0
    unsigned __int64 BufferSize;  // 0x8
    unsigned __int64 TotalPinnedSize;  // 0x10
    unsigned __int64 PinSizeLimit;  // 0x18
    Scaleform::List<Scaleform::Render::MeshStagingNode, Scaleform::Render::MeshStagingNode> MeshList;  // 0x20
};

class MeshBuffer : public Scaleform::ListNode<Scaleform::Render::MeshBuffer>, public Scaleform::NewOverrideBase<2> {
public:
    enum AllocType {
        AT_None,
        AT_Reserve,
        AT_Chunk,
        AT_Direct,
    };
    virtual ~MeshBuffer() {}
    MeshBuffer(unsigned __int64 aiValue, Scaleform::Render::MeshBuffer::AllocType aeAllocType, unsigned int auiValue) :
        Arena(auiValue),
        Type(aeAllocType),
        Size(aiValue),
        pData(0) {
    }
    Scaleform::Render::MeshBuffer::AllocType GetType() const { return Type; }
    unsigned __int64 GetSize() const { return Size; }
    unsigned GetArena() const { return Arena; }
    unsigned int Arena;  // 0x18
    Scaleform::Render::MeshBuffer::AllocType Type;  // 0x1c
    unsigned __int64 Size;  // 0x20
    void * pData;  // 0x28
};

class MeshCache : public Scaleform::Render::CacheBase, public Scaleform::Render::MeshCacheConfig {
public:
    enum AllocResult {
        Alloc_Fail,
        Alloc_Fail_TooBig,
        Alloc_Fail_ThisFrame,
        Alloc_Success,
        Alloc_StateError,
    };
    enum QueueMode {
        QM_WaitForFences,
        QM_ExtendLocks,
    };
    class StagingBufferPrep {
    public:
        StagingBufferPrep(Scaleform::Render::MeshCache *, Scaleform::Render::MeshCacheItem::MeshContent &, const Scaleform::Render::VertexFormat *, bool);
    private:
        StagingBufferPrep(const Scaleform::Render::MeshCache::StagingBufferPrep &);
        void operator=(Scaleform::Render::MeshCache::StagingBufferPrep &);
    public:
        void GenerateMeshes(Scaleform::Render::MeshCacheItem *);
        ~StagingBufferPrep();
    private:
        Scaleform::Render::MeshCache * pCache;  // 0x0
        Scaleform::Render::MeshCacheItem::MeshContent & MC;  // 0x8
        bool CanCopyData;  // 0x10
        bool PinMeshes;  // 0x11
        const Scaleform::Render::VertexFormat * pVertexFormat;  // 0x18
        bool PinnedFlagArray[256];  // 0x20
    };
    struct MeshResult {
        enum ResultType {
            Success_Staging,
            Success_LargeMesh,
            Fail_Staging_NoBuffer,
            Fail_LargeMesh_NeedCache,
            Fail_LargeMesh_TooBig = 5,
            Fail_LargeMesh_ThisFrame = 7,
            Fail_General = 6,
        };
        MeshResult(const Scaleform::Render::MeshCache::MeshResult &arMeshResult) { Value = arMeshResult.Value; }
        MeshResult(Scaleform::Render::MeshCache::MeshResult::ResultType aeResultType) : Value(aeResultType) {}
        bool operator==(Scaleform::Render::MeshCache::MeshResult::ResultType aeResultType) { return Value == aeResultType; }
        bool operator==(const MeshResult &other) { return Value == other.Value; }
        bool operator!=(Scaleform::Render::MeshCache::MeshResult::ResultType aeResultType) { return Value != aeResultType; }
        bool operator!=(const MeshResult &other) { return Value != other.Value; }
        bool IsLargeMesh() const { return (Value & 1) != 0; }
        bool Succeded() const { return Value <= Success_LargeMesh; }
        Scaleform::Render::MeshCache::MeshResult::ResultType Value;  // 0x0
    };
    enum StatType {
        MeshBuffer_Common,
        MeshBuffer_Vertex,
        MeshBuffer_Index,
        MeshBuffer_GpuMem = 4,
        MeshBuffer_StatCount = 7,
    };
    struct Stats {
        Stats() {
            UsedSize[0] = 0;
            TotalSize[0] = 0;
            UsedSize[1] = 0;
            TotalSize[1] = 0;
            UsedSize[2] = 0;
            TotalSize[2] = 0;
            UsedSize[3] = 0;
            TotalSize[3] = 0;
            UsedSize[4] = 0;
            TotalSize[4] = 0;
            UsedSize[5] = 0;
            TotalSize[5] = 0;
            UsedSize[6] = 0;
            TotalSize[6] = 0;
        }
        unsigned __int64 GetTotal(int) const;
        unsigned __int64 GetUsed(int) const;
        unsigned __int64 TotalSize[7];  // 0x0
        unsigned __int64 UsedSize[7];  // 0x38
    };
    typedef Scaleform::HashSetLH<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::Render::MeshCacheItem::HashFunctor, 2, Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor> > CacheItemHashType;
    virtual Scaleform::Render::MeshCache::QueueMode GetQueueMode() const { return QM_WaitForFences; }
    virtual void BeginFrame() { }
    virtual void EndFrame() = 0;
    virtual bool LockBuffers() { return false; }
    virtual bool AreBuffersLocked() const { return false; }
    virtual Scaleform::Render::MeshUseStatus GetItemUseStatus(const Scaleform::Render::MeshCacheItem *);
    virtual unsigned __int64 Evict(Scaleform::Render::MeshCacheItem *, Scaleform::AllocAddr *, Scaleform::Render::MeshBase *) = 0;
    virtual bool PreparePrimitive(Scaleform::Render::PrimitiveBatch *, Scaleform::Render::MeshCacheItem::MeshContent &, bool) = 0;
    virtual bool SetLargeMeshVertices(Scaleform::Render::MeshCacheItem *, const Scaleform::Render::VertexFormat *, unsigned __int64, unsigned char *, unsigned int, const Scaleform::Render::VertexFormat *, unsigned char *);
    virtual bool SetLargeMeshIndices(Scaleform::Render::MeshCacheItem *, const Scaleform::Render::VertexFormat *, unsigned __int64, const unsigned short *, unsigned int, const Scaleform::Render::VertexFormat *, unsigned char *);
    virtual Scaleform::Render::MeshCache::AllocResult AllocCacheItem(Scaleform::Render::MeshCacheItem **, unsigned char **, unsigned short **, Scaleform::Render::MeshCacheItem::MeshType, Scaleform::Render::MeshCacheItem::MeshBaseContent &, unsigned __int64, unsigned int, unsigned int, bool, const Scaleform::Render::VertexFormat *) = 0;
    virtual void PostUpdateMesh(MeshCacheItem *) { }
    virtual void GetStats(Scaleform::Render::MeshCache::Stats *apStats) {}
    MeshCache(Scaleform::MemoryHeap *, const Scaleform::Render::MeshCacheParams &);
    virtual ~MeshCache();
    void SetRQCacheInterface(Scaleform::Render::RQCacheInterface *);
    virtual const Scaleform::Render::MeshCacheParams & GetParams() const { return Params; }
    virtual void UnlockBuffers() {}
    void MoveToCacheListFront(MeshCacheListType list, MeshCacheItem *p) {
        if (p)
            p->MoveToCacheListFront(list);
    }
    bool GetHashPrimitive(PrimitiveBatch *pbatch, MeshCacheItem::MeshContent &mc) {
        MeshCacheItem **ppitem = BatchCacheItemHash.GetAlt(mc);
        if (ppitem) {
            pbatch->SetCacheItem(*ppitem);
            return true;
        }
        return false;
    }
    Scaleform::Render::MeshCache::MeshResult GenerateMesh(Scaleform::Render::Mesh *, const Scaleform::Render::VertexFormat *, const Scaleform::Render::VertexFormat *, const Scaleform::Render::VertexFormat *, bool);
    bool PrepareComplexMesh(Scaleform::Render::ComplexMesh *, bool);
    Scaleform::MemoryHeap * pHeap;  // 0x10
    Scaleform::Render::RQCacheInterface * pRQCaches;  // 0x18
    Scaleform::Render::MeshCacheParams Params;  // 0x20
    Scaleform::Render::MeshStagingBuffer StagingBuffer;  // 0x68
    Scaleform::HashSetLH<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor, Scaleform::Render::MeshCacheItem::HashFunctor, 2, Scaleform::HashsetCachedEntry<Scaleform::Render::MeshCacheItem *, Scaleform::Render::MeshCacheItem::HashFunctor> > BatchCacheItemHash;  // 0x98
};

}  // namespace Render

}  // namespace Scaleform
