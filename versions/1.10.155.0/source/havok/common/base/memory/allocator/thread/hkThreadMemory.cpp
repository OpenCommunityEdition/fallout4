#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x141e20f50
// hkThreadMemory::blockAlloc   hkthreadmemory.cpp:227
namespace f4m_141e20f60 {
class hkMemoryAllocator
{
public:
    virtual void* allocatorFn0();
    virtual void* blockAlloc(int nbytes);
};

struct hkThreadMemory : hkMemoryAllocator
{
    struct FreeList
    {
        void* m_blocks;
        int m_numBlocks;
    };

    hkMemoryAllocator* m_memory;
    int m_maxNumElemsOnFreeList;
    FreeList m_free_list[17];
    int m_row_to_size_lut[17];
    char m_small_size_to_row_lut[41];
    int m_large_size_to_row_lut[8];

    virtual void* blockAlloc(int nbytes);

protected:
    void* onRowEmpty(int row);
};

// src: PC_PDB_2019 0x141e20f60
void* hkThreadMemory::blockAlloc(int nbytes)
{
    if (nbytes <= 640)
    {
        __int64 rowIndex = (nbytes + 15) >> 4;
        int row = m_small_size_to_row_lut[rowIndex];
        FreeList& list = m_free_list[row];
        if (list.m_blocks)
        {
            void* block = list.m_blocks;
            --list.m_numBlocks;
            list.m_blocks = *(void**)block;
            return block;
        }
        return onRowEmpty(row);
    }
    return m_memory->blockAlloc(nbytes);
}
}   // namespace f4m_141e20f60

// @f4 0x141e20fb0
// hkThreadMemory::blockFree   hkthreadmemory.cpp:250
namespace f4m_141e20fc0 {
typedef uint64_t vfunc_t(...);

class hkThreadMemory;
class hkThreadMemory {
public:
    virtual void blockFree(void * p, int nbytes);
protected:
    void onRowFull(int, void *);
};

// src: PC_PDB_2019 0x141e20fc0
void hkThreadMemory::blockFree(void * p, int nbytes)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)p;
    int v1;

    if (a1 == (uint8_t *)0x0) {
        return;
    }
    if (nbytes <= 0x280) {
        v1 = (int64_t)(char)self[((int64_t)(nbytes + 0xf) >> 4) + 0x16c];
        if (*(int *)(self + (v1 + 2) * 0x10) >= *(int *)(self + 0x10)) {
            ((hkThreadMemory *)(self))->onRowFull((int)(char)self[((int64_t)(nbytes + 0xf) >> 4) + 0x16c], (void *)(a1));
            return;
        }
        *(int *)(self + v1 * 0x10 + 0x20) = *(int *)(self + v1 * 0x10 + 0x20) + 1;
        *(uint64_t *)a1 = *(uint64_t *)(self + v1 * 0x10 + 0x18);
        *(uint8_t **)(self + v1 * 0x10 + 0x18) = a1;
        return;
    }

    (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 8) + 0x10)))(*(int64_t **)(self + 8));
    return;
}
}   // namespace f4m_141e20fc0

// @f4 0x141e21020
// hkThreadMemory::bufAlloc   hkthreadmemory.cpp:13
namespace f4m_141e21030 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1(int);
};

struct Object2
{
    int m0; // +0x0
};


void hkThreadMemory_bufAlloc(Object* apArg1, Object2* apArg2)
{
    apArg1->vf1(apArg2->m0);
}
}   // namespace f4m_141e21030

// @f4 0x141e21030
// hkThreadMemory::bufFree   hkthreadmemory.cpp:17
namespace f4m_141e21040 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
};


void hkThreadMemory_bufFree(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s2();
    return;
}
}   // namespace f4m_141e21040

// @f4 0x141e21040
// hkThreadMemory::bufRealloc   hkthreadmemory.cpp:21
namespace f4m_141e21050 {
struct hkThreadMemory
{
    virtual ~hkThreadMemory();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pold, int oldNum, int& reqNumInOut);
    uint8_t pad08[0x1b8];
};

void* hkThreadMemory_blockAlloc(hkThreadMemory* obj, int numBytes);
void hkThreadMemory_blockFree(hkThreadMemory* obj, void* p, int numBytes);
void hkMemUtil_memCpy(void* dst, const void* src, int numBytes);

