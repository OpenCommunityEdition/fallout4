#include "f4_common.h"
#include <windows.h>
#include <stdint.h>

// @f4 0x14211fff0
// Scaleform::MemoryHeapPT::MemoryHeapPT   heappt_memoryheap.cpp:168
namespace f4m_142120000 {
struct Object
{
	void** pVtable;
	char pad08[0xc0];
	unsigned __int64 uc8;
	unsigned __int64 ud0;
};
extern void* DAT_142eb9a40[];
void Scaleform_MemoryHeap_ctor(Object* apThis);

Object* Scaleform_MemoryHeapPT_ctor(Object* apThis)
{
	Scaleform_MemoryHeap_ctor(apThis);
	apThis->pVtable = DAT_142eb9a40;
	apThis->uc8 = 0;
	apThis->ud0 = 0;
	return apThis;
}
}   // namespace f4m_142120000

// @f4 0x142120050
// Scaleform::HeapPT::HeapRoot::`scalar deleting destructor'
namespace f4m_142120060 {
void HeapPT_HeapRoot_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* HeapPT_HeapRoot_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HeapPT_HeapRoot_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142120060

// @f4 0x142120080
// Scaleform::MemoryHeapPT::`scalar deleting destructor'
namespace f4m_142120090 {
extern "C" {
    extern char DAT_142eae230[];
    void Scaleform_Lock_dtor(void* base);
    void op_delete(void* block);
}

struct TargetObject {
    void* vptr;             // offset 0
    char pad[0x90];         // offsets 8..0x97
    char subobject;         // offset 0x98
};

extern "C" void* Scaleform_MemoryHeapPT_scalar_deleting_destructor(TargetObject* self, int flags) {
    self->vptr = DAT_142eae230;
    Scaleform_Lock_dtor(&self->subobject);
    if (flags & 1)
        op_delete(self);
    return self;
}
}   // namespace f4m_142120090

// @f4 0x1421200d0
// Scaleform::MemoryHeapPT::AddRef   heappt_memoryheap.cpp:293
namespace f4m_1421200e0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);
extern "C" void* Scaleform_HeapPT_GlobalRoot;

extern "C" void Scaleform_MemoryHeapPT_AddRef(void* self)
{
    void* global = Scaleform_HeapPT_GlobalRoot;
    EnterCriticalSection(reinterpret_cast<uint8_t*>(global) + 0x888);
    ++*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x20);
    LeaveCriticalSection(reinterpret_cast<uint8_t*>(global) + 0x888);
}
}   // namespace f4m_1421200e0

// @f4 0x142120220
// Scaleform::MemoryHeapPT::AllocAutoHeap   heappt_memoryheap.cpp:773
namespace f4m_142120230 {
// A bucket of the engine's hierarchical global-object table: each bucket holds
// two pointer slots, one of which is selected at every level of the lookup.
struct TableBucket {
    void* slots[2];
};

struct TableManager;

// The leaf produced by the final index; its 0x28 field owns the manager.
struct TableEntry {
    char pad[0x28];
    TableManager* manager;
};

// The manager carries a Windows critical section and a lock-required flag.
struct TableManager {
    char pad0[0x98];
    void* lockStorage;
    char pad1[0x20];
    bool useLock;
    char pad2[7];
    void* helperTarget;
};

extern "C" TableBucket* Scaleform_HeapPT_GlobalPageTable;
extern "C" void* HeapPT_AllocEngine_Alloc(void* target, void* arg3, void* arg4);
extern "C" void __declspec(dllimport) EnterCriticalSection(void* lock);
extern "C" void __declspec(dllimport) LeaveCriticalSection(void* lock);

// A scoped lock over the manager's critical section.
struct LockGuard {
    void* lock;
    LockGuard(void* value) : lock(value) { EnterCriticalSection(lock); }
    ~LockGuard() { LeaveCriticalSection(lock); }
};

// src: reasoned name -- resolve a global object from the packed table key and
// dispatch into its helper, taking the object's critical section when needed.
void* LookupAndDispatchGlobal(void* /*context*/, uint64_t key, void* arg3, void* arg4)
{
    TableBucket* level0 = (TableBucket*)Scaleform_HeapPT_GlobalPageTable[(key >> 52) & 0xfff].slots[1];
    TableBucket* level1 = (TableBucket*)level0[(key >> 40) & 0xfff].slots[0];
    TableBucket* level2 = (TableBucket*)level1[(key >> 28) & 0xfff].slots[0];
    void** leaf = (void**)(level2[(key >> 20) & 0xff].slots[0]);
    TableEntry* entry = (TableEntry*)leaf[(key >> 12) & 0xff];
    TableManager* manager = entry->manager;

    if (manager->useLock) {
        LockGuard guard(&manager->lockStorage);
        return HeapPT_AllocEngine_Alloc(manager->helperTarget, arg3, arg4);
    }
    return HeapPT_AllocEngine_Alloc(manager->helperTarget, arg3, arg4);
}
}   // namespace f4m_142120230

