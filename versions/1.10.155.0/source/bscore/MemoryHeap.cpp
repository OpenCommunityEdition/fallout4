#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <stddef.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141b1a1c0
// MemoryHeap::MemoryHeap   memoryheap.cpp:57
namespace f4m_141b1a1d0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x2a0];
	unsigned char u2a8;
};

extern void* DAT_142e0b068[];
void AbstractHeap_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned char, unsigned char);
void AbstractHeap_InitHeap(Object*);

Object* MemoryHeap_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned char auiArg4, unsigned char auiArg5)
{
	AbstractHeap_ctor(apThis, auiArg1, auiArg2, auiArg3, 0x10000, (unsigned char)((unsigned char)auiArg4), (unsigned char)((unsigned char)auiArg5));
	apThis->u2a8 = 0;
	apThis->pVtable = DAT_142e0b068;
	AbstractHeap_InitHeap(apThis);
	return apThis;
}
}   // namespace f4m_141b1a1d0

// @f4 0x141b1a210
// MemoryHeap::MemoryHeap   memoryheap.cpp:67
namespace f4m_141b1a220 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x2a0];
	unsigned char u2a8;
};

extern void* DAT_142e0b068[];
void AbstractHeap_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned char, unsigned char);

Object* MemoryHeap_ctor_2(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	AbstractHeap_ctor(apThis, auiArg1, auiArg2, auiArg3, 0x10000, 0, 1);
	apThis->pVtable = DAT_142e0b068;
	apThis->u2a8 = 0;
	return apThis;
}
}   // namespace f4m_141b1a220

// @f4 0x141b1a250
// MemoryHeap::~MemoryHeap   memoryheap.cpp:75
namespace f4m_141b1a260 {
extern "C" {
    void AbstractHeap_DeleteHeap(void* param);
    void AbstractHeap_dtor(void* param);
}

extern "C" {
    const void* DAT_142e0b068[];
}

void MemoryHeap_dtor(void* param) {
    *(const void**)param = DAT_142e0b068;
    AbstractHeap_DeleteHeap(param);
    ((uint8_t*)param)[0x2a8] = 1;
    AbstractHeap_dtor(param);
}
}   // namespace f4m_141b1a260

// @f4 0x141b1a290
// MemoryHeap::Allocate   memoryheap.cpp:166
namespace f4m_141b1a2a0 {
void* AbstractHeap_BaseAllocate(void* heap, void* memory, unsigned long long size, bool flag);

// src: reasoned; AbstractHeap_BaseAllocate with the 32-bit size widened and the flag set. Name unknown.
void* MemoryHeap_Allocate(void* heap, void* memory, unsigned int size)
{
    return AbstractHeap_BaseAllocate(heap, memory, size, true);
}
}   // namespace f4m_141b1a2a0

// @f4 0x141b1a2b0
// MemoryHeap::Deallocate   memoryheap.cpp:171
namespace f4m_141b1a2c0 {
// Frees a block back to the heap, when there is one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (IMemoryStore, IMemoryHeap); slots 00-09 after CommonLibF4 MemoryManager.h
class IMemoryHeap
{
public:
    virtual ~IMemoryHeap();
    virtual size_t Size(const void* block) const;
    virtual void GetMemoryStats(void* stats);
    virtual bool ContainsBlockImpl(const void* block) const;
    virtual void* AllocateAlignImpl(size_t size, uint32_t alignment);
    virtual void DeallocateAlignImpl(void*& block);
    virtual void* TryAllocateImpl(size_t size, uint32_t alignment);
    virtual const char* GetName() const;
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void Deallocate(void* memory, uint32_t);
};

// src: RTTI (AbstractHeap)
class AbstractHeap : public IMemoryHeap
{
};

// src: RTTI (MemoryHeap)
class MemoryHeap : public AbstractHeap
{
public:
    void MemoryHeap_Deallocate(void* memory, uint32_t);   // MemoryHeap's Deallocate (slot 09)
    void AbstractHeap_BaseFree(void* memory);              // the heap's own free
};

void MemoryHeap::MemoryHeap_Deallocate(void* memory, uint32_t)
{
    if (memory)
        AbstractHeap_BaseFree(memory);
}
}   // namespace f4m_141b1a2c0