// src: PC_PDB_2019 0x141e21050
void* hkThreadMemory::bufRealloc(void* pold, int oldNum, int& reqNumInOut)
{
    int copyNum = oldNum;
    void* result = hkThreadMemory_blockAlloc(this, reqNumInOut);
    if (result != 0)
    {
        if (reqNumInOut < copyNum)
            copyNum = reqNumInOut;
        hkMemUtil_memCpy(result, pold, copyNum);
    }
    hkThreadMemory_blockFree(this, pold, oldNum);
    return result;
}
}   // namespace f4m_141e21050

// @f4 0x141e210c0
// hkThreadMemory::blockAllocBatch   hkthreadmemory.cpp:31
namespace f4m_141e210d0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* p, int oldNumBytes, int& reqNumBytesInOut);
    virtual void blockAllocBatch(void** ptrsOut, int numPtrs, int blockSize);
    virtual void blockFreeBatch(void** ptrs, int numPtrs, int blockSize);
};

class hkThreadMemory : public hkMemoryAllocator
{
public:
    virtual void blockAllocBatch(void** ptrsOut, int numPtrs, int blockSize);

private:
    hkMemoryAllocator* m_memory;
    int m_maxNumElemsOnFreeList;
    unsigned char m_free_list[272];
    int m_row_to_size_lut[17];
    char m_small_size_to_row_lut[41];
    int m_large_size_to_row_lut[8];
};

// src: PC_PDB_2019 0x141e210d0
void hkThreadMemory::blockAllocBatch(void** ptrsOut, int numPtrs, int blockSize)
{
    if (blockSize <= 0x2000)
    {
        for (int index = 0; index < numPtrs; ++index)
            ptrsOut[index] = blockAlloc(blockSize);
        return;
    }

    m_memory->blockAllocBatch(ptrsOut, numPtrs, blockSize);
}
}   // namespace f4m_141e210d0

// @f4 0x141e21160
// hkThreadMemory::blockFreeBatch   hkthreadmemory.cpp:45
namespace f4m_141e21170 {
class hkMemoryAllocator_e21170
{
public:
    virtual ~hkMemoryAllocator_e21170();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* p, int oldNumBytes, int& reqNumBytesInOut);
    virtual void blockAllocBatch(void** ptrsOut, int numPtrs, int blockSize);
    virtual void blockFreeBatch(void** ptrs, int numPtrs, int blockSize);
};

class hkThreadMemory_e21170 : public hkMemoryAllocator_e21170
{
public:
    virtual void blockFreeBatch(void** ptrsIn, int numPtrs, int blockSize);

private:
    hkMemoryAllocator_e21170* m_memory;
    int m_maxNumElemsOnFreeList;
    unsigned char m_free_list[272];
    int m_row_to_size_lut[17];
    char m_small_size_to_row_lut[41];
    int m_large_size_to_row_lut[8];
};

// src: PC_PDB_2019 0x141e21170
void hkThreadMemory_e21170::blockFreeBatch(void** ptrsIn, int numPtrs, int blockSize)
{
    if (blockSize <= 0x2000)
    {
        for (int index = 0; index < numPtrs; ++index)
            blockFree(ptrsIn[index], blockSize);
        return;
    }

    m_memory->blockFreeBatch(ptrsIn, numPtrs, blockSize);
}
}   // namespace f4m_141e21170

// @f4 0x141e21200
// hkThreadMemory::hkThreadMemory   hkthreadmemory.cpp:62
namespace f4m_141e21210 {
extern const char DAT_142e454d8;

struct ThreadMemoryBlock_141e21210
{
    void* ptr;                              
    uint32_t size;                          
};

struct ThreadMemory_141e21210
{
    const void* vtable;                     
    uint64_t unk08;                         
    uint64_t unk10;                         
    ThreadMemoryBlock_141e21210 blocks[17]; 
};

void hkThreadMemory_initLookupTables(ThreadMemory_141e21210* self);
void hkThreadMemory_setMemory(ThreadMemory_141e21210* self, uint32_t first, uint32_t second);

ThreadMemory_141e21210* hkThreadMemory_ctor(ThreadMemory_141e21210* self)
{
    self->vtable = &DAT_142e454d8;
    int index = 16;
    ThreadMemoryBlock_141e21210* block = self->blocks;
    do {
        --index;
        block->ptr = 0;
        block->size = 0;
        ++block;
    } while (index >= 0);
    hkThreadMemory_initLookupTables(self);
    hkThreadMemory_setMemory(self, 0, 8);
    return self;
}
}   // namespace f4m_141e21210

