#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"

// @f4 0x141e21cc0
// bhkThreadMemorySource::~bhkThreadMemorySource   bhkthreadmemorysource.cpp:338
namespace f4m_141e21cd0 {
extern "C" void MemoryManager_UpdateInitState(void* self, void* other);
extern "C" void* MemoryManager_QExternalHavokAllocator(void* self);
extern "C" void MemoryManager_SetExternalHavokAllocator(void* self, void* arg);
extern "C" void IMemoryHeap_dtor(void* self);
extern "C" void hkMemoryAllocator_dtor(void* self);
extern "C" void* imp_VirtualFree;
extern "C" void* imp_DeleteCriticalSection;
extern "C" uint8_t DAT_142e9b628[];
extern "C" uint8_t DAT_142e9b698[];
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

struct Cls_141e21cd0 {
    void* vtbl0;
    void* vtbl8;
    uint8_t unk10[0x60];
    void* unk70;
};

extern "C" void bhkThreadMemorySource_dtor(Cls_141e21cd0* self)
{
    self->vtbl0 = DAT_142e9b628;
    self->vtbl8 = DAT_142e9b698;
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* rax = MemoryManager_QExternalHavokAllocator(DAT_1438cc980);
    if (rax == &self->vtbl8) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_SetExternalHavokAllocator(DAT_1438cc980, nullptr);
    }
    if (self->unk70 != nullptr) {
        reinterpret_cast<void(*)(void*, void*, uint32_t)>(imp_VirtualFree)(self->unk70, nullptr, 0x8000U);
    }
    reinterpret_cast<void(*)(void*)>(imp_DeleteCriticalSection)(&self->unk10);
    IMemoryHeap_dtor(&self->vtbl8);
    hkMemoryAllocator_dtor(self);
}
}   // namespace f4m_141e21cd0

// @f4 0x141e21d80
// bhkThreadMemorySource::blockAlloc   bhkthreadmemorysource.cpp:1504
namespace f4m_141e21d90 {
class bhkThreadMemorySource;

void bhkThreadMemorySource_bufAlloc(bhkThreadMemorySource* object, const uint32_t* value);

// src: RTTI (slot 1 of bhkThreadMemorySource's vtable); the function's name is not known. Hands the 32-bit value it is
// given, by address, to bhkThreadMemorySource_bufAlloc.
void bhkThreadMemorySource_blockAlloc(bhkThreadMemorySource* object, uint32_t value)
{
    bhkThreadMemorySource_bufAlloc(object, &value);
}
}   // namespace f4m_141e21d90

// @f4 0x141e21da0
// bhkThreadMemorySource::blockFree   bhkthreadmemorysource.cpp:1511
namespace f4m_141e21db0 {
extern "C" void bhkThreadMemorySource_BaseFree(void* self, void* ptr, int64_t index);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141e21db0 {
    uint8_t unk00[0x78];
    void* begin;
    uint8_t unk80[0x20];
    void* end;
};

extern "C" void bhkThreadMemorySource_blockFree(Cls_141e21db0* self, void* ptr, uint32_t index)
{
    if (ptr >= self->begin && ptr < self->end) {
        bhkThreadMemorySource_BaseFree(self, ptr, static_cast<int64_t>(static_cast<int32_t>(index)));
        return;
    }
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, ptr, true);
}
}   // namespace f4m_141e21db0

// @f4 0x141e21f60
// bhkThreadMemorySource::bufFree   bhkthreadmemorysource.cpp:1552
namespace f4m_141e21f70 {
extern "C" void bhkThreadMemorySource_BaseFree(void* self, void* ptr, int64_t index);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141e21db0 {
    uint8_t unk00[0x78];
    void* begin;
    uint8_t unk80[0x20];
    void* end;
};

extern "C" void bhkThreadMemorySource_bufFree(Cls_141e21db0* self, void* ptr, uint32_t index)
{
    if (ptr >= self->begin && ptr < self->end) {
        bhkThreadMemorySource_BaseFree(self, ptr, static_cast<int64_t>(static_cast<int32_t>(index)));
        return;
    }
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, ptr, true);
}
}   // namespace f4m_141e21f70

// @f4 0x141e21fc0
// bhkThreadMemorySource::bufRealloc   bhkthreadmemorysource.cpp:1561
namespace f4m_141e21fd0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dst, size_t dstSize, const void* src, size_t count);
extern "C" void bhkThreadMemorySource_BaseFree(void* self, void* ptr, int64_t size);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_141e21fd0 {
    uint8_t unk00[0x78];
    void* unk78;
    uint8_t unk80[0x20];
    void* unka0;
};

extern "C" void* bhkThreadMemorySource_bufRealloc(Cls_141e21fd0* self, void* dst, int32_t size, int32_t* srcLen)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    void* buf = reinterpret_cast<void*(*)(void*, int32_t*)>(vtbl[3])(self, srcLen);
    int32_t n = *srcLen;
    if (size < n) {
        n = size;
    }
    memcpy_s(buf, static_cast<size_t>(n), dst, static_cast<size_t>(n));
    if (dst >= self->unk78 && dst < self->unka0) {
        bhkThreadMemorySource_BaseFree(self, dst, static_cast<int64_t>(size));
    } else {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, dst, true);
    }
    return buf;
}
}   // namespace f4m_141e21fd0

// @f4 0x141e22440
// bhkThreadMemorySource::getMemoryStatistics   bhkthreadmemorysource.cpp:1672
namespace f4m_141e22450 {
class bhkThreadMemorySource;

// src: RTTI (slot 8 of bhkThreadMemorySource's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkThreadMemorySource_getMemoryStatistics(bhkThreadMemorySource* object)
{
}
}   // namespace f4m_141e22450

// @f4 0x141e22450
// bhkThreadMemorySource::getAllocatedSize   bhkthreadmemorysource.cpp:1679
namespace f4m_141e22460 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();
uint32_t MemoryManager_Size(MemoryManager*, void*) throw();

class bhkThreadMemorySource
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual uint32_t bhkThreadMemorySource_getAllocatedSize(void* ptr, uint32_t size);

    char pad08[0x70];
    char* begin;    // 0x78
    char pad80[0x20];
    char* end;      // 0xa0
};

uint32_t bhkThreadMemorySource::bhkThreadMemorySource_getAllocatedSize(void* ptr, uint32_t size)
{
    if ((char*)ptr >= begin && (char*)ptr < end)
        return (size + 15) & ~15u;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Size(&DAT_1438cc980, ptr);
}
}   // namespace f4m_141e22460

// @f4 0x141e224b0
// bhkThreadMemorySource::AttemptMergeAndDecommit   bhkthreadmemorysource.cpp:1735
namespace f4m_141e224c0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

struct Manager_141e224c0;
struct Guard_141e224c0
{
    void* cs;
    Guard_141e224c0(void* c) throw() : cs(c) { EnterCriticalSection(cs); }
    ~Guard_141e224c0() throw() { if (cs) LeaveCriticalSection(cs); }
};
struct Entry_141e224c0
{
    uint64_t header;        // 0x00
    char pad08[0x18];
    struct Entry_141e224c0* Next() { Entry_141e224c0* after = this + 1; return (Entry_141e224c0*)((uint8_t*)after + (header & 0x1fffffffffffffffULL)); }
    bool IsMarked() const { return (header >> 62) & 1; }
};

void bhkThreadMemorySource_ClearFullPages(Manager_141e224c0* self, void* item) throw();
void bhkThreadMemorySource_MergeBlocksAdjacentToUpwards(Manager_141e224c0* self, Entry_141e224c0* entry) throw();
void bhkThreadMemorySource_CleanEndBlocks(Manager_141e224c0* self) throw();

struct Manager_141e224c0
{
    char pad00[0x10];
    char lock[0x28];                // 0x10
    char* items;                    // 0x38
    char pad40[0x20];
    Entry_141e224c0* begin;         // 0x60
    Entry_141e224c0* end;           // 0x68
    char pad70[0x50];
    uint32_t itemCount;             // 0xc0

    void bhkThreadMemorySource_AttemptMergeAndDecommit();
};

void Manager_141e224c0::bhkThreadMemorySource_AttemptMergeAndDecommit()
{
    Guard_141e224c0 guard(lock);
    uint32_t count = itemCount;
    char* item = items;
    if (count)
    {
        do
        {
            bhkThreadMemorySource_ClearFullPages(this, item);
            --count;
            item += 0x20;
        } while (count);
    }
    for (Entry_141e224c0* e = begin; e != end; )
    {
        if (e->IsMarked())
            bhkThreadMemorySource_MergeBlocksAdjacentToUpwards(this, e);
        e = e->Next();
    }
    bhkThreadMemorySource_CleanEndBlocks(this);
}
}   // namespace f4m_141e224c0

// @f4 0x141e22570
// bhkThreadMemorySource::GetName   bhkthreadmemorysource.cpp:1881
namespace f4m_141e22580 {
extern void* pname;

void* bhkThreadMemorySource_GetName()
{
    return pname;
}
}   // namespace f4m_141e22580

// @f4 0x141e22580
// bhkThreadMemorySource::GetPageSize   bhkthreadmemorysource.cpp:1886
namespace f4m_141e22590 {
class bhkThreadMemorySource;

unsigned int bhkThreadMemorySource_GetPageSize(const bhkThreadMemorySource*)
{
    return 0x40000u;
}
}   // namespace f4m_141e22590

// @f4 0x141e22590
// bhkThreadMemorySource::Size   bhkthreadmemorysource.cpp:1762
namespace f4m_141e225a0 {
uint64_t bhkThreadMemorySource_Size(void *, const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<const uint64_t *>(bytes - 0x20) &
         0x1fffffffffffffffULL;
}
}   // namespace f4m_141e225a0

// @f4 0x141e225b0
// bhkThreadMemorySource::GetMemoryStats   bhkthreadmemorysource.cpp:1871
namespace f4m_141e225c0 {
extern uint64_t pname_2;

struct Source_141e225c0
{
    uint8_t unk00[0x70];
    int32_t field70;          
    uint8_t unk74[0x04];
    int32_t field78;          
    uint8_t unk7c[0x0c];
    int32_t field88;          
    uint8_t unk8c[0x04];
    int32_t field90;          
    uint8_t unk94[0x04];
    int32_t field98;          
    uint8_t unk9c[0x14];
    int32_t fieldb0;          
    uint8_t unkb4[0x08];
    int32_t fieldbc;          
    uint8_t unkc0[0x04];
    int32_t fieldc4;          
};

struct Result_141e225c0
{
    uint64_t field00;         
    uint64_t field08;         
    uint64_t field10;         
    uint64_t field18;         
    int32_t field20;          
    uint8_t unk24[0x04];
    uint64_t field28;         
};

void bhkThreadMemorySource_GetMemoryStats(Source_141e225c0* src, Result_141e225c0* out)
{
    out->field00 = pname_2;
    out->field08 = (uint64_t)(uint32_t)src->fieldbc;
    out->field10 = (uint64_t)(uint32_t)(src->field98 - src->field90 - src->field70 + src->field88);
    out->field18 = (uint64_t)(uint32_t)src->fieldb0;
    out->field20 = (src->fieldc4 << 5) + src->field78 - src->field70 + 0xd8;
    out->field28 = (uint64_t)(uint32_t)(src->field88 - (src->fieldc4 << 5) - src->field70 - src->fieldbc);
}
}   // namespace f4m_141e225c0