// @f4 0x141b1a2d0
// MemoryHeap::Size   memoryheap.cpp:193
namespace f4m_141b1a2e0 {
extern "C" uint64_t MemoryHeap_Size(void* unk_rcx, uint64_t* unk_rdx_minus_0x20)
{
    uint64_t value = unk_rdx_minus_0x20[-4];
    uint64_t mask = 0x1fffffffffffffff;

    return value & mask;
}
}   // namespace f4m_141b1a2e0

// @f4 0x141b1a2f0
// MemoryHeap::TotalSize   memoryheap.cpp:203
namespace f4m_141b1a300 {
// The bookkeeping header the heap keeps immediately in front of every block it hands out.
// src: RTTI (IMemoryHeap/MemoryHeap); the 0x20-byte layout and the size word are read from the machine code.
struct MemoryHeapBlockHeader {
    uint64_t sizeAndFlags;  // low 61 bits hold the requested size, the top three bits are flags
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// MemoryHeap, virtual function slot 11: the total size of a heap block, header included.
// src: RTTI (MemoryHeap vtable, slot 11)
class MemoryHeap {
public:
    uint64_t GetSize(const void* block);
};

uint64_t MemoryHeap::GetSize(const void* block)
{
    const MemoryHeapBlockHeader* header =
        reinterpret_cast<const MemoryHeapBlockHeader*>(block) - 1;
    uint64_t size = header->sizeAndFlags & 0x1fffffffffffffffULL;
    return ((size + 0xf) & ~0xfULL) + 0x20;
}
}   // namespace f4m_141b1a300

// @f4 0x141b1a320
// MemoryHeap::GetHeapStats   memoryheap.cpp:230
namespace f4m_141b1a330 {
void AbstractHeap_GetHeapStats();

void MemoryHeap_GetHeapStats(void)
{
    AbstractHeap_GetHeapStats();
    return;
}
}   // namespace f4m_141b1a330

// @f4 0x141b1a330
// MemoryHeap::GetCalculatedMemoryUsed   memoryheap.cpp:212
namespace f4m_141b1a340 {
int MemoryHeap_GetCalculatedMemoryUsed()
{
    return 0;
}
}   // namespace f4m_141b1a340

// @f4 0x141b1a340
// MemoryHeap::GetReportedMemoryUsed   memoryheap.cpp:221
namespace f4m_141b1a350 {
// Null stub: returns zero.
int MemoryHeap_GetReportedMemoryUsed() { return 0; }
}   // namespace f4m_141b1a350

// @f4 0x141b1a350
// MemoryHeap::DoHeapAllocation   memoryheap.cpp:86
namespace f4m_141b1a360 {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* lpAddress, size_t dwSize, uint32_t flAllocationType, uint32_t flProtect);
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* lpAddress, size_t dwSize, uint32_t dwFreeType);

struct Allocator
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void Hook();
};

void* MemoryHeap_DoHeapAllocation(Allocator* alloc, size_t reserveSize, size_t size)
{
    void* base = VirtualAlloc(nullptr, reserveSize, 0x2000, 4);
    if (base && size)
    {
        alloc->Hook();
        void* result = VirtualAlloc(base, size, 0x1000, 4);
        if (!result)
        {
            VirtualFree(base, 0, 0x8000);
            return nullptr;
        }
        return base;
    }
    return base;
}
}   // namespace f4m_141b1a360

// @f4 0x141b1a3f0
// MemoryHeap::DoHeapFree   memoryheap.cpp:109
namespace f4m_141b1a400 {
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* address, unsigned long long size, unsigned long freeType);

