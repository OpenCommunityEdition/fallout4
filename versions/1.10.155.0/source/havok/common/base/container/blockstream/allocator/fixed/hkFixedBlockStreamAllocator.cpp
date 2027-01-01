#include "f4_common.h"
#include <Windows.h>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1419bf140
// hkFixedBlockStreamAllocator::blockFreeBatch   hkfixedblockstreamallocator.cpp:208
namespace f4m_1419bf150 {
// src: PC_PDB_2019 (block type in the allocator declaration)
class hkBlockStreamBase
{
public:
    struct Block;
};

// src: reasoned from the native lock and the fixed allocator's member layout
class __declspec(align(16)) hkCriticalSection
{
public:
    CRITICAL_SECTION m_section;
};

// src: RTTI and virtual slots in the allocator hierarchy
class hkBlockStreamAllocator : public hkReferencedObject
{
public:
    virtual void blockAllocBatch(hkBlockStreamBase::Block** blocks, int nblocks) = 0;
    virtual void blockFreeBatch(hkBlockStreamBase::Block** blocks, int nblocks) = 0;
    virtual int getBytesUsed() const = 0; // src: reasoned from the memory size counter
};

// src: reasoned from the per-thread command buffer and its memory size counter
class hkMonitorStream
{
public:
    struct AddValueCommand
    {
        const char* m_command;
        float m_value;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

// src: reasoned from the thread-local monitor stream lookup
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

// src: PC_PDB_2019 (fixed allocator class and member layout)
class hkFixedBlockStreamAllocator : public hkBlockStreamAllocator
{
public:
    virtual void blockFreeBatch(hkBlockStreamBase::Block** blocks, int nblocks);

private:
    hkCriticalSection m_criticalSection;
    hkBlockStreamBase::Block* m_blocks;
    hkArray<hkBlockStreamBase::Block*, hkContainerHeapAllocator> m_freeList;
    int m_capacity;
    int m_minFreeListSize;
    hkBool m_dontDeallocate;
    hkBool m_enableAllocationTimerInfo;
};

// src: PC_PDB_2019 0x1419bf150
void hkFixedBlockStreamAllocator::blockFreeBatch(hkBlockStreamBase::Block** blocks, int nblocks)
{
    if (nblocks == 0)
        return;

    EnterCriticalSection(&m_criticalSection.m_section);

    // Q14: Walk the input with a pointer and count.
    for (int i = 0; i < nblocks; ++i, ++blocks)
    {
        hkBlockStreamBase::Block* block = *blocks;
        if (block)
            m_freeList.pushBackUnchecked(block);
    }

    if (m_enableAllocationTimerInfo)
    {
        hkMonitorStream& stream = *hkMonitorStream_m_instance.getData();
        if (stream.m_end < stream.m_capacityMinus16)
        {
            hkMonitorStream::AddValueCommand* __restrict command =
                reinterpret_cast<hkMonitorStream::AddValueCommand*>(stream.m_end);
            // Q14: Keep the command payload separate from the stream and allocator.
            command->m_command = "MiMemSizeUsed";
            command->m_value = static_cast<float>(getBytesUsed());
            stream.m_end = reinterpret_cast<char*>(command + 1);
        }
    }

    LeaveCriticalSection(&m_criticalSection.m_section);
}
}   // namespace f4m_1419bf150

// @f4 0x1419bf210
// hkFixedBlockStreamAllocator::getBytesUsed   hkfixedblockstreamallocator.cpp:117
namespace f4m_1419bf220 {
struct UnkObject_1419bf220 {
    uint8_t unk00[0x50];   
    uint32_t unk50;        
    uint32_t unk54;        
    uint32_t unk58;        
};

uint64_t hkFixedBlockStreamAllocator_getBytesUsed(UnkObject_1419bf220* obj)
{
    return (uint64_t)(uint32_t)(obj->unk58 - obj->unk50) << 12;
}
}   // namespace f4m_1419bf220

// @f4 0x1419bf230
// hkFixedBlockStreamAllocator::getMaxBytesUsed   hkfixedblockstreamallocator.cpp:123
namespace f4m_1419bf240 {
struct UnkObject_1419bf240 {
    uint8_t unk00[0x58];
    int unk58;
    int unk5c;
};

uint64_t hkFixedBlockStreamAllocator_getMaxBytesUsed(UnkObject_1419bf240* obj)
{
    return (uint64_t)(uint32_t)(obj->unk58 - obj->unk5c) << 12;
}
}   // namespace f4m_1419bf240

// @f4 0x1419bf250
// hkFixedBlockStreamAllocator::getCapacity   hkfixedblockstreamallocator.cpp:112
namespace f4m_1419bf260 {
// Block-stream allocator with fixed-size blocks.  // src: PDB 1.10.155
struct hkFixedBlockStreamAllocator  // src: PC_PDB_2019 0x1419bf260
{
    virtual unsigned __int64 getCapacity() const;  // src: PC_PDB_2019 0x1419bf260
    char pad[0x50];
    int m_capacity;  // src: PDB 1.10.155
};

unsigned __int64 hkFixedBlockStreamAllocator::getCapacity() const  // src: PC_PDB_2019 0x1419bf260
{
    return (unsigned __int64)(unsigned int)m_capacity << 12;
}
}   // namespace f4m_1419bf260

// @f4 0x1419bf260
// hkFixedBlockStreamAllocator::init   hkfixedblockstreamallocator.cpp:43
namespace f4m_1419bf270 {
// Windows critical section (the kit has no windows.h)
struct _RTL_CRITICAL_SECTION
{
	void* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSection
{
protected:
	_RTL_CRITICAL_SECTION m_section;
};

class hkBlockStreamAllocator;

// Havok 2014.1 hkBlockStreamBaseBlock.h
namespace hkBlockStreamBase
{
	class Stream;