// @f4 0x141e21260
// hkThreadMemory::hkThreadMemory   hkthreadmemory.cpp:68
namespace f4m_141e21270 {
extern const char DAT_142e454d8;

void hkThreadMemory_initLookupTables(void* self);
void hkThreadMemory_setMemory(void* self, void* arg, int count);

struct hkThreadMemory1
{
    void* vtable;
    void* m_memory;
    int m_maxNumElemsOnFreeList;
    struct FreeList1
    {
        void* ptr;
        uint32_t count;
        uint32_t unk0c;
    } m_free_list[17];
};

hkThreadMemory1* hkThreadMemory_ctor_2(hkThreadMemory1* self, void* arg)
{
    self->vtable = (void*)&DAT_142e454d8;
    hkThreadMemory1::FreeList1* bucket = self->m_free_list;
    for (int i = 16; i >= 0; --i, ++bucket)
    {
        bucket->ptr = nullptr;
        bucket->count = 0;
    }
    hkThreadMemory_initLookupTables(self);
    hkThreadMemory_setMemory(self, arg, 8);
    return self;
}
}   // namespace f4m_141e21270

// @f4 0x141e212d0
// hkThreadMemory::setMemory   hkthreadmemory.cpp:124
namespace f4m_141e212e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
};


void hkThreadMemory_setMemory(Object* apArg1, void* apArg2, int apArg3)
{
    if (apArg2 != 0)
    {
        apArg1->m8 = apArg2;
        apArg1->m10 = apArg3;
        return;
    }
    apArg1->m8 = 0;
}
}   // namespace f4m_141e212e0

// @f4 0x141e212f0
// hkThreadMemory::releaseCachedMemory   hkthreadmemory.cpp:138
namespace f4m_141e21300 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct MemoryRow
{
    uint32_t unknown000;
    uint8_t unknown004[0xc];
};

class hkThreadMemory
{
public:
    virtual void releaseCachedMemory();
    friend void hkThreadMemory_releaseCachedMemory(hkThreadMemory* object);
protected:
    void clearRow(int index);
public:
    uint8_t unknown008[0x18];
    MemoryRow unknown020[0x11];
};

void hkThreadMemory_releaseCachedMemory(hkThreadMemory* object)
{
    for (int index = 0x10; index >= 0; --index)
    {
        if (object->unknown020[index].unknown000 != 0)
            object->clearRow(index);
    }
}
}   // namespace f4m_141e21300

// @f4 0x141e21340
// hkThreadMemory::getCachedSizeUnchecked   hkthreadmemory.cpp:112
namespace f4m_141e21350 {
// src: PC_PDB_2019 (class name and member names; layout from the pack)
class hkThreadMemory : public hkMemoryAllocator {
public:
    enum {
        MEMORY_MAX_ALL_ROW = 17
    };

    // One row's cache of free blocks.  Reasoned layout.
    struct FreeList {
        void* m_head;
        int m_numElem;
    };

    hk_size_t getCachedSizeUnchecked();

    hkMemoryAllocator* m_memory;
    int m_maxNumElemsOnFreeList;
    FreeList m_free_list[MEMORY_MAX_ALL_ROW];
    int m_row_to_size_lut[MEMORY_MAX_ALL_ROW];
    char m_small_size_to_row_lut[41];
    int m_large_size_to_row_lut[8];
};

// src: PC_PDB_2019 0x141e21350
hk_size_t hkThreadMemory::getCachedSizeUnchecked()
{
    int totalSize = 0;
    for (int i = 0; i < MEMORY_MAX_ALL_ROW; i++) {
        totalSize += m_free_list[i].m_numElem * m_row_to_size_lut[i];
    }
    return totalSize;
}
}   // namespace f4m_141e21350

