#include "f4_common.h"
#include <stdint.h>
#include <d3d11.h>

// @f4 0x142338280
// Scaleform::Render::D3D1x::MeshCache::EndFrame   d3d1x_meshcache.cpp:228
namespace f4m_142338290 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class MemoryHeap;

    namespace Alg
    {
        template <class T>
        inline const T Min(const T a, const T b)
        {
            return (a < b) ? a : b;
        }
    }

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

    template <class T>
    struct ListNode
    {
        void RemoveNode()
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
            pNext = pPrev = (T*)(UPInt)-1;
        }

        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        const T* GetListRoot() const { return static_cast<const T*>(&Root); }
        T* GetListRoot() { return static_cast<T*>(&Root); }
        T* GetLast() { return Root.pPrev; }
        bool IsEmpty() const { return Root.pNext == GetListRoot(); }
        void PushBack(T* pnew)
        {
            pnew->pPrev = Root.pPrev;
            pnew->pNext = (T*)((char*)&Root - 8);
            Root.pPrev->pNext = pnew;
            Root.pPrev = pnew;
        }

        ListNode<B> Root;
    };

    namespace Render
    {
        class MeshBuffer : public ListNode<MeshBuffer>
        {
        public:
            enum BufferType
            {
                Buffer_Vertex,
                Buffer_Index
            };

            virtual ~MeshBuffer();
            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual BufferType GetBufferType() const;

            UPInt GetSize() const { return Size; }
            UPInt GetIndex() const { return Index; }

            unsigned Arena;
            int Type;
            UPInt Size;
            void* pData;
            UPInt Index;
        };

        enum MeshCacheListType
        {
            MCL_Uncached,
            MCL_InFlight,
            MCL_PrevFrame,
            MCL_ThisFrame,
            MCL_LRUTail,
            MCL_PendingFree,
            MCL_ItemCount
        };

        class MeshCacheListSet
        {
        public:
            struct ListSlot
            {
                List<void> Items;
                UPInt Size;
            };

            void EndFrame();
            bool EvictPendingFree(AllocAddr& allocator, bool all = false);
            UPInt GetSlotSize(MeshCacheListType type) const { return Slots[type].Size; }
            ListSlot* GetSlots() { return Slots; }

            void* pCache;
            ListSlot Slots[MCL_ItemCount];
        };

        class MeshBufferSet
        {
        public:
            virtual ~MeshBufferSet();

            AllocAddr& GetAllocator() { return Allocator; }
            UPInt GetTotalSize() const { return TotalSize; }

            void Free(MeshBuffer* pbuffer)
            {
                Allocator.RemoveSegment(pbuffer->GetIndex() << 24, (pbuffer->GetSize() + 15) >> 4);
                TotalSize -= pbuffer->GetSize();
                Buffers[pbuffer->GetIndex()] = 0;
            }

            ArrayLH<MeshBuffer*> Buffers;
            AllocAddr Allocator;
            UPInt TotalSize;
        };

        namespace D3D1x
        {
            class MeshBuffer : public Render::MeshBuffer
            {
            };

            template <class Buffer>
            class MeshBufferSetImpl : public MeshBufferSet
            {
            };

            class VertexBuffer : public D3D1x::MeshBuffer
            {
            };

            class IndexBuffer : public D3D1x::MeshBuffer
            {
            };

            class MeshCache
            {
            public:
                virtual ~MeshCache();
                virtual void EndFrame();

                UPInt getTotalSize() const { return VertexBuffers.GetTotalSize() + IndexBuffers.GetTotalSize(); }

            private:
                void destroyPendingBuffers();
                bool evictMeshesInBuffer(MeshCacheListSet::ListSlot* plist, UPInt slotCount, D3D1x::MeshBuffer* pbuffer);

            public:
                MemoryHeap* pHeap;
                char pad10[0x30 - 0x10];
                UPInt MemGranularity;
                UPInt LRUTailSize;
                char pad40[0xb8 - 0x40];
                MeshCacheListSet CacheList;
                MeshBufferSetImpl<VertexBuffer> VertexBuffers;
                MeshBufferSetImpl<IndexBuffer> IndexBuffers;
                bool Locked;
                UPInt VBSizeEvictedInLock;
                void* LockedBuffers;
                List<Render::MeshBuffer> ChunkBuffers;
                List<Render::MeshBuffer> PendingDestructionBuffers;
            };

            // src: PC_PDB_2019 0x142338290
            void MeshCache::EndFrame()
            {
                CacheList.EndFrame();
                CacheList.EvictPendingFree(IndexBuffers.GetAllocator());
                CacheList.EvictPendingFree(VertexBuffers.GetAllocator());
                destroyPendingBuffers();

                UPInt totalFrameSize = CacheList.GetSlotSize(MCL_ThisFrame);
                UPInt lruTailSize = CacheList.GetSlotSize(MCL_LRUTail);
                UPInt expectedSize = totalFrameSize + Alg::Min(lruTailSize, LRUTailSize);
                expectedSize += expectedSize / 4;

                SPInt extraSpace = (SPInt)getTotalSize() - (SPInt)expectedSize;
                if (extraSpace > (SPInt)MemGranularity)
                {
                    while (!ChunkBuffers.IsEmpty() && (extraSpace > (SPInt)MemGranularity))
                    {
                        D3D1x::MeshBuffer* p = static_cast<D3D1x::MeshBuffer*>(ChunkBuffers.GetLast());
                        p->RemoveNode();
                        extraSpace -= (SPInt)p->GetSize();
                        MeshBufferSet& mbs = (p->GetBufferType() == Render::MeshBuffer::Buffer_Vertex) ? (MeshBufferSet&)VertexBuffers : (MeshBufferSet&)IndexBuffers;
                        bool freeNow = evictMeshesInBuffer(CacheList.GetSlots(), MCL_ItemCount, p);
                        mbs.Free(p);
                        if (freeNow)
                            delete p;
                        else
                            PendingDestructionBuffers.PushBack(p);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142338290

// @f4 0x142338450
// Scaleform::Render::D3D1x::MeshCache::Evict   d3d1x_meshcache.cpp:417
namespace f4m_142338460 {
struct Member;

struct GroupHandle
{
    void*   object;  // 00
    uint8_t unk08;   // 08
    uint8_t unk09;   // 09
    uint8_t active;  // 0A
};

struct GroupResource
{
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t id;     // 30
};

class Group
{
public:
    void Release(Member* member, bool freeMemory);

    Group*         next;        // 00
    Group*         prev;        // 08
    uint64_t       unk10;       // 10
    uint32_t       state;       // 18
    uint32_t       unk1C;       // 1C
    uint64_t       unk20;       // 20
    uint64_t       unk28;       // 28
    uint64_t       unk30;       // 30
    uint64_t       unk38;       // 38
    uint64_t       size;        // 40
    uint64_t       unk48;       // 48
    GroupHandle*   handle;      // 50
    GroupResource* primary;     // 58
    GroupResource* secondary;   // 60
    uint64_t       primaryOffset;     // 68
    uint64_t       primarySize;       // 70
    uint64_t       secondaryOffset;   // 78
    uint64_t       secondarySize;     // 80
};

struct GroupList
{
    Group* next;  // 00
    Group* prev;  // 08
};

struct GroupPool
{
    uint64_t unk00;  // 00
};

bool     Render_FenceImpl_IsPending(void* object, bool wait);
uint64_t Scaleform_AllocAddr_Free(GroupPool* pool, uint64_t key, uint64_t blocks);

struct GroupManager
{
    uint64_t  unk000;  // 000
    uint64_t  unk008;  // 008
    uint64_t  unk010;  // 010
    uint64_t  unk018;  // 018
    uint64_t  unk020;  // 020
    uint64_t  unk028;  // 028
    uint64_t  unk030;  // 030
    uint64_t  unk038;  // 038
    uint64_t  unk040;  // 040
    uint64_t  unk048;  // 048
    uint64_t  unk050;  // 050
    uint64_t  unk058;  // 058
    uint64_t  unk060;  // 060
    uint64_t  unk068;  // 068
    uint64_t  unk070;  // 070
    uint64_t  unk078;  // 078
    uint64_t  unk080;  // 080
    uint64_t  unk088;  // 088
    uint64_t  unk090;  // 090
    uint64_t  unk098;  // 098
    uint64_t  unk0A0;  // 0A0
    uint64_t  unk0A8;  // 0A8
    uint64_t  unk0B0;  // 0B0
    uint64_t  unk0B8;  // 0B8
    uint64_t  unk0C0;  // 0C0
    uint64_t  unk0C8;  // 0C8
    uint64_t  unk0D0;  // 0D0
    uint64_t  unk0D8;  // 0D8
    uint64_t  unk0E0;  // 0E0
    uint64_t  unk0E8;  // 0E8
    uint64_t  unk0F0;  // 0F0
    uint64_t  unk0F8;  // 0F8
    uint64_t  unk100;  // 100
    uint64_t  unk108;  // 108
    uint64_t  unk110;  // 110
    uint64_t  unk118;  // 118
    uint64_t  unk120;  // 120
    uint64_t  unk128;  // 128
    uint64_t  unk130;  // 130
    GroupList pending;      // 138
    uint64_t  pendingSize;  // 148
    uint64_t  unk150;       // 150
    uint64_t  unk158;       // 158
    uint64_t  unk160;       // 160
    uint64_t  unk168;       // 168
    GroupPool primaryPool;  // 170
    uint64_t  unk178;  // 178
    uint64_t  unk180;  // 180
    uint64_t  unk188;  // 188
    uint64_t  unk190;  // 190
    uint64_t  unk198;  // 198
    uint64_t  unk1A0;  // 1A0
    uint64_t  unk1A8;  // 1A8
    uint64_t  unk1B0;  // 1B0
    GroupPool secondaryPool;  // 1B8
    uint64_t  unk1C0;  // 1C0
    uint64_t  unk1C8;  // 1C8
    uint64_t  unk1D0;  // 1D0
    uint64_t  unk1D8;  // 1D8
    uint64_t  unk1E0;  // 1E0
    uint64_t  releasedSize;   // 1E8
};

inline uint64_t FreeBlocks(GroupPool* pool, GroupResource* resource, uint64_t offset, uint64_t size)
{
    return Scaleform_AllocAddr_Free(pool, (resource->id << 24) | (offset >> 4), (size + 15) >> 4) << 4;
}

uint64_t D3D1x_MeshCache_Evict(GroupManager* manager, Group* group, GroupPool* pool, Member* member)
{
    GroupHandle* handle = group->handle;
    if (handle && handle->active && handle->object && Render_FenceImpl_IsPending(handle->object, false)) {
        group->Release(member, false);
        group->state = 5;
        GroupList* list = &manager->pending;
        Group* tail = list->prev;
        group->next = reinterpret_cast<Group*>(list);
        group->prev = tail;
        list->prev->next = group;
        list->prev = group;
        manager->pendingSize += group->size;
        return 0;
    }

    uint64_t primaryFreed = group->primary ? FreeBlocks(&manager->primaryPool, group->primary, group->primaryOffset, group->primarySize) : 0;
    uint64_t secondaryFreed = group->secondary ? FreeBlocks(&manager->secondaryPool, group->secondary, group->secondaryOffset, group->secondarySize) : 0;

    uint64_t freed;
    if (pool) {
        freed = (&manager->primaryPool == pool) ? primaryFreed : secondaryFreed;
    } else {
        freed = primaryFreed + secondaryFreed;
    }
    manager->releasedSize += static_cast<uint32_t>(group->primarySize);
    group->Release(member, true);
    return freed;
}
}   // namespace f4m_142338460