	struct Block
	{
		enum
		{
			BLOCK_TOTAL_SIZE = 1024*4,
			BLOCK_HEADER_SIZE = 32,
			BLOCK_DATA_SIZE = BLOCK_TOTAL_SIZE - BLOCK_HEADER_SIZE,
			BLOCK_ALIGNMENT = 128,
		};

	protected:
		__declspec(align(16)) hkUint32 m_numElementsAndBytesUsed;

	public:
		int m_blockIndexInStream;
		Block* m_next;
		hkBlockStreamAllocator* m_allocator;
		Stream* m_blockStream;
		__declspec(align(16)) hkUchar m_data[BLOCK_DATA_SIZE];
	};
}

// Havok 2014.1 hkBlockStreamAllocator.h
class hkBlockStreamAllocator : public hkReferencedObject
{
public:
	typedef hkBlockStreamBase::Block Block;

	virtual void blockAllocBatch(Block** blocksOut, int nblocks) = 0;
	virtual void blockFreeBatch(Block** blocks, int nblocks) = 0;
	virtual int getBytesUsed() const = 0;
	virtual int getMaxBytesUsed() const = 0;
	virtual int getCapacity() const = 0;
	virtual void freeAllRemainingAllocations() = 0;
	virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics& statsOut) const = 0;
};

// Havok 2014.1 hkFixedBlockStreamAllocator.h
class hkFixedBlockStreamAllocator : public hkBlockStreamAllocator
{
public:
	typedef hkBlockStreamBase::Block Block;

	void init(int byteSize);

private:
	void rebuildFreelist();

public:
	mutable hkCriticalSection m_criticalSection;
	__declspec(align(16)) Block* m_blocks;
	hkArray<Block*> m_freeList;
	int m_capacity;
	int m_minFreeListSize;
	hkBool m_dontDeallocate;
	hkBool m_enableAllocationTimerInfo;
};

// src: PC_PDB_2019 0x1419bf270
void hkFixedBlockStreamAllocator::init(int byteSize)
{
	m_capacity = int(byteSize / sizeof(Block));
	m_dontDeallocate = false;
	m_blocks = hkAlignedAllocate<Block>(Block::BLOCK_ALIGNMENT, m_capacity, 0);
	rebuildFreelist();
}
}   // namespace f4m_1419bf270

// @f4 0x1419bf300
// hkFixedBlockStreamAllocator::clear   hkfixedblockstreamallocator.cpp:99
namespace f4m_1419bf310 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryRouter_alignedFree(uint64_t, uint64_t);

void hkFixedBlockStreamAllocator_clear(int64_t argument1)
{
  uint64_t value1;
  int64_t value2;

  if (*(char *)(argument1 + 0x60) == '\0') {
    value1 = *(uint64_t *)(argument1 + 0x40);
    value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    hkMemoryRouter_alignedFree((uint64_t)(*(uint64_t *)(value2 + 0x58)), (uint64_t)(value1));
  }
  *(uint8_t *)(argument1 + 0x60) = 1;
  *(uint32_t *)(argument1 + 0x50) = 0;
  *(uint32_t *)(argument1 + 0x58) = 0;
  *(uint64_t *)(argument1 + 0x40) = 0;
  return;
}
}   // namespace f4m_1419bf310

// @f4 0x1419bf360
// hkFixedBlockStreamAllocator::freeAllRemainingAllocations   hkfixedblockstreamallocator.cpp:90
namespace f4m_1419bf370 {
struct Object_1419bf370 {
    char pad00[0x50];
    uint32_t field50;
    uint32_t field54;
    uint32_t field58;
};

void hkFixedBlockStreamAllocator_rebuildFreelist(Object_1419bf370* object);

void hkFixedBlockStreamAllocator_freeAllRemainingAllocations(Object_1419bf370* object)
{
    uint32_t value = object->field58;
    if (object->field50 != value)
        hkFixedBlockStreamAllocator_rebuildFreelist(object);
}
}   // namespace f4m_1419bf370

// @f4 0x1419bf380
// hkFixedBlockStreamAllocator::hkFixedBlockStreamAllocator   hkfixedblockstreamallocator.cpp:31
namespace f4m_1419bf390 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x2f];
    void* m40; // +0x40
    void* m48; // +0x48
    int m50; // +0x50
    unsigned int m54; // +0x54
    int m58; // +0x58
    uint8_t pad5c[0x4];
    unsigned short m60; // +0x60
};

