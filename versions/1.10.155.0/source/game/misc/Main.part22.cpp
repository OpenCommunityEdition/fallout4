#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include <time.h>
#include <windows.h>
#include "Setting.h"
#include <stdlib.h>
#include "NiRefObject.h"
#include "BSSimpleList.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <atomic>
#include "BSScrapArray.h"
#include <cstdint>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140d42740
// <lambda_f1fa02b40732e3e77df6d92c74d4463c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d42750 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f1fa02b4_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d42750

// @f4 0x140d428c0
// <lambda_da074075c29b4d63d28928c6c793b89d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d428d0 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_7(void* apList, void* apObject, unsigned int auiValue);

bool lambda_da074075_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_7(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d428d0

// @f4 0x140d42c20
// <lambda_c3d5019208b773353995dcbe9e6c9842>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d42c30 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140d42c30 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140d42c30 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140d42c30* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140d42c30* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_c3d50192_op_call(void* context, Entry140d42c30** item)
{
    EntryManager140d42c30* manager = DAT_1458cd0a0;
    Entry140d42c30* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140d42c30

// @f4 0x140d42e10
// <lambda_4dd279542019435e59d7487989670ffb>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d42e20 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_4dd27954_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140d42e20

// @f4 0x140d42e30
// <lambda_4dd279542019435e59d7487989670ffb>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d42e40 {
extern void* DAT_1458cf070;
void BSResource_EntryDB_Force_3(void* apManager, void* apArg);

bool lambda_4dd27954(void* apArg)
{
	BSResource_EntryDB_Force_3(DAT_1458cf070, apArg);
	return true;
}
}   // namespace f4m_140d42e40

// @f4 0x140d44210
// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d44220 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d44220

// @f4 0x140d44250
// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d44260 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d44260

// @f4 0x140d442f0
// BSTArray<BGSInventoryInterface::Agent,BSTArrayHeapAllocator>::BSTArray<BGSInventoryInterface::Agent,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140d44300 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_8(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140d44300

// @f4 0x140d445b0
// BSTEventSource<InventoryInterface::CountChangedEvent>::BSTEventSource<InventoryInterface::CountChangedEvent>   bstevent.h:126
namespace f4m_140d445c0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D445C0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D445C0();
};

// Starts unlocked with empty lists.
LockedLists140D445C0::LockedLists140D445C0() : flag(false)
{
}
}   // namespace f4m_140d445c0

// @f4 0x140d44690
// BSTEventSource<InventoryInterface::FavoriteChangedEvent>::BSTEventSource<InventoryInterface::FavoriteChangedEvent>   bstevent.h:126
namespace f4m_140d446a0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D446A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D446A0();
};

// Starts unlocked with empty lists.
LockedLists140D446A0::LockedLists140D446A0() : flag(false)
{
}
}   // namespace f4m_140d446a0

// @f4 0x140d45270
// BGSInventoryInterface::BGSInventoryInterface   bgsinventoryinterface.h:127
namespace f4m_140d45280 {
extern unsigned __int64 DAT_1458d4980;

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// An array holds its heap allocator first, then its element-count base.  src: PDB 1.10.155
struct EventArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    EventArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

// The lock of one event source starts out clear.  src: PDB 1.10.155
struct EventLock {
    BSSpinLock lock;

    EventLock()
    {
        lock.owningThread = 0;
        lock.lockCount = 0;
        (void)lock;
    }
};

// One event source: a clear lock, three listener arrays and a notification flag.  src: PDB 1.10.155
struct EventSource : EventLock {
    EventArray sinks;
    EventArray pendingRegisters;
    EventArray pendingUnregisters;
    uint8_t notifying;

    EventSource() { notifying = 0; }
};

// The singleton base publishes the instance pointer.  src: PDB 1.10.155
struct SingletonBase {
    uint64_t reserved;

    SingletonBase() { DAT_1458d4980 = (unsigned __int64)this; }
};

// BGSInventoryInterface  // src: PC_PDB_2019 0x140d45280
struct BGSInventoryInterface : SingletonBase {
    EventSource countChanged;      // src: PDB 1.10.155
    EventSource favoriteChanged;   // src: PDB 1.10.155
    EventArray agentArray;         // src: PDB 1.10.155

    BGSInventoryInterface(); // src: PC_PDB_2019 0x140d45280
};

BGSInventoryInterface::BGSInventoryInterface() {} // src: PC_PDB_2019 0x140d45280
}   // namespace f4m_140d45280

// @f4 0x140d45fa0
// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d45fb0 {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkInventoryInterface_CountChangedEventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d45fb0

// @f4 0x140d46020
// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d46030 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d46030