// @f4 0x1421203f0
// Scaleform::MemoryHeapPT::AllocSysDirect   heappt_memoryheap.cpp:852
namespace f4m_142120400 {
extern void* Scaleform_HeapPT_GlobalRoot;
void HeapPT_HeapRoot_AllocSysDirect(void*);

void Scaleform_MemoryHeapPT_AllocSysDirect()
{
    HeapPT_HeapRoot_AllocSysDirect(Scaleform_HeapPT_GlobalRoot);
}
}   // namespace f4m_142120400

// @f4 0x142120400
// Scaleform::MemoryHeapPT::ArenaIsEmpty   heappt_memoryheap.cpp:189
namespace f4m_142120410 {
extern void* Scaleform_HeapPT_GlobalRoot;
void HeapPT_HeapRoot_ArenaIsEmpty(void*);

void Scaleform_MemoryHeapPT_ArenaIsEmpty()
{
    HeapPT_HeapRoot_ArenaIsEmpty(Scaleform_HeapPT_GlobalRoot);
}
}   // namespace f4m_142120410

// @f4 0x142120410
// Scaleform::HeapPT::AllocBitSet2::CheckIntegrity   heappt_allocbitset2.h:81
namespace f4m_142120420 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	Member10_Object k10;
};

void HeapPT_FreeBin_CheckIntegrity(void*, unsigned __int64);

void HeapPT_AllocBitSet2_CheckIntegrity(Object* apThis)
{
	HeapPT_FreeBin_CheckIntegrity(&apThis->k10, apThis->u0);
}
}   // namespace f4m_142120420

// @f4 0x142120420
// Scaleform::HeapPT::AllocEngine::CheckIntegrity   heappt_allocengine.h:107
namespace f4m_142120430 {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x38 and an item pointer at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x28];
    Item* item;
    char unknown030[0x8];
    Member member;

    void HeapPT_AllocEngine_CheckIntegrity();
};

void HeapPT_FreeBin_CheckIntegrity(Member* member, Item* item);

// Hands the item to the member.
void Owner::HeapPT_AllocEngine_CheckIntegrity()
{
    HeapPT_FreeBin_CheckIntegrity(&member, item);
}
}   // namespace f4m_142120430

// @f4 0x142120430
// Scaleform::MemoryHeap::CleanUpPT   heappt_memoryheap.cpp:86
namespace f4m_142120440 {
extern void* Scaleform_HeapPT_GlobalPageTable;
extern void* Scaleform_HeapPT_GlobalRoot;
void HeapPT_HeapRoot_dtor(void*);
void HeapPT_HeapRoot_DestroyAllArenas(void*);

void Scaleform_MemoryHeap_CleanUpPT()
{
    if (Scaleform_HeapPT_GlobalPageTable != 0)
    {
        if (Scaleform_HeapPT_GlobalRoot != 0)
        {
            HeapPT_HeapRoot_DestroyAllArenas(Scaleform_HeapPT_GlobalRoot);
            Scaleform_HeapPT_GlobalPageTable = 0;
            HeapPT_HeapRoot_dtor(Scaleform_HeapPT_GlobalRoot);
            Scaleform_HeapPT_GlobalRoot = 0;
        }
    }
}
}   // namespace f4m_142120440

// @f4 0x142120480
// Scaleform::MemoryHeapPT::CreateArena   heappt_memoryheap.cpp:177
namespace f4m_142120490 {
extern void* Scaleform_HeapPT_GlobalRoot;
void HeapPT_HeapRoot_CreateArena(void*);

void Scaleform_MemoryHeapPT_CreateArena()
{
    HeapPT_HeapRoot_CreateArena(Scaleform_HeapPT_GlobalRoot);
}
}   // namespace f4m_142120490

