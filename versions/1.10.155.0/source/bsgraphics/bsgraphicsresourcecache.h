#pragma once

namespace BSGraphics {

struct ResourceCacheAllocator {
    static void * Allocate(unsigned __int64 aiSize);
    static void Deallocate(void * apPtr);
};

template <class T>
class ResourceCache {
    // TODO typedef BSSmallBlockAllocatorUtil::TLockingUserPool<DEPENDENT, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock> AllocType
public:
    ResourceCache();
    void Init(unsigned int auiSize);
    void Shutdown();
    T * Get() const;
    void Free(T * apObject) const;
    // TODO pAlloc: its type differs between instantiations, such as ?
protected:
    char cAllocInstanceBuffer[64];
};

}  // namespace BSGraphics