// @f4 0x141e213b0
// hkThreadMemory::getMemoryStatistics   hkthreadmemory.cpp:75
namespace f4m_141e213c0 {
class hkMemoryAllocator
{
public:
    struct MemoryStatistics
    {
        int64_t m_allocated;        // 0x00
        int64_t m_inUse;            // 0x08
        int64_t m_peakInUse;        // 0x10
        int64_t m_available;        // 0x18
        int64_t m_totalAvailable;   // 0x20
        int64_t m_largestBlock;     // 0x28
    };

    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
};

class hkThreadMemory : public hkMemoryAllocator
{
public:
    struct FreeList
    {
        void* m_head;               // 0x00
        int m_numElements;          // 0x08
        int m_pad;
    };

    virtual void getMemoryStatistics(MemoryStatistics& u) const;

    hkMemoryAllocator* m_memory;    // 0x08
    int m_maxNumElemsOnFreeList;    // 0x10
    FreeList m_free_list[17];       // 0x18
    int m_row_to_size_lut[17];      // 0x128
};

// src: PC_PDB_2019 0x141e213c0
void hkThreadMemory::getMemoryStatistics(MemoryStatistics& u) const
{
    u.m_allocated = -1;
    u.m_inUse = -1;
    u.m_peakInUse = -1;
    int64_t available = 0;
    for (int i = 0; i < 17; i++)
        available += m_free_list[i].m_numElements * m_row_to_size_lut[i];
    u.m_available = available;
    u.m_totalAvailable = -1;
    u.m_largestBlock = -1;
}
}   // namespace f4m_141e213c0

// @f4 0x141e21450
// hkThreadMemory::getAllocatedSize   hkthreadmemory.cpp:279
namespace f4m_141e21460 {
class hkMemoryAllocator
{
public:
    virtual void* allocatorFn0();
    virtual void* allocatorFn1();
    virtual void* allocatorFn2();
    virtual void* allocatorFn3();
    virtual void* allocatorFn4();
    virtual void* allocatorFn5();
    virtual void* allocatorFn6();
    virtual void* allocatorFn7();
    virtual void* allocatorFn8();
    virtual int getAllocatedSize(void const* obj, int numBytes) const;
};

struct hkThreadMemory : hkMemoryAllocator
{
    struct FreeList
    {
        void* m_blocks;
        int m_numBlocks;
    };

    hkMemoryAllocator* m_memory;
    int m_maxNumElemsOnFreeList;
    FreeList m_free_list[17];
    int m_row_to_size_lut[17];
    char m_small_size_to_row_lut[41];
    int m_large_size_to_row_lut[8];

    virtual int getAllocatedSize(void const* obj, int numBytes) const;
};

// src: PC_PDB_2019 0x141e21460
int hkThreadMemory::getAllocatedSize(void const* obj, int numBytes) const
{
    if (numBytes <= 8192)
    {
        int row;
        if (numBytes <= 640)
        {
            __int64 index = (numBytes + 15) >> 4;
            row = m_small_size_to_row_lut[index];
        }
        else
        {
            __int64 index = (numBytes - 1) >> 10;
            row = m_large_size_to_row_lut[index];
        }
        numBytes = m_row_to_size_lut[row];
    }
    return m_memory->getAllocatedSize(obj, numBytes);
}
}   // namespace f4m_141e21460

// @f4 0x141e214b0
// hkThreadMemory::onRowEmpty   hkthreadmemory.cpp:150
namespace f4m_141e214c0 {
// Havok 2014.1 hkThreadMemory.h
class hkThreadMemory : public hkMemoryAllocator
{
	public:
		struct FreeList
		{
			FreeList() : m_head(0), m_numElem(0) {}
			void put( void* p )
			{
				m_numElem += 1;
				FreeElem* fl = static_cast<FreeElem*>(p);
				fl->m_next = m_head;
				m_head = fl;
			}

			struct FreeElem	{ FreeElem* m_next; };
			FreeElem* m_head;
			int m_numElem;
		};

		virtual void* blockAlloc( int numBytes );
		virtual void blockFree( void* p, int numBytes );
		virtual void getMemoryStatistics( MemoryStatistics& u ) const;
		virtual int getAllocatedSize(const void* obj, int nbytes) const;

		enum
		{
			MEMORY_MAX_SMALL_ROW  = 13,
			MEMORY_MAX_ALL_ROW = (MEMORY_MAX_SMALL_ROW+4)
		};

	protected:

		enum { BATCH_SIZE=4 };

		void* onRowEmpty(int row);

	public:

		hkMemoryAllocator* m_memory;
		int m_maxNumElemsOnFreeList;
		FreeList m_free_list[MEMORY_MAX_ALL_ROW];
		int m_row_to_size_lut[MEMORY_MAX_ALL_ROW];
};

// src: PC_PDB_2019 0x141e214c0
void* hkThreadMemory::onRowEmpty(int row)
{
	if ( m_maxNumElemsOnFreeList == 0 )
	{
		return m_memory->blockAlloc( m_row_to_size_lut[row] );
	}
	else
	{
		void* ptrs[BATCH_SIZE];
		int numPtrs = hkMath::min2( m_maxNumElemsOnFreeList, (int)BATCH_SIZE );
		m_memory->blockAllocBatch( ptrs, numPtrs, m_row_to_size_lut[row] );
		FreeList& fl = m_free_list[row];
		for ( int i = 1; i < numPtrs; ++i )
		{
			fl.put( ptrs[i] );
		}
		return ptrs[0];
	}
}
}   // namespace f4m_141e214c0

// @f4 0x141e21560
// hkThreadMemory::onRowFull   hkthreadmemory.cpp:174
namespace f4m_141e21570 {
// Havok 2014.1 hkThreadMemory.h
class hkThreadMemory : public hkMemoryAllocator
{
	public:
		struct FreeList
		{
			FreeList() : m_head(0), m_numElem(0) {}
			void put( void* p )
			{
				m_numElem += 1;
				FreeElem* fl = static_cast<FreeElem*>(p);
				fl->m_next = m_head;
				m_head = fl;
			}
			void* get()
			{
				if(void* p = m_head)
				{
					m_numElem -= 1;
					m_head = m_head->m_next;
					return p;
				}
				return 0;
			}

			struct FreeElem	{ FreeElem* m_next; };
			FreeElem* m_head;
			int m_numElem;
		};

		virtual void* blockAlloc( int numBytes );
		virtual void blockFree( void* p, int numBytes );
		virtual void blockFreeBatch(void** ptrsIn, int numPtrs, int blockSize);
		virtual void getMemoryStatistics( MemoryStatistics& u ) const;
		virtual int getAllocatedSize(const void* obj, int nbytes) const;

		enum
		{
			MEMORY_MAX_SMALL_ROW  = 13,
			MEMORY_MAX_ALL_ROW = (MEMORY_MAX_SMALL_ROW+4)
		};

	protected:

		enum { BATCH_SIZE=4 };

		void onRowFull(int row, void* p);

	public:

		hkMemoryAllocator* m_memory;
		int m_maxNumElemsOnFreeList;
		FreeList m_free_list[MEMORY_MAX_ALL_ROW];
		int m_row_to_size_lut[MEMORY_MAX_ALL_ROW];
};

// src: PC_PDB_2019 0x141e21570
void hkThreadMemory::onRowFull(int row, void* p)
{
	const int blockSize = m_row_to_size_lut[row];
	if ( m_maxNumElemsOnFreeList == 0 )
	{
		m_memory->blockFree( p, blockSize );
	}
	else
	{
		// give half of the list back to the main memory, in batches
		const int keep = m_maxNumElemsOnFreeList / 2;
		FreeList& fl = m_free_list[row];
		int numElem = fl.m_numElem;
		while ( numElem > keep )
		{
			void* ptrs[BATCH_SIZE];
			int numPtrs = hkMath::min2( (int)BATCH_SIZE, numElem - keep );
			for ( int i = 0; i < numPtrs; ++i )
			{
				ptrs[i] = fl.get();
			}
			numElem -= numPtrs;
			m_memory->blockFreeBatch( ptrs, numPtrs, blockSize );
		}
		fl.put( p );
	}
}
}   // namespace f4m_141e21570

// @f4 0x141e21670
// hkThreadMemory::clearRow   hkthreadmemory.cpp:207
namespace f4m_141e21680 {
// Havok's per-thread small-block cache: returns every cached block of one size row to the parent allocator.

namespace hkMath {
template <typename T>
inline T min2(T x, T y)
{
    return x < y ? x : y;
}
}

// src: RTTI (class key)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pold, int oldNumBytes, int& reqNumBytesInOut);
    virtual void blockAllocBatch(void** ptrsOut, int numPtrs, int blockSize);
    virtual void blockFreeBatch(void** ptrsIn, int numPtrs, int blockSize);
};