// @f4 0x141e22630
// bhkThreadMemorySource::Allocate   bhkthreadmemorysource.cpp:1767
namespace f4m_141e22640 {
struct CRITICAL_SECTION { uint8_t pad[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct AutoCriticalSection
{
    CRITICAL_SECTION* pSection;
    void Lock(CRITICAL_SECTION* apSection) { pSection = apSection; EnterCriticalSection(pSection); }
    void Unlock() { if (pSection) LeaveCriticalSection(pSection); }
};

struct HeapBlock
{
    union { uint64_t uiHeader; uint32_t uiSize; };
    uint8_t pad08[0x18];
};

class bhkThreadMemorySource;
extern "C" HeapBlock* bhkThreadMemorySource_RequestHeapBlock(bhkThreadMemorySource* apThis, int32_t aiSize);
extern "C" bool bhkThreadMemorySource_TryUseBlockForAllocation(bhkThreadMemorySource* apThis, HeapBlock* apBlock, uint64_t aiSize, int32_t aiMinSplit);
extern "C" HeapBlock* bhkThreadMemorySource_ExtendUsedSpace(bhkThreadMemorySource* apThis, uint64_t aiSize);

class BaseAllocator { public: virtual ~BaseAllocator(); };
class IMemoryStoreBase { public: virtual void* Allocate(uint64_t aiSize, uint32_t auiAlign) = 0; };

class bhkThreadMemorySource : public BaseAllocator, public IMemoryStoreBase
{
public:
    CRITICAL_SECTION kLock;
    uint8_t pad38[0x8C];
    uint32_t uiUsedSpace;
    virtual void* Allocate(uint64_t aiSize, uint32_t);
};

// src: PC_PDB_2019 0x141e22640
void* bhkThreadMemorySource::Allocate(uint64_t aiSize, uint32_t)
{
    AutoCriticalSection kLockGuard;
    kLockGuard.Lock(&kLock);
    bhkThreadMemorySource* pSelf = this;
    void* pResult = 0;
    HeapBlock* pBlock = bhkThreadMemorySource_RequestHeapBlock(pSelf, static_cast<int32_t>(aiSize));
    if (!pBlock || !bhkThreadMemorySource_TryUseBlockForAllocation(pSelf, pBlock, aiSize, 0x40))
        pBlock = bhkThreadMemorySource_ExtendUsedSpace(pSelf, aiSize);
    if (pBlock)
    {
        pBlock->uiHeader &= 0xBFFFFFFFFFFFFFFFULL;
        pSelf->uiUsedSpace += pBlock->uiSize;
        pResult = pBlock + 1;
    }
    kLockGuard.Unlock();
    return pResult;
}
}   // namespace f4m_141e22640

// @f4 0x141e226f0
// bhkThreadMemorySource::Deallocate   bhkthreadmemorysource.cpp:1777
namespace f4m_141e22700 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section) throw();
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section) throw();

struct CriticalSection_141e22700
{
    char data[0x28];
};

struct BSCriticalSection_141e22700
{
    explicit BSCriticalSection_141e22700(CriticalSection_141e22700* s) throw() : section(s) { EnterCriticalSection(section); }
    ~BSCriticalSection_141e22700() throw()
    {
        if (section)
            LeaveCriticalSection(section);
    }

    CriticalSection_141e22700* section;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class bhkThreadMemorySource;

class IMemoryHeap
{
public:
    virtual ~IMemoryHeap();
    void bhkThreadMemorySource_Deallocate(void* apMem);

    CriticalSection_141e22700 Lock;     // 0x10 of bhkThreadMemorySource
    char pad30[0xd8 - 0x38];
};

class bhkThreadMemorySource : public hkMemoryAllocator, public IMemoryHeap
{
public:
private:
    friend class IMemoryHeap;
    void BaseNonRowBlockFree(void* apMem) throw();
};

void IMemoryHeap::bhkThreadMemorySource_Deallocate(void* apMem)
{
    bhkThreadMemorySource* self = (bhkThreadMemorySource*)((char*)this - 8);
    BSCriticalSection_141e22700 guard(&Lock);
    self->BaseNonRowBlockFree(apMem);
}
}   // namespace f4m_141e22700

// @f4 0x141e22750
// bhkThreadMemorySource::PointerInHeap   bhkthreadmemorysource.cpp:1782
namespace f4m_141e22760 {
class bhkThreadMemorySource
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual bool Owns(void* ptr);

    char pad08[0x68];
    char* begin;    // 0x70
    char pad78[0x20];
    char* end;      // 0x98
};

bool bhkThreadMemorySource::Owns(void* ptr)
{
    return (char*)ptr >= begin && (char*)ptr < end;
}
}   // namespace f4m_141e22760

// @f4 0x141e22770
// bhkThreadMemorySource::TotalSize   bhkthreadmemorysource.cpp:1786
namespace f4m_141e22780 {
extern "C" uint64_t bhkThreadMemorySource_TotalSize(void* unk_rcx, uint64_t* unk_rdx_minus_0x20)
{
    uint64_t value = unk_rdx_minus_0x20[-4];
    uint64_t mask = 0x1fffffffffffffff;

    return value & mask;
}
}   // namespace f4m_141e22780

// @f4 0x141e22790
// bhkThreadMemorySource::GetHeapStats   bhkthreadmemorysource.cpp:1791
namespace f4m_141e227a0 {
struct _RTL_CRITICAL_SECTION {
	void* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION*);

// src: PC_PDB_2019 0x141e227a0

struct HeapStats {
	const char* pHeapName;
	unsigned __int64 MemHeapSize;
	unsigned __int64 MemHeapCommitted;
	unsigned __int64 iMemAllocatedToBlocks;
	int iNumBlocks;
	int iNumFreeBlocks;
	unsigned __int64 iMemFreeInBlocks;
	unsigned __int64 iMemUsedInBlocks;
	unsigned __int64 iSmallestFreeBlock;
	unsigned __int64 iLargestFreeBlock;
	unsigned __int64 iHeapOverhead;
	unsigned __int64 iFreeListOverhead;
	unsigned __int64 iBlockOverhead;
	unsigned __int64 iTotalFree;
};

struct HeapBlock {
	unsigned __int64 uiMemSize;
	HeapBlock* pPrevious;
	HeapBlock* pFreeOrUsed;
	HeapBlock* pNextFree;

	unsigned __int64 GetSize() const { return uiMemSize & 0x1fffffffffffffffull; }
	HeapBlock* GetNext() { return (HeapBlock*)((char*)(this + 1) + GetSize()); }
	bool IsFree() const { return ((uiMemSize >> 62) & 1) != 0; }
	bool IsMega() const { return ((uiMemSize >> 61) & 1) != 0; }
};

struct BSCriticalSection {
	_RTL_CRITICAL_SECTION CriticalSection;
};

struct BSAutoLockCS {
	BSCriticalSection* m_lock;
	BSAutoLockCS(BSCriticalSection* aLock) : m_lock(aLock) { EnterCriticalSection(&m_lock->CriticalSection); }
	~BSAutoLockCS() { if (m_lock) LeaveCriticalSection(&m_lock->CriticalSection); }
};

extern const char* pname_3;

class bhkThreadMemorySource {
public:
	virtual void GetHeapStats(HeapStats* apStats, bool abFullBlockInfo);

	BSCriticalSection Lock;
	void* pRowA;
	void* pSmallRowIndexA;
	void* pLargeRowIndexA;
	void* pListA;
	void* pLargeFreeTreeA;
	HeapBlock* pFirstBlock;
	HeapBlock* pLastBlock;
	void* pMemoryRoot;
	char* pAllocBase;
	char* pBlockStart;
	char* pAllocEnd;
	char* pCommitEnd;
	char* pBlockPageCommit;
	char* pAddressSpaceEnd;
	void* pMegaBlockPageList;
	void* pCurrMegaBlockPageAlloc;
	int iAddressSpaceSize;
	int iTotalFreeBlockPages;
	unsigned int uiUsedRows;
	int iTotalAllocated;
	int iTotalFreeBlocks;
	int iTotalBlocks;
	bool bAllowDecommits;
};

void bhkThreadMemorySource::GetHeapStats(HeapStats* apStats, bool abFullBlockInfo)
{
	BSAutoLockCS kLock(&Lock);

	apStats->pHeapName = pname_3;
	apStats->MemHeapSize = iAddressSpaceSize;
	apStats->MemHeapCommitted = (unsigned __int64)(pAddressSpaceEnd - pBlockPageCommit) - (unsigned __int64)pAllocBase + (unsigned __int64)pCommitEnd;
	apStats->iMemAllocatedToBlocks = iTotalAllocated;
	apStats->iNumBlocks = iTotalBlocks;
	apStats->iNumFreeBlocks = iTotalFreeBlocks;
	apStats->iHeapOverhead = 0xd8;
	apStats->iFreeListOverhead = (unsigned __int64)(pBlockStart - pAllocBase);
	apStats->iBlockOverhead = iTotalBlocks * 32;
	HeapBlock* pBlock = pFirstBlock;
	apStats->iMemFreeInBlocks = (unsigned __int64)pCommitEnd - ((long long)(iTotalBlocks - iTotalFreeBlocks) << 5) - iTotalAllocated - (unsigned __int64)pBlockStart;
	apStats->iMemUsedInBlocks = ((long long)(iTotalBlocks - iTotalFreeBlocks) << 5) + iTotalAllocated;
	apStats->iSmallestFreeBlock = 0xfffffff;
	apStats->iLargestFreeBlock = 0;

	if (abFullBlockInfo) {
		apStats->iMemFreeInBlocks = 0;
		apStats->iMemUsedInBlocks = 0;
		if (pBlock) {
			do {
				unsigned __int64 size = pBlock->GetSize();
				if (pBlock->IsFree()) {
					apStats->iMemFreeInBlocks += size + 32;
					if (size < apStats->iSmallestFreeBlock)
						apStats->iSmallestFreeBlock = size;
					if (size > apStats->iLargestFreeBlock)
						apStats->iLargestFreeBlock = size;
					if (pBlock->IsMega())
						apStats->MemHeapCommitted -= (((unsigned int)size + 32 + (unsigned int)(size_t)pBlock) & 0xfffc0000) - (((unsigned int)(size_t)pBlock + 0x3ffff) & 0xfffc0000);
				} else {
					apStats->iMemUsedInBlocks += size + 32;
				}
				if (pBlock == pLastBlock)
					break;
				pBlock = pBlock->GetNext();
			} while (pBlock);
		}
		if (apStats->iNumFreeBlocks == 0)
			apStats->iSmallestFreeBlock = 0;
	}
	apStats->iTotalFree = apStats->iMemFreeInBlocks - apStats->iMemAllocatedToBlocks + apStats->MemHeapSize;
}
}   // namespace f4m_141e227a0

// @f4 0x141e22980
// bhkThreadMemorySource::ShouldTrySmallBlockPools   bhkthreadmemorysource.cpp:1863
namespace f4m_141e22990 {
class bhkThreadMemorySource;

// src: RTTI (slot 13 of bhkThreadMemorySource's vtable); the function's name is not known. Answers whether a block of
// the given size is small enough (at most 0x200 bytes) for this source.
bool bhkThreadMemorySource_ShouldTrySmallBlockPools(bhkThreadMemorySource* object, size_t size)
{
    return size <= 0x200;
}
}   // namespace f4m_141e22990