// src: Windows import (VirtualFree with MEM_RELEASE); releases the whole reservation. Name unknown.
int MemoryHeap_DoHeapFree(void* unused, void* address)
{
    return VirtualFree(address, 0, 0x8000);
}
}   // namespace f4m_141b1a400

// @f4 0x141b1a410
// MemoryHeap::CreateMorePages   memoryheap.cpp:122
namespace f4m_141b1a420 {
// src: reasoned MemoryHeap::CreateMorePages
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* addr, unsigned long long size, unsigned long type, unsigned long prot);
class AbstractHeap {
public:
  virtual void VSlot0(); virtual void VSlot1(); virtual void VSlot2(); virtual void VSlot3();
  virtual void VSlot4(); virtual void VSlot5(); virtual void VSlot6();
  virtual void Lock();
  char pad[0x38];
  unsigned int uiPageSize;
};
class MemoryHeap : public AbstractHeap {
public:
  virtual unsigned long long CreateMorePages(void* apMem, unsigned long long aiCurrentSize, unsigned long long aiRequestedBytes);
};
unsigned long long MemoryHeap::CreateMorePages(void* apMem, unsigned long long aiCurrentSize, unsigned long long aiRequestedBytes)
{
  unsigned long long size = (aiRequestedBytes - 1 + uiPageSize) & ~(uiPageSize - 1);
  Lock();
  if (!VirtualAlloc((char*)apMem + aiCurrentSize, size, 0x1000, 4))
    size = 0;
  return size;
}
}   // namespace f4m_141b1a420

// @f4 0x141b1a480
// MemoryHeap::CleanExtraPages   memoryheap.cpp:144
namespace f4m_141b1a490 {
typedef int BOOL;
typedef unsigned long DWORD;

extern "C" __declspec(dllimport) BOOL VirtualFree(void* lpAddress, size_t dwSize, DWORD dwFreeType);

// Page based heap from the game's memory manager; only the members used here are named.
class MemoryHeap // src: PDB 1.10.155
{
public:
    void* vtable;                       // 0x00
    char criticalSection[0x28];         // 0x08
    const char* pName;                  // 0x30
    unsigned __int64 minFreeBlockSize;  // 0x38
    unsigned int iPageSize;             // 0x40

    size_t CleanExtraPages(char* apMem, unsigned __int64 aiCurrentSize, unsigned __int64 aiFreeBytes);
};

// Decommits the whole free pages at the end of the heap and returns the bytes given back, 0 when nothing went.
size_t MemoryHeap::CleanExtraPages(char* apMem, unsigned __int64 aiCurrentSize, unsigned __int64 aiFreeBytes) // src: PDB 1.10.155
{
    unsigned int iPageSize = this->iPageSize;
    size_t currentSize = aiCurrentSize;

    aiFreeBytes &= ~(iPageSize - 1);
    if (aiFreeBytes >= iPageSize && VirtualFree(&apMem[currentSize - aiFreeBytes], aiFreeBytes, 0x4000) == 1)
        return aiFreeBytes;
    return 0;
}
}   // namespace f4m_141b1a490

// @f4 0x141b1a4d0
// MemoryHeap::DecommitPages   memoryheap.cpp:291
namespace f4m_141b1a4e0 {
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* address, size_t size, uint32_t freeType);
extern "C" void* imp_VirtualFree;

struct Cls_141b1a4e0 {
    uint64_t unk00;
    uint8_t unk08[0x38];
    uint32_t unk40;
};

extern "C" void MemoryHeap_DecommitPages(Cls_141b1a4e0* self, uint8_t* obj)
{
    uint64_t rax = *reinterpret_cast<uint64_t*>(obj);
    uint32_t r8d = self->unk40;
    uint8_t* rcx = obj + 0x3f;
    uint32_t r9d = ~(r8d - 1);
    rax &= 0x1fffffffffffffffULL;
    rcx += r8d;
    uint8_t* rdx = obj + 0x20;
    rcx = reinterpret_cast<uint8_t*>(reinterpret_cast<uintptr_t>(rcx) & r9d);
    rdx += rax;
    rdx = reinterpret_cast<uint8_t*>(reinterpret_cast<uintptr_t>(rdx) & r9d);
    if (rcx < rdx) {
        VirtualFree(rcx, static_cast<size_t>(rdx - rcx), 0x4000);
        *reinterpret_cast<uint64_t*>(obj) |= 0x2000000000000000ULL;
    }
}
}   // namespace f4m_141b1a4e0