// src: RTTI (class key)
class hkThreadMemory : public hkMemoryAllocator {
public:
    enum { MAX_ROW = 17, BATCH_SIZE = 4 };

    // A singly linked list of free blocks of one size.
    struct Stack {
        Stack* m_next;
    };

    struct FreeList {
        void* get()
        {
            if (m_head) {
                m_numElem--;
                Stack* result = m_head;
                m_head = m_head->m_next;
                return result;
            }
            return 0;
        }

        Stack* m_head;   // 00
        int m_numElem;   // 08
        int unk0C;       // 0C
    };

    void clearRow(int rowIndex);

    hkMemoryAllocator* m_memory;           // 08
    uint64_t unk10;                        // 10
    FreeList m_free_list[MAX_ROW];         // 18
    int m_row_to_size_lut[MAX_ROW];        // 128
};

// src: PC_PDB_2019 0x141e21680
void hkThreadMemory::clearRow(int rowIndex)
{
    int blockSize = m_row_to_size_lut[rowIndex];
    FreeList& flist = m_free_list[rowIndex];
    int numElem = flist.m_numElem;
    while (numElem > 0) {
        void* blocks[BATCH_SIZE];
        int n = hkMath::min2(int(BATCH_SIZE), numElem);
        for (int i = 0; i < n; ++i) {
            blocks[i] = flist.get();
        }
        numElem -= n;
        m_memory->blockFreeBatch(blocks, n, blockSize);
    }
}
}   // namespace f4m_141e21680

// @f4 0x141e21720
// hkThreadMemory::initLookupTables   hkthreadmemory.cpp:92
namespace f4m_141e21730 {
// Per-thread small-block memory: free lists per size row plus the size/row lookup tables.
class hkThreadMemory
{
public:
    enum
    {
        MEMORY_MAX_ALL_ROW = 17,
        MEMORY_SMALL_BLOCK_RSHIFT_BITS = 4,
        MEMORY_MAX_SIZE_SMALL_BLOCK = 640,
        MEMORY_LARGE_BLOCK_RSHIFT_BITS = 10,
        MEMORY_MAX_SIZE_LARGE_BLOCK = 8192,
        MEMORY_SMALL_ROWS = (MEMORY_MAX_SIZE_SMALL_BLOCK >> MEMORY_SMALL_BLOCK_RSHIFT_BITS) + 1,
        MEMORY_LARGE_ROWS = MEMORY_MAX_SIZE_LARGE_BLOCK >> MEMORY_LARGE_BLOCK_RSHIFT_BITS
    };

    struct Stack
    {
        void* m_head;
        int m_numElem;
    };