// @f4 0x141e229a0
// bhkThreadMemorySource::BlockPage::PopBlock   bhkthreadmemorysource.cpp:122
namespace f4m_141e229b0 {
uint64_t bhkThreadMemorySource_BlockPage_PopBlock(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value2;
    *reinterpret_cast<uint16_t*>(arg1 + 0x1a) = (*reinterpret_cast<const uint16_t*>(arg1 + 0x1a) + static_cast<uint16_t>(0xffff));
    return value1;
}
}   // namespace f4m_141e229b0

// @f4 0x141e229c0
// bhkThreadMemorySource::BlockPage::PushBlock   bhkthreadmemorysource.cpp:132
namespace f4m_141e229d0 {
struct FreeList_141e229d0 {
    char unused0[0x10];
    void* head;
    char unused18[2];
    uint16_t count;
};

// Pushes a free block onto the list: links it to the old head, counts it and makes it the new head.
void bhkThreadMemorySource_BlockPage_PushBlock(FreeList_141e229d0* list, void** block)
{
    *block = list->head;
    ++list->count;
    list->head = block;
}
}   // namespace f4m_141e229d0

// @f4 0x141e229e0
// bhkThreadMemorySource::Row::RemoveFullPage   bhkthreadmemorysource.cpp:171
namespace f4m_141e229f0 {
struct Node_141e229f0 {
    Node_141e229f0* next;
    Node_141e229f0* prev;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint16_t unk1a;
    uint32_t unk1c;
};

struct List_141e229f0 {
    Node_141e229f0* head;
    Node_141e229f0* tail;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
};

extern "C" void bhkThreadMemorySource_Row_RemoveFullPage(List_141e229f0* self, Node_141e229f0* node)
{
    Node_141e229f0* next = node->prev;
    if (next == node) {
        self->head = nullptr;
        self->tail = nullptr;
    } else {
        if (node == self->tail) {
            self->tail = nullptr;
        }
        if (node == self->head) {
            self->head = next;
        }
        Node_141e229f0* prev = node->next;
        next->next = prev;
        Node_141e229f0* prev2 = node->next;
        prev2->prev = next;
    }
    uint32_t size = node->unk18;
    node->prev = nullptr;
    node->next = nullptr;
    self->unk10 -= size;
    self->unk18 += 0xFFFFE000U;
}
}   // namespace f4m_141e229f0

// @f4 0x141e22a30
// bhkThreadMemorySource::Row::AddPage   bhkthreadmemorysource.cpp:230
namespace f4m_141e22a40 {
struct FUN_141e22a40_Item {
    FUN_141e22a40_Item* next;
};

struct FUN_141e22a40_Block {
    FUN_141e22a40_Block* next;
    FUN_141e22a40_Block* prev;
    FUN_141e22a40_Item* freeItems;
    uint16_t itemCount;
    uint16_t freeCount;
};

struct FUN_141e22a40_Pool {
    FUN_141e22a40_Block* head;
    FUN_141e22a40_Block* current;
    uint32_t freeTotal;
    uint32_t pad;
    uint32_t totalBytes;
    int32_t itemSize;
};

// Links a fresh block into the pool's block ring and threads its memory into a list of free items.
void bhkThreadMemorySource_Row_AddPage(FUN_141e22a40_Pool* pool, FUN_141e22a40_Block* block, int bytes, FUN_141e22a40_Item* memory)
{
    pool->totalBytes += 0x2000;
    if (pool->head) {
        block->prev = pool->head;
        block->next = pool->head->next;
        pool->head->next->prev = block;
        pool->head->next = block;
    } else {
        block->next = block;
        block->prev = block;
    }
    FUN_141e22a40_Item* freeItems = 0;
    uint16_t count = 0;
    while (bytes >= pool->itemSize) {
        memory->next = freeItems;
        freeItems = memory;
        bytes -= pool->itemSize;
        memory = (FUN_141e22a40_Item*)((char*)memory + pool->itemSize);
        ++count;
    }
    block->freeItems = freeItems;
    block->freeCount = count;
    block->itemCount = count;
    pool->current = block;
    pool->freeTotal += count;
    pool->head = block;
}
}   // namespace f4m_141e22a40

// @f4 0x141e22be0
// bhkThreadMemorySource::ConstructTables   bhkthreadmemorysource.cpp:387
namespace f4m_141e22bf0 {
struct HeapBlock;
struct HeapBlockFreeHead;

class bhkThreadMemorySource
{
    struct Row
    {
        HeapBlock* pFreeBlock;
        HeapBlock* pFirstBlock;
        HeapBlock* pLastBlock;
        unsigned int uiFreeBlocks;
        unsigned int uiBlockSize;
    };

    unsigned char allocatorBasesAndLock[0x38];
    Row* pRowA;
    unsigned short* pSmallRowIndexA;
    unsigned short* pLargeRowIndexA;
    HeapBlock** pListA;
    HeapBlockFreeHead** pLargeFreeTreeA;
    HeapBlock* pFirstBlock;
    HeapBlock* pLastBlock;
    void* pMemoryRoot;
    char* pAllocBase;
    char* pBlockStart;
    char* pAllocEnd;
    char* pCommitEnd;
    char* pBlockPageCommit;
    char* pAddressSpaceEnd;
    unsigned char megaBlockPages[0x10];
    int iAddressSpaceSize;
    int iTotalFreeBlockPages;
    unsigned int uiUsedRows;

    void ConstructTables();

    void AddRow(unsigned int blockSize)
    {
        memset(pRowA + uiUsedRows, 0, sizeof(Row));
        pRowA[uiUsedRows].uiBlockSize = blockSize;
        ++uiUsedRows;
    }
};

// src: PC_PDB_2019 0x141e22bf0
void bhkThreadMemorySource::ConstructTables()
{
    const unsigned int smallCount = 41;
    const unsigned int largeCount = 8;
    pSmallRowIndexA = reinterpret_cast<unsigned short*>(pAllocBase);
    pLargeRowIndexA = pSmallRowIndexA + smallCount;
    char* cursor = reinterpret_cast<char*>(
        (reinterpret_cast<uintptr_t>(pLargeRowIndexA + largeCount) + 7) & ~uintptr_t(7));
    pRowA = reinterpret_cast<Row*>(cursor);

    unsigned int remaining = smallCount;
    unsigned int previousSmallRow = smallCount;
    for (; remaining != 0; --remaining)
    {
        const size_t smallIndex = size_t(remaining) - 1;
        size_t size = smallIndex << 4;
        size_t alignment;
        if (size > 512)
        {
            size = 640;
            alignment = 128;
        }
        else if (size == 512)
            alignment = 128;
        else if (size >= 256)
            alignment = 64;
        else
            alignment = size >= 64 ? 32 : 16;

        const size_t blockSize = (size - 1 + alignment) & ~(alignment - 1);
        const unsigned int row = static_cast<unsigned int>(blockSize >> 4);
        if (row != previousSmallRow)
        {
            AddRow(static_cast<unsigned int>(blockSize));
            cursor += sizeof(Row);
            previousSmallRow = row;
        }

        const unsigned short rowIndex = static_cast<unsigned short>(uiUsedRows) - 1;
        unsigned short* table = pSmallRowIndexA;
        table[smallIndex] = rowIndex;
    }

    remaining = largeCount;
    unsigned int previousLargeRow = largeCount;
    for (; remaining != 0; --remaining)
    {
        const size_t size = size_t(remaining) << 10;
        size_t blockSize;
        if (size > 4096)
            blockSize = 8192;
        else if (size > 2048)
            blockSize = 4096;
        else
            blockSize = size > 1024 ? 2048 : 1024;

        const unsigned int row = (static_cast<unsigned int>(blockSize) - 1) >> 10;
        if (row != previousLargeRow)
        {
            AddRow(static_cast<unsigned int>(blockSize));
            cursor += sizeof(Row);
            previousLargeRow = row;
        }

        const unsigned short rowIndex = static_cast<unsigned short>(uiUsedRows) - 1;
        pLargeRowIndexA[remaining - 1] = rowIndex;
    }

    pListA = reinterpret_cast<HeapBlock**>(cursor);
    cursor += smallCount * sizeof(*pListA);
    char* listStart = reinterpret_cast<char*>(pListA);
    memset(listStart, 0, cursor - listStart);

    pLargeFreeTreeA = reinterpret_cast<HeapBlockFreeHead**>(cursor);
    cursor += 32 * sizeof(*pLargeFreeTreeA);
    char* treeStart = reinterpret_cast<char*>(pLargeFreeTreeA);
    memset(treeStart, 0, cursor - treeStart);

    pBlockStart = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(cursor) + 127) & ~uintptr_t(127));
    pAllocEnd = pBlockStart;
}
}   // namespace f4m_141e22bf0

// @f4 0x141e22e10
// bhkThreadMemorySource::RequestHeapBlock   bhkthreadmemorysource.cpp:916
namespace f4m_141e22e20 {
struct HeapBlock;          // src: PDB 1.10.155
struct HeapBlockFreeHead;  // src: PDB 1.10.155

// Header in front of every block the thread memory source hands out.
struct HeapBlock  // src: PDB 1.10.155
{
    unsigned __int64 uiMemSize;
    HeapBlock* pPrevious;
    union
    {
        struct { HeapBlock* pPrevFree; } Free;
        struct
        {
            unsigned int uiMemContext : 8;
            unsigned int uiStackTrace : 22;
            unsigned int uiCheckPoint : 2;
        } Used;
    } FreeOrUsed;
    HeapBlock* pNextFree;

    // Marks a block that carries a stack trace request on its current context.
    bool IsContinuation() const  // src: reasoned
    {
        return ((uiMemSize >> 61) & 1) != 0;
    }
};

// First free block of a run; also a node of the large free tree.
struct HeapBlockFreeHead : HeapBlock  // src: PDB 1.10.155
{
    unsigned __int64 uiParentPtrAndBlackBit;
    HeapBlockFreeHead* pLeftChild;
    HeapBlockFreeHead* pRightChild;
    HeapBlockFreeHead** ppRoot;
};

// Per-thread block cache in front of the main Havok memory source.
struct bhkThreadMemorySource  // src: PDB 1.10.155
{
    char m_header[0x50];                  // allocator bases, lock and row index tables
    HeapBlock** pListA;                   // 0x50  free block heads by sixteen-byte row
    HeapBlockFreeHead** pLargeFreeTreeA;  // 0x58  free trees by kilobyte row
    HeapBlock* pFirstBlock;               // 0x60
    HeapBlock* pLastBlock;                // 0x68
    void* pMemoryRoot;                    // 0x70
    char* pAllocBase;                     // 0x78
    char* pBlockStart;                    // 0x80
    char* pAllocEnd;                      // 0x88

private:
    HeapBlock* RequestHeapBlock(int ainBytes);  // src: PC_PDB_2019 0x141e22e20
};

HeapBlockFreeHead* HeapBlockFreeHead_TreeSearch(HeapBlockFreeHead* pNode, unsigned __int64 uiBytes);

// src: PC_PDB_2019 0x141e22e20
HeapBlock* bhkThreadMemorySource::RequestHeapBlock(int ainBytes)
{
    unsigned __int64 uiBytes = ainBytes;
    HeapBlock* pResult = nullptr;
    __int64 iRow = (int)((uiBytes + 15) >> 4);

    // Small blocks: first non-empty free list at or above the requested row.
    if (iRow < 41)
    {
        HeapBlock** ppFree = &this->pListA[iRow];
        do
        {
            pResult = *ppFree;
            ++iRow;
            ++ppFree;
            if (pResult != nullptr)
                return pResult;
        } while (iRow < 41);
    }

    // Large blocks: search the free trees, starting at the tree for this size.
    int iBit = 0;
    _BitScanReverse((unsigned long*)&iBit, (unsigned long)((uiBytes + 1023) >> 10));
    __int64 iTree = iBit;
    HeapBlockFreeHead* pRun;
    HeapBlockFreeHead* pRunStart;
    do
    {
        pRun = HeapBlockFreeHead_TreeSearch(this->pLargeFreeTreeA[iTree], uiBytes);
        pRunStart = pRun;
        if (pRun != nullptr)
            goto ScanRun;
    } while (++iTree < 32);
    goto Done;

ScanRun:
    for (HeapBlock* pBlock = pRun; pBlock != nullptr; pBlock = pBlock->pNextFree)
    {
        // The first block of the run and a traced block each score one higher;
        // an offset of all ones marks a block that must not be handed out.
        unsigned int uiOffset = (unsigned int)(__int64)pBlock - (unsigned int)(__int64)this->pBlockStart;
        if (pBlock == pRunStart)
            ++uiOffset;
        if (pBlock->IsContinuation())
            ++uiOffset;
        if (uiOffset < 0xFFFFFFFFu)
            pResult = pBlock;
    }

Done:
    return pResult;
}
}   // namespace f4m_141e22e20