extern unsigned char DAT_142de9af8[];
void hkCriticalSection_ctor(void*, int);
void hkFixedBlockStreamAllocator_init(void*, int);

void* hkFixedBlockStreamAllocator_ctor(Object* apArg1, int apArg2)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142de9af8;
    hkCriticalSection_ctor(&apArg1->m10, 0xfa0);
    apArg1->m54 = 0x80000000;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m40 = 0;
    if (apArg2 != 0)
    {
        hkFixedBlockStreamAllocator_init(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1419bf390

// @f4 0x1419bf3f0
// hkFixedBlockStreamAllocator::~hkFixedBlockStreamAllocator   hkfixedblockstreamallocator.cpp:84
namespace f4m_1419bf400 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x37];
    void* m48; // +0x48
    int m50; // +0x50
    int m54; // +0x54
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142de9af8[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
void hkFixedBlockStreamAllocator_clear(Object*);

void* hkFixedBlockStreamAllocator_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142de9af8;
    hkFixedBlockStreamAllocator_clear(apArg1);
    int value2 = apArg1->m54;
    apArg1->m50 = 0;
    if (value2 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m48, (value2 & 0x3fffffff) * 8);
    }
    apArg1->m48 = 0;
    apArg1->m54 = 0x80000000;
    DeleteCriticalSection(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1419bf400

// @f4 0x1419bf470
// hkFixedBlockStreamAllocator::getMemoryStatistics   hkfixedblockstreamallocator.cpp:129
namespace f4m_1419bf480 {
namespace hkMemoryAllocator {
struct MemoryStatistics
{
    int64_t m_allocated;
    int64_t m_inUse;
    int64_t m_peakInUse;
    int64_t m_available;
    int64_t m_totalAvailable;
    int64_t m_largestBlock;
};
}

class hkFixedBlockStreamAllocator
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual int getSize6() const;
    virtual int getSize7() const;
    virtual int getSize8() const;
    virtual void v9();
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics& statsOut) const;
};

// src: PC_PDB_2019 0x1419bf480
void hkFixedBlockStreamAllocator::getMemoryStatistics(hkMemoryAllocator::MemoryStatistics& statsOut) const
{
    statsOut.m_allocated = getSize8();
    statsOut.m_inUse = getSize6();
    statsOut.m_peakInUse = getSize7();
    statsOut.m_available = statsOut.m_allocated - getSize6();
    statsOut.m_totalAvailable = statsOut.m_available;
    statsOut.m_largestBlock = 0x1000;
}
}   // namespace f4m_1419bf480

// @f4 0x1419bf4e0
// hkFixedBlockStreamAllocator::rebuildFreelist   hkfixedblockstreamallocator.cpp:69
namespace f4m_1419bf4f0 {
// Windows critical section (the kit has no windows.h)
struct _RTL_CRITICAL_SECTION
{
	void* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSection
{
protected:
	_RTL_CRITICAL_SECTION m_section;
};

class hkBlockStreamAllocator;

// Havok 2014.1 hkBlockStreamBaseBlock.h
namespace hkBlockStreamBase
{
	class Stream;

	struct Block
	{
		enum
		{
			BLOCK_TOTAL_SIZE = 1024*4,
			BLOCK_HEADER_SIZE = 32,
			BLOCK_DATA_SIZE = BLOCK_TOTAL_SIZE - BLOCK_HEADER_SIZE,
			BLOCK_ALIGNMENT = 128,
		};

	protected:
		__declspec(align(16)) hkUint32 m_numElementsAndBytesUsed;