// @f4 0x142120550
// Scaleform::MemoryHeap::CreateRootHeapPT   heappt_memoryheap.cpp:105
namespace f4m_142120560 {
struct GlobalManager_142120560
{
    uint8_t unk00[0x888]; 
    CRITICAL_SECTION criticalSection; 
};

struct Data_142120560
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
};

extern GlobalManager_142120560* Scaleform_HeapPT_GlobalRoot;
extern void* Scaleform_Memory_pGlobalHeap;

void* HeapPT_HeapRoot_CreateHeap(GlobalManager_142120560* manager, const char* name, int mode, Data_142120560* data);

void* Scaleform_MemoryHeap_CreateRootHeapPT(const Data_142120560* source)
{
    if (Scaleform_HeapPT_GlobalRoot != 0)
    {
        CRITICAL_SECTION* criticalSection = &Scaleform_HeapPT_GlobalRoot->criticalSection;
        EnterCriticalSection(criticalSection);
        if (Scaleform_Memory_pGlobalHeap != 0)
        {
            LeaveCriticalSection(criticalSection);
            return 0;
        }
        Data_142120560 data = *source;
        data.unk30 = 1;
        Scaleform_Memory_pGlobalHeap = HeapPT_HeapRoot_CreateHeap(Scaleform_HeapPT_GlobalRoot, "Global", 0, &data);
        LeaveCriticalSection(criticalSection);
        return Scaleform_Memory_pGlobalHeap;
    }
    return 0;
}
}   // namespace f4m_142120560

// @f4 0x142120610
// Scaleform::MemoryHeap::CreateRootHeapPT   heappt_memoryheap.cpp:128
namespace f4m_142120620 {
struct DisplayHeapDescriptor {
  DisplayHeapDescriptor() {
    arena = 0;
    flags = 8;
    minimumAlignment = 16;
    granularity = 0x4000;
    reserve = 0x4000;
    threshold = 0x40000;
    limit = 0;
    heapId = 1;
  }
  uint32_t flags;
  uint64_t minimumAlignment;
  uint64_t granularity;
  uint64_t reserve;
  uint64_t threshold;
  uint64_t limit;
  uint64_t heapId;
  uint64_t arena;
};
extern void *Scaleform_MemoryHeap_CreateRootHeapPT(const DisplayHeapDescriptor *descriptor);

// src: reasoned creation of the global display heap with its default descriptor.
void *CreateDefaultDisplayHeap() {
  DisplayHeapDescriptor descriptor;
  return Scaleform_MemoryHeap_CreateRootHeapPT(&descriptor);
}
}   // namespace f4m_142120620

// @f4 0x142120660
// Scaleform::MemoryHeapPT::DestroyArena   heappt_memoryheap.cpp:183
namespace f4m_142120670 {
extern void* Scaleform_HeapPT_GlobalRoot;
void HeapPT_HeapRoot_DestroyArena(void*);

void Scaleform_MemoryHeapPT_DestroyArena()
{
    HeapPT_HeapRoot_DestroyArena(Scaleform_HeapPT_GlobalRoot);
}
}   // namespace f4m_142120670

// @f4 0x142120760
// Scaleform::MemoryHeapPT::FreeSysDirect   heappt_memoryheap.cpp:856
namespace f4m_142120770 {
extern void* Scaleform_HeapPT_GlobalRoot;
void HeapPT_HeapRoot_FreeSysDirect(void*);

void Scaleform_MemoryHeapPT_FreeSysDirect()
{
    HeapPT_HeapRoot_FreeSysDirect(Scaleform_HeapPT_GlobalRoot);
}
}   // namespace f4m_142120770

