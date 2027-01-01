#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"

class hkThreadMemory : public hkMemoryAllocator {
public:
    struct FreeList {
        struct FreeElem {
            FreeList::FreeElem *m_next;
        };
        FreeList() : m_head(0), m_numElem(0) {}
        void put(void *p) {
            m_numElem++;
            FreeElem *element = static_cast<FreeElem *>(p);
            element->m_next = m_head;
            m_head = element;
        }

        void *get() {
            FreeElem *element = m_head;
            if (element) {
                m_numElem--;
                m_head = element->m_next;
                return element;
            }
            return 0;
        }

        FreeList::FreeElem *m_head;
        int m_numElem;
    };
    virtual void releaseCachedMemory();
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    virtual void *blockAlloc(int);
    virtual void blockFree(void *, int);
    virtual void *bufAlloc(int &);
    virtual void bufFree(void *, int);
    virtual void *bufRealloc(void *, int, int &);
    virtual void blockAllocBatch(void **, int, int);
    virtual void blockFreeBatch(void **, int, int);
    hkThreadMemory(hkMemoryAllocator *);
    hkThreadMemory();
    void setMemory(hkMemoryAllocator *, int);
    virtual ~hkThreadMemory() { releaseCachedMemory(); }
    unsigned __int64 getCachedSizeUnchecked();
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics &) const;
    virtual int getAllocatedSize(const void *, int) const;
    int getRow(int size) const {
        if (size <= 640) {
            return m_small_size_to_row_lut[(size + 15) >> 4];
        }
        return m_large_size_to_row_lut[(size - 1) >> 10];
    }

    static int constSizeToRow(int size) {
        if (size <= 16) return 1;
        if (size <= 32) return 2;
        if (size <= 48) return 3;
        if (size <= 64) return 4;
        if (size <= 96) return 5;
        if (size <= 128) return 6;
        if (size <= 160) return 7;
        if (size <= 192) return 8;
        if (size <= 256) return 9;
        if (size <= 320) return 10;
        if (size <= 512) return 11;
        if (size <= 640) return 12;
        if (size <= 1024) return 13;
        if (size <= 2048) return 14;
        if (size <= 4096) return 15;
        if (size <= 8192) return 16;
        __debugbreak();
        return -1;
    }

    int rowToSize(int row) const { return m_row_to_size_lut[row]; }
protected:
    void *onRowEmpty(int);
    void onRowFull(int, void *);
    void clearRow(int);
    void initLookupTables();
public:
    hkMemoryAllocator *m_memory;
    int m_maxNumElemsOnFreeList;
    FreeList m_free_list[17];
    int m_row_to_size_lut[17];
    char m_small_size_to_row_lut[41];
    int m_large_size_to_row_lut[8];
};
