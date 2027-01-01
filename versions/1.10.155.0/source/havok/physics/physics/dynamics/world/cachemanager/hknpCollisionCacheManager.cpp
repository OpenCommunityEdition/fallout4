#include "havok/common/base/container/blockstream/allocator/hkthreadlocalblockstreamallocator.h"
#include "havok/physics/physics/dynamics/world/cachemanager/hknpcollisioncachemanager.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambasestream.h"

hknpCollisionCacheManager::~hknpCollisionCacheManager() {
}

void hknpCollisionCacheManager::clear(hkThreadLocalBlockStreamAllocator *apArg2) {
    m_cacheStream.clear(apArg2);
    m_newCacheStream.clear(apArg2);
    m_mergeCacheStream.clear(apArg2);
    m_newUserCacheStream.clear(apArg2);
    m_inactiveCacheStream.clear(apArg2);
    m_crossGridCacheStream.clear(apArg2);
    m_childCacheStream.clear(apArg2);
    m_newChildCacheStream.clear(apArg2);
    m_mergeChildCacheStream.clear(apArg2);
    m_newUserChildCacheStream.clear(apArg2);
    m_inactiveChildCacheStream.clear(apArg2);
    m_crossGridChildCacheStream.clear(apArg2);
}