// @f4 0x142120770
// Scaleform::MemoryHeapPT::GetAllocHeap   heappt_memoryheap.cpp:798
namespace f4m_142120780 {
extern uint64_t Scaleform_HeapPT_GlobalPageTable;

uint64_t Scaleform_MemoryHeapPT_GetAllocHeap(uint64_t argument1,uint64_t argument2)



{

  return *(uint64_t *)

          (*(int64_t *)

            (*(int64_t *)

              (*(int64_t *)

                (*(int64_t *)

                  (*(int64_t *)(Scaleform_HeapPT_GlobalPageTable + 8 + (argument2 >> 0x34) * 0x10) +

                  (uint64_t)((uint32_t)(argument2 >> 0x28) & 0xfff) * 0x10) +

                (uint64_t)((uint32_t)(argument2 >> 0x1c) & 0xfff) * 0x10) +

              (argument2 >> 0x14 & 0xff) * 0x10) + (argument2 >> 0xc & 0xff) * 8) + 0x28);

}
}   // namespace f4m_142120780

// @f4 0x142120840
// Scaleform::MemoryHeapPT::GetRootStats   heappt_memoryheap.cpp:980
namespace f4m_142120850 {
struct Arg1;
class Type_146577eb0;

struct Arg1
{
	char pad00[0x40];
	unsigned __int64 u40;
	unsigned __int64 u48;
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34(Arg1*);
};

extern unsigned __int64 Scaleform_HeapPT_GlobalRoot;
extern Type_146577eb0* Scaleform_Memory_pGlobalHeap;
void HeapPT_HeapRoot_GetStats(unsigned __int64);

void Scaleform_MemoryHeapPT_GetRootStats(void*, Arg1* apArg1)
{
	HeapPT_HeapRoot_GetStats(Scaleform_HeapPT_GlobalRoot);
	apArg1->u40 = 0;
	apArg1->u48 = 0;
	Scaleform_Memory_pGlobalHeap->V34(apArg1);
}
}   // namespace f4m_142120850

// @f4 0x1421209f0
// Scaleform::MemoryHeapPT::GetTotalFootprint   heappt_memoryheap.cpp:231
namespace f4m_142120a00 {
class ListNode;

// The operating system's lock; its fields are opaque here.
struct CriticalSection {
    uint64_t storage[5];
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection* section);

// The link part of a list node.
struct ListLink {
    __forceinline ListNode* End() throw();

    uint64_t unk00;
    ListNode* next;
};

// A list node; the 22nd virtual function reports how large it is.
class ListNode : public ListLink {
public:
    virtual void Slot00() throw();
    virtual void Slot01() throw();
    virtual void Slot02() throw();
    virtual void Slot03() throw();
    virtual void Slot04() throw();
    virtual void Slot05() throw();
    virtual void Slot06() throw();
    virtual void Slot07() throw();
    virtual void Slot08() throw();
    virtual void Slot09() throw();
    virtual void Slot10() throw();
    virtual void Slot11() throw();
    virtual void Slot12() throw();
    virtual void Slot13() throw();
    virtual void Slot14() throw();
    virtual void Slot15() throw();
    virtual void Slot16() throw();
    virtual void Slot17() throw();
    virtual void Slot18() throw();
    virtual void Slot19() throw();
    virtual void Slot20() throw();
    virtual size_t GetSize() throw();
};

// Holds a critical section for as long as it lives.
struct LockGuard {
    LockGuard(CriticalSection* section) throw() : section(section) { EnterCriticalSection(section); }
    ~LockGuard() throw() { LeaveCriticalSection(section); }

    CriticalSection* section;
};

__forceinline ListNode* ListLink::End() throw() { return static_cast<ListNode*>(this); }

size_t HeapPT_AllocEngine_GetFootprint(void* source) throw();

struct Registry {
    size_t Scaleform_MemoryHeapPT_GetTotalFootprint() throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t flags;
    uint32_t unk3C;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    ListLink list;
    CriticalSection lock;
    uint64_t unkC0;
    void* source;
};

// Adds up the size of the source and of every node in the list while holding the lock.
size_t Registry::Scaleform_MemoryHeapPT_GetTotalFootprint() throw()
{
    LockGuard guard(&lock);
    size_t total = 0;
    if (!(flags & 0x1000)) {
        total = HeapPT_AllocEngine_GetFootprint(source);
    }
    for (ListNode* node = list.next; node != list.End(); node = node->next) {
        total += node->GetSize();
    }
    return total;
}
}   // namespace f4m_142120a00