// @f4 0x141b1a540
// MemoryHeap::BlockIsInHeap   memoryheap.cpp:184
namespace f4m_141b1a550 {
struct Self { void** m_pVtable; };
typedef bool (*VFunc)(void* self);
bool MemoryHeap_BlockIsInHeap(Self* self, uint8_t* arg2)
{
    if (((VFunc*)*(void***)self)[10](self))
    {
        uint64_t flags = *(uint64_t*)(arg2 - 0x20);
        uint32_t hi = (uint32_t)(flags >> 0x3e);
        if ((hi & 1) == 0)
            return true;
    }
    return false;
}
}   // namespace f4m_141b1a550

// @f4 0x141b1a580
// UnitTestMemoryHeap::UnitTestMemoryHeap   memoryheap.cpp:319
namespace f4m_141b1a590 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x2a0];
	unsigned char u2a8;
};

extern void* DAT_142e0b068[];
extern void* DAT_142e0b118[];
void AbstractHeap_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned char, unsigned char);
void AbstractHeap_InitHeap(Object*);

Object* UnitTestMemoryHeap_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned char auiArg4, unsigned char auiArg5)
{
	AbstractHeap_ctor(apThis, auiArg1, auiArg2, auiArg3, 0x10000, (unsigned char)((unsigned char)auiArg4), (unsigned char)((unsigned char)auiArg5));
	apThis->u2a8 = 0;
	apThis->pVtable = DAT_142e0b068;
	AbstractHeap_InitHeap(apThis);
	apThis->pVtable = DAT_142e0b118;
	return apThis;
}
}   // namespace f4m_141b1a590

// @f4 0x141b1a5e0
// UnitTestMemoryHeap::~UnitTestMemoryHeap   memoryheap.cpp:323
namespace f4m_141b1a5f0 {
extern "C" {
    void AbstractHeap_DeleteHeap(void* param);
    void AbstractHeap_dtor(void* param);
}

extern "C" {
    const void* DAT_142e0b068[];
}

void UnitTestMemoryHeap_dtor(void* param) {
    *(const void**)param = DAT_142e0b068;
    AbstractHeap_DeleteHeap(param);
    ((uint8_t*)param)[0x2a8] = 1;
    AbstractHeap_dtor(param);
}
}   // namespace f4m_141b1a5f0

// @f4 0x141b1a620
// UnitTestMemoryHeap::TestMergeFreeBlocks   memoryheap.cpp:327
namespace f4m_141b1a630 {
// src: PC_PDB_2019 0x141b1a630 (UnitTestMemoryHeap::TestMergeFreeBlocks, BSCore/MemoryHeap.cpp)
// Unit test: merges two neighbouring free blocks and checks the merged block covers both (the second block's
// 16-byte-aligned size plus its header) and that the heap counts one block less.

// src: PC_PDB_2019 (HeapBlock, reduced: the header sits right before the memory it hands out)
class HeapBlock
{
public:
    enum
    {
        HEADER_SIZE = 0x20,
        ALIGNMENT = 16
    };

    static HeapBlock* FromMemory(void* apMemory)
    {
        return reinterpret_cast<HeapBlock*>(static_cast<char*>(apMemory) - HEADER_SIZE);
    }

    unsigned __int64 GetSize() const { return uiSize; }
    bool IsFree() const { return bFree; }
    HeapBlock* GetNext() { return reinterpret_cast<HeapBlock*>(reinterpret_cast<char*>(this) + HEADER_SIZE + GetSize()); }

