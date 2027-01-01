#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

struct hkContainerTempAllocator {
    struct Allocator : public hkMemoryAllocator {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Allocator);
        virtual void *blockAlloc(int);
        virtual void blockFree(void *, int);
        virtual void *bufAlloc(int &);
        virtual void bufFree(void *, int);
        virtual void *bufRealloc(void *, int, int &);
        virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const;
        virtual int getAllocatedSize(const void *, int) const;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkContainerTempAllocator);
    hkMemoryAllocator &get(const void *) { return s_alloc; }
    static Allocator s_alloc;
};

struct hkContainerHeapAllocator {
    struct Allocator : public hkMemoryAllocator {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Allocator);
        virtual void *blockAlloc(int);
        virtual void blockFree(void *, int);
        virtual void *bufAlloc(int &);
        virtual void bufFree(void *, int);
        virtual void *bufRealloc(void *, int, int &);
        virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const;
        virtual int getAllocatedSize(const void *, int) const;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkContainerHeapAllocator);
    hkMemoryAllocator &get(const void *) { return s_alloc; }
    static Allocator s_alloc;
};

struct hkContainerDebugAllocator {
    struct Allocator : public hkMemoryAllocator {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Allocator);
        virtual void *blockAlloc(int);
        virtual void blockFree(void *, int);
        virtual void *bufAlloc(int &);
        virtual void bufFree(void *, int);
        virtual void *bufRealloc(void *, int, int &);
        virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const;
        virtual int getAllocatedSize(const void *, int) const;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkContainerDebugAllocator);
    hkMemoryAllocator &get(const void *) { return s_alloc; }
    static Allocator s_alloc;
};

struct hkContainerDefaultMallocAllocator {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkContainerDefaultMallocAllocator);
    hkMemoryAllocator &get(const void *);
};