// @f4 0x142120c70
// Scaleform::MemoryHeap::InitPT   heappt_memoryheap.cpp:65
namespace f4m_142120c80 {
extern unsigned char RootMem[];
extern void* Scaleform_HeapPT_GlobalPageTable;
extern void* Scaleform_HeapPT_GlobalRoot;

void HeapPT_PageTable_Init(void*);
void HeapPT_HeapRoot_ctor(void*, void*);

void Scaleform_MemoryHeap_InitPT(void* object)
{
    if (Scaleform_HeapPT_GlobalPageTable == 0) {
        if (Scaleform_HeapPT_GlobalRoot == 0) {
            HeapPT_PageTable_Init(object);
            HeapPT_HeapRoot_ctor(RootMem, object);
        }
    }
}
}   // namespace f4m_142120c80

// @f4 0x142120fc0
// Scaleform::MemoryHeapPT::SetLimitHandler   heappt_memoryheap.cpp:274
namespace f4m_142120fd0 {
// Scaleform::MemoryHeapPT::SetLimitHandler  // src: PDB 1.10.155

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

struct CriticalSectionGuard {
    explicit CriticalSectionGuard(void* section) : target(section) { EnterCriticalSection(target); }
    ~CriticalSectionGuard() { LeaveCriticalSection(target); }
    void* target;
};

void Scaleform_MemoryHeapPT_SetLimitHandler(void* heap, void* handler)
{
    CriticalSectionGuard guard((char*)heap + 0x98);
    *(void**)((char*)(*(void**)((char*)heap + 0xc8)) + 0x748) = handler;
}
}   // namespace f4m_142120fd0

// @f4 0x142121010
// Scaleform::MemoryHeapPT::SetTracer   heappt_memoryheap.cpp:1006
namespace f4m_142121020 {
class DebugText;

// src: RTTI (slot 67 of DebugText's vtable); the function's name is not known. It does nothing (an empty virtual function).
void Scaleform_MemoryHeapPT_SetTracer(DebugText* object)
{
}
}   // namespace f4m_142121020

// @f4 0x142121020
// Scaleform::MemoryHeapPT::VisitHeapSegments   heappt_memoryheap.cpp:950
namespace f4m_142121030 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_MemoryHeap.cpp, MemoryHeapPT::VisitHeapSegments
// src: PC_PDB_2019 0x142121030

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

namespace Scaleform {

namespace Heap {
class SegVisitor;
}

namespace HeapPT {
class AllocEngine;
}

class MemoryHeapPT {
public:
    class Locker {
        void* pLock;
    public:
        Locker(void* lock) : pLock(lock) { EnterCriticalSection(pLock); }
        ~Locker() { LeaveCriticalSection(pLock); }
    };
    void VisitHeapSegments(Heap::SegVisitor* visitor) const;
};

}  // namespace Scaleform

extern "C" void HeapPT_AllocEngine_VisitSegments(void* engine, Scaleform::Heap::SegVisitor* visitor);

void Scaleform::MemoryHeapPT::VisitHeapSegments(Heap::SegVisitor* visitor) const
{
    Locker locker((void*)((const char*)this + 0x98));
    HeapPT_AllocEngine_VisitSegments(*(void**)((const char*)this + 0xc8), visitor);
}
}   // namespace f4m_142121030

// @f4 0x142121070
// Scaleform::MemoryHeapPT::VisitMem   heappt_memoryheap.cpp:940
namespace f4m_142121080 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

struct ScopedCS_142121080
{
    explicit ScopedCS_142121080(void* cs) throw() : section(cs) { EnterCriticalSection(section); }
    ~ScopedCS_142121080() throw() { LeaveCriticalSection(section); }
    void* section;
};

struct Target_142121080;
void HeapPT_AllocEngine_VisitMem(Target_142121080* target, void* a, uint32_t b) throw();

struct Owner_142121080
{
    char pad00[0x98];
    char lock[0x30];                // 0x98: CRITICAL_SECTION
    Target_142121080* target;       // 0xc8

    void Scaleform_MemoryHeapPT_VisitMem(void* a, uint32_t b);
};

void Owner_142121080::Scaleform_MemoryHeapPT_VisitMem(void* a, uint32_t b)
{
    ScopedCS_142121080 guard(lock);
    HeapPT_AllocEngine_VisitMem(target, a, b);
}
}   // namespace f4m_142121080

