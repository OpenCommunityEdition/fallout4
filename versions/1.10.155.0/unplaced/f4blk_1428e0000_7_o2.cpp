#include "f4_common.h"
#include <cstdint>
#include <cstddef>
#include <emmintrin.h>
#include <stdint.h>
#include <float.h>
#include <limits.h>


// 1.10.163: 0x1428e7440
namespace f4m_1428e7440 {
namespace Umbra
{

struct BuilderAllocator // src: reasoned
{
    virtual ~BuilderAllocator();
    virtual void* allocate(unsigned int size, const char* info);
    virtual void deallocate(void* memory);
};

class OutOfMemoryException // src: PDB 1.10.155
{
};

struct MemEntry // src: reasoned
{
    void* object;          // 0x00
    unsigned char pad[0x10];
}; // 0x18 bytes

struct RuntimeStructBuilder // src: PDB 1.10.155
{
    BuilderAllocator* allocator0;     // 0x00
    unsigned char pad00[0x85];
    bool ownsData;                    // 0x8d
    unsigned char pad8e[2];
    BuilderAllocator* allocator;      // 0x90
    MemEntry* entries;                // 0x98
    int capacity;                     // 0xa0
    int count;                        // 0xa4
};

} // namespace Umbra

void FUN_1428e7440(Umbra::RuntimeStructBuilder* builder)
{
    if (!builder->ownsData)
    {
        int index = 0;
        if (builder->count > 0)
        {
            size_t byteOffset = 0;
            do
            {
                Umbra::MemEntry* entry = (Umbra::MemEntry*)((unsigned char*)builder->entries + byteOffset);
                void* object = entry->object;
                Umbra::BuilderAllocator* allocator = builder->allocator0;
                if (object)
                {
                    unsigned int headerSize = *(unsigned int*)((unsigned char*)object - 4);
                    allocator->deallocate((unsigned char*)object - headerSize);
                }
                ++index;
                byteOffset += 0x18;
            } while (index < builder->count);
        }
    }

    if (builder->capacity < 0)
    {
        void* memory = builder->allocator->allocate(16, 0);
        if (!memory)
            throw Umbra::OutOfMemoryException();

        Umbra::MemEntry* newEntries = (Umbra::MemEntry*)((unsigned char*)memory + 16);
        *(unsigned int*)memory = 0;
        builder->capacity = 0;

        if (newEntries)
        {
            if (builder->entries)
                builder->allocator->deallocate((unsigned char*)builder->entries - 16);
            builder->entries = newEntries;
        }
    }

    builder->count = 0;
}
}   // namespace f4m_1428e7440