// @f4 0x141e22f00
// bhkThreadMemorySource::TryUseBlockForAllocation   bhkthreadmemorysource.cpp:761
namespace f4m_141e22f10 {
extern "C" __declspec(dllimport) void *__stdcall VirtualAlloc(void *lpAddress, unsigned __int64 dwSize,
                                                             unsigned long flAllocationType, unsigned long flProtect);

extern BSFixedString AllocNameC_f;

class HeapBlock {
public:
  enum : unsigned __int64 {
    SIZE_MASK = 0x1fffffffffffffffULL,
    FLAG_MASK = 0xe000000000000000ULL,
    UNCOMMITTED = 0x2000000000000000ULL,
  };
  unsigned __int64 uiSizeAndFlags;
  HeapBlock *pPrevBlock;
  void *pad10[2];

  unsigned __int64 GetSize() const { return uiSizeAndFlags & SIZE_MASK; }
  char *GetData() { return reinterpret_cast<char *>(this + 1); }
  HeapBlock *GetNextBlock() { return reinterpret_cast<HeapBlock *>(GetData() + GetSize()); }
  void InitAsFree(unsigned __int64 aiSize);
};

class bhkThreadMemorySource {
public:
  char pad00[0x68];
  HeapBlock *pLastBlock;
  char pad70[0xcc - 0x70];
  int iTotalBlocks;
  bool bAllowDecommits;

private:
  void RemoveFreeBlock(HeapBlock *apBlock, unsigned __int64 ainBytes);
  void AddFreeBlock(HeapBlock *apBlock, unsigned __int64 ainBytes);
  void MergeBlocksAdjacentToUpwards(HeapBlock *apBlock);
  void DecommitPages(HeapBlock *apBlock);
  void CleanEndBlocks();
  bool TryCommitPages(HeapBlock *apBlock);
  bool TryUseBlockForAllocation(HeapBlock *apBlock, unsigned __int64 ainBytes, int aiSplitMin);
};

static __forceinline char *AlignUp(char *p) {
  return reinterpret_cast<char *>((reinterpret_cast<unsigned __int64>(p) + 0x3ffff) & ~0x3ffffULL);
}
static __forceinline char *AlignDown(char *p) {
  return reinterpret_cast<char *>(reinterpret_cast<unsigned __int64>(p) & ~0x3ffffULL);
}
// src: PC_PDB_2019 0x141e22f10
bool bhkThreadMemorySource::TryUseBlockForAllocation(HeapBlock *apBlock, unsigned __int64 ainBytes, int aiSplitMin) {
  bool bResult = false;
  int iSize = static_cast<int>(apBlock->GetSize());
  unsigned __int64 uiRemaining = iSize - ainBytes;
  RemoveFreeBlock(apBlock, iSize);
  if (static_cast<unsigned int>(uiRemaining) >= aiSplitMin + sizeof(HeapBlock)) {
    HeapBlock *pNewBlock = reinterpret_cast<HeapBlock *>(apBlock->GetData() + ainBytes);
    unsigned __int64 uiNewSize = uiRemaining - sizeof(HeapBlock);
    unsigned __int64 uiUncommitted = apBlock->uiSizeAndFlags & HeapBlock::UNCOMMITTED;
    bool bCommitted = true;
    if (uiUncommitted) {
      char *pEnd = apBlock->GetData() + iSize;
      char *pNewEnd = pNewBlock->GetData() + sizeof(HeapBlock);
      char *pCommitEnd = AlignUp(pEnd < pNewEnd ? pEnd : pNewEnd);
      char *pCommitStart = AlignDown(reinterpret_cast<char *>(apBlock));
      AllocNameC_f.QString();
      if (!VirtualAlloc(pCommitStart, pCommitEnd - pCommitStart, 0x1000, 4)) {
        bCommitted = false;
      } else {
        if (pCommitEnd == reinterpret_cast<char *>(pNewBlock) + uiRemaining)
          uiUncommitted = 0;
        apBlock->uiSizeAndFlags &= ~HeapBlock::UNCOMMITTED;
      }
    }
    if (bCommitted) {
      pNewBlock->InitAsFree(uiNewSize);
      pNewBlock->pPrevBlock = apBlock;
      pNewBlock->uiSizeAndFlags |= uiUncommitted & HeapBlock::UNCOMMITTED;
      if (apBlock == pLastBlock)
        pLastBlock = pNewBlock;
      else
        pNewBlock->GetNextBlock()->pPrevBlock = pNewBlock;
      AddFreeBlock(pNewBlock, uiNewSize);
      ++iTotalBlocks;
      apBlock->uiSizeAndFlags &= HeapBlock::FLAG_MASK;
      apBlock->uiSizeAndFlags |= ainBytes;
      MergeBlocksAdjacentToUpwards(pNewBlock);
      if (bAllowDecommits)
        DecommitPages(pNewBlock);
      CleanEndBlocks();
      bResult = true;
    }
  } else {
    bResult = TryCommitPages(apBlock);
  }
  if (!bResult)
    AddFreeBlock(apBlock, iSize);
  return bResult;
}
}   // namespace f4m_141e22f10

// @f4 0x141e23280
// bhkThreadMemorySource::BaseNonRowBlockAllocate   bhkthreadmemorysource.cpp:990
namespace f4m_141e23290 {
// The header of a block of memory; the payload starts 0x20 bytes in.
struct Block {
    union {
        uint64_t header;
        uint32_t size;
    };
};

struct Heap;
Block* bhkThreadMemorySource_RequestHeapBlock(Heap* heap) throw();
bool bhkThreadMemorySource_TryUseBlockForAllocation(Heap* heap, Block* block, size_t size, uint32_t alignment) throw();
Block* bhkThreadMemorySource_ExtendUsedSpace(Heap* heap, size_t size) throw();

struct Heap {
    void* bhkThreadMemorySource_BaseNonRowBlockAllocate(size_t size, uint32_t* granted) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint32_t unkC0;
    uint32_t used;
};

// Gets a block that fits the request, marks it taken, and returns its payload; null when none could be had.
void* Heap::bhkThreadMemorySource_BaseNonRowBlockAllocate(size_t size, uint32_t* granted) throw()
{
    Block* block = bhkThreadMemorySource_RequestHeapBlock(this);
    if (!block || !bhkThreadMemorySource_TryUseBlockForAllocation(this, block, size, 0x40)) {
        block = bhkThreadMemorySource_ExtendUsedSpace(this, size);
    }
    void* result;
    if (block) {
        block->header &= 0xBFFFFFFFFFFFFFFFULL;
        uint32_t blockSize = block->size;
        *granted = blockSize;
        used += blockSize;
        result = reinterpret_cast<uint8_t*>(block) + 0x20;
    } else {
        result = 0;
    }
    return result;
}
}   // namespace f4m_141e23290

// @f4 0x141e23320
// bhkThreadMemorySource::BaseRowBlockAllocate   bhkthreadmemorysource.cpp:1014
namespace f4m_141e23330 {
class bhkThreadMemorySource
{
public:
    struct BlockPage
    {
        BlockPage* pPrev;              // 00
        BlockPage* pNext;              // 08
        void* pFreeList;               // 10
        unsigned short usTotalBlocks;  // 18
        unsigned short usFreeBlocks;   // 1A
    };

    struct Row
    {
        BlockPage* pPageList;  // 00
        BlockPage* pCurrPage;  // 08
        int iFreeBlocks;       // 10
        int iUsedBlocks;       // 14
        int iTotalBytes;       // 18
        int iBlockSize;        // 1C
    };

private:
    BlockPage* AllocBlockPage(char*& arpOutBuffer, bool abAddPages);
    void* BaseRowBlockAllocate(Row& arRow, int& arOutBytes, bool abAddPages);
};

static __forceinline void AddPageToRow(bhkThreadMemorySource::Row& arRow, bhkThreadMemorySource::BlockPage* apPage)
{
    if (arRow.pPageList)
    {
        apPage->pNext = arRow.pPageList;
        apPage->pPrev = arRow.pPageList->pPrev;
        arRow.pPageList->pPrev->pNext = apPage;
        arRow.pPageList->pPrev = apPage;
    }
    else
    {
        apPage->pNext = apPage;
        apPage->pPrev = apPage;
        arRow.pPageList = apPage;
    }
}

static __forceinline void BuildFreeList(bhkThreadMemorySource::Row& arRow, bhkThreadMemorySource::BlockPage* apPage, char* apBuffer)
{
    void* pFree = 0;
    unsigned short usCount = 0;
    int iRemaining = 0x2000;
    while (iRemaining >= arRow.iBlockSize)
    {
        *(void**)apBuffer = pFree;
        pFree = apBuffer;
        iRemaining -= arRow.iBlockSize;
        apBuffer += arRow.iBlockSize;
        ++usCount;
    }
    apPage->pFreeList = pFree;
    apPage->usFreeBlocks = usCount;
    apPage->usTotalBlocks = usCount;
    arRow.pCurrPage = apPage;
    arRow.pPageList = apPage;
    arRow.iFreeBlocks += usCount;
}

// src: PC_PDB_2019 0x141e23330
void* bhkThreadMemorySource::BaseRowBlockAllocate(Row& arRow, int& arOutBytes, bool abAddPages)
{
    void* pResult = 0;
    BlockPage* pPage;
    if (arRow.iFreeBlocks != 0)
    {
        pPage = arRow.pCurrPage;
        if (!pPage)
        {
            BlockPage* pHead = arRow.pPageList;
            pPage = pHead;
            for (BlockPage* pIter = pHead->pNext; pIter != pHead; pIter = pIter->pNext)
            {
                if (pIter->usFreeBlocks == 0)
                    break;
                if (pIter->usFreeBlocks < pPage->usFreeBlocks
                    || (pIter->usFreeBlocks == pPage->usFreeBlocks && pIter > pPage))
                    pPage = pIter;
            }
        }
    }
    else
    {
        char* pbuffer = 0;
        pPage = AllocBlockPage(pbuffer, abAddPages);
        if (pPage)
        {
            arRow.iTotalBytes += 0x2000;
            if (arRow.pPageList)
            {
                pPage->pNext = arRow.pPageList;
                pPage->pPrev = arRow.pPageList->pPrev;
                arRow.pPageList->pPrev->pNext = pPage;
                arRow.pPageList->pPrev = pPage;
            }
            else
            {
                pPage->pPrev = pPage;
                pPage->pNext = pPage;
            }
            BuildFreeList(arRow, pPage, pbuffer);
        }
    }
    if (pPage)
    {
        pResult = pPage->pFreeList;
        pPage->pFreeList = *(void**)pResult;
        --pPage->usFreeBlocks;
        --arRow.iFreeBlocks;
        ++arRow.iUsedBlocks;
        arOutBytes = arRow.iBlockSize;
        if (pPage->usFreeBlocks == 0)
        {
            BlockPage* pNext = pPage->pNext;
            if (pNext == pPage)
            {
                arRow.pPageList = 0;
                arRow.pCurrPage = 0;
            }
            else
            {
                if (pPage == arRow.pCurrPage)
                    arRow.pCurrPage = 0;
                if (pPage == arRow.pPageList)
                    arRow.pPageList = pNext;
                pNext->pPrev = pPage->pPrev;
                pPage->pPrev->pNext = pNext;
            }
            pPage->pNext = 0;
            pPage->pPrev = 0;
            AddPageToRow(arRow, pPage);
        }
        else
        {
            arRow.pCurrPage = pPage;
        }
    }
    return pResult;
}
}   // namespace f4m_141e23330

