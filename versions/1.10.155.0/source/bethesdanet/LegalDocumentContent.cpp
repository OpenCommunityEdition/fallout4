#include "f4_common.h"
#include <new>

// @f4 0x1426dab10
// ??0?$FixedPool@$0CIAAA@$02@_impl@bnet@@QEAA@AEBVAllocator@2@@Z
namespace f4m_1426dab20 {
namespace bnet
{
    class Allocator;

    namespace _impl
    {
        class FixedPoolBase_1426dab20
        {
        public:
            FixedPoolBase_1426dab20() {}
            virtual ~FixedPoolBase_1426dab20();
        };

        template <size_t BlockSize, size_t Count>
        class FixedPool : public FixedPoolBase_1426dab20
        {
        public:
            // src: PDB 1.10.155
            FixedPool(const Allocator& alloc);
            virtual ~FixedPool();

            uint8_t m_member[0x10];
            uint8_t m_blocks[Count][BlockSize];
            void* m_freeHeads[Count];
            uint32_t m_countersLow;
    uint32_t m_countersHigh;
        };
    }
}

void bnet_Allocator_ctor(void* member, const bnet::Allocator& alloc);

// src: PDB 1.10.155
template <>
bnet::_impl::FixedPool<0x28000, 3>::FixedPool(const bnet::Allocator& alloc)
{
    bnet_Allocator_ctor(m_member, alloc);
    m_countersLow = 0;
    m_countersHigh = 0;
    m_freeHeads[0] = m_blocks[0];
    m_freeHeads[1] = m_blocks[1];
    m_freeHeads[2] = m_blocks[2];
}
}   // namespace f4m_1426dab20

// @f4 0x1426dab90
// ??_G?$FixedPool@$0CIAAA@$02@_impl@bnet@@UEAAPEAXI@Z
namespace f4m_1426daba0 {
void op_delete(void *object);

extern void *DAT_14304b718;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_1426dab90(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_14304b718;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_1426daba0

// @f4 0x1426dabc0
// ?Allocate@?$FixedPool@$0CIAAA@$02@_impl@bnet@@UEAAPEAEXZ
namespace f4m_1426dabd0 {
struct Pool_1426dabd0 {
    char pad00[8];
    void* (*allocate)(size_t size);  // 08
    char pad10[0x78008];
    void* cache[3];                  // 78018
    int32_t next;                    // 78030
};

// Takes a cached 0x28000-byte block (rotating through the three slots), else allocates one.
void* impl_FixedPool_Allocate(Pool_1426dabd0* pool)
{
    void** slot = &pool->cache[pool->next];
    void* block = *slot;
    if (!block) {
        return pool->allocate(0x28000);
    }
    *slot = 0;
    ++pool->next;
    pool->next = pool->next >= 3 ? 0 : pool->next;
    return block;
}
}   // namespace f4m_1426dabd0

// @f4 0x1426dac10
// ?Deallocate@?$FixedPool@$0CIAAA@$02@_impl@bnet@@UEAAXPEAX@Z
namespace f4m_1426dac20 {
struct Pool_1426dac20 {
    char pad00[0x10];
    void (*release)(void* block);    // 10
    char blocks[0x78000];            // 18
    void* cache[3];                  // 78018
    int32_t next;                    // 78030
    int32_t free;                    // 78034
};

// Caches a block from the pool's own storage (rotating through the three slots), else releases it.
void impl_FixedPool_Deallocate(Pool_1426dac20* pool, char* block)
{
    if (block >= pool->blocks && block < reinterpret_cast<char*>(pool->cache)) {
        pool->cache[pool->free] = block;
        ++pool->free;
        if (pool->free >= 3) {
            pool->free = 0;
        }
        return;
    }
    pool->release(block);
}
}   // namespace f4m_1426dac20

// @f4 0x1426dac60
// ?GetElementSize@?$FixedPool@$0CIAAA@$02@_impl@bnet@@UEBA_KXZ
namespace f4m_1426dac70 {
// Returns the fixed value 0x28000; what the value means is not known yet.
int impl_FixedPool_GetElementSize()
{
    return 0x28000;
}
}   // namespace f4m_1426dac70

// @f4 0x1426dac70
// ?Increment@?$FixedPool@$0CIAAA@$02@_impl@bnet@@AEAAXAEAH@Z
namespace f4m_1426dac80 {
// Advances a counter that cycles through 0, 1 and 2.
void impl_FixedPool_Increment(void* owner, int* index)
{
    if (++*index >= 3) {
        *index = 0;
    }
}
}   // namespace f4m_1426dac80