    unsigned __int64 uiSize : 61;   // 00
    unsigned __int64 bUnknown : 1;
    unsigned __int64 bFree : 1;
    unsigned __int64 bUnknown2 : 1;
    HeapBlock* pPrev;               // 08
};

// src: PC_PDB_2019 (AbstractHeap, reduced)
class AbstractHeap
{
protected:
    void MergeFreeBlocks(HeapBlock* apFirst, HeapBlock* apSecond);

public:
    char unk00[0x88];
    unsigned int uiBlockCount;   // 88
};

class MemoryHeap : public AbstractHeap
{
};

class UnitTestMemoryHeap : public MemoryHeap
{
public:
    bool TestMergeFreeBlocks(void* apFirstBlock, void* apSecondBlock);
};

bool UnitTestMemoryHeap::TestMergeFreeBlocks(void* apFirstBlock, void* apSecondBlock)
{
    unsigned int uiOldBlockCount = uiBlockCount;
    bool bResult = false;
    HeapBlock* pFirst;
    HeapBlock* pSecond;
    if (apFirstBlock < apSecondBlock)
    {
        pFirst = HeapBlock::FromMemory(apFirstBlock);
        pSecond = HeapBlock::FromMemory(apSecondBlock);
    }
    else
    {
        pFirst = HeapBlock::FromMemory(apSecondBlock);
        pSecond = HeapBlock::FromMemory(apFirstBlock);
    }

    if (pFirst->GetNext() == pSecond && pSecond->pPrev == pFirst)
    {
        unsigned __int64 uiExpectedSize = pFirst->GetSize() + HeapBlock::HEADER_SIZE
            + ((pSecond->GetSize() + HeapBlock::ALIGNMENT - 1) & ~static_cast<unsigned __int64>(HeapBlock::ALIGNMENT - 1));
        if (pFirst->IsFree() && pSecond->IsFree())
            MergeFreeBlocks(pFirst, pSecond);
        if (pFirst->GetSize() == uiExpectedSize)
        {
            if (uiOldBlockCount == uiBlockCount + 1)
                bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_141b1a630

// @f4 0x141b1a700
// UnitTestMemoryHeap::DeallocateWithoutDefragment   memoryheap.cpp:364
namespace f4m_141b1a710 {
// UnitTestMemoryHeap::DeallocateWithoutDefragment  // src: PDB 1.10.155

extern "C" __declspec(dllimport) void EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* cs);

struct HeapBlock {
    uint64_t uiMemSize;      // 0x00
    HeapBlock* pPrevious;    // 0x08
    uint64_t FreeOrUsed;     // 0x10
    HeapBlock* pNextFree;    // 0x18
};

struct UnitTestMemoryHeap;
extern "C" void AbstractHeap_AddBlockToFreeList(UnitTestMemoryHeap* self, HeapBlock* block);

struct BSCriticalSection {
    char CriticalSection[0x28];
};

struct CriticalSectionGuard {
    void* section;
    CriticalSectionGuard(void* s) : section(s) { EnterCriticalSection(section); }
    ~CriticalSectionGuard() { if (section != nullptr) LeaveCriticalSection(section); }
};

struct UnitTestMemoryHeap {
    void* vftable;                        // 0x00
    BSCriticalSection CriticalSectionO;   // 0x08
    char pad30[0x48];                     // 0x30
    uint64_t iBlockMemAllocated;          // 0x78

    void DeallocateWithoutDefragment(HeapBlock* apPointer);
};

void UnitTestMemoryHeap::DeallocateWithoutDefragment(HeapBlock* apPointer)
{
    if (apPointer != nullptr)
    {
        CriticalSectionGuard guard(&this->CriticalSectionO);
        iBlockMemAllocated += -32 - (((apPointer[-1].uiMemSize & 0x1fffffffffffffffULL) + 15) & ~15ULL);
        AbstractHeap_AddBlockToFreeList(this, apPointer - 1);
    }
}
}   // namespace f4m_141b1a710

// @f4 0x141b1a790
// UnitTestMemoryHeap::QLargeBlockTree   memoryheap.cpp:389
namespace f4m_141b1a7a0 {
unsigned long long AbstractHeap_GetLargeFreeTreeForSize(unsigned int size);

// src: reasoned layout: a table of pointers at +0x1a8
struct Heap_141b1a7a0 {
    char unk000[0x1a8];
    void* bins[1];  // 1a8
};

// src: reasoned; the bin for the size (AbstractHeap_GetLargeFreeTreeForSize gives the bin index). Name unknown.
void* UnitTestMemoryHeap_QLargeBlockTree(const Heap_141b1a7a0* heap, unsigned int size)
{
    return heap->bins[AbstractHeap_GetLargeFreeTreeForSize(size)];
}
}   // namespace f4m_141b1a7a0

// @f4 0x141b1a810
// MemoryHeap::`scalar deleting destructor'
namespace f4m_141b1a820 {
extern "C" void* DAT_142e0b068;
extern "C" void AbstractHeap_DeleteHeap(void* self);
extern "C" void AbstractHeap_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct MemoryHeap_141b1a820 {
    void* vtable;
    uint8_t unk08[0x2a0];
    uint8_t unk2a8;
};

extern "C" MemoryHeap_141b1a820* MemoryHeap_scalar_deleting_destructor(MemoryHeap_141b1a820* self, int flags)
{
    self->vtable = &DAT_142e0b068;
    AbstractHeap_DeleteHeap(self);
    self->unk2a8 = 1;
    AbstractHeap_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141b1a820

// @f4 0x141b1a880
// UnitTestMemoryHeap::`scalar deleting destructor'
namespace f4m_141b1a890 {
extern "C" void* DAT_142e0b068;
extern "C" void AbstractHeap_DeleteHeap(void* self);
extern "C" void AbstractHeap_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct MemoryHeap_141b1a820 {
    void* vtable;
    uint8_t unk08[0x2a0];
    uint8_t unk2a8;
};

extern "C" MemoryHeap_141b1a820* UnitTestMemoryHeap_scalar_deleting_destructor(MemoryHeap_141b1a820* self, int flags)
{
    self->vtable = &DAT_142e0b068;
    AbstractHeap_DeleteHeap(self);
    self->unk2a8 = 1;
    AbstractHeap_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141b1a890

// @f4 0x141b1a9b0
// AbstractHeap::PointerInHeap   abstractheap.h:60
namespace f4m_141b1a9c0 {
// src: reasoned layout: a block base at +0x80 and its size at +0x48
struct Heap_141b1a9c0 {
    char unk00[0x48];
    unsigned long long size;  // 48
    char unk50[0x30];
    char* base;               // 80
};

// src: reasoned; true when the address lies inside the block. Name unknown.
bool AbstractHeap_PointerInHeap(const Heap_141b1a9c0* heap, const char* address)
{
    return address >= heap->base && address < heap->base + heap->size;
}
}   // namespace f4m_141b1a9c0

// @f4 0x141b1a9d0
// HeapBlock::Prev   heapblocks.h:95
namespace f4m_141b1a9e0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* HeapBlock_Prev(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_141b1a9e0

// @f4 0x141b1a9e0
// HeapBlock::SetAsDecommitted   heapblocks.h:123
namespace f4m_141b1a9f0 {
// src: reasoned; sets bit 61 of the word. Name unknown.
void HeapBlock_SetAsDecommitted(unsigned long long* word)
{
    *word |= 0x2000000000000000;
}
}   // namespace f4m_141b1a9f0

// @f4 0x141b1a9f0
// HeapBlock::TotalSize   heapblocks.h:155
namespace f4m_141b1aa00 {
// src: reasoned; the size rounded up to 16 bytes plus a 32-byte header. Name unknown.
unsigned long long HeapBlock_TotalSize(unsigned long long size)
{
    return ((size + 15) & ~15ull) + 0x20;
}
}   // namespace f4m_141b1aa00