// @f4 0x1421210d0
// Scaleform::MemoryHeapPT::VisitRootSegments   heappt_memoryheap.cpp:957
namespace f4m_1421210e0 {
extern void* Scaleform_HeapPT_GlobalRoot;
void HeapPT_HeapRoot_VisitSegments(void*);

void Scaleform_MemoryHeapPT_VisitRootSegments()
{
    HeapPT_HeapRoot_VisitSegments(Scaleform_HeapPT_GlobalRoot);
}
}   // namespace f4m_1421210e0

// @f4 0x1421210e0
// Scaleform::MemoryHeapPT::allocMem   heappt_memoryheap.cpp:501
namespace f4m_1421210f0 {
struct Object;

struct Object
{
	char pad00[0xc8];
	unsigned __int64 uc8;
};

void HeapPT_AllocEngine_Alloc(unsigned __int64, unsigned __int64, unsigned __int64);

void Scaleform_MemoryHeapPT_allocMem(Object* apThis, void*, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	HeapPT_AllocEngine_Alloc(apThis->uc8, auiArg2, auiArg3);
}
}   // namespace f4m_1421210f0

// @f4 0x142121100
// Scaleform::MemoryHeapPT::allocMem   heappt_memoryheap.cpp:460
namespace f4m_142121110 {
struct Object;

struct Object
{
	char pad00[0xc8];
	unsigned __int64 uc8;
};

void HeapPT_AllocEngine_Alloc_2(unsigned __int64, unsigned __int64);

void Scaleform_MemoryHeapPT_allocMem_2(Object* apThis, void*, unsigned __int64 auiArg2)
{
	HeapPT_AllocEngine_Alloc_2(apThis->uc8, auiArg2);
}
}   // namespace f4m_142121110

// @f4 0x142121110
// Scaleform::MemoryHeapPT::allocMem   heappt_memoryheap.cpp:427
namespace f4m_142121120 {
struct Allocator;
void* HeapPT_AllocEngine_Alloc(Allocator* a_allocator, size_t a_size, size_t a_alignment);

struct AllocatorOwner
{
	void* Scaleform_MemoryHeapPT_allocMem_3(size_t a_size, size_t a_alignment);

	void* unk000;  // 00
	void* unk008;  // 08
	void* unk010;  // 10
	void* unk018;  // 18
	void* unk020;  // 20
	void* unk028;  // 28
	void* unk030;  // 30
	void* unk038;  // 38
	void* unk040;  // 40
	void* unk048;  // 48
	void* unk050;  // 50
	void* unk058;  // 58
	void* unk060;  // 60
	void* unk068;  // 68
	void* unk070;  // 70
	void* unk078;  // 78
	void* unk080;  // 80
	void* unk088;  // 88
	void* unk090;  // 90
	void* unk098;  // 98
	void* unk0A0;  // A0
	void* unk0A8;  // A8
	void* unk0B0;  // B0
	void* unk0B8;  // B8
	void* unk0C0;  // C0
	Allocator* m_allocator;  // C8
};

// Allocates through the allocator held at +0xC8 (size and alignment passed on).
void* AllocatorOwner::Scaleform_MemoryHeapPT_allocMem_3(size_t a_size, size_t a_alignment)
{
	return HeapPT_AllocEngine_Alloc(m_allocator, a_size, a_alignment);
}
}   // namespace f4m_142121120

// @f4 0x142121120
// Scaleform::MemoryHeapPT::allocMem   heappt_memoryheap.cpp:392
namespace f4m_142121130 {
// Scaleform_MemoryHeapPT_allocMem_4: passes the call on to the object held at +0xC8.
// src: reasoned (name unknown)
struct Inner_142121130 {
    uint64_t unk00;  // 00

    void HeapPT_AllocEngine_Alloc_2();
};

struct Object_142121130 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    Inner_142121130* inner;  // C8

    void Scaleform_MemoryHeapPT_allocMem_4();
};

void Object_142121130::Scaleform_MemoryHeapPT_allocMem_4()
{
    inner->HeapPT_AllocEngine_Alloc_2();
}
}   // namespace f4m_142121130