// @f4 0x141e23530
// bhkThreadMemorySource::BaseBlockAllocate   bhkthreadmemorysource.cpp:1087
namespace f4m_141e23540 {
struct Row_141e23540
{
    uint8_t unk00[0x20];                 
};

struct Block_141e23540
{
    uint64_t flags;                      
    uint8_t unk08[0x10];                 
    Block_141e23540* next;               
};

struct Source_141e23540
{
    uint8_t unk00[0x38];                 
    Row_141e23540* rows;                 
    uint16_t* rowIndices;                
    uint16_t* sizeIndices;               
    Block_141e23540** buckets;           
    uint8_t unk58[0x6c];                 
    int32_t totalSize;                   
};

void* bhkThreadMemorySource_BaseRowBlockAllocate(Source_141e23540* source, Row_141e23540& row, int& alignment, bool reuse);
bool bhkThreadMemorySource_TryUseBlockForAllocation(Source_141e23540* source, Block_141e23540* block, uint64_t size, int flags);
void* bhkThreadMemorySource_BaseNonRowBlockAllocate(Source_141e23540* source, uint64_t size, int& alignment);

void* bhkThreadMemorySource_BaseBlockAllocate(Source_141e23540* source, uint64_t size, int& alignment)
{
    int rowCount = (int)((size + 15) >> 4);
    void* result = 0;

    if (rowCount < 41)
    {
        result = bhkThreadMemorySource_BaseRowBlockAllocate(source, source->rows[source->rowIndices[rowCount]], alignment, false);
        if (result != 0)
            return result;

        Block_141e23540* block = 0;
        int i = rowCount;
        do
        {
            block = source->buckets[i++];
            while (block != 0 && (block->flags & 0x2000000000000000ull) != 0)
                block = block->next;
            if (block != 0)
                break;
        } while (i < 41);

        if (block != 0 && bhkThreadMemorySource_TryUseBlockForAllocation(source, block, size, 64))
        {
            block->flags &= 0xbfffffffffffffffull;
            int32_t amount = (int32_t)block->flags;
            alignment = amount;
            source->totalSize += amount;
            result = (uint8_t*)block + 0x20;
        }
        else
        {
            result = bhkThreadMemorySource_BaseRowBlockAllocate(source, source->rows[source->rowIndices[rowCount]], alignment, true);
        }
    }
    else
    {
        int bucketIndex = (int)((size - 1) >> 10);
        if (bucketIndex < 8)
        {
            if ((uint32_t)size == 0x400 || (uint32_t)size == 0x800 || (uint32_t)size == 0x1000 || (uint32_t)size == 0x2000)
                result = bhkThreadMemorySource_BaseRowBlockAllocate(source, source->rows[source->sizeIndices[bucketIndex]], alignment, false);
            else
                result = bhkThreadMemorySource_BaseNonRowBlockAllocate(source, size, alignment);
        }
    }

    if (result == 0)
        result = bhkThreadMemorySource_BaseNonRowBlockAllocate(source, size, alignment);
    return result;
}
}   // namespace f4m_141e23540

// @f4 0x141e236a0
// bhkThreadMemorySource::BaseAllocate   bhkthreadmemorysource.cpp:1159
namespace f4m_141e236b0 {
struct BSCriticalSection {
    void* CriticalSection;
};

struct HeapBlock;

struct hkMemoryAllocator {
    void* vtable;
};
struct IMemoryHeap {
    void* vtable;
};

struct bhkThreadMemorySource : hkMemoryAllocator, IMemoryHeap {
    BSCriticalSection Lock;
};

extern "C" __declspec(dllimport) void EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* cs);

extern "C" HeapBlock* __fastcall bhkThreadMemorySource_BaseBlockAllocate(bhkThreadMemorySource* thisPtr, unsigned __int64 alignedSize, int* arOutBytes);

struct CriticalSectionGuard {
    BSCriticalSection* section;
    explicit CriticalSectionGuard(BSCriticalSection* p) : section(p) { EnterCriticalSection(&p->CriticalSection); }
};

HeapBlock* __fastcall bhkThreadMemorySource_BaseAllocate(bhkThreadMemorySource* thisPtr, unsigned __int64 ainBytes, int* arOutBytes) {
    CriticalSectionGuard guard(&thisPtr->Lock);
    HeapBlock* result = bhkThreadMemorySource_BaseBlockAllocate(thisPtr, (ainBytes + 15) & 0xFFFFFFFFFFFFFFF0ULL, arOutBytes);
    HeapBlock* v8 = result;
    if (guard.section != nullptr) {
        LeaveCriticalSection(&guard.section->CriticalSection);
        return v8;
    }
    return result;
}
}   // namespace f4m_141e236b0

// @f4 0x141e23710
// bhkThreadMemorySource::BaseNonRowBlockFree   bhkthreadmemorysource.cpp:1407
namespace f4m_141e23720 {
extern "C" void bhkThreadMemorySource_AddFreeBlock(void* self, void* block, int64_t size);
extern "C" void* bhkThreadMemorySource_MergeBlocksAdjacentTo(void* self, void* block);
extern "C" void bhkThreadMemorySource_CleanEndBlocks(void* self);
extern "C" void* imp_VirtualFree;

typedef int (__stdcall *VirtualFreeFn)(void*, size_t, uint32_t);

struct Cls_141e23720 {
    uint8_t unk00[0xc4];
    uint32_t unk_c4;
    uint8_t unk_c8[8];
    uint8_t unk_d0;
};

extern "C" void bhkThreadMemorySource_BaseNonRowBlockFree(Cls_141e23720* self, uint8_t* block)
{
    uint8_t* header = block - 0x20;
    int64_t size = *reinterpret_cast<int32_t*>(header);
    *reinterpret_cast<uint64_t*>(header) |= 0x4000000000000000ULL;
    bhkThreadMemorySource_AddFreeBlock(self, header, size);
    self->unk_c4 -= static_cast<uint32_t>(size);
    if (self->unk_d0 != 0) {
        uint8_t* base = static_cast<uint8_t*>(bhkThreadMemorySource_MergeBlocksAdjacentTo(self, header));
        uint64_t start = *reinterpret_cast<uint64_t*>(base) & 0x1fffffffffffffffULL;
        uint64_t end = reinterpret_cast<uint64_t>(base + 0x4003f) & 0xfffffffffffc0000ULL;
        start += 0x20;
        start += reinterpret_cast<uint64_t>(base);
        start &= 0xfffffffffffc0000ULL;
        if (end < start) {
            uint64_t regionSize = start - end;
            reinterpret_cast<VirtualFreeFn>(imp_VirtualFree)(reinterpret_cast<void*>(end), static_cast<size_t>(regionSize), 0x4000);
            *reinterpret_cast<uint64_t*>(base) |= 0x2000000000000000ULL;
        }
    } else {
        bhkThreadMemorySource_MergeBlocksAdjacentTo(self, header);
    }
    bhkThreadMemorySource_CleanEndBlocks(self);
}
}   // namespace f4m_141e23720

// @f4 0x141e237d0
// bhkThreadMemorySource::BaseRowBlockFree   bhkthreadmemorysource.cpp:1434
namespace f4m_141e237e0 {
class bhkThreadMemorySource;
class bhkThreadMemorySource {
public:
    struct BlockPage;
    struct MegaBlockPage;
    struct Row;
private:
    void BaseRowBlockFree(bhkThreadMemorySource::Row & arRow, void * apPtr);
    void FreeBlockPage(bhkThreadMemorySource::BlockPage *, bhkThreadMemorySource::MegaBlockPage *);
};

// src: PC_PDB_2019 0x141e237e0
void bhkThreadMemorySource::BaseRowBlockFree(bhkThreadMemorySource::Row & arRow, void * apPtr)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&arRow;
    uint8_t * a2 = (uint8_t *)apPtr;
    uint16_t v1;
    uint8_t *v2;
    uint8_t *v3;
    uint8_t *v4;

    v4 = (uint8_t *)(((int64_t)a2 - *(int64_t *)(self + 0x78) & 0xffffffffffe00000U) + *(int64_t *)(self + 0x78));
    v3 = (uint8_t *)(v4 + ((((int64_t)a2 - (int64_t)v4) >> 0xd) + 0xff00) * 0x20);
    *(uint64_t *)a2 = *(uint64_t *)(v3 + 0x10);
    *(short *)(v3 + 0x1a) = *(short *)(v3 + 0x1a) + 1;
    *(uint8_t **)(v3 + 0x10) = a2;
    *(int *)(a1 + 0x10) = *(int *)(a1 + 0x10) + 1;
    *(int *)(a1 + 0x14) = *(int *)(a1 + 0x14) + -1;
    if ((*(uint16_t *)(v3 + 0x1a) == *(uint16_t *)(v3 + 0x18)) && (0 < (int)(*(int *)(a1 + 0x10) - (uint32_t)*(uint16_t *)(v3 + 0x18)))) {
        v2 = *(uint8_t **)(v3 + 8);
        if (v2 == v3) {
            *(uint64_t *)a1 = 0;
            *(uint64_t *)(a1 + 8) = 0;
        }
        else {
            if (v3 == *(uint8_t **)(a1 + 8)) {
                *(uint64_t *)(a1 + 8) = 0;
            }
            if (v3 == *(uint8_t **)a1) {
                *(uint8_t **)a1 = v2;
            }
            *(uint64_t *)v2 = *(uint64_t *)v3;
            *(uint8_t **)(*(int64_t *)v3 + 8) = v2;
        }
        v1 = *(uint16_t *)(v3 + 0x18);
        *(uint64_t *)(v3 + 8) = 0;
        *(uint64_t *)v3 = 0;
        *(int *)(a1 + 0x18) = *(int *)(a1 + 0x18) + -0x2000;
        *(uint32_t *)(a1 + 0x10) = *(int *)(a1 + 0x10) - (uint32_t)v1;
        ((bhkThreadMemorySource *)((uint8_t *)self))->FreeBlockPage((bhkThreadMemorySource::BlockPage *)(v3), (bhkThreadMemorySource::MegaBlockPage *)(v4));
        return;
    }
    if (*(uint16_t *)(v3 + 0x1a) == 1) {
        v2 = *(uint8_t **)(v3 + 8);
        if (v2 == v3) {
            *(uint64_t *)a1 = 0;
            *(uint64_t *)(a1 + 8) = 0;
        }
        else {
            if (v3 == *(uint8_t **)(a1 + 8)) {
                *(uint64_t *)(a1 + 8) = 0;
            }
            if (v3 == *(uint8_t **)a1) {
                *(uint8_t **)a1 = v2;
            }
            *(uint64_t *)v2 = *(uint64_t *)v3;
            *(uint8_t **)(*(int64_t *)v3 + 8) = v2;
        }
        *(uint64_t *)(v3 + 8) = 0;
        *(uint64_t *)v3 = 0;
        if (*(int64_t *)a1 != 0) {
            *(int64_t *)(v3 + 8) = *(int64_t *)a1;
            *(uint64_t *)v3 = **(uint64_t **)a1;
            *(uint8_t **)(**(int64_t **)a1 + 8) = v3;
            **(uint64_t **)a1 = (uint64_t)(v3);
        }
        else {
            *(uint8_t **)v3 = v3;
            *(uint8_t **)(v3 + 8) = v3;
        }
        *(uint8_t **)a1 = v3;
        if (*(int64_t *)(a1 + 8) == 0) {
            *(uint8_t **)(a1 + 8) = v3;
        }
    }
    return;
}
}   // namespace f4m_141e237e0

