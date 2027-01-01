#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x14243af50
// Scaleform::Render::Primitive::EmitToHAL   render_primitiveprocessor.cpp:35
namespace f4m_14243af60 {
extern "C" {
void* Render_Primitive_emitToHAL(void* arg1, void* arg2, void* arg3, void* arg4, void* arg5);
}

// Node whose tail holds the linked record and whose head carries a vtable.
// src: layout inferred from this function's field offsets
struct RecordNode {
    void* vtable;          // +0x00
    char reserved04[0x28]; // +0x04
    uint32_t flag;         // +0x30
    char reserved34[0xD4]; // +0x34
};

// Render_Primitive_EmitToHAL: forwards to the record visitor when the node is still live.
extern "C" void* Render_Primitive_EmitToHAL(void* owner, void* context, RecordNode* node)
{
    if (node->flag != 0)
        return node;
    return Render_Primitive_emitToHAL((char*)owner - 0x10, context, (char*)node + 0x48,
                         (char*)node + 0x108, node->vtable);
}
}   // namespace f4m_14243af60

// @f4 0x14243afd0
// Scaleform::Render::MeshCache::GetHashPrimitive   render_meshcache.h:553
namespace f4m_14243afe0 {
namespace Scaleform {
class MemoryHeap;
template<class T, int Stat> struct AllocatorLH;
template<class T, class H> class HashsetCachedEntry {
public:
    ptrdiff_t NextInChain;
    size_t HashValue;
    T Value;
    size_t GetCachedHash(size_t) const { return HashValue; }
};
template<class T, class HashF, class AltHashF, class Alloc, class Entry> class HashSetBase {
    struct TableType {
        size_t EntryCount, SizeMask;
        Entry Entries[1];
    };
    TableType* pTable;
    template<class K> ptrdiff_t findIndexCore(const K& key, size_t hash) const {
        ptrdiff_t index = hash;
        const Entry* entry = &pTable->Entries[index];
        if (entry->NextInChain == -2 || entry->GetCachedHash(pTable->SizeMask) != hash)
            return -1;
        for (;;) {
            if (entry->GetCachedHash(pTable->SizeMask) == hash && key == entry->Value)
                return index;
            index = entry->NextInChain;
            if (index == -1)
                return -1;
            entry = &pTable->Entries[index];
        }
    }
    template<class K> ptrdiff_t findIndexAlt(const K& key) const {
        if (!pTable)
            return -1;
        size_t hash = AltHashF()(key);
        return findIndexCore(key, hash & pTable->SizeMask);
    }
public:
    template<class K> bool GetAlt(const K& key, T* result) const {
        ptrdiff_t index = findIndexAlt(key);
        if (index >= 0) {
            if (result)
                *result = pTable->Entries[index].Value;
            return true;
        }
        return false;
    }
};
template<class T> struct ListNode { T* pPrev; T* pNext; };
template<class T, class Node = T> class List { ListNode<Node> Root; };

namespace Render {
class Mesh;
class MeshStagingNode;
class RQCacheInterface;
template<class T> class StrideArray {
    T* Data;
    size_t Size, Stride;
public:
    size_t GetSize() const { return Size; }
    const T& operator[](size_t index) const {
        return *reinterpret_cast<const T*>(reinterpret_cast<const char*>(Data) + index * Stride);
    }
};
class MeshCacheListSet;
class MeshCacheItemUseNode;
class MeshBase;
class MeshCacheItem : public ListNode<MeshCacheItem> {
    MeshCacheListSet* pCacheList;
    unsigned ListType, MeshType;
    List<MeshCacheItemUseNode> UseNodes;
    unsigned HashKey, MeshCount;
    MeshBase** pMeshes;
public:
    struct MeshContent {
        StrideArray<MeshBase*> Meshes;
        unsigned HashKey;
        bool operator==(const MeshCacheItem* item) const;
    };
    class HashFunctor {
    public:
        size_t operator()(const MeshContent& content) const { return content.HashKey; }
    };
};
inline bool MeshCacheItem::MeshContent::operator==(const MeshCacheItem* item) const
{
    if (item->MeshCount != unsigned(Meshes.GetSize()))
        return false;
    for (unsigned i = 0; i < item->MeshCount; ++i)
        if (item->pMeshes[i] != Meshes[i])
            return false;
    return true;
}
class MeshCacheItemUseNode : public ListNode<MeshCacheItemUseNode> {
    MeshCacheItem* pMeshItem;
public:
    void SetMeshItem(MeshCacheItem* item);
};
class PrimitiveBatch : public ListNode<PrimitiveBatch> {
public:
    MeshCacheItemUseNode CacheItem;
};

// The primary base exposes cache unlocking to the render queue; its spelling is inferred.
class CacheBase {
public:
    virtual ~CacheBase();
    virtual void UnlockBuffers() = 0;
};
class MeshCacheConfig {
public:
    virtual ~MeshCacheConfig();
};
struct MeshCacheParams {
    size_t MemReserve, MemLimit, MemGranularity, LRUTailSize;
    size_t StagingBufferSize, VBLockEvictSizeLimit;
    unsigned MaxBatchInstances, InstancingThreshold, NoBatchVerticesSizeThreshold;
    unsigned MaxVerticesSizeInBatch, MaxIndicesInBatch;
};
class MeshStagingBuffer {
    unsigned char* pBuffer;
    size_t BufferSize, TotalPinnedSize, PinSizeLimit;
    List<MeshStagingNode> StagingNodes;
};
class MeshCache : public CacheBase, public MeshCacheConfig {
    MemoryHeap* pHeap;
    RQCacheInterface* pRQCache;
    MeshCacheParams Params;
    MeshStagingBuffer StagingBuffer;
    typedef MeshCacheItem::HashFunctor HashFunctor;
    HashSetBase<MeshCacheItem*, HashFunctor, HashFunctor, AllocatorLH<MeshCacheItem*, 2>,
                HashsetCachedEntry<MeshCacheItem*, HashFunctor> > MeshSet;
public:
    bool GetHashPrimitive(PrimitiveBatch* batch, MeshCacheItem::MeshContent& content);
};

// src: PC_PDB_2019 0x14243afe0
bool MeshCache::GetHashPrimitive(PrimitiveBatch* batch, MeshCacheItem::MeshContent& content)
{
    MeshCacheItem* item;
    if (!MeshSet.GetAlt(content, &item))
        return false;
    batch->CacheItem.SetMeshItem(item);
    return true;
}
}}
}   // namespace f4m_14243afe0