// @f4 0x140d46220
// BSTArray<BGSInventoryInterface::Agent,BSTArrayHeapAllocator>::~BSTArray<BGSInventoryInterface::Agent,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140d46230 {
struct BGSInventoryInterface_Agent;  // BGSInventoryInterface::Agent
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>
struct BGSInventoryInterface_AgentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_12();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSInventoryInterface_AgentArray::BSTArray_dtor_12()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140d46230

// @f4 0x140d468f0
// BSTEventSource<InventoryInterface::CountChangedEvent>::~BSTEventSource<InventoryInterface::CountChangedEvent>
namespace f4m_140d46900 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_2(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140d46900

// @f4 0x140d46a30
// BSTEventSource<InventoryInterface::FavoriteChangedEvent>::~BSTEventSource<InventoryInterface::FavoriteChangedEvent>
namespace f4m_140d46a40 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_4(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140d46a40

// @f4 0x140d47e30
// BGSInventoryInterface::~BGSInventoryInterface
namespace f4m_140d47e40 {
// Destructor of a singleton manager (class name unknown): shuts it down (ControlMap_ClearControlMap), destroys its array (+0x128)
// and its member at +0x110 (BSTArray_dtor_24), then the singleton base clears the instance pointer (DAT_1458d4980).

void BSTArrayBase_dtor(BSTArrayBase* base) throw();                     // ~BSTArrayBase
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();       // ~BSTArrayHeapAllocator

struct Manager140d47e40;
extern Manager140d47e40* DAT_1458d4980;   // the singleton instance

// src: modding community (BSTSingletonSDM-style base: forgets the instance when destroyed)
struct SingletonBase140d47e40
{
    ~SingletonBase140d47e40() throw() { DAT_1458d4980 = 0; }
};

struct FirstPart140d47e40
{
    ~FirstPart140d47e40() throw() { BSTEventSource_dtor_2(); }
    void BSTEventSource_dtor_2() throw();

    char unk00[0x58];
};

struct SecondPart140d47e40
{
    ~SecondPart140d47e40() throw() { BSTEventSource_dtor_4(); }
    void BSTEventSource_dtor_4() throw();

    char unk00[0x58];
};

struct PodArray140d47e40
{
    ~PodArray140d47e40() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

struct Manager140d47e40 : SingletonBase140d47e40
{
    ~Manager140d47e40();

    void* unk00;                  // 00
    FirstPart140d47e40 first;     // 08
    SecondPart140d47e40 second;   // 60
    PodArray140d47e40 items;      // b8
};

Manager140d47e40::~Manager140d47e40()
{
}
}   // namespace f4m_140d47e40

// @f4 0x140d49790
// BGSInventoryInterface::`scalar deleting destructor'
namespace f4m_140d497a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSInventoryInterface_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSInventoryInterface_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSInventoryInterface_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d497a0

// @f4 0x140d4a800
// PipboyDataManager::`scalar deleting destructor'
namespace f4m_140d4a810 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PipboyDataManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PipboyDataManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    PipboyDataManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d4a810

// @f4 0x140d4d5c0
// BSTSingletonSDM<BGSInventoryInterface,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d5d0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d4980;
extern SingletonSource DAT_145aa8860;
Singleton* BGSInventoryInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_15()
{
    if (!DAT_1458d4980)
        DAT_1458d4980 = BGSInventoryInterface_ctor(&DAT_145aa8860);
}
}   // namespace f4m_140d4d5d0

// @f4 0x140d4ddf0
// BSTSingletonSDM<PipboyDataManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4de00 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0af0;
extern SingletonSource DAT_145abc790;
Singleton* PipboyDataManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_56()
{
    if (!DAT_1458d0af0)
        DAT_1458d0af0 = PipboyDataManager_ctor(&DAT_145abc790);
}
}   // namespace f4m_140d4de00

// @f4 0x140d4de20
// BSTSingletonSDM<PipboyManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4de30 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459d9dd0;
extern SingletonSource DAT_145abd4e0;
Singleton* PipboyManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_57()
{
    if (!DAT_1459d9dd0)
        DAT_1459d9dd0 = PipboyManager_ctor(&DAT_145abd4e0);
}
}   // namespace f4m_140d4de30

// @f4 0x140d4e250
// BSTSingletonSDMBase<BSTSDMTraits<BGSInventoryInterface,BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e260 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d4980;
extern SingletonSource DAT_145aa8860;
Singleton* BGSInventoryInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_16()
{
    if (!DAT_1458d4980)
        DAT_1458d4980 = BGSInventoryInterface_ctor(&DAT_145aa8860);
}
}   // namespace f4m_140d4e260