// @f4 0x141e23910
// bhkThreadMemorySource::BaseBlockFree   bhkthreadmemorysource.cpp:1469
namespace f4m_141e23920 {
struct AllocMgr {
    uint8_t unk00[0x38];
    uint8_t* base38;
    uint16_t* table40;
    uint16_t* table48;
    uint8_t unk50[0x98 - 0x50];
    uint64_t lo98;
    uint64_t hoa0;
};

extern void* bhkThreadMemorySource_BaseNonRowBlockFree(AllocMgr* mgr, uint64_t ptr, uint64_t sz);
extern void* bhkThreadMemorySource_BaseRowBlockFree(AllocMgr* mgr, void* bin, uint64_t ptr);

void* free_block(AllocMgr* mgr, uint64_t ptr, uint64_t sz) {
    if (ptr < mgr->lo98 || ptr >= mgr->hoa0) {
        return bhkThreadMemorySource_BaseNonRowBlockFree(mgr, ptr, sz);
    }
    int32_t idx = (int32_t)((sz + 0xf) >> 4);
    if (idx < 0x29) {
        return bhkThreadMemorySource_BaseRowBlockFree(mgr, mgr->base38 + ((uint64_t)mgr->table40[idx] << 5), ptr);
    }
    return bhkThreadMemorySource_BaseRowBlockFree(mgr, mgr->base38 + ((uint64_t)mgr->table48[(int32_t)((sz - 1) >> 10)] << 5), ptr);
}
}   // namespace f4m_141e23920

// @f4 0x141e23990
// bhkThreadMemorySource::BaseFree   bhkthreadmemorysource.cpp:1495
namespace f4m_141e239a0 {
// src: PC_PDB_2019 (class BSCriticalSection: a Win32 critical section)
class BSCriticalSection {
public:
    void Lock() { EnterCriticalSection(&kCriticalSection); }
    void Unlock() { LeaveCriticalSection(&kCriticalSection); }

    CRITICAL_SECTION kCriticalSection;
};

class IMemoryHeap {
public:
    virtual ~IMemoryHeap();
};

class bhkThreadMemorySource : public hkMemoryAllocator, public IMemoryHeap {
public:
    struct Row { char pad[32]; };
    struct MegaBlockPage;
    struct HeapBlock;
    struct HeapBlockFreeHead;

private:
    void BaseFree(void* apPtr, unsigned __int64 ainBytes);
    void BaseNonRowBlockFree(void* apPtr) throw();
    void BaseRowBlockFree(Row& arRow, void* apPtr) throw();

    static unsigned __int64 GetAlignedSize(unsigned __int64 auiSize) { return (auiSize + 15) & ~(unsigned __int64)15; }
    Row& GetRow(unsigned __int64 auiSize) {
        int iIndex = (int)((auiSize + 15) >> 4);
        unsigned int uiRow;
        if (iIndex < 41)
            uiRow = pSmallRowIndexA[iIndex];
        else
            uiRow = pLargeRowIndexA[(int)((auiSize - 1) >> 10)];
        return pRowA[uiRow];
    }

public:
    BSCriticalSection Lock;
    Row* pRowA;
    unsigned short* pSmallRowIndexA;
    unsigned short* pLargeRowIndexA;
    HeapBlock** pListA;
    HeapBlockFreeHead** pLargeFreeTreeA;
    HeapBlock* pFirstBlock;
    HeapBlock* pLastBlock;
    void* pMemoryRoot;
    char* pAllocBase;
    char* pBlockStart;
    char* pAllocEnd;
    char* pCommitEnd;
    char* pBlockPageCommit;
    char* pAddressSpaceEnd;
    MegaBlockPage* pMegaBlockPageList;
    MegaBlockPage* pCurrMegaBlockPageAlloc;
    int iAddressSpaceSize;
    int iTotalFreeBlockPages;
    unsigned int uiUsedRows;
    int iTotalAllocated;
    int iTotalFreeBlocks;
    int iTotalBlocks;
    bool bAllowDecommits;
};

// src: PC_PDB_2019 0x141e239a0
void bhkThreadMemorySource::BaseFree(void* apPtr, unsigned __int64 ainBytes) {
    BSAutoLock<BSCriticalSection> kLock(Lock);
    unsigned __int64 uiSize = GetAlignedSize(ainBytes);
    if (apPtr >= pBlockPageCommit && apPtr < pAddressSpaceEnd) {
        int iIndex = (int)((uiSize + 15) >> 4);
        if (iIndex < 41)
            BaseRowBlockFree(pRowA[pSmallRowIndexA[iIndex]], apPtr);
        else
            BaseRowBlockFree(pRowA[pLargeRowIndexA[(int)((uiSize - 1) >> 10)]], apPtr);
    } else
        BaseNonRowBlockFree(apPtr);
}
}   // namespace f4m_141e239a0

// @f4 0x141e23af0
// bhkThreadMemorySource::RemoveFreeBlock   bhkthreadmemorysource.cpp:532
namespace f4m_141e23b00 {
struct Block_141e23b00
{
    char pad00[0x10];
    Block_141e23b00* prev;      // 0x10
    Block_141e23b00* next;      // 0x18
};

void HeapBlockFreeHead_TreeRemove(Block_141e23b00* block);

class Pool_141e23b00
{
public:
    void bhkThreadMemorySource_RemoveFreeBlock(Block_141e23b00* block, int size);

    char pad00[0x50];
    Block_141e23b00** buckets;  // 0x50
    char pad58[0xc8 - 0x58];
    int count;                  // 0xc8
};

void Pool_141e23b00::bhkThreadMemorySource_RemoveFreeBlock(Block_141e23b00* block, int size)
{
    int bucket = (int)((uint64_t)((int64_t)size + 15) >> 4);
    if (bucket < 41)
    {
        Block_141e23b00** head = &buckets[bucket];
        if (*head == block)
            *head = block->next;
        Block_141e23b00* prev = block->prev;
        Block_141e23b00* next = block->next;
        if (prev)
            prev->next = next;
        if (next)
            next->prev = prev;
        block->prev = 0;
        block->next = 0;
    }
    else
    {
        HeapBlockFreeHead_TreeRemove(block);
    }
    --count;
}
}   // namespace f4m_141e23b00

// @f4 0x141e23b70
// bhkThreadMemorySource::MergeBlocksAdjacentTo   bhkthreadmemorysource.cpp:680
namespace f4m_141e23b80 {
static const uint64_t kBlockSizeMask = 0x1FFFFFFFFFFFFFFFull;
static const uint64_t kBlockSizeFlag = 0x2000000000000000ull;
static const uint64_t kBlockFlagBits = 0xE000000000000000ull;
static const int kSmallBinCount = 0x29;

struct HeapBlock
{
    uint64_t header;          // size in the low 61 bits, flags above
    HeapBlock* previous;      // block immediately before this one in memory
    HeapBlock* freePrevious;  // links within a free bin
    HeapBlock* freeNext;

    int GetSize() const { return (int)header; }
    bool IsFree() const { return ((header >> 62) & 1) != 0; }
    HeapBlock* GetNext() { return (HeapBlock*)((char*)this + (header & kBlockSizeMask) + sizeof(HeapBlock)); }
};

void HeapBlockFreeHead_TreeRemove(HeapBlock* block);

struct BlockHeap
{
    char field_00[0x50];
    HeapBlock** smallBins;
    char field_58[0x10];
    HeapBlock* lastBlock;
    char field_70[0x18];
    HeapBlock* endOfLastBlock;
    char field_90[0x38];
    int freeBlockCount;
    int blockCount;

    void RemoveFreeBlock(HeapBlock* block, int size)
    {
        int bin = (int)(((size_t)size + 15) >> 4);
        if (bin < kSmallBinCount)
        {
            HeapBlock** slot = &smallBins[bin];
            if (*slot == block)
                *slot = block->freeNext;
            HeapBlock* before = block->freePrevious;
            HeapBlock* after = block->freeNext;
            if (before)
                before->freeNext = after;
            if (after)
                after->freePrevious = before;
            block->freePrevious = 0;
            block->freeNext = 0;
        }
        else
        {
            HeapBlockFreeHead_TreeRemove(block);
        }
        --freeBlockCount;
    }
};

void bhkThreadMemorySource_RemoveFreeBlock(BlockHeap* heap, HeapBlock* block, size_t size);
void bhkThreadMemorySource_AddFreeBlock(BlockHeap* heap, HeapBlock* block, size_t size);

HeapBlock* bhkThreadMemorySource_MergeBlocksAdjacentTo(BlockHeap* heap, HeapBlock* block)
{
    uint64_t header = block->header;
    HeapBlock* merged = block;
    HeapBlock* previous = block->previous;
    HeapBlock* next = block->GetNext();
    HeapBlock* lastBlock = heap->lastBlock;
    int originalSize = block->GetSize();
    uint64_t sizeFlag = header & kBlockSizeFlag;
    int size = originalSize;

    if (previous && previous->IsFree())
    {
        bhkThreadMemorySource_RemoveFreeBlock(heap, block, originalSize);
        do
        {
            heap->RemoveFreeBlock(previous, previous->GetSize());
            --heap->blockCount;
            size += ((previous->GetSize() + 15) & ~15) + (int)sizeof(HeapBlock);
            sizeFlag |= previous->header & kBlockSizeFlag;
            if (merged == lastBlock)
                lastBlock = previous;
            else
                next->previous = previous;
            merged = previous;
            previous = previous->previous;
        } while (previous && previous->IsFree());
    }

    HeapBlock* following = next;
    if (following <= lastBlock && following->IsFree())
    {
        if (merged == block)
            bhkThreadMemorySource_RemoveFreeBlock(heap, merged, originalSize);
        do
        {
            next = following->GetNext();
            heap->RemoveFreeBlock(following, following->GetSize());
            --heap->blockCount;
            size += ((following->GetSize() + 15) & ~15) + (int)sizeof(HeapBlock);
            sizeFlag |= following->header & kBlockSizeFlag;
            if (following == lastBlock)
                lastBlock = merged;
            else
                next->previous = merged;
            following = next;
        } while (following <= lastBlock && following->IsFree());
    }

    if (size > originalSize)
    {
        merged->header &= kBlockFlagBits;
        merged->header |= (sizeFlag & kBlockSizeFlag) | size;
        bhkThreadMemorySource_AddFreeBlock(heap, merged, size);
        heap->lastBlock = lastBlock;
        heap->endOfLastBlock = lastBlock->GetNext();
    }
    return merged;
}
}   // namespace f4m_141e23b80