// @f4 0x14243b140
// Scaleform::Render::Primitive::Prepare   render_primitiveprocessor.cpp:26
namespace f4m_14243b150 {
extern uint64_t Render_PrimitivePrepareBuffer_ProcessPrimitive(uint64_t, uint64_t);
extern void Render_PrimitivePrepareBuffer_StartPrimitive(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t Render_Primitive_Prepare(int64_t argument1,int64_t argument2,uint64_t *argument3,uint8_t argument4)
{
  uint64_t value1;

  if (*(int *)((int64_t)argument3 + 0x2c) != 0) {
    return 0;
  }
  if (argument2 != argument3[9]) {
    Render_PrimitivePrepareBuffer_StartPrimitive((uint64_t)(argument3 + 9), (uint64_t)(argument2), (uint64_t)(argument1 + -0x10), (uint64_t)(argument3 + 0x21), (uint64_t)(*argument3), (uint64_t)(argument3[1]));
  }
  value1 = Render_PrimitivePrepareBuffer_ProcessPrimitive((uint64_t)(argument3 + 9), (uint64_t)(argument4));
  return value1;
}
}   // namespace f4m_14243b150

// @f4 0x14243b420
// Scaleform::Render::PrimitivePrepareBuffer::StartPrimitive   render_primitiveprocessor.cpp:98
namespace f4m_14243b430 {
struct Info_14243b430
{
    char pad00[0x10];
    uint32_t id;                    // 0x10
    char pad14[0x1c];
    void* data;                     // 0x30
};

struct Source_14243b430
{
    char pad00[0x20];
    Info_14243b430* info;           // 0x20
    char pad28[8];
    void* cursor;                   // 0x30
};

class Reader_14243b430
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual void v40();
    virtual void v41();
    virtual void Read(uint32_t id, void* data, void** a, void** b, void** c, int flag);     // 0x210
    virtual int Count(Source_14243b430* source);                                  // 0x218
};

struct Scanner_14243b430
{
    void* f00;                      // 0x00
    void* f08;                      // 0x08
    Reader_14243b430* reader;       // 0x10
    void* f18;                      // 0x18
    Source_14243b430* source;       // 0x20
    int count;                      // 0x28
    void* data;                     // 0x30
    void* a;                        // 0x38
    void* b;                        // 0x40
    void* c;                        // 0x48
    int f50;                        // 0x50
    void* cur0;                     // 0x58
    void* cur1;                     // 0x60
    void* cur2;                     // 0x68
    uint8_t f70;                    // 0x70

