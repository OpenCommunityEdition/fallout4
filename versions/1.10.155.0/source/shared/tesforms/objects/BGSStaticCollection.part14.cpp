#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <string.h>
#include <functional>
#include <intrin.h>
#include "BSTArray.h"
#include <atomic>
#include <xmmintrin.h>

// @f4 0x1403055d0
// BSResource::EntryDB<BSModelDB::DBTraits>::RequestUserCreate   bsresourceentrydb.h:1483
namespace f4m_1403055e0 {
struct Resource;
struct ResourceKey;
struct ResourceCache;
struct ResourcePtr
{
    Resource* resource;
};

typedef void (*ResourceInitializer)(Resource* resource);

Resource* BSResource_REntryCache_Acquire(ResourceCache* cache, const ResourceKey& key, ResourceInitializer initialize);
void BSResource_REntryCache_NoOpFunctor(Resource* resource);
ResourcePtr* BSResource_RHandleType_op_assign_2(ResourcePtr* pointer, Resource* replacement);
uint32_t BSResource_EntryDBBaseUtil_RequestUserCreateAction(Resource* resource);

struct ResourceManager
{
    ResourceCache* Cache()
    {
        const size_t cacheOffset = 0x180;
        return reinterpret_cast<ResourceCache*>(reinterpret_cast<char*>(this) + cacheOffset);
    }

    uint32_t BSResource_EntryDB_RequestUserCreate(const ResourceKey& key, ResourcePtr& output);
};

uint32_t ResourceManager::BSResource_EntryDB_RequestUserCreate(const ResourceKey& key, ResourcePtr& output)
{
    const uint32_t missingResource = 8;
    uint32_t status = missingResource;
    Resource* resource = BSResource_REntryCache_Acquire(Cache(), key, BSResource_REntryCache_NoOpFunctor);
    if (resource)
    {
        if (output.resource == resource)
            BSResource_RHandleType_op_assign_2(&output, 0);
        status = BSResource_EntryDBBaseUtil_RequestUserCreateAction(resource);
    }
    BSResource_RHandleType_op_assign_2(&output, resource);
    return status;
}
}   // namespace f4m_1403055e0
