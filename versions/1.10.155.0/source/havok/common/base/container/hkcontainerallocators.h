#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"

class hkMemoryAllocator;

struct hkContainerTempAllocator {
    struct Allocator : public hkMemoryAllocator {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        virtual void * blockAlloc(int);
        virtual void blockFree(void *, int);
        virtual void * bufAlloc(int &);
        virtual void bufFree(void *, int);
        virtual void * bufRealloc(void *, int, int &);
        virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const;
        virtual int getAllocatedSize(const void *, int) const;
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkMemoryAllocator & get(const void *);
    static hkContainerTempAllocator::Allocator s_alloc;
};

struct hkContainerHeapAllocator {
    struct Allocator : public hkMemoryAllocator {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        virtual void * blockAlloc(int);
        virtual void blockFree(void *, int);
        virtual void * bufAlloc(int &);
        virtual void bufFree(void *, int);
        virtual void * bufRealloc(void *, int, int &);
        virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const;
        virtual int getAllocatedSize(const void *, int) const;
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkMemoryAllocator & get(const void *);
    static hkContainerHeapAllocator::Allocator s_alloc;
};

struct hkContainerDebugAllocator {
    struct Allocator : public hkMemoryAllocator {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        virtual void * blockAlloc(int);
        virtual void blockFree(void *, int);
        virtual void * bufAlloc(int &);
        virtual void bufFree(void *, int);
        virtual void * bufRealloc(void *, int, int &);
        virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const;
        virtual int getAllocatedSize(const void *, int) const;
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkMemoryAllocator & get(const void *);
    static hkContainerDebugAllocator::Allocator s_alloc;
};

struct hkContainerDefaultMallocAllocator {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkMemoryAllocator & get(const void *);
};