// @f4 0x141e23e20
// bhkThreadMemorySource::MergeBlocksAdjacentToUpwards   bhkthreadmemorysource.cpp:636
namespace f4m_141e23e30 {
class HeapBlock  // src: PC_PDB_2019 0x141e23e30
{
public:
    unsigned __int64 uiMemSize;
    HeapBlock* pPrevious;
    union
    {
        HeapBlock* pPrevFree;
        unsigned __int64 uiUsedBits;
    } FreeOrUsed;
    HeapBlock* pNextFree;
};

class HeapBlockFreeHead : public HeapBlock  // src: PC_PDB_2019 0x141e23e30
{
public:
    unsigned __int64 uiParentPtrAndBlackBit;
    HeapBlockFreeHead* pLeftChild;
    HeapBlockFreeHead* pRightChild;
    HeapBlockFreeHead** ppRoot;

    static void TreeRemove(HeapBlock* pBlock);
};

class bhkThreadMemorySource  // src: PC_PDB_2019 0x141e23e30
{
    char pad0[0x50];
    HeapBlock** pListA;
    char pad1[0x10];
    HeapBlock* pLastBlock;
    char pad2[0x58];
    int iTotalFreeBlocks;
    int iTotalBlocks;

    void MergeBlocksAdjacentToUpwards(HeapBlock* apBlock);
    void AddFreeBlock(HeapBlock* apBlock, unsigned __int64 uiMemSize);
    void RemoveFreeBlock(HeapBlock* apBlock, unsigned __int64 uiMemSize);
};

// bhkThreadMemorySource::MergeBlocksAdjacentToUpwards  // src: PC_PDB_2019 0x141e23e30
void bhkThreadMemorySource::MergeBlocksAdjacentToUpwards(HeapBlock* apBlock)
{
    int iMemSize;
    unsigned __int64 uiFlags;
    const HeapBlock* pConstBlock = apBlock;
    HeapBlock* pLastBlock = this->pLastBlock;
    HeapBlock* pBlock = (HeapBlock*)((char*)&((HeapBlockFreeHead*)apBlock)->uiParentPtrAndBlackBit
                                     + (pConstBlock->uiMemSize & 0x1FFFFFFFFFFFFFFFULL));
    if (pBlock > pLastBlock)
        return;
    if (((unsigned char)(pBlock->uiMemSize >> 62) & 1) == 0)
        return;

    iMemSize = (int)pConstBlock->uiMemSize;
    uiFlags = pConstBlock->uiMemSize & 0x2000000000000000ULL;
    unsigned __int64 uiSizeArg = (unsigned __int64)iMemSize;
    this->RemoveFreeBlock(apBlock, uiSizeArg);

    for (;;)
    {
        HeapBlock* pNextBlock = (HeapBlock*)((char*)pBlock
                                             + ((pBlock->uiMemSize & 0x1FFFFFFFFFFFFFFFULL) + 0x20));
        unsigned __int64 uiRow = ((unsigned __int64)((int)pBlock->uiMemSize + 15LL)) >> 4;
        if ((int)uiRow < 41)
        {
            HeapBlock** pSlot = &this->pListA[(int)uiRow];
            if (*pSlot == pBlock)
                *pSlot = pBlock->pNextFree;
            HeapBlock* pPrevFree = pBlock->FreeOrUsed.pPrevFree;
            HeapBlock* pNextFree = pBlock->pNextFree;
            if (pPrevFree != nullptr)
                pPrevFree->pNextFree = pNextFree;
            if (pNextFree != nullptr)
                pNextFree->FreeOrUsed.pPrevFree = pPrevFree;
            pBlock->FreeOrUsed.pPrevFree = nullptr;
            pBlock->pNextFree = nullptr;
        }
        else
        {
            HeapBlockFreeHead::TreeRemove(pBlock);
        }
        --this->iTotalFreeBlocks;
        --this->iTotalBlocks;
        iMemSize += (((unsigned int)pBlock->uiMemSize + 15u) & 0xFFFFFFF0u) + 32u;
        uiFlags |= pBlock->uiMemSize & 0x2000000000000000ULL;
        if (pBlock == pLastBlock)
            pLastBlock = apBlock;
        else
            pNextBlock->pPrevious = apBlock;
        pBlock = pNextBlock;
        if (pBlock > pLastBlock)
            break;
        if (((unsigned char)(pBlock->uiMemSize >> 62) & 1) == 0)
            break;
    }

    apBlock->uiMemSize &= 0xE000000000000000ULL;
    apBlock->uiMemSize |= (unsigned __int64)iMemSize | (uiFlags & 0x2000000000000000ULL);
    this->AddFreeBlock(apBlock, (unsigned __int64)iMemSize);
    this->pLastBlock = pLastBlock;
}
}   // namespace f4m_141e23e30

// @f4 0x141e23fb0
// bhkThreadMemorySource::CleanEndBlocks   bhkthreadmemorysource.cpp:551
namespace f4m_141e23fc0 {
// src: PC_PDB_2019 0x141e23fc0 — bhkThreadMemorySource::CleanEndBlocks
typedef int BOOL;
typedef unsigned long DWORD;
typedef size_t SIZE_T;
typedef void* LPVOID;
extern "C" __declspec(dllimport) BOOL VirtualFree(LPVOID lpAddress, SIZE_T dwSize, DWORD dwFreeType);

class HeapBlock;

// src: shared symbol map 0x141b1f780 (HeapBlockFreeHead::TreeRemove)
void HeapBlockFreeHead_TreeRemove(HeapBlock* block);

class HeapBlock {
public:
    union {
        int32_t size;
        uint64_t flags;
    };
    HeapBlock* pNextEnd;
    HeapBlock* pPrev;
    HeapBlock* pNext;
};

struct BhkAllocatorBase { void* vftable; };
struct BhkHeapBase { void* vftable; };

// src: PC_PDB_2019 0x141e23fc0
class bhkThreadMemorySource : public BhkAllocatorBase, public BhkHeapBase {
public:
private:
    void CleanEndBlocks();
    unsigned char pad0[0x40];
    HeapBlock** pListA;
    void* pLargeFreeTreeA;
    HeapBlock* pFirstBlock;
    HeapBlock* pLastBlock;
    unsigned char pad1[0x18];
    char* pAllocEnd;
    char* pCommitEnd;
    char* pAllocBase;
    unsigned char pad2[0x28];
    int iTotalFreeBlocks;
    int iTotalBlocks;
    bool bAllowDecommits;
};

void bhkThreadMemorySource::CleanEndBlocks()
{
    HeapBlock* block = pLastBlock;
    char* allocEnd = pAllocEnd;

    while (block) {
        if ((int)((block->flags >> 62) & 1) == 0)
            break;

        const int index = (int)(((uint64_t)block->size + 15) >> 4);
        if (index < 41) {
            if (pListA[index] == block)
                pListA[index] = block->pNext;
            HeapBlock* prev = block->pPrev;
            HeapBlock* next = block->pNext;
            if (prev)
                prev->pNext = next;
            if (next)
                next->pPrev = prev;
            block->pPrev = 0;
            block->pNext = 0;
        } else {
            HeapBlockFreeHead_TreeRemove(block);
        }

        --iTotalFreeBlocks;
        --iTotalBlocks;
        allocEnd = (char*)block;
        block = block->pNextEnd;
    }

    if (!block)
        pFirstBlock = 0;

    if (bAllowDecommits) {
        char* limit = (pCommitEnd <= pAllocBase) ? pCommitEnd : pAllocBase;
        int amount = ((int)limit - (int)allocEnd) & 0xFFFC0000;
        if (amount) {
            limit -= amount;
            VirtualFree(limit, amount, 0x4000);
            pCommitEnd = limit;
        }
    }

    pLastBlock = block;
    pAllocEnd = allocEnd;
}
}   // namespace f4m_141e23fc0

// @f4 0x141e240d0
// bhkThreadMemorySource::DecommitPages   bhkthreadmemorysource.cpp:593
namespace f4m_141e240e0 {
extern "C" {
__declspec(dllimport) int VirtualFree(void* lpAddress, size_t dwSize, unsigned long dwFreeType);
}

// DecommitRegionTail: releases the decommitable tail of a growable region and
// marks the region released.  src: reasoned name from VirtualFree(MEM_DECOMMIT)
// and the packed release bit in the region's state word.
void DecommitRegionTail(int /* managerState */, uint64_t* state) {
    uint64_t used = *state & 0x1fffffffffffffffULL;
    uintptr_t start = ((uintptr_t)state + 0x4003fULL) & ~0x3ffffULL;
    uintptr_t end = ((uintptr_t)state + 0x20ULL + used) & ~0x3ffffULL;
    if (start < end) {
        VirtualFree((void*)start, end - start, 0x4000UL);
        *state |= 0x2000000000000000ULL;
    }
}
}   // namespace f4m_141e240e0

// @f4 0x141e24140
// bhkThreadMemorySource::TryCommitPages   bhkthreadmemorysource.cpp:615
namespace f4m_141e24150 {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* address, size_t size, uint32_t type, uint32_t protect);

extern BSFixedString AllocNameC_f;     // AllocNameC

class HeapBlock
{
public:
    uint64_t uiMemSize;
    bool IsUncommitted() const { return (uiMemSize >> 61) & 1; }
    HeapBlock* pPrevious;
    uint64_t FreeOrUsed;
    HeapBlock* pNextFree;
};

class bhkThreadMemorySource
{
public:
    bool TryCommitPages(HeapBlock* apBlock);
};

// src: PC_PDB_2019 0x141e24150
bool bhkThreadMemorySource::TryCommitPages(HeapBlock* apBlock)
{
    bool bResult = true;
    if (apBlock->IsUncommitted())
    {
        uint64_t start = (uint64_t)apBlock & ~0x3ffffull;
        uint64_t end = ((uint64_t)apBlock + 0x4001f + (apBlock->uiMemSize & 0x1fffffffffffffffull)) & ~0x3ffffull;
        AllocNameC_f.QString();
        if (VirtualAlloc((void*)start, end - start, 0x1000, 4))
            apBlock->uiMemSize &= 0xdfffffffffffffffull;
        else
            bResult = false;
    }
    return bResult;
}
}   // namespace f4m_141e24150

// @f4 0x141e24220
// bhkThreadMemorySource::AllocBlockPage   bhkthreadmemorysource.cpp:1174
namespace f4m_141e24230 {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* address, size_t size, unsigned long allocationType,
                                                          unsigned long protect);

// Page allocator that commits 2 MB blocks downwards from the top of a reserved range. Each block holds 255
// pages of 8 KB, one 32-byte descriptor per page and a header; blocks with free pages sit on a circular list.

struct PageDescriptor
{
    void* owner;              // 0x00
    PageDescriptor* next;     // 0x08 next free descriptor
    uint64_t data10;          // 0x10
    uint64_t data18;          // 0x18
};

struct Page
{
    char bytes[0x2000];
};

struct PageBlock
{
    Page pages[255];                    // 0x000000
    PageDescriptor descriptors[255];    // 0x1fe000
    PageBlock* prev;                    // 0x1fffe0
    PageBlock* next;                    // 0x1fffe8
    PageDescriptor* freeDescriptors;    // 0x1ffff0
    uint16_t freePages;                 // 0x1ffff8
    uint16_t usedPages;                 // 0x1ffffa
    bool locked;                        // 0x1ffffc
};