// @f4 0x140d4ea80
// BSTSingletonSDMBase<BSTSDMTraits<PipboyDataManager,BSTSingletonSDMOpStaticBuffer<PipboyDataManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4ea90 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0af0;
extern SingletonSource DAT_145abc790;
Singleton* PipboyDataManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_57()
{
    if (!DAT_1458d0af0)
        DAT_1458d0af0 = PipboyDataManager_ctor(&DAT_145abc790);
}
}   // namespace f4m_140d4ea90

// @f4 0x140d4eab0
// BSTSingletonSDMBase<BSTSDMTraits<PipboyManager,BSTSingletonSDMOpStaticBuffer<PipboyManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4eac0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459d9dd0;
extern SingletonSource DAT_145abd4e0;
Singleton* PipboyManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_58()
{
    if (!DAT_1459d9dd0)
        DAT_1459d9dd0 = PipboyManager_ctor(&DAT_145abd4e0);
}
}   // namespace f4m_140d4eac0

// @f4 0x140d4efa0
// BSTSingletonSDM<BGSInventoryInterface,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4efb0 {
extern void* DAT_1458d4980;
void BGSInventoryInterface_dtor(void*);

void BSTSingletonSDM_KillSDM_8()
{
    if (DAT_1458d4980 != 0)
    {
        BGSInventoryInterface_dtor(DAT_1458d4980);
        DAT_1458d4980 = 0;
    }
}
}   // namespace f4m_140d4efb0

// @f4 0x140d4f8c0
// BSTSingletonSDM<PipboyDataManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f8d0 {
extern void* DAT_1458d0af0;
void PipboyDataManager_dtor(void*);

void BSTSingletonSDM_KillSDM_38()
{
    if (DAT_1458d0af0 != 0)
    {
        PipboyDataManager_dtor(DAT_1458d0af0);
        DAT_1458d0af0 = 0;
    }
}
}   // namespace f4m_140d4f8d0

// @f4 0x140d4f8f0
// BSTSingletonSDM<PipboyManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f900 {
// PipboyManager: the singleton object (destroyed through its virtual destructor).
class PipboyManager {
public:
    virtual ~PipboyManager();
};

extern PipboyManager* g_1459d9dd0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<PipboyManager,BSTSingletonSDMOpStaticBuffer>
struct PipboyManagerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PipboyManagerSDM::KillSDM()
{
    if (g_1459d9dd0) {
        g_1459d9dd0->~PipboyManager();
        g_1459d9dd0 = nullptr;
    }
}
}   // namespace f4m_140d4f900

// @f4 0x140d4fd00
// BSTSingletonSDMBase<BSTSDMTraits<BGSInventoryInterface,BSTSingletonSDMOpStaticBuffer<BGSInventoryInterface> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fd10 {
extern void* DAT_1458d4980;
void BGSInventoryInterface_dtor(void* arg);

void BSTSingletonSDMBase_KillSDM_8()
{
    void* p = DAT_1458d4980;
    if (p) {
        BGSInventoryInterface_dtor(p);
        DAT_1458d4980 = 0;
    }
}
}   // namespace f4m_140d4fd10

// @f4 0x140d50620
// BSTSingletonSDMBase<BSTSDMTraits<PipboyDataManager,BSTSingletonSDMOpStaticBuffer<PipboyDataManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50630 {
extern void* DAT_1458d0af0;
void PipboyDataManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_38()
{
    if (DAT_1458d0af0 != 0)
    {
        PipboyDataManager_dtor(DAT_1458d0af0);
        DAT_1458d0af0 = 0;
    }
}
}   // namespace f4m_140d50630

// @f4 0x140d50650
// BSTSingletonSDMBase<BSTSDMTraits<PipboyManager,BSTSingletonSDMOpStaticBuffer<PipboyManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50660 {
// PipboyManager: the singleton object (destroyed through its virtual destructor).
class PipboyManager {
public:
    virtual ~PipboyManager();
};

extern PipboyManager* g_1459d9dd0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<PipboyManager,BSTSingletonSDMOpStaticBuffer<PipboyManager>>>
struct PipboyManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PipboyManagerSDMBase::KillSDM()
{
    if (g_1459d9dd0) {
        g_1459d9dd0->~PipboyManager();
        g_1459d9dd0 = nullptr;
    }
}
}   // namespace f4m_140d50660

// @f4 0x142a9f2c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits   bsresourcestreamer.h:162
namespace f4m_142a9f2d0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a9f2d0

// @f4 0x142a9f2d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >:   bsresourcestreamer.h:162
namespace f4m_142a9f2e0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a9f2e0

// @f4 0x142a9f2e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a9f2f0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a9f2f0

// @f4 0x142a9f2f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a9f300 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a9f300

// @f4 0x142bd9720
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DB
namespace f4m_142bd9730 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd9730