    // Maps an allocation size to the free-list row that serves it.
    static __forceinline int constSizeToRow(int size)
    {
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

    void initLookupTables();

    void* m_vtable;                                               // 0x000
    void* m_memory;                                               // 0x008
    int m_maxNumElemsOnFreeList;                                  // 0x010
    Stack m_free_list[MEMORY_MAX_ALL_ROW];                        // 0x018
    int m_row_to_size_lookup_table[MEMORY_MAX_ALL_ROW];           // 0x128
    char m_small_size_to_row_lookup_table[MEMORY_SMALL_ROWS];     // 0x16c
    int m_large_size_to_row_lookup_table[MEMORY_LARGE_ROWS];      // 0x198
};

// src: reasoned name (fills hkThreadMemory size<->row lookup tables) 0x141e21730
// Builds the size-to-row and row-to-size lookup tables.
void hkThreadMemory::initLookupTables()
{
    for (int i = 0; i <= (MEMORY_MAX_SIZE_SMALL_BLOCK >> MEMORY_SMALL_BLOCK_RSHIFT_BITS); i++)
    {
        int size = i << MEMORY_SMALL_BLOCK_RSHIFT_BITS;
        int row = constSizeToRow(size);
        m_small_size_to_row_lookup_table[i] = char(row);
        m_row_to_size_lookup_table[row] = size;
    }

    for (int i = 0; i < MEMORY_LARGE_ROWS; i++)
    {
        int size = (i + 1) << MEMORY_LARGE_BLOCK_RSHIFT_BITS;
        int row = constSizeToRow(size);
        m_large_size_to_row_lookup_table[i] = row;
        m_row_to_size_lookup_table[row] = size;
    }
}
}   // namespace f4m_141e21730

// @f4 0x141e21980
// hkMath::min2<int,int>   hkssemathfuncs.inl:856
namespace f4m_141e21990 {
// The smaller of two integers.
int32_t hkMath_min2(int32_t a, int32_t b)
{
    return a < b ? a : b;
}
}   // namespace f4m_141e21990

// @f4 0x141e21990
// hkThreadMemory::FreeList::FreeList   hkthreadmemory.h:40
namespace f4m_141e219a0 {
void** hkThreadMemory_FreeList_ctor(void** apThis)
{
	apThis[0] = 0;
	*reinterpret_cast<int*>(apThis + 1) = 0;
	return apThis;
}
}   // namespace f4m_141e219a0

// @f4 0x141e219a0
// hkThreadMemory::constSizeToRow   hkthreadmemory.inl:30
namespace f4m_141e219b0 {
// Reference: FNV hkpconstraintatomutil.cpp bucket thresholds. Target returns ordinal and breaks on unsupported size.
int hkThreadMemory_constSizeToRow(int size){
if(size<=16)return 1;
if(size<=32)return 2;
if(size<=48)return 3;
if(size<=64)return 4;
if(size<=96)return 5;
if(size<=128)return 6;
if(size<=160)return 7;
if(size<=192)return 8;
if(size<=256)return 9;
if(size<=320)return 10;
if(size<=512)return 11;
if(size<=640)return 12;
if(size<=1024)return 13;
if(size<=2048)return 14;
if(size<=4096)return 15;
if(size<=8192)return 16;
__debugbreak();return -1;
}
}   // namespace f4m_141e219b0

// @f4 0x141e21a80
// hkThreadMemory::FreeList::get   hkthreadmemory.h:49
namespace f4m_141e21a90 {
struct FreeList_141e21a90 {
    void** head;
    int count;
};

// Pops a block off the free list (null when it is empty).
void** hkThreadMemory_FreeList_get(FreeList_141e21a90* list)
{
    void** block = list->head;
    if (block) {
        --list->count;
        list->head = static_cast<void**>(*block);
        return block;
    }
    return block;
}
}   // namespace f4m_141e21a90

// @f4 0x141e21aa0
// hkThreadMemory::getRow   hkthreadmemory.inl:10
namespace f4m_141e21ab0 {
struct LookupTable_141e21ab0
{
    uint8_t unk000[0x16c];
    int8_t smallTable[0x2c];      
    uint32_t unk198[0x3a];        
};

int hkThreadMemory_getRow(LookupTable_141e21ab0* table, int index)
{
    if (index <= 0x280)
    {
        int shifted = (index + 0xf) >> 4;
        return table->smallTable[shifted];
    }
    else
    {
        int shifted = (index - 1) >> 10;
        return (int)table->unk198[shifted];
    }
}
}   // namespace f4m_141e21ab0

// @f4 0x141e21ae0
// hkThreadMemory::FreeList::put   hkthreadmemory.h:42
namespace f4m_141e21af0 {
// A node of an intrusive singly linked list: the link is its first member.
struct ListNode_141e21af0
{
	ListNode_141e21af0* m_next;  // 00
};

// The head of an intrusive singly linked list with a count of its nodes.
struct NodeStack_141e21af0
{
	ListNode_141e21af0* m_head;  // 00
	int m_count;                 // 08

	void hkThreadMemory_FreeList_put(ListNode_141e21af0* a_node);
};

// Pushes a_node onto the front of the list.
void NodeStack_141e21af0::hkThreadMemory_FreeList_put(ListNode_141e21af0* a_node)
{
	++m_count;
	a_node->m_next = m_head;
	m_head = a_node;
}
}   // namespace f4m_141e21af0

// @f4 0x141e21af0
// hkThreadMemory::rowToSize   hkthreadmemory.inl:25
namespace f4m_141e21b00 {
struct Object_141e21b00
{
    uint32_t hkThreadMemory_rowToSize(int32_t index) const;

    uint8_t unk00[0x128];
    uint32_t values[1]; // 0x128
};

// Returns the value at the index.
uint32_t Object_141e21b00::hkThreadMemory_rowToSize(int32_t index) const
{
    return values[index];
}
}   // namespace f4m_141e21b00
