#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"

class hkThreadMemory : public hkMemoryAllocator {
public:
    struct FreeList {
        struct FreeElem {
            hkThreadMemory::FreeList::FreeElem * m_next;  // 0x0
        };
        FreeList();
        void put(void *);
        void * get();
        hkThreadMemory::FreeList::FreeElem * m_head;  // 0x0
        int m_numElem;  // 0x8
    };
    virtual void releaseCachedMemory();
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
    virtual void * blockAlloc(int);
    virtual void blockFree(void *, int);
    virtual void * bufAlloc(int &);
    virtual void bufFree(void *, int);
    virtual void * bufRealloc(void *, int, int &);
    virtual void blockAllocBatch(void **, int, int);
    virtual void blockFreeBatch(void **, int, int);
    hkThreadMemory(hkMemoryAllocator *);
    hkThreadMemory();
    void setMemory(hkMemoryAllocator *, int);
    virtual ~hkThreadMemory();
    unsigned __int64 getCachedSizeUnchecked();
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const;
    virtual int getAllocatedSize(const void *, int) const;
    int getRow(int) const;
    static int constSizeToRow(int);
    int rowToSize(int) const;
protected:
    void * onRowEmpty(int);
    void onRowFull(int, void *);
    void clearRow(int);
    void initLookupTables();
public:
    hkMemoryAllocator * m_memory;  // 0x8
    int m_maxNumElemsOnFreeList;  // 0x10
    hkThreadMemory::FreeList m_free_list[17];  // 0x18
    int m_row_to_size_lut[17];  // 0x128
    char m_small_size_to_row_lut[41];  // 0x16c
    int m_large_size_to_row_lut[8];  // 0x198
};