struct LockStats;
extern LockStats AllocNameC_f;
void BSFixedString_QString(LockStats* stats);

struct PageAllocator
{
    char base00[0x90];
    PageBlock* bottom;          // 0x90 lowest address of the reserved range
    PageBlock* top;             // 0x98 lowest committed block
    uint64_t reservedSize;      // 0xa0
    PageBlock* blocks;          // 0xa8 blocks with free pages, fullest first
    PageBlock* current;         // 0xb0
    uint32_t blockCount;        // 0xb8
    uint32_t freePages;         // 0xbc
    uint32_t reservedPages;     // 0xc0
    uint32_t committedBytes;    // 0xc4

    PageDescriptor* bhkThreadMemorySource_AllocBlockPage(void** page, bool grow);
};

PageDescriptor* PageAllocator::bhkThreadMemorySource_AllocBlockPage(void** page, bool grow)
{
    PageDescriptor* result = 0;
    PageBlock* block = 0;
    if (freePages != 0) {
        block = current;
        if (!block) {
            PageBlock* head = blocks;
            block = head;
            for (PageBlock* candidate = head->next; candidate != head; candidate = candidate->next) {
                const uint16_t count = candidate->freePages;
                if (count == 0)
                    break;
                const uint16_t best = block->freePages;
                if (count < best || (count == best && candidate > block))
                    block = candidate;
            }
        }
    } else if (grow) {
        PageBlock* const newBlock = top - 1;
        if (newBlock >= bottom) {
            BSFixedString_QString(&AllocNameC_f);
            if (VirtualAlloc(newBlock, sizeof(PageBlock), 0x1000, 4)) {
                block = newBlock;
                top = block;
                if (blocks) {
                    block->next = blocks;
                    block->prev = blocks->prev;
                    blocks->prev->next = block;
                    blocks->prev = block;
                } else {
                    block->prev = block;
                    block->next = block;
                }
                blocks = block;
                block->freeDescriptors = 0;
                block->usedPages = 0;
                block->freePages = 255;
                block->locked = false;
                committedBytes += sizeof(PageBlock);
                freePages += 255;
            }
        }
    }

    if (block) {
        PageDescriptor* descriptor = block->freeDescriptors;
        if (descriptor) {
            const ptrdiff_t offset = reinterpret_cast<char*>(descriptor) - reinterpret_cast<char*>(block) - 0x1fe000;
            *page = reinterpret_cast<char*>(block) + ((offset << 8) & ~static_cast<ptrdiff_t>(0x1fff));
            block->freeDescriptors = descriptor->next;
        } else {
            *page = reinterpret_cast<char*>(block) + block->usedPages * static_cast<int>(sizeof(Page));
            descriptor = &block->descriptors[block->usedPages];
            ++block->usedPages;
        }

        if (--block->freePages != 0) {
            --freePages;
            current = block;
        } else if (blocks) {
            PageBlock* next = block->next;
            if (next == block) {
                --freePages;
                current = 0;
            } else {
                if (block == current)
                    current = 0;
                if (block == blocks)
                    blocks = next;
                next->prev = block->prev;
                block->prev->next = next;
                block->next = blocks;
                block->prev = blocks->prev;
                blocks->prev->next = block;
                blocks->prev = block;
                --freePages;
            }
        } else {
            block->next = block;
            block->prev = block;
            --freePages;
            blocks = block;
        }
        result = descriptor;
    }
    return result;
}
}   // namespace f4m_141e24230

// @f4 0x141e24540
// bhkThreadMemorySource::FreeBlockPage   bhkthreadmemorysource.cpp:1320
namespace f4m_141e24550 {
struct PageFreeBlock {
    void* unk00;
    PageFreeBlock* next;
};

// A 2 MB page of equal blocks; its bookkeeping sits at the end of the page.
struct BlockPage {
    char blocks[0x1fffe0];
    BlockPage* prev;
    BlockPage* next;
    PageFreeBlock* freeList;
    unsigned short freeCount;
};

struct BlockPageAllocator {
    char pad00[0x98];
    BlockPage* decommitPage;
    char pad0a0[0x8];
    BlockPage* currentPage;
    BlockPage* firstFreePage;
    char pad0b8[0x4];
    int freeBlocks;
    char pad0c0[0x4];
    unsigned int committedBytes;
    char pad0c8[0x8];
    bool decommitEmptyPages;
};

// src: reasoned name (returns a block to its 2 MB page: free-list push, re-links a page that was full, decommits an emptied page)
void BlockPageAllocator_FreeBlock(BlockPageAllocator* allocator, PageFreeBlock* block, BlockPage* page)
{
    block->next = page->freeList;
    ++page->freeCount;
    page->freeList = block;
    ++allocator->freeBlocks;
    if (page->freeCount == 1) {
        BlockPage* next = page->next;
        if (next != page && page != allocator->currentPage) {
            next->prev = page->prev;
            page->prev->next = next;
            page->next = allocator->currentPage;
            page->prev = allocator->currentPage->prev;
            allocator->currentPage->prev->next = page;
            allocator->currentPage->prev = page;
            allocator->currentPage = page;
        }
        if (allocator->firstFreePage == 0) {
            allocator->firstFreePage = page;
        }
    } else if (page->freeCount == 0xff && allocator->decommitEmptyPages) {
        BlockPage* next = page->next;
        if (next != page && allocator->freeBlocks - 0xff > 0 && page == allocator->decommitPage) {
            if (page == allocator->firstFreePage) {
                allocator->firstFreePage = 0;
            }
            if (page == allocator->currentPage) {
                allocator->currentPage = next;
            }
            next->prev = page->prev;
            page->prev->next = next;
            allocator->decommitPage = (BlockPage*)((char*)allocator->decommitPage + 0x200000);
            VirtualFree(page, 0x200000, MEM_DECOMMIT);
            allocator->freeBlocks -= 0xff;
            allocator->committedBytes -= 0x200000;
        }
    }
}
}   // namespace f4m_141e24550

// @f4 0x141e246e0
// bhkThreadMemorySource::ClearFullPages   bhkthreadmemorysource.cpp:1695
namespace f4m_141e246f0 {
struct BlockPage;

struct PageFreeBlock
{
    PageFreeBlock* prev;        // 0x00
    PageFreeBlock* next;        // 0x08
    char pad10[8];
    uint16_t blockCount;        // 0x18
    uint16_t freeCount;         // 0x1a
};

struct PageList_141e246f0
{
    PageFreeBlock* head;        // 0x00
    PageFreeBlock* tail;        // 0x08
    uint32_t blockTotal;        // 0x10
    uint32_t pad14;
    uint32_t byteTotal;         // 0x18
};

struct BlockPageAllocator
{
    char pad00[0x78];
    char* base;                 // 0x78
};

void BlockPageAllocator_FreeBlock(BlockPageAllocator* a, PageFreeBlock* block, BlockPage* page);

void bhkThreadMemorySource_ClearFullPages(BlockPageAllocator* alloc, PageList_141e246f0* list)
{
    PageFreeBlock* first = list->head;
    if (!first)
        return;
    PageFreeBlock* cur = first;
    do {
        if (cur->freeCount == cur->blockCount) {
            PageFreeBlock* page = cur;
            PageFreeBlock* prev = page->prev;
            if (cur == prev) {
                cur = 0;
            } else {
                if (cur == first)
                    first = prev;
                cur = cur->next;
            }
            PageFreeBlock* next = page->next;
            if (next == page) {
                list->head = 0;
                list->tail = 0;
            } else {
                if (page == list->tail)
                    list->tail = 0;
                if (page == list->head)
                    list->head = next;
                next->prev = page->prev;
                page->prev->next = next;
            }
            uint32_t count = page->blockCount;
            page->next = 0;
            page->prev = 0;
            list->byteTotal -= 0x2000;
            list->blockTotal -= count;
            BlockPageAllocator_FreeBlock(alloc, page,
                (BlockPage*)((((char*)page - alloc->base) & 0xffffffffffe00000ULL) + (uintptr_t)alloc->base));
        } else {
            cur = cur->next;
        }
    } while (cur && cur != first);
}
}   // namespace f4m_141e246f0

// @f4 0x141e247d0
// `anonymous namespace'::bhkThreadMemorySourceRunPMP   bhkthreadmemorysource.cpp:79
namespace f4m_141e247e0 {
struct Local20;

struct Local20
{
	unsigned char u0;
	char pad01[0x7];
};

extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_ProcessMemoryProblem(void*, unsigned __int64, unsigned int, void*, unsigned __int64);

void bhkThreadMemorySourceRunPMP_f(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	Local20 kLocal20;
	kLocal20.u0 = 0;
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
	}
	MemoryManager_ProcessMemoryProblem(DAT_1438cc980, auiArg0, (unsigned int)auiArg1, &kLocal20, auiArg2);
}
}   // namespace f4m_141e247e0

// @f4 0x141e24840
// `anonymous namespace'::IsLargeRowBlockSize   bhkthreadmemorysource.cpp:98
namespace f4m_141e24850 {
// True for 1024, 2048, 4096 and 8192.  src: reasoned name
// What the sizes are used for is not known yet.
bool IsSize1KTo8K(int size)
{
    switch (size) {
    case 0x400:
    case 0x800:
    case 0x1000:
    case 0x2000:
        return true;
    default:
        return false;
    }
}
}   // namespace f4m_141e24850

// @f4 0x141e24870
// MemoryManager::AutoEnableFailedAlloc::AutoEnableFailedAlloc   memorymanager.h:405
namespace f4m_141e24880 {
struct Bool_141e24880 {
    char value;
    Bool_141e24880(bool b) : value(b) {}
};

bool MemoryManager_EnableFailedAlloc(bool flag);

// Returns MemoryManager_EnableFailedAlloc's answer for `true` as a one-byte boolean returned by value.
Bool_141e24880 MemoryManager_AutoEnableFailedAlloc_ctor()
{
    return Bool_141e24880(MemoryManager_EnableFailedAlloc(true));
}
}   // namespace f4m_141e24880

// @f4 0x141e248b0
// bhkThreadMemorySource::`scalar deleting destructor'
namespace f4m_141e248c0 {
void bhkThreadMemorySource_dtor(void* apThis);

void* bhkThreadMemorySource_scalar_deleting_destructor(void* apThis)
{
	bhkThreadMemorySource_dtor(apThis);
	return apThis;
}
}   // namespace f4m_141e248c0

// @f4 0x142b14dc0
// `anonymous namespace'::`dynamic initializer for 'AllocNameC''   bhkthreadmemorysource.cpp:56
namespace f4m_142b14dd0 {
class BSFixedString;

extern BSFixedString AllocNameC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_AllocNameC();
extern int atexit_f(void (*cleanup)());

void init_AllocNameC()
{
    BSFixedString_ctor(&AllocNameC_f, "bhkThreadMemorySource");
    atexit_f(destroy_AllocNameC);
}
}   // namespace f4m_142b14dd0

// @f4 0x142c00a90
// `anonymous namespace'::`dynamic atexit destructor for 'AllocNameC''
namespace f4m_142c00aa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AllocNameC_f;
void BSFixedString_dtor(void *object);

void destroy_AllocNameC() { BSFixedString_dtor(&AllocNameC_f); }
}   // namespace f4m_142c00aa0