	public:
		int m_blockIndexInStream;
		Block* m_next;
		hkBlockStreamAllocator* m_allocator;
		Stream* m_blockStream;
		__declspec(align(16)) hkUchar m_data[BLOCK_DATA_SIZE];
	};
}

// Havok 2014.1 hkBlockStreamAllocator.h
class hkBlockStreamAllocator : public hkReferencedObject
{
public:
	typedef hkBlockStreamBase::Block Block;

	virtual void blockAllocBatch(Block** blocksOut, int nblocks) = 0;
	virtual void blockFreeBatch(Block** blocks, int nblocks) = 0;
	virtual int getBytesUsed() const = 0;
	virtual int getMaxBytesUsed() const = 0;
	virtual int getCapacity() const = 0;
	virtual void freeAllRemainingAllocations() = 0;
	virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics& statsOut) const = 0;
};

// Havok 2014.1 hkFixedBlockStreamAllocator.h
class hkFixedBlockStreamAllocator : public hkBlockStreamAllocator
{
public:
	typedef hkBlockStreamBase::Block Block;

private:
	void rebuildFreelist();

public:
	mutable hkCriticalSection m_criticalSection;
	__declspec(align(16)) Block* m_blocks;
	hkArray<Block*> m_freeList;
	int m_capacity;
	int m_minFreeListSize;
	hkBool m_dontDeallocate;
	hkBool m_enableAllocationTimerInfo;
};

// src: PC_PDB_2019 0x1419bf4f0
void hkFixedBlockStreamAllocator::rebuildFreelist()
{
	m_freeList.setSize(m_capacity);
	int j = 0;
	for (int i = m_capacity - 1; i >= 0; i--)
	{
		Block* block = &m_blocks[i];
		block->m_allocator = this;
		m_freeList[j++] = block;
	}
	m_minFreeListSize = m_freeList.getSize();
}
}   // namespace f4m_1419bf4f0

// @f4 0x1419bf580
// hkAlignedAllocate<hkBlockStreamBase::Block>   hkmemoryrouter.h:304
namespace f4m_1419bf590 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
void hkMemoryRouter_alignedAlloc(void* base, uint32_t offset, uint32_t value);

void hkAlignedAllocate_f(uint32_t value, uint32_t index)
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    uint32_t offset = index << 12;
    hkMemoryRouter_alignedAlloc(*(void**)((char*)tls + 0x58), offset, value);
}
}   // namespace f4m_1419bf590

// @f4 0x1419bf5c0
// hkAlignedDeallocate<hkBlockStreamBase::Block>   hkmemoryrouter.h:312
namespace f4m_1419bf5d0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryRouter_alignedFree(uint64_t, uint64_t);

void hkAlignedDeallocate_f(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkMemoryRouter_alignedFree((uint64_t)(*(uint64_t *)(value1 + 0x58)), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_1419bf5d0

// @f4 0x1419bf660
// hkBlockStreamAllocator::operator delete   hkblockstreamallocator.h:18
namespace f4m_1419bf670 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkBlockStreamAllocator_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419bf670

// @f4 0x1419bf6b0
// hkFixedBlockStreamAllocator::operator delete   hkfixedblockstreamallocator.h:21
namespace f4m_1419bf6c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkFixedBlockStreamAllocator_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419bf6c0

// @f4 0x1419bf700
// hkBlockStreamAllocator::`scalar deleting destructor'
namespace f4m_1419bf710 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1419bf710(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419bf710

// @f4 0x1419bf760
// hkFixedBlockStreamAllocator::`scalar deleting destructor'
namespace f4m_1419bf770 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkFixedBlockStreamAllocator_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1419bf770(hkObj* self, uint32_t flags) {
    hkFixedBlockStreamAllocator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419bf770

// @f4 0x1419bf7c0
// hkArrayBase<hkBlockStreamBase::Block *>::_setSize   hkarray.inl:310
namespace f4m_1419bf7d0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1419bf7d0 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419bf7d0
template <>
void hkArrayBase<Elem_1419bf7d0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1419bf7d0)));
    }
    m_size = n;
}
}   // namespace f4m_1419bf7d0

// @f4 0x1419bf850
// hkArray<hkBlockStreamBase::Block *,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_1419bf860 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_1419bf860 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_1419bf860 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1419bf860
template <>
void hkArray<Elem_1419bf860, Alloc_1419bf860>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1419bf860::get(), this, newCap, static_cast<int>(sizeof(Elem_1419bf860)));
    }
    m_size = n;
}
}   // namespace f4m_1419bf860