// @f4 0x1421211c0
// Scaleform::MemoryHeapPT::destroyItself   heappt_memoryheap.cpp:378
namespace f4m_1421211d0 {
extern "C" void* Scaleform_HeapPT_GlobalRoot;
extern "C" void HeapPT_HeapRoot_DestroyHeap(void* a, void* b);

struct Cls_1421211d0 {
    uint8_t unk00[0x88];
    uint64_t unk88;
    uint64_t unk90;
};

extern "C" void Scaleform_MemoryHeapPT_destroyItself(Cls_1421211d0* self)
{
    void* rcx = reinterpret_cast<void*>(self->unk90);
    uint64_t* rdi = &self->unk88;
    for (;;) {
        uint64_t* rax;
        if (rdi != nullptr) {
            rax = rdi - 1;
        } else {
            rax = nullptr;
        }
        if (rcx == rax) {
            break;
        }
        void** vtable = *reinterpret_cast<void***>(rcx);
        void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rcx) + 0x10);
        reinterpret_cast<void(*)(void*)>(vtable[0x1d])(rcx);
        rcx = rbx;
    }
    HeapPT_HeapRoot_DestroyHeap(Scaleform_HeapPT_GlobalRoot, self);
}
}   // namespace f4m_1421211d0

// @f4 0x142121230
// Scaleform::MemoryHeapPT::dumpMemoryLeaks   heappt_memoryheap.cpp:349
namespace f4m_142121240 {
class DebugText;

// src: RTTI (slot 71 of DebugText's vtable); the function's name is not known. It returns false.
bool Scaleform_MemoryHeapPT_dumpMemoryLeaks(DebugText* object)
{
    return false;
}
}   // namespace f4m_142121240

// @f4 0x1421212f0
// Scaleform::SysAllocPaged::initHeapEngine   heappt_memoryheap.cpp:1019
namespace f4m_142121300 {
extern uint8_t RootMem[];
extern uint64_t Scaleform_HeapPT_GlobalPageTable;
extern uint64_t Scaleform_HeapPT_GlobalRoot;
extern uint64_t Scaleform_MemoryHeap_CreateRootHeapPT(uint64_t);
extern void HeapPT_PageTable_Init(void);
extern void HeapPT_HeapRoot_ctor(uint64_t, uint64_t);

bool Scaleform_SysAllocPaged_initHeapEngine(uint64_t argument1,uint64_t argument2)
{
  int64_t value1;

  if ((Scaleform_HeapPT_GlobalPageTable == 0) && (Scaleform_HeapPT_GlobalRoot == 0)) {
    HeapPT_PageTable_Init();
    HeapPT_HeapRoot_ctor((uint64_t)(RootMem), (uint64_t)(argument1));
  }
  value1 = Scaleform_MemoryHeap_CreateRootHeapPT((uint64_t)(argument2));
  return value1 != 0;
}
}   // namespace f4m_142121300

// @f4 0x1421213f0
// Scaleform::SysAllocPaged::shutdownHeapEngine   heappt_memoryheap.cpp:1027
namespace f4m_142121400 {
extern void* Scaleform_HeapPT_GlobalPageTable;
extern void* Scaleform_HeapPT_GlobalRoot;

bool Scaleform_MemoryHeap_ReleaseRootHeapPT();
void HeapPT_HeapRoot_DestroyAllArenas(void* ptr);
void HeapPT_HeapRoot_dtor(void* ptr);

bool Scaleform_SysAllocPaged_shutdownHeapEngine()
{
    bool result = Scaleform_MemoryHeap_ReleaseRootHeapPT();
    if (Scaleform_HeapPT_GlobalPageTable != 0) {
        void* ptr = Scaleform_HeapPT_GlobalRoot;
        if (ptr != 0) {
            HeapPT_HeapRoot_DestroyAllArenas(ptr);
            Scaleform_HeapPT_GlobalPageTable = 0;
            HeapPT_HeapRoot_dtor(Scaleform_HeapPT_GlobalRoot);
            Scaleform_HeapPT_GlobalRoot = 0;
        }
    }
    return result;
}
}   // namespace f4m_142121400

// @f4 0x142121450
// Scaleform::MemoryHeapPT::ultimateCheck   heappt_memoryheap.cpp:923
namespace f4m_142121460 {
// Empty stub: returns immediately without touching any state.
void Scaleform_MemoryHeapPT_ultimateCheck() {
}
}   // namespace f4m_142121460