    void Render_PrimitivePrepareBuffer_StartPrimitive(void* p0, Source_14243b430* src, void* p1, Reader_14243b430* rd, void* p3);
};

void Scanner_14243b430::Render_PrimitivePrepareBuffer_StartPrimitive(void* p0, Source_14243b430* src, void* p1, Reader_14243b430* rd, void* p3)
{
    f00 = p0;
    f08 = p1;
    reader = rd;
    f18 = p3;
    source = src;
    count = 0;
    data = src->info->data;
    if (data)
    {
        rd->Read(src->info->id, data, &a, &b, &c, 0);
        count = reader->Count(src);
    }
    else
    {
        c = 0;
        b = 0;
        a = 0;
    }
    f50 = 0;
    void* cursor = src->cursor;
    f70 = 0;
    cur2 = cursor;
    cur1 = cursor;
    cur0 = cursor;
}
}   // namespace f4m_14243b430

// @f4 0x14243b4f0
// Scaleform::Render::PrimitivePrepareBuffer::attemptMergeBatches   render_primitiveprocessor.cpp:552
namespace f4m_14243b500 {
// src: PC_PDB_2019 0x14243b500 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (member, IsEmitting)
        struct RQEmitBuffer
        {
            bool IsEmitting(void* item) const { return item == pItem; }

            void* pItem;
        };

        // src: PDB 1.10.155 (member, GetItem)
        struct RQPrepareBuffer
        {
            void* GetItem() const { return pItem; }

            void* pItem;
        };

        // src: PDB 1.10.155 (member)
        struct VertexFormat
        {
            unsigned int Size;
        };

        // src: PDB 1.10.155 (members)
        struct MeshCacheParams
        {
            uint8_t unknown000[0x3c];
            unsigned int MaxVerticesSizeInBatch;
            unsigned int MaxIndicesInBatch;
        };

        // src: PDB 1.10.155 (slots)
        class CacheBase
        {
        public:
            virtual ~CacheBase();
            virtual void UnlockBuffers() = 0;
        };

        // src: PDB 1.10.155 (slots)
        class MeshCacheConfig
        {
        public:
            virtual ~MeshCacheConfig();
            virtual void unknown008();
            virtual const MeshCacheParams& GetParams() const = 0;
        };

        class MeshCache : public CacheBase, public MeshCacheConfig
        {
        };

        // src: PDB 1.10.155 (BatchType, members, CalcMeshSizes, ClearCacheItem, RemoveAndFree)
        class PrimitiveBatch
        {
        public:
            enum BatchType
            {
                DP_Single = 0,
                DP_Batch = 1,
                DP_Instanced = 2
            };

            void CalcMeshSizes(unsigned int* pvertexCount, unsigned int* pindexCount);
            void ClearCacheItem();
            void RemoveAndFree();

            uint8_t unknown000[0x28];
            BatchType Type;
            uint8_t unknown02c[0xc];
            bool LargeMesh;
            uint8_t unknown039[0xf];
            unsigned int MeshCount;
            unsigned int MeshIndex;
        };

        // src: PDB 1.10.155 (base, member)
        class PrimitiveEmitBuffer : public RQEmitBuffer
        {
        public:
            PrimitiveBatch* pDraw;
        };

        // src: PDB 1.10.155 (base, members, attemptMergeBatches, patchEmitDrawStartIfEq)
        class PrimitivePrepareBuffer : public RQPrepareBuffer
        {
        public:
            PrimitiveEmitBuffer* pEmitBuffer;
            uint8_t unknown010[0x8];
            MeshCache* pCache;
            uint8_t unknown020[0x8];
            unsigned int MaximumBatchCount;
            uint8_t unknown02c[0x14];
            const VertexFormat* pBatchVFormat;
            uint8_t unknown048[0x10];
            PrimitiveBatch* pPrepare;
            uint8_t unknown060[0x8];
            PrimitiveBatch* pConvert;
            bool Converting;

        private:
            bool attemptMergeBatches(PrimitiveBatch* pfirst, PrimitiveBatch* psecond, PrimitiveBatch* pother,
                                     PrimitiveBatch* pknown, unsigned int& knownVerticesSize,
                                     unsigned int& knownIndexCount);

            // declared inline by the library
            inline void patchEmitDrawStartIfEq(PrimitiveBatch* oldStart, PrimitiveBatch* newStart);
        };

        void PrimitivePrepareBuffer::patchEmitDrawStartIfEq(PrimitiveBatch* oldStart, PrimitiveBatch* newStart)
        {
            if (pEmitBuffer->IsEmitting(GetItem()))
            {
                if (pEmitBuffer->pDraw == oldStart)
                {
                    pEmitBuffer->pDraw = newStart;
                }
            }
        }

