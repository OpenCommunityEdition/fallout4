#pragma once

#include "havok/common/base/types/hkbasetypes.h"

class hkMemorySnapshot;

// For classes that are never made on the heap: only placement new.
#define HK_DECLARE_PLACEMENT_ALLOCATOR()                             \
    static void *operator new(unsigned __int64, void *p) { return p; } \
    static void operator delete(void *, unsigned __int64) {}           \
    static void operator delete(void *, void *) {}

// Made on the heap, and may be made anywhere else. The size comes from the class itself.
// Include hkmemoryrouter.h where a class that is no template uses it.
#define HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CLASS_NAME)                                                \
    static void *operator new(unsigned __int64, void *p) { return p; }                                   \
    static void *operator new(unsigned __int64) {                                                        \
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(sizeof(CLASS_NAME)));    \
    }                                                                                                    \
    static void operator delete(void *, void *) {}                                                       \
    static void operator delete(void *p, unsigned __int64) {                                             \
        if (p) {                                                                                         \
            hkMemoryRouter::getInstance().heap().blockFree(p, static_cast<int>(sizeof(CLASS_NAME)));     \
        }                                                                                                \
    }                                                                                                    \
    static void *operator new[](unsigned __int64, void *p) { return p; }                                 \
    static void operator delete[](void *, void *) {}

// For what derives from hkReferencedObject, which knows how large its memory is.
#define HK_DECLARE_CLASS_ALLOCATOR(CLASS_NAME)                                                           \
    static void *operator new(unsigned __int64, void *p) { return p; }                                   \
    static void *operator new(unsigned __int64 nbytes) {                                                 \
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));                \
    }                                                                                                    \
    static void operator delete(void *, void *) {}                                                       \
    static void operator delete(void *p, unsigned __int64 nbytes) {                                      \
        unsigned short size = static_cast<CLASS_NAME *>(p)->getMemorySizeAndFlags();                     \
        int numBytes = size == 0xffff ? static_cast<int>(nbytes) : size;                                 \
        hkMemoryRouter::getInstance().heap().blockFree(p, numBytes);                                     \
    }                                                                                                    \
    static void *operator new[](unsigned __int64, void *p) { return p; }                                 \
    static void operator delete[](void *, void *) {}

template <class T>
struct hkSizeOfTypeOrVoid {
    enum {
        val = sizeof(T),
    };
};

template <>
struct hkSizeOfTypeOrVoid<void> {
    enum {
        val = 1,
    };
};

class hkMemoryAllocator {
public:
    enum MemoryState {
        MEMORY_STATE_OK,
        MEMORY_STATE_OUT_OF_MEMORY,
    };
    struct MemoryStatistics {
        MemoryStatistics();
        static const __int64 INFINITE_SIZE;
        __int64 m_allocated;
        __int64 m_inUse;
        __int64 m_peakInUse;
        __int64 m_available;
        __int64 m_totalAvailable;
        __int64 m_largestBlock;
    };
    struct ExtendedInterface {
        virtual ~ExtendedInterface();
        virtual void garbageCollect() = 0;
        virtual void incrementalGarbageCollect(int) = 0;
        virtual hkResult setMemorySoftLimit(unsigned __int64) = 0;
        virtual unsigned __int64 getMemorySoftLimit() const = 0;
        virtual bool canAllocTotal(int) = 0;
        virtual hkResult walkMemory(void (*)(void *, unsigned __int64, bool, int, void *), void *) = 0;
        virtual unsigned __int64 getApproxTotalAllocated() const = 0;
        virtual void setScrubValues(unsigned int, unsigned int) = 0;
        virtual int addToSnapshot(hkMemorySnapshot &, int) = 0;
    };
    typedef void (*MemoryWalkCallback)(void *, unsigned __int64, bool, int, void *);
    virtual ~hkMemoryAllocator();
    virtual void *blockAlloc(int) = 0;
    virtual void blockFree(void *, int) = 0;
    virtual void *bufAlloc(int &);
    virtual void bufFree(void *, int);
    virtual void *bufRealloc(void *, int, int &);
    virtual void blockAllocBatch(void **, int, int);
    virtual void blockFreeBatch(void **, int, int);
    virtual void getMemoryStatistics(MemoryStatistics &) const = 0;
    virtual int getAllocatedSize(const void *, int) const = 0;
    virtual void resetPeakMemoryStatistics() {}
    virtual ExtendedInterface *getExtendedInterface() { return 0; }
    HK_DECLARE_PLACEMENT_ALLOCATOR();

    template <class T>
    T *_bufAlloc(int &reqNumInOut) {
        int numBytes = reqNumInOut * hkSizeOfTypeOrVoid<T>::val;
        void *p = bufAlloc(numBytes);
        reqNumInOut = numBytes / hkSizeOfTypeOrVoid<T>::val;
        return static_cast<T *>(p);
    }

    template <class T>
    void _bufFree(void *p, int num) {
        bufFree(p, num * hkSizeOfTypeOrVoid<T>::val);
    }

    template <class T>
    T *_bufRealloc(void *pold, int oldNum, int &reqNumInOut) {
        int numBytes = reqNumInOut * hkSizeOfTypeOrVoid<T>::val;
        void *p = bufRealloc(pold, oldNum * hkSizeOfTypeOrVoid<T>::val, numBytes);
        reqNumInOut = numBytes / hkSizeOfTypeOrVoid<T>::val;
        return static_cast<T *>(p);
    }

    template <class T>
    T *_blockAlloc(int num) {
        return static_cast<T *>(blockAlloc(num * hkSizeOfTypeOrVoid<T>::val));
    }

    template <class T>
    void _blockFree(void *p, int num) {
        blockFree(p, num * hkSizeOfTypeOrVoid<T>::val);
    }
};