        bool PrimitivePrepareBuffer::attemptMergeBatches(PrimitiveBatch* pfirst, PrimitiveBatch* psecond,
                                                         PrimitiveBatch* pother, PrimitiveBatch* pknown,
                                                         unsigned int& knownVerticesSize, unsigned int& knownIndexCount)
        {
            if (pother->LargeMesh || !pBatchVFormat ||
                ((pother->Type != PrimitiveBatch::DP_Batch) && (pother->Type != PrimitiveBatch::DP_Single)))
            {
                return false;
            }

            const MeshCacheParams& cacheParams = pCache->GetParams();
            unsigned int meshCount = pfirst->MeshCount + psecond->MeshCount;
            if (meshCount > MaximumBatchCount)
            {
                return false;
            }

            // room for the other batch's meshes
            unsigned int otherVertexCount, otherIndexCount;
            pother->CalcMeshSizes(&otherVertexCount, &otherIndexCount);

            if (((knownVerticesSize + otherVertexCount * pBatchVFormat->Size) > cacheParams.MaxVerticesSizeInBatch) ||
                ((knownIndexCount + otherIndexCount) > cacheParams.MaxIndicesInBatch))
            {
                return false;
            }

            // the known batch takes over both; the first batch has the smaller mesh index
            pknown->MeshCount = meshCount;
            pknown->MeshIndex = pfirst->MeshIndex;
            pknown->Type = PrimitiveBatch::DP_Batch;
            pknown->ClearCacheItem();

            pother->RemoveAndFree();

            patchEmitDrawStartIfEq(pfirst, pknown);
            if (pPrepare == pfirst)
            {
                pPrepare = pknown;
            }
            pConvert = pknown;

            knownVerticesSize += otherVertexCount * pBatchVFormat->Size;
            knownIndexCount += otherIndexCount;

            // the conversion has to run again, the first mesh index changed
            Converting = false;
            return false;
        }
    }
}
}   // namespace f4m_14243b500

// @f4 0x14243b630
// Scaleform::Render::PrimitivePrepareBuffer::batchConvertBegin   render_primitiveprocessor.cpp:229
namespace f4m_14243b640 {
extern "C" void Render_Primitive_updateMeshIndicies_Impl(void* self);

struct Inner_14243b640 {
    uint8_t unk00[0x48];
    uint32_t unk48;
    uint8_t unk4c[0x0c];
    uint32_t unk58;
};

struct Mid_14243b640 {
    uint8_t unk00[0x40];
    Inner_14243b640* unk40;
    uint32_t unk48;
};

struct Outer_14243b640 {
    uint8_t unk00[0x68];
    Mid_14243b640* unk68;
    uint8_t unk70;
};

extern "C" bool Render_PrimitivePrepareBuffer_batchConvertBegin(Outer_14243b640* self)
{
    Inner_14243b640* inner = self->unk68->unk40;
    if (inner->unk58 < inner->unk48) {
        Render_Primitive_updateMeshIndicies_Impl(inner);
    }
    if (self->unk68->unk48 == 0) {
        return false;
    }
    self->unk70 = 1;
    return true;
}
}   // namespace f4m_14243b640

// @f4 0x14243bb00
// Scaleform::Render::Primitive::emitToHAL   render_primitiveprocessor.cpp:61
namespace f4m_14243bb10 {
struct Arg3;
struct Object;
struct Arg2;
struct Type3_28;
class Arg4;

struct Arg3
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Object
{
	char pad00[0x28];
	Type3_28* p28;
	unsigned __int64 u30;
	char pad38[0x10];
	unsigned int u48;
	char pad4c[0xc];
	unsigned int u58;
};

struct Arg2
{
	unsigned __int64 u0;
	char pad08[0x50];
	unsigned __int64 u58;
};

struct Type3_28
{
	char pad00[0x8];
	unsigned __int64 u8;
};

class Arg4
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
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34(Object*, unsigned __int64, unsigned __int64);
};

void Render_Primitive_updateMeshIndicies_Impl();

void Render_Primitive_emitToHAL(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2, Arg3* apArg3, Arg4* apArg4)
{
	unsigned __int64 v1;
	if (auiArg1 != apArg3->u0)
	{
	unsigned __int64 v0 = apThis->u30;
	apArg3->u0 = auiArg1;
	apArg3->u8 = v0;
	v1 = v0;
	}
	else
	{
	v1 = apArg3->u8;
	}
	unsigned __int64 v3;
	if (auiArg1 != apArg2->u0)
	{
	v3 = apThis->p28->u8;
	}
	else
	{
	unsigned __int64 v2 = apArg2->u58;
	apArg3->u8 = v2;
	v3 = v2;
	}
	if (apThis->u58 < apThis->u48)
	{
	Render_Primitive_updateMeshIndicies_Impl();
	}
	apArg4->V34(apThis, v1, v3);
}
}   // namespace f4m_14243bb10

// @f4 0x142b37ed0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:61
namespace f4m_142b37ee0 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b37ee0()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b37ee0
