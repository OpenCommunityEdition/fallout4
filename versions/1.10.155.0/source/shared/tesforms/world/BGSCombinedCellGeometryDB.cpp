#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include <string.h>
#include <new>
#include "MemoryManager.h"
#include <atomic>
#include <cstring>
#include <Windows.h>
#include <emmintrin.h>
#include <windows.h>
#include "BSTEventSource.h"
#include <type_traits>

// @f4 0x14035bef0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_14035bf00 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14035bf00

// @f4 0x14035bf10
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_14035bf20 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14035bf20

// @f4 0x14035bf50
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_14035bf60 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14035bf60

// @f4 0x14035bf60
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14035bf70 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14035bf70

// @f4 0x14035bfb0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14035bfc0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14035bfc0

// @f4 0x14035c000
// BGSCombinedCellGeometryDB::ModelDB::DBTraits::ArgsType::ArgsType   bgscombinedcellgeometrydb.cpp:2468
namespace f4m_14035c010 {
// src: reasoned name; an entry with two cleared pointers and six default flags.
struct Entry14035c010
{
    Entry14035c010();

    void* unk00;        // 0x00
    uint8_t flag0 : 1;  // 0x08
    uint8_t flag1 : 1;
    uint8_t flag2 : 1;
    uint8_t flag3 : 1;
    uint8_t flag4 : 1;
    uint8_t flag5 : 1;
    uint8_t unk8e : 2;
    void* unk10;        // 0x10
};

// Clears both pointers and sets the default flags.
Entry14035c010::Entry14035c010()
{
    unk00 = nullptr;
    flag0 = 1;
    flag1 = 0;
    flag2 = 1;
    flag3 = 1;
    flag4 = 0;
    flag5 = 1;
    void** tail = &unk10;
    *tail = nullptr;
}
}   // namespace f4m_14035c010

// @f4 0x14035c020
// BGSCombinedCellGeometryDB::ModelDB::DBTraits::ArgsType::ArgsType   bgscombinedcellgeometrydb.cpp:2472
namespace f4m_14035c030 {
// BGSCombinedCellGeometryDB::ModelDB::DBTraits::ArgsType::ArgsType
// src: PC_PDB_2019 0x14035c030
struct LoadTask_14035c030
{
    unsigned char reserved[0x30];
    volatile long refCount;
};

struct OwnerPointer_14035c030
{
    LoadTask_14035c030* ptr;
};

struct BaseFlags_14035c030
{
    unsigned char f0 : 1;
    unsigned char f1 : 1;
    unsigned char f2 : 1;
    unsigned char f3 : 1;
    unsigned char f4 : 1;
    unsigned char f5 : 1;
    unsigned char : 2;
};

struct ArgsType_14035c030
{
    unsigned int zeroLow;                // +0x00
    unsigned int zeroHigh;               // +0x04
    BaseFlags_14035c030 flags;           // +0x08
    unsigned char reserved[7];
    OwnerPointer_14035c030 spOwner;      // +0x10
};

ArgsType_14035c030* DBTraits_ArgsType_ctor(ArgsType_14035c030* self, const OwnerPointer_14035c030* arspOwner)
{
    self->zeroLow = 0;
    self->zeroHigh = 0;
    self->flags.f0 = 1;
    self->flags.f1 = 0;
    self->flags.f2 = 1;
    self->flags.f3 = 1;
    self->flags.f4 = 0;
    self->flags.f5 = 1;

    self->spOwner.ptr = arspOwner->ptr;

    LoadTask_14035c030* owner = arspOwner->ptr;
    if (owner != nullptr)
        _InterlockedIncrement(&owner->refCount);

    self->spOwner.ptr = owner;
    return self;
}
}   // namespace f4m_14035c030

// @f4 0x14035c060
// BGSCombinedCellGeometryDB::ModelDB::DBTraits::ArgsType::ArgsType   bgscombinedcellgeometrydb.cpp:2476
namespace f4m_14035c070 {
struct Counted {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t refCount;
};

struct HandleInfo {
    uint32_t id;
    uint32_t extra;
    uint8_t bit0 : 1;
    uint8_t bit1 : 1;
    uint8_t bit2 : 1;
    uint8_t bit3 : 1;
    uint8_t bit4 : 1;
    uint8_t bit5 : 1;
    Counted* object;

    HandleInfo(const HandleInfo& other);
};

HandleInfo::HandleInfo(const HandleInfo& other)
{
    id = other.id;
    extra = other.extra;
    bit0 = other.bit0;
    bit1 = other.bit1;
    bit2 = other.bit2;
    bit3 = other.bit3;
    bit4 = other.bit4;
    bit5 = other.bit5;
    object = other.object;
    Counted* held = other.object;
    if (held) {
        _InterlockedIncrement((long*)&held->refCount);
    }
    object = held;
}
}   // namespace f4m_14035c070

// @f4 0x14035c0f0
// BGSCombinedCellGeometryDB::ModelDB::DBTraits::ArgsType::~ArgsType   bgscombinedcellgeometrydb.cpp:2484
namespace f4m_14035c100 {
struct RefCounted_14035c100 {
    void** vtable;
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct Container_14035c100 {
    uint8_t unk00[0x10];
    RefCounted_14035c100* ptr;
};

extern "C" {
    typedef void (*FUN_14035c100_Destructor)(RefCounted_14035c100* self, int);
}

extern "C" void DBTraits_ArgsType_dtor(Container_14035c100* rcx)
{
    Container_14035c100* self = rcx;
    RefCounted_14035c100* obj = self->ptr;

    if (obj != nullptr)
    {
        if (_InterlockedDecrement(&obj->refCount) == 0)
        {
            void** vtable = (void**)obj->vtable;
            FUN_14035c100_Destructor dtor = (FUN_14035c100_Destructor)vtable[0];
            dtor(obj, 1);
        }
    }
}
}   // namespace f4m_14035c100

// @f4 0x14035c120
// BGSCombinedCellGeometryDB::ModelDB::DBTraits::ArgsType::operator=   bgscombinedcellgeometrydb.cpp:2478
namespace f4m_14035c130 {
struct RefObject14035c130 {
    virtual void unk00(int flags) = 0;

    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;              
    long refCount;               
};

struct RefPtr14035c130 {
    RefObject14035c130* ptr;

    RefPtr14035c130& operator=(const RefPtr14035c130& rhs)
    {
        RefObject14035c130* current = ptr;
        if (current != rhs.ptr) {
            RefObject14035c130* incoming = rhs.ptr;
            if (incoming != 0) {
                _InterlockedIncrement(&incoming->refCount);
            }
            ptr = incoming;
            if (current != 0) {
                if (_InterlockedDecrement(&current->refCount) == 0) {
                    current->unk00(1);
                }
            }
        }
        return *this;
    }
};

struct Flags14035c130 {
    uint8_t bit0 : 1;            
    uint8_t bit1 : 1;            
    uint8_t bit2 : 1;            
    uint8_t bit3 : 1;            
    uint8_t bit4 : 1;            
    uint8_t bit5 : 1;            
    uint8_t unk06 : 2;           
};

struct Record14035c130 {
    uint32_t field00;            
    uint32_t unk04;              
    Flags14035c130 flags;        
    uint8_t unk09;               
    uint8_t unk0a;               
    uint8_t unk0b;               
    uint32_t unk0c;              
    RefPtr14035c130 object;
};

Record14035c130* DBTraits_ArgsType_op_assign(Record14035c130* dest, const Record14035c130* src)
{
    dest->field00 = src->field00;
    dest->unk04 = src->unk04;

    dest->flags.bit0 = src->flags.bit0;
    dest->flags.bit1 = src->flags.bit1;
    dest->flags.bit2 = src->flags.bit2;
    dest->flags.bit3 = src->flags.bit3;
    dest->flags.bit4 = src->flags.bit4;
    dest->flags.bit5 = src->flags.bit5;

    dest->object = src->object;
    return dest;
}
}   // namespace f4m_14035c130

// @f4 0x14035c230
// BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType::~StorageType   bgscombinedcellgeometrydb.cpp:2492
namespace f4m_14035c240 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object whose count sits at +0x30; it deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero.
class DeletedRefObject30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void* m_unk08;  // 08
	void* m_unk10;  // 10
	void* m_unk18;  // 18
	void* m_unk20;  // 20
	void* m_unk28;  // 28
	volatile long m_refCount;  // 30
};

// The part of an object that this teardown touches: a reference-counted pointer at +0 (deleted through its
// second virtual) and one at +8 (count at +0x30, deleted through its first virtual, the deleting destructor).
struct RefPointerPair_14035c240
{
	NiPointer<NiRefObject>        m_first;   // 0
	NiPointer<DeletedRefObject30> m_second;  // 8

	void DBTraits_StorageType_dtor();
};

// The teardown written out: the pointers are released last to first (members in reverse order).
void RefPointerPair_14035c240::DBTraits_StorageType_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_14035c240

// @f4 0x14035c280
// BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType::operator=   bgscombinedcellgeometrydb.cpp:2494
namespace f4m_14035c290 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class First_14035c290
{
public:
    virtual void Unused0();
    virtual void Destroy();                 // +8
    volatile long refCount;                 // 0x08
};

class Second_14035c290
{
public:
    virtual void* Delete(uint32_t flags);   // +0
    char pad08[0x28];
    volatile long refCount;                 // 0x30
};

struct Handles_14035c290
{
    First_14035c290* first;
    Second_14035c290* second;

    Handles_14035c290* DBTraits_StorageType_op_assign(Handles_14035c290* other);
};

Handles_14035c290* Handles_14035c290::DBTraits_StorageType_op_assign(Handles_14035c290* other)
{
    First_14035c290* oldFirst = first;
    First_14035c290* newFirst = other->first;
    if (oldFirst != newFirst)
    {
        if (newFirst)
            _InterlockedIncrement(&newFirst->refCount);
        first = newFirst;
        if (oldFirst && AtomicDecrement(&oldFirst->refCount) == 0)
            oldFirst->Destroy();
    }
    Second_14035c290* oldSecond = second;
    Second_14035c290* newSecond = other->second;
    if (oldSecond != newSecond)
    {
        if (newSecond)
            _InterlockedIncrement(&newSecond->refCount);
        second = newSecond;
        if (oldSecond && AtomicDecrement(&oldSecond->refCount) == 0)
            oldSecond->Delete(1);
    }
    return this;
}
}   // namespace f4m_14035c290

// @f4 0x14035c340
// BGSCombinedCellGeometryDB::ModelDB::DBTraits::Create   bgscombinedcellgeometrydb.cpp:2513
namespace f4m_14035c350 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    Object4* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x30];
    int m30; // +0x30
};

struct Object4
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
    uint8_t pad38[0xf4];
    int m12c; // +0x12c
};


extern void* DAT_1458e3f90;
void* BGSCombinedCellGeometryDB_Unpacker_AddTask(void*, void*);
void* BSModelDB_DBTraits_Create(void*, void*, void*, void*, void*);

void ModelDB_DBTraits_Create(void* apArg1, void* apArg2, Object2* apArg3, Object* apArg4)
{
    int tmp;
    BSModelDB_DBTraits_Create(apArg1, apArg2, apArg3, apArg4, &tmp);
    if ((void*)apArg4->m8 != (void*)apArg3->m10)
    {
        void* value4 = apArg3->m10;
        Object4* value5 = apArg4->m8;
        if (apArg3->m10 != 0)
        {
            void* value2 = apArg3->m10;
            void* value3 = apArg4->m8;
            _InterlockedIncrement((long*)&apArg3->m10->m30);
            value4 = value2;
            value5 = (Object4*)value3;
        }
        apArg4->m8 = (Object4*)value4;
        if (value5 != 0)
        {
            if (_InterlockedDecrement((long*)&value5->m30) == 0)
            {
                value5->vf0(1);
            }
        }
    }
    if (apArg4->m8->m34 != 6)
    {
        _InterlockedIncrement((long*)&apArg4->m8->m12c);
        BGSCombinedCellGeometryDB_Unpacker_AddTask(DAT_1458e3f90, apArg4);
    }
    if (apArg4->m8 != 0)
    {
        Object4* value9 = apArg4->m8;
        apArg4->m8 = 0;
        if (_InterlockedDecrement((long*)&value9->m30) == 0)
        {
            value9->vf0(1);
        }
    }
}
}   // namespace f4m_14035c350

// @f4 0x14035c3e0
// BGSCombinedCellGeometryDB::ModelDB::DBTraits::Destroy   bgscombinedcellgeometrydb.cpp:2531
namespace f4m_14035c3f0 {
struct InterlockedWord4At30 {
    uint8_t precedingFields[48];
    volatile long value;
};
class DispatchInterface14035c3f0_47 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface14035c3f0_25 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void ModelDB_DBTraits_Destroy(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value131 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1) = 0;
        const uint32_t atomicValue281 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue281 != 0)) {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface14035c3f0_25*>(value131)->Invoke();
        }
    }
    const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value401 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
        const uint32_t atomicValue571 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At30*>(value401)->value));
        if (!(atomicValue571 != 0)) {
            const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value401);
            reinterpret_cast<DispatchInterface14035c3f0_47*>(value401)->Invoke(1);
        }
    }
}
}   // namespace f4m_14035c3f0

// @f4 0x14035c440
// BGSCombinedCellGeometryDB::ModelDB::DBTraits::IsReleasable   bgscombinedcellgeometrydb.cpp:2537
namespace f4m_14035c450 {
// Always true (a trivial override).
bool ModelDB_DBTraits_IsReleasable()
{
    return true;
}
}   // namespace f4m_14035c450

// @f4 0x14035c450
// BGSCombinedCellGeometryDB::ModelDB::QueuedHandles::QueuedHandles   bgscombinedcellgeometrydb.cpp:788
namespace f4m_14035c460 {
// BGSCombinedCellGeometryDB::ModelDB::QueuedHandles: a BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>, 2> (primary vtable at +0,
// BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct BGSCombinedCellGeometryDB_ModelDB_QueuedHandles {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    volatile uint32_t queueState;  // shared with the loader threads
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
};

// vtables of the collection base and of BGSCombinedCellGeometryDB::ModelDB::QueuedHandles (primary, PostFlushNotify) (src: RTTI)
extern const void* const DAT_142c82398[];
extern const void* const DAT_142c82450[];
extern const void* const DAT_142c82478[];
extern const void* const DAT_142c82530[];
// base-class constructor
void BSQueuedResourceCollectionBase_ctor(BGSCombinedCellGeometryDB_ModelDB_QueuedHandles* collection, void* arg1, void* arg2, bool arg3);
// BSTArrayBase constructor
void BSTArrayBase_ctor(uint32_t* arrayBase);

// src: RTTI: constructor of BGSCombinedCellGeometryDB::ModelDB::QueuedHandles (BSQueuedResourceCollection constructor inlined)
BGSCombinedCellGeometryDB_ModelDB_QueuedHandles* ConstructBGSCombinedCellGeometryDB_ModelDB_QueuedHandles(BGSCombinedCellGeometryDB_ModelDB_QueuedHandles* handles, void* arg1, void* arg2)
{
    BSQueuedResourceCollectionBase_ctor(handles, arg1, arg2, false);
    handles->vtable = DAT_142c82398;
    handles->postFlushNotifyVtable = DAT_142c82450;
    handles->queueState = 0x80000000;
    BSTArrayBase_ctor(&handles->queueSize);
    handles->unkc8 = -1;
    handles->vtable = DAT_142c82478;
    handles->postFlushNotifyVtable = DAT_142c82530;
    return handles;
}
}   // namespace f4m_14035c460

// @f4 0x14035d070
// BGSCombinedCellGeometryDB::ModelDB::QueuedHandles::GetDescription   bgscombinedcellgeometrydb.cpp:803
namespace f4m_14035d080 {
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

// The NIF combiner's task queue; the queued count sits at +0xc0.  src: STRING "Queued %u NIFs for combination."
struct NifCombineQueue {
    char unknown000[0xc0];
    unsigned int queuedCount;

    bool ModelDB_QueuedHandles_GetDescription(char* buffer, unsigned int bufferSize);
};

// Writes the queue's status line.
bool NifCombineQueue::ModelDB_QueuedHandles_GetDescription(char* buffer, unsigned int bufferSize)
{
    FormatTextBuffer(buffer, bufferSize, "Queued %u NIFs for combination.", queuedCount);
    return true;
}
}   // namespace f4m_14035d080

// @f4 0x14035d0a0
// BGSCombinedCellGeometryDB::ModelDB::QueuedHandles::DoOnChildrenFinished   bgscombinedcellgeometrydb.cpp:812
namespace f4m_14035d0b0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

class IOTask
{
public:
    virtual ~IOTask();

    char pad08[0x34 - 0x08];
    volatile long iState;          // +34
};

class QueuedFile : public IOTask
{
public:
    bool QQueueing() const;
};

class IOManager
{
public:
    unsigned int GetThreadID() const;
    bool RemoveTask(IOTask* apTask);
};

extern "C" IOManager* pIOManager;   // IOManager singleton

namespace BSResource
{
    enum ErrorCode { };

    template <class StorageType, class CArgs>
    class Entry
    {
    public:
        char pad00[0x0c];
        volatile unsigned int uiFlags;   // +0C, bits 28-30 hold the load state
    };

    template <class T, class DB>
    class RHandleType
    {
    public:
        T* pEntry;
    };

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class Traits>
    class EntryDB
    {
    public:
        typedef Entry<typename Traits::StorageType, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
        typedef RHandleType<EntryType, EntryDB<Traits> > HandleType;

        ErrorCode Force(const HandleType& arHandle);
    };
}

class BGSCombinedCellGeometryDB
{
public:
    class ModelDB
    {
    public:
        struct DBTraits
        {
            struct StorageType;
        };
        class QueuedHandles;
    };
};

typedef BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> ModelEntryDB;
extern "C" ModelEntryDB* DAT_1458d08a8;   // EntryDB<ModelDB::DBTraits>::pinstanceS

template <class T, unsigned int N>
class BSTSmallArray
{
public:
    T* GetData() { return (uiCapacityAndLocal & 0x80000000) ? reinterpret_cast<T*>(LocalData) : pHeap; }
    T& operator[](unsigned int i) { return GetData()[i]; }
    unsigned int GetSize() const { return uiSize; }

    unsigned int uiCapacityAndLocal;              // +00, top bit set: elements are stored locally
    union
    {
        T* pHeap;
        char LocalData[sizeof(T) * N];
    };                                            // +08
    unsigned int uiSize;
};

template <class DB, unsigned int N>
class BSQueuedResourceCollection : public QueuedFile
{
public:
    struct QueuedHandle
    {
        typename DB::HandleType Handle;
        void* pUnk08;
        void* pUnk10;
    };

    char pad38[0x78 - 0x38];
    unsigned int uiPending;                       // +78
    char pad7C[0x88 - 0x7C];
    BSTSmallArray<QueuedHandle, N> Handles;       // +88
};

class BGSCombinedCellGeometryDB::ModelDB::QueuedHandles : public BSQueuedResourceCollection<ModelEntryDB, 2>
{
protected:
    virtual void DoOnChildrenFinished();
};

// src: PC_PDB_2019 0x14035d0b0
void BGSCombinedCellGeometryDB::ModelDB::QueuedHandles::DoOnChildrenFinished()
{
    const long iOldState = iState;
    if (!QQueueing() && (unsigned long)iOldState <= 1 && _InterlockedCompareExchange(&iState, 3, iOldState) == iOldState)
    {
        _mm_mfence();
        const unsigned int uiThreadID = GetCurrentThreadId();
        if (uiThreadID == pIOManager->GetThreadID())
        {
            unsigned int uiRemaining = uiPending;
            const unsigned int uiCount = Handles.GetSize();
            for (unsigned int i = 0; uiRemaining && i < uiCount; ++i)
            {
                const ModelEntryDB::EntryType* pEntry = Handles[i].Handle.pEntry;
                if (pEntry)
                {
                    const unsigned int uiState = pEntry->uiFlags & 0x70000000;
                    if (uiState == 0x10000000 || uiState == 0x20000000)
                    {
                        DAT_1458d08a8->Force(Handles[i].Handle);
                        --uiRemaining;
                    }
                }
            }
            uiPending = 0;
        }
        if (uiPending == 0)
        {
            iState = 5;
            if (iOldState == 1)
                pIOManager->RemoveTask(this);
        }
        else
        {
            iState = iOldState;
        }
    }
}
}   // namespace f4m_14035d0b0

// @f4 0x14035d1e0
// BGSCombinedCellGeometryDB::ModelDB::QueuedHandles::OnErrorImpl   bgscombinedcellgeometrydb.cpp:796
namespace f4m_14035d1f0 {
// Does nothing (an empty override or callback).
void ModelDB_QueuedHandles_OnErrorImpl()
{
}
}   // namespace f4m_14035d1f0

// @f4 0x14035d1f0
// BGSCombinedCellGeometryDB::Data::~Data   bgscombinedcellgeometrydb.cpp:678
namespace f4m_14035d200 {
extern "C" void BSTScatterTableBase_dtor(void* self);
extern "C" void BSTScatterTableBase_dtor_2(void* self);

struct RefCounted_14035d200 {
    void** vtable;
    volatile long refCount;
};

struct Cls_14035d200 {
    uint8_t unk00[8];
    uint8_t unk08[0x58];
    RefCounted_14035d200* ptr60;
    uint8_t unk68[0x30];
};

extern "C" void BGSCombinedCellGeometryDB_Data_dtor(Cls_14035d200* self)
{
    RefCounted_14035d200* p = self->ptr60;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            reinterpret_cast<void(*)(RefCounted_14035d200*)>(p->vtable[1])(p);
        }
    }
    BSTScatterTableBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x38);
    BSTScatterTableBase_dtor_2(reinterpret_cast<uint8_t*>(self) + 8);
}
}   // namespace f4m_14035d200

// @f4 0x14035d230
// BGSCombinedCellGeometryDB::Data::Data   bgscombinedcellgeometrydb.cpp:676
namespace f4m_14035d240 {
// Stand-in for the 0x28-byte block of the owner that has its own initialiser.
struct InnerBlock
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
};

// Stand-in for the object being set up.
struct InitTarget
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    uint32_t unk20;
    uint32_t unk24;
    void* unk28;
    uint32_t unk30;
    uint32_t unk34;
    InnerBlock unk38;
    void* unk60;
};

extern uint32_t DAT_1436e7aac;
void BSTScatterTableBase_ctor(InnerBlock* block);

// Clears the counters and the links and sets up the embedded block.
InitTarget* BGSCombinedCellGeometryDB_Data_ctor(InitTarget* self)
{
    self->unk18 = &DAT_1436e7aac;
    self->unk0C = 0;
    self->unk10 = 0;
    self->unk14 = 0;
    self->unk28 = 0;
    BSTScatterTableBase_ctor(&self->unk38);
    self->unk60 = 0;
    return self;
}
}   // namespace f4m_14035d240

// @f4 0x14035d290
// BGSCombinedCellGeometryDB::DBTraits::Destroy   bgscombinedcellgeometrydb.cpp:687
namespace f4m_14035d2a0 {
extern uint8_t DAT_1438cc980[];   // the block allocator
extern int32_t DAT_1438cce00;     // its init state, 2 once ready

void MemoryManager_UpdateInitState(void* allocator, int32_t* state);
void MemoryManager_Deallocate(void* allocator, void* block, int flags);
void BSTScatterTableBase_dtor(void* member);
void BSTScatterTableBase_dtor_2(void* member);

// src: modding community (NiRefObject: reference count at 0x08)
struct NiRefObject_14035d2a0
{
    virtual ~NiRefObject_14035d2a0();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

// src: reasoned
struct Data_14035d2a0
{
    uint64_t               unk00;
    uint8_t                list08[0x30]; // 0x08
    uint8_t                list38[0x28]; // 0x38
    NiRefObject_14035d2a0* object;       // 0x60
};

// src: reasoned
struct Holder_14035d2a0
{
    void BGSCombinedCellGeometryDB_DBTraits_Destroy();

    Data_14035d2a0* data; // 0x00
};

// Destroys the held data and returns its block to the allocator.
void Holder_14035d2a0::BGSCombinedCellGeometryDB_DBTraits_Destroy()
{
    Data_14035d2a0* d = data;
    if (d)
    {
        NiRefObject_14035d2a0* object = d->object;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
        {
            object->DeleteThis();
        }
        BSTScatterTableBase_dtor(d->list38);
        BSTScatterTableBase_dtor_2(d->list08);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, d, 0);
    }
}
}   // namespace f4m_14035d2a0

// @f4 0x14035d310
// BGSCombinedCellGeometryDB::DBTraits::IsReleasable   bgscombinedcellgeometrydb.cpp:693
namespace f4m_14035d320 {
// Always true (a trivial override).
bool BGSCombinedCellGeometryDB_DBTraits_IsReleasable()
{
    return true;
}
}   // namespace f4m_14035d320

// @f4 0x14035db80
// BGSCombinedCellGeometryDB::PreloadGrid   bgscombinedcellgeometrydb.cpp:1732
namespace f4m_14035db90 {
extern unsigned __int64 DAT_1458e3f88;
void BGSCombinedCellGeometryDB_CDX_PreloadGrid(unsigned __int64, unsigned int, unsigned int, unsigned int, unsigned __int64, unsigned int);

void BGSCombinedCellGeometryDB_PreloadGrid(unsigned int auiArg0, unsigned int auiArg1, unsigned int auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4)
{
	BGSCombinedCellGeometryDB_CDX_PreloadGrid(DAT_1458e3f88, (unsigned int)auiArg0, (unsigned int)auiArg1, (unsigned int)auiArg2, auiArg3, (unsigned int)auiArg4);
}
}   // namespace f4m_14035db90

// @f4 0x14035dbb0
// BGSCombinedCellGeometryDB::PurgeCache   bgscombinedcellgeometrydb.cpp:2333
namespace f4m_14035dbc0 {
extern void* DAT_1458d08a8;
extern void* DAT_1458e3f80;

void BSResource_EntryDB_FlushReleases(void*, uint32_t);
void BSResource_EntryDB_FlushReleases_2(void*, uint32_t);

void BGSCombinedCellGeometryDB_PurgeCache(uint8_t value)
{
    if (DAT_1458e3f80 != 0) {
        BSResource_EntryDB_FlushReleases(DAT_1458e3f80, value);
    }
    if (DAT_1458d08a8 != 0) {
        BSResource_EntryDB_FlushReleases_2(DAT_1458d08a8, value);
    }
}
}   // namespace f4m_14035dbc0

// @f4 0x14035dc00
// BGSCombinedCellGeometryDB::RegisterResourceIndexList   bgscombinedcellgeometrydb.cpp:2548
namespace f4m_14035dc10 {
struct CombinedCellGeometryIndex;

struct GeometryEntryCursor
{
    uint64_t* index;
};

extern CombinedCellGeometryIndex DAT_145975e30;
extern CombinedCellGeometryIndex* DAT_1458e3f88;

CombinedCellGeometryIndex* BGSCombinedCellGeometryDB_CDX_ctor(CombinedCellGeometryIndex* storage);
void BSResource_TraverseNameTextList(const char* cellNames, const GeometryEntryCursor& cursor);

void BGSCombinedCellGeometryDB_RegisterResourceIndexList(const char* cellNames, uint64_t firstIndex)
{
    if (!DAT_1458e3f88)
        DAT_1458e3f88 = BGSCombinedCellGeometryDB_CDX_ctor(&DAT_145975e30);

    uint64_t index = firstIndex;
    GeometryEntryCursor cursor = { &index };
    BSResource_TraverseNameTextList(cellNames, cursor);
}
}   // namespace f4m_14035dc10

// @f4 0x14035dcc0
// BGSCombinedCellGeometryDB::InitSDM   bgscombinedcellgeometrydb.cpp:2313
namespace f4m_14035dcd0 {
// Initialises the geometry databases' single instances and points the
// model database at the resource root location.

extern void *BSResource_GetLocationRoot(void **locationOut, bool useOverride);
extern void *BSResource_EntryDB_ctor(void *buffer);
extern void *BSResource_EntryDB_ctor_2(void *buffer);
extern void *BGSCombinedCellGeometryDB_CDX_ctor(void *buffer);
extern void *BGSCombinedCellGeometryDB_Unpacker_ctor(void *buffer);

extern void *DAT_1458d08a8;      // model database instance
extern void *DAT_1458e3f80;      // resource index list instance
extern void *DAT_1458e3f88;      // cell data extractor instance
extern void *DAT_1458e3f90;      // unpacker instance
extern unsigned char DAT_1458e3fa0[];  // model database static buffer
extern unsigned char DAT_1459747a0[];  // resource index list static buffer
extern unsigned char DAT_145975e30[];  // cell data extractor static buffer
extern unsigned char DAT_145975e70[];  // unpacker static buffer

// Entry database of the combined cell geometry model; only the root
// location belongs to this function.  // src: PDB 1.10.155
struct CombinedCellGeometryModelDB {
  unsigned char unk000[0x100];
  void *pRootLocation;
};

void BGSCombinedCellGeometryDB_InitSDM(void) {
  void *pRoot;  // filled in by GetLocationRoot

  BSResource_GetLocationRoot(&pRoot, false);

  CombinedCellGeometryModelDB *pModelDB =
      (CombinedCellGeometryModelDB *)DAT_1458d08a8;
  if (!pModelDB) {
    pModelDB = (CombinedCellGeometryModelDB *)BSResource_EntryDB_ctor_2(DAT_1458e3fa0);
    DAT_1458d08a8 = pModelDB;
  }
  pModelDB->pRootLocation = pRoot;

  if (!DAT_1458e3f80)
    DAT_1458e3f80 = BSResource_EntryDB_ctor(DAT_1459747a0);
  if (!DAT_1458e3f88)
    DAT_1458e3f88 = BGSCombinedCellGeometryDB_CDX_ctor(DAT_145975e30);
  if (!DAT_1458e3f90)
    DAT_1458e3f90 = BGSCombinedCellGeometryDB_Unpacker_ctor(DAT_145975e70);
}
}   // namespace f4m_14035dcd0

// @f4 0x14035dd60
// BGSCombinedCellGeometryDB::KillSDM   bgscombinedcellgeometrydb.cpp:2350
namespace f4m_14035dd70 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface14035dd70_7a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface14035dd70_4b {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface14035dd70_31 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t BGSCombinedCellGeometryDB_Unpacker_dtor(uint64_t);

extern uint64_t DAT_1458e3f90;
extern uint64_t DAT_1458d08a8;
extern uint64_t DAT_1458e3f80;
extern uint64_t BGSCombinedCellGeometryDB_spPreloadTaskInstance;

void BGSCombinedCellGeometryDB_KillSDM()
{
    const uint64_t value61 = DAT_1458e3f90;
    if (!(value61 == 0)) {
        BGSCombinedCellGeometryDB_Unpacker_dtor(value61);
        DAT_1458e3f90 = static_cast<uint64_t>(0);
    }
    const uint64_t value321 = DAT_1458d08a8;
    if (!(value321 == 0)) {
        const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value321);
        reinterpret_cast<DispatchInterface14035dd70_31*>(value321)->Invoke(0);
        DAT_1458d08a8 = static_cast<uint64_t>(0);
    }
    const uint64_t value581 = DAT_1458e3f80;
    if (!(value581 == 0)) {
        const uint64_t value701 = *reinterpret_cast<const uint64_t*>(value581);
        reinterpret_cast<DispatchInterface14035dd70_4b*>(value581)->Invoke(0);
        DAT_1458e3f80 = static_cast<uint64_t>(0);
    }
    const uint64_t value841 = BGSCombinedCellGeometryDB_spPreloadTaskInstance;
    if (!(value841 == 0)) {
        BGSCombinedCellGeometryDB_spPreloadTaskInstance = static_cast<uint64_t>(0);
        const uint32_t atomicValue1031 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value841)->value));
        if (!(atomicValue1031 != 0)) {
            const uint64_t value1091 = *reinterpret_cast<const uint64_t*>(value841);
            reinterpret_cast<DispatchInterface14035dd70_7a*>(value841)->Invoke(1);
        }
    }
}
}   // namespace f4m_14035dd70

// @f4 0x14035ddf0
// BGSCombinedCellGeometryDB::SetThreadAffinityEnabled   bgscombinedcellgeometrydb.cpp:3022
namespace f4m_14035de00 {
// Does nothing (an empty override or callback).
void BGSCombinedCellGeometryDB_SetThreadAffinityEnabled()
{
}
}   // namespace f4m_14035de00

// @f4 0x14035de00
// BGSCombinedCellGeometryDB::PostBuildTriShape   bgscombinedcellgeometrydb.cpp:2447
namespace f4m_14035de10 {
struct Localm28;
class Object;

struct Localm28
{
	float f0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	char pad1c[0x4];
};

class Object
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
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52(unsigned int);
};

extern char BSPackedCombinedGeomDataExtra_TagS[];
void NiAVObject_Update(unsigned __int64, void*);
void NiObjectNET_RemoveExtraData(unsigned __int64, void*);

void BGSCombinedCellGeometryDB_PostBuildTriShape(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Localm28 kLocalm28;
	kLocalm28.u8 = 0;
	kLocalm28.u10 = 0;
	kLocalm28.u18 = 0;
	kLocalm28.f0 = 0.0f;
	NiAVObject_Update(auiArg2, &kLocalm28);
	apThis->V52(0);
	NiObjectNET_RemoveExtraData(auiArg1, BSPackedCombinedGeomDataExtra_TagS);
}
}   // namespace f4m_14035de10

// @f4 0x14035e000
// BGSCombinedCellGeometryDB::CDX::QueueVisibility   bgscombinedcellgeometrydb.cpp:1336
namespace f4m_14035e010 {
// src: PC_PDB_2019 0x14035e010

template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;

namespace BSResource
{
    namespace Archive2
    {
        struct ClearRegistryEvent;
    }

    enum ErrorCode
    {
        ERROR_FLAG_NONE = 0
    };

    struct FileID
    {
        unsigned int uiFile;    // 0x0
        unsigned int uiExt;     // 0x4

        FileID() : uiFile(0), uiExt(0) {}
        FileID(unsigned int auiFile, unsigned int auiExt);
        // Q14: 64-bit conversion/assignment reproduces the engine's compose-and-split FileID copy.
        operator unsigned long long() const { return ((unsigned long long)uiExt << 32) | uiFile; }
        FileID& operator=(unsigned long long auiRaw)
        {
            uiFile = (unsigned int)auiRaw;
            uiExt = (unsigned int)(auiRaw >> 32);
            return *this;
        }
        FileID& operator=(const FileID& aRhs) { return *this = (unsigned long long)aRhs; }
    };

    struct ID : public FileID
    {
        unsigned int uiDir;     // 0x8

        ID() : FileID(), uiDir(0) {}
        ID(unsigned int auiDir, unsigned int auiFile, unsigned int auiExt)
            : FileID(auiFile, auiExt), uiDir(auiDir) {}
    };

    template <class T0> class EntryDB;
    template <class T0, class T1> struct EntryDBTraits { struct CArgs; };
    template <class T0, class T1> class Entry;
    template <class T0, class T1> class RHandleType { public: void* pEntry; };
}

namespace BSPrecomputedVisibility
{
    class CellVisibilityData;

    namespace BSVisDB
    {
        struct DBTraits;

        BSResource::ErrorCode Request(const BSResource::ID& aID,
            BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<CellVisibilityData, BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> >& arHandle,
            unsigned int auiPriority);
    }

    typedef BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<CellVisibilityData, BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSVisDB::DBTraits, BSResource::EntryDB<BSVisDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSVisDB::DBTraits> > CellVisibilityHandle;
}

namespace BSBTreeFile
{
    template <class Key, class Value, unsigned int PageSize>
    struct PGFSEDL
    {
        typedef Key KeyType;

        struct LeafNode
        {
            union
            {
                Key Entries[PageSize / sizeof(Key)];   // 0x0
                struct
                {
                    Key unkEntries[PageSize / sizeof(Key) - 1];
                    unsigned long long unk0FF0;        // 0xFF0
                    unsigned int unk0FF8;              // 0xFF8
                    unsigned int uiCount;              // 0xFFC, bit 31 marks a leaf
                };
            };

            unsigned int QCount() const { return uiCount & 0x7FFFFFFF; }
            Key QEntry(unsigned int auiIndex) const { return Entries[auiIndex]; }
        };
    };

    template <class Pager, class Format, unsigned int Depth>
    class BPTree
    {
    public:
        typedef typename Format::LeafNode LeafNode;

        struct PageEntry
        {
            typename Format::LeafNode* pPage;   // 0x0
            unsigned long long uiPageID;        // 0x8
        };

        struct Cursor
        {
            PageEntry PageA[Depth];             // 0x0
            unsigned int uiPosA[Depth];         // 0x30
            unsigned int uiDepth;               // 0x3c
        };

        void* pPager;                           // 0x0
        typename Format::LeafNode* pRoot;       // 0x8
        unsigned long long uiRootPageID;        // 0x10
        unsigned int unk18;                     // 0x18
        unsigned int uiDepth;                   // 0x1c

        bool CursorGoto(Cursor& aCursor, const typename Format::KeyType& aKey) const;

        // Q14: early-return helper with out-params reproduces the inlined cursor validity check (setb/test/je and register order).
        bool QCursorLeafPos(const Cursor& aCursor, const LeafNode*& apLeaf, unsigned int& auiPos) const
        {
            if (aCursor.uiDepth != uiDepth)
                return false;
            apLeaf = aCursor.PageA[uiDepth - 1].pPage;
            auiPos = aCursor.uiPosA[uiDepth - 1];
            return auiPos < apLeaf->QCount();
        }
    };
}

namespace BGSCombinedCellGeometryDB
{
    class CDXInfoKey
    {
    public:
        unsigned long long HighBits;            // 0x0
        unsigned long long LowBits;             // 0x8

        static unsigned int TypeToExt(unsigned int auiType);
    };

    class LoadTask
    {
    public:
        void* pTaskVTable;                      // 0x0
        union                                   // 0x8: task key with IO priority in the top byte
        {
            unsigned long long uiTaskKey;
            struct
            {
                unsigned long long uiKey : 56;
                unsigned long long uiPriority : 8;
            };
        };
        unsigned char unk010[0x110];            // 0x10
        BSPrecomputedVisibility::CellVisibilityHandle hVis;   // 0x120
    };

    class CDX :
        public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>,
        public BSTSingletonSDM<CDX, BSTSingletonSDMOpStaticBuffer>
    {
    public:
        class Pager;

        BSReadWriteLock RWLock;                 // 0xc
        unsigned int Pg;                        // 0x14
        BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<CDXInfoKey, CDXInfoKey, 4096>, 3> Tr;   // 0x18

    private:
        void QueueVisibility(BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<CDXInfoKey, CDXInfoKey, 4096>, 3>::Cursor& aCursor, const CDXInfoKey& aCellKey, LoadTask* apLoadTask);
    };

    typedef BSBTreeFile::PGFSEDL<CDXInfoKey, CDXInfoKey, 4096> CDXFormat;

    void CDX::QueueVisibility(BSBTreeFile::BPTree<CDX::Pager, CDXFormat, 3>::Cursor& aCursor, const CDXInfoKey& aCellKey, LoadTask* apLoadTask)
    {
        // Q14: hold HighBits in a local scalar so it stays in a register across CursorGoto (whose body is out of line here).
        const unsigned long long uiStartHighBits = (aCellKey.HighBits & ~0x7F) | 7;
        {
            const CDXInfoKey startVisKey = { uiStartHighBits, 0 };
            Tr.CursorGoto(aCursor, startVisKey);
        }

        const CDXFormat::LeafNode* pLeaf;
        unsigned int uiPos;
        if (Tr.QCursorLeafPos(aCursor, pLeaf, uiPos))
        {
            // Q14: binding to a by-value QEntry result loads both 64-bit fields before the key compare.
            const CDXInfoKey& key = pLeaf->QEntry(uiPos);
            if (key.HighBits == uiStartHighBits)
            {
                BSResource::ID id;
                id = BSResource::ID((unsigned int)(key.LowBits >> 32), (unsigned int)key.LowBits, CDXInfoKey::TypeToExt((unsigned int)key.HighBits & 0x7F));
                BSPrecomputedVisibility::BSVisDB::Request(id, apLoadTask->hVis, (unsigned int)apLoadTask->uiPriority);
            }
        }
    }
}
}   // namespace f4m_14035e010

// @f4 0x14035ee30
// <lambda_8624987c54e848cfa2e8961a216f1424>::operator()   bgscombinedcellgeometrydb.cpp:907
namespace f4m_14035ee40 {
extern "C" {
    void* BGSCombinedCellGeometryDB_LoadTask_CreateData(void* param);
}

void lambda_8624987c_op_call(void** param_ptr, void* value) {
    void* target = *param_ptr;
    void* result = BGSCombinedCellGeometryDB_LoadTask_CreateData(target);
    *(void**)value = result;
}
}   // namespace f4m_14035ee40

// @f4 0x14035ee60
// <lambda_1fdfd57842a6e6bc8ee9d2d490e05701>::operator()   bgscombinedcellgeometrydb.cpp:957
namespace f4m_14035ee70 {
extern "C" void BGSCombinedCellGeometryDB_LoadTask_ProcessTriShape(void* self, void* arg);

struct VTable_14035ee70 {
    uint64_t unk_field_1[10];
    void* (__fastcall* getValue)(void* self);
};

struct Obj_14035ee70 {
    uint64_t unk_field_2[6];
    uint32_t unk_field_3;
    uint32_t state;
};

extern "C" uint32_t lambda_1fdfd578_op_call(Obj_14035ee70** self, void* obj)
{
    Obj_14035ee70* target = *self;
    uint32_t result = 0;
    if (target->state != 6) {
        VTable_14035ee70* vtbl = *reinterpret_cast<VTable_14035ee70**>(obj);
        void* value = vtbl->getValue(obj);
        if (value != nullptr) {
            BGSCombinedCellGeometryDB_LoadTask_ProcessTriShape(target, value);
        }
    }
    if (target->state == 6) {
        result = 1;
    }
    return result;
}
}   // namespace f4m_14035ee70

// @f4 0x14035eec0
// <lambda_58464e6e30f5ff8d353d1599f83a6e5e>::operator()   bgscombinedcellgeometrydb.cpp:1263
namespace f4m_14035eed0 {
extern "C" {
    void* BGSCombinedCellGeometryDB_LoadTask_CreateData(void* param);
}

void lambda_58464e6e_op_call(void** param_ptr, void* value) {
    void* target = *param_ptr;
    void* result = BGSCombinedCellGeometryDB_LoadTask_CreateData(target);
    *(void**)value = result;
}
}   // namespace f4m_14035eed0

// @f4 0x14035ef00
// <lambda_c1dcb44410c58d3568f01a458b617dd3>::operator()   bgscombinedcellgeometrydb.cpp:1574
namespace f4m_14035ef10 {
// src: RTTI
class QueuedFile;
// src: RTTI
class TESBoundObject;
// src: symbol map
struct BSTObjectArenaScrapAlloc;

// src: PC_PDB_2019 0x140160a20
class TESModel
{
public:
    void QueueChildData(QueuedFile* apFile, unsigned int auiFlags) const;  // src: PC_PDB_2019 0x140160a20
};

// src: PC_PDB_2019 0x140152c90
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiID);  // src: PC_PDB_2019 0x140152c90
};

// src: PC_PDB_2019 0x140362930
template <class T>
class BSTScrapSet
{
public:
    // src: symbol map
    struct Entry;
};

// src: PC_PDB_2019 0x140370a10
template <class K, class V, class E, class A, unsigned int N, unsigned int M>
class BSTBTreePolicy
{
public:
    // src: PC_PDB_2019 0x140370a10
    bool SetAtIfNotPresentImpl(const K& arKey, const K& arValue);

    bool Insert(K aKey)
    {
        return SetAtIfNotPresentImpl(aKey, aKey);
    }
};

typedef BSTBTreePolicy<TESBoundObject*, TESBoundObject*, BSTScrapSet<TESBoundObject*>::Entry,
                       BSTObjectArenaScrapAlloc, 128, 0> BoundObjectSet_14035ef10;

// Reference view: base object at 0xe0, model lookup in vtable slot 144.
class Ref_14035ef10
{
public:
    virtual void unk00(); virtual void unk08(); virtual void unk10(); virtual void unk18();
    virtual void unk20(); virtual void unk28(); virtual void unk30(); virtual void unk38();
    virtual void unk40(); virtual void unk48(); virtual void unk50(); virtual void unk58();
    virtual void unk60(); virtual void unk68(); virtual void unk70(); virtual void unk78();
    virtual void unk80(); virtual void unk88(); virtual void unk90(); virtual void unk98();
    virtual void unka0(); virtual void unka8(); virtual void unkb0(); virtual void unkb8();
    virtual void unkc0(); virtual void unkc8(); virtual void unkd0(); virtual void unkd8();
    virtual void unke0(); virtual void unke8(); virtual void unkf0(); virtual void unkf8();
    virtual void unk100(); virtual void unk108(); virtual void unk110(); virtual void unk118();
    virtual void unk120(); virtual void unk128(); virtual void unk130(); virtual void unk138();
    virtual void unk140(); virtual void unk148(); virtual void unk150(); virtual void unk158();
    virtual void unk160(); virtual void unk168(); virtual void unk170(); virtual void unk178();
    virtual void unk180(); virtual void unk188(); virtual void unk190();
    virtual Ref_14035ef10* unk198();
    virtual void unk1a0(); virtual void unk1a8(); virtual void unk1b0(); virtual void unk1b8();
    virtual void unk1c0(); virtual void unk1c8(); virtual void unk1d0(); virtual void unk1d8();
    virtual void unk1e0(); virtual void unk1e8(); virtual void unk1f0(); virtual void unk1f8();
    virtual void unk200(); virtual void unk208(); virtual void unk210(); virtual void unk218();
    virtual void unk220(); virtual void unk228(); virtual void unk230(); virtual void unk238();
    virtual void unk240(); virtual void unk248(); virtual void unk250(); virtual void unk258();
    virtual void unk260(); virtual void unk268(); virtual void unk270(); virtual void unk278();
    virtual void unk280(); virtual void unk288(); virtual void unk290(); virtual void unk298();
    virtual void unk2a0(); virtual void unk2a8(); virtual void unk2b0(); virtual void unk2b8();
    virtual void unk2c0(); virtual void unk2c8(); virtual void unk2d0(); virtual void unk2d8();
    virtual void unk2e0(); virtual void unk2e8(); virtual void unk2f0(); virtual void unk2f8();
    virtual void unk300(); virtual void unk308(); virtual void unk310(); virtual void unk318();
    virtual void unk320(); virtual void unk328(); virtual void unk330(); virtual void unk338();
    virtual void unk340(); virtual void unk348(); virtual void unk350(); virtual void unk358();
    virtual void unk360(); virtual void unk368(); virtual void unk370(); virtual void unk378();
    virtual void unk380(); virtual void unk388(); virtual void unk390(); virtual void unk398();
    virtual void unk3a0(); virtual void unk3a8(); virtual void unk3b0(); virtual void unk3b8();
    virtual void unk3c0(); virtual void unk3c8(); virtual void unk3d0(); virtual void unk3d8();
    virtual void unk3e0(); virtual void unk3e8(); virtual void unk3f0(); virtual void unk3f8();
    virtual void unk400(); virtual void unk408(); virtual void unk410(); virtual void unk418();
    virtual void unk420(); virtual void unk428(); virtual void unk430(); virtual void unk438();
    virtual void unk440(); virtual void unk448(); virtual void unk450(); virtual void unk458();
    virtual void unk460(); virtual void unk468(); virtual void unk470(); virtual void unk478();
    virtual TESModel* unk480() const;

    uint8_t pad08[0xe0 - 0x08];
    TESBoundObject* pBaseObject;
};

// Captured state: queued file (by reference), visited set, queue flags.
struct Captures_14035ef10
{
    QueuedFile** ppFile;
    BoundObjectSet_14035ef10* pVisited;
    uint32_t uiFlags;
};

// Queues the model of each newly seen base object for the given form id.
// src: PC_PDB_2019 0x14035ef10
int lambda_c1dcb444_op_call(const Captures_14035ef10* self, uint32_t aID, void* __formal)
{
    Ref_14035ef10* form = (Ref_14035ef10*)TESForm::GetFormByNumericID(aID);
    if (form)
    {
        Ref_14035ef10* ref = form->unk198();
        if (ref)
        {
            if (self->pVisited->Insert(ref->pBaseObject))
            {
                if (const TESModel* model = ref->unk480())
                    model->QueueChildData(*self->ppFile, self->uiFlags);
            }
        }
    }
    return 1;
}
}   // namespace f4m_14035ef10

// @f4 0x14035efb0
// <lambda_f75173361261fecfe4646eacd19d6132>::operator()   bgscombinedcellgeometrydb.cpp:2555
namespace f4m_14035efc0 {
struct Registry;
struct RegisteredItem;

extern Registry* DAT_1458e3f88;

void BGSCombinedCellGeometryDB_CDX_Register(Registry* registry, RegisteredItem* item, uint64_t id);

// Hands out ids from a shared counter.
struct IdAssigner
{
    uint64_t* nextId;

    void lambda_f7517336_op_call(RegisteredItem* item);
};

// Registers the item under the next id, then advances the counter.
void IdAssigner::lambda_f7517336_op_call(RegisteredItem* item)
{
    BGSCombinedCellGeometryDB_CDX_Register(DAT_1458e3f88, item, *nextId);
    ++*nextId;
}
}   // namespace f4m_14035efc0

// @f4 0x14035eff0
// <lambda_4a8ba2aee51b85d27aff5cdb8702326a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14035f000 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_4a8ba2ae_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14035f000

// @f4 0x14035f070
// <lambda_f095721bbc687f31d22cc47226107e81>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14035f080 {
extern void* DAT_1458d08a8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_f095721b_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1458d08a8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14035f080

// @f4 0x14035f0f0
// <lambda_9cd7200933f6cfca250a05471503a01c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14035f100 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_4(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_9cd72009_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_4(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14035f100

// @f4 0x14035f180
// <lambda_8c482efdbec60c334237b106c6f5cd8f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14035f190 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_8c482efd_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14035f190

// @f4 0x14035f1a0
// <lambda_8c482efdbec60c334237b106c6f5cd8f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14035f1b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_8c482efd(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14035f1b0

// @f4 0x14035f1f0
// <lambda_b6433731229dfb31fb439b39b43d46eb>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14035f200 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458d08a8;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_b6433731_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458d08a8;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14035f200

// @f4 0x14035f240
// <lambda_b6433731229dfb31fb439b39b43d46eb>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14035f250 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b6433731(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a8);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14035f250

// @f4 0x14035f350
// <lambda_239a8b1ba58c05f4d05693f9da1b4f21>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14035f360 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_3(DispatchSink* sink, Record* record);

bool lambda_239a8b1b_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14035f360

// @f4 0x14035f3a0
// <lambda_239a8b1ba58c05f4d05693f9da1b4f21>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14035f3b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_3(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_239a8b1b(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14035f3b0

// @f4 0x14035f420
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTr   bsresourceentrycache.h:415
namespace f4m_14035f430 {
namespace BSResource {

struct FileID_14035f430 {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID_14035f430 : public FileID_14035f430 {
    uint32_t uiDir;
};

struct Entry_14035f430 {
    ID_14035f430 id;
    volatile long refCount;
    uint64_t pad10;
    void* pData18;
    void* pData20;
    uint32_t uiFlags28;
    uint32_t pad2c;
};

struct VolInt_14035f430 {
    volatile long v;
    explicit VolInt_14035f430(long x) : v(x) {}
};

} // namespace BSResource

extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern uint32_t DAT_1436d4358;
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

extern BSResource::Entry_14035f430* BSResource_REntryCache_Create(void* self, const BSResource::ID_14035f430& arID);
extern void BSResource_REntryCache_RemoveTombstones(void* self);
extern BSResource::Entry_14035f430** BSResource_REntryCache_Search(void* self, const BSResource::ID_14035f430& arID, void* sentinel);
extern void* MemoryManager_Allocate(void* memMgr, uint64_t size, uint32_t align, bool aligned);
extern void MemoryManager_UpdateInitState(void* memMgr, uint32_t* fence);
extern void BSResource_EntryBase_ctor(void* entry, const BSResource::ID_14035f430& arID);
extern void* BSResource_DAP_Allocate(uint32_t size);
extern void BSResource_DAP_Deallocate(void* ptr);

namespace BSResource {

struct REntryCache_14035f430 {
    volatile long lock;
    uint32_t pad04;
    Entry_14035f430** pTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiGrowThreshold;
    uint32_t uiTotalAllocated;

    void LockRead(uint32_t& spins) {
        int32_t cur = lock & 0x7FFFFFFF;
        VolInt_14035f430 expected(cur);
        VolInt_14035f430 desired(cur + 1);
        long prev = _InterlockedCompareExchange(&lock, desired.v, expected.v);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            VolInt_14035f430 exp2(cur);
            VolInt_14035f430 des2(cur + 1);
            prev = _InterlockedCompareExchange(&lock, des2.v, exp2.v);
        }
    }

    bool UpgradeToWrite(uint32_t& spins) {
        VolInt_14035f430 desired((long)0x80000000);
        VolInt_14035f430 expected(1);
        bool ok = (_InterlockedCompareExchange(&lock, desired.v, expected.v) == 1);
        if (!ok) {
            _InterlockedDecrement(&lock);
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } else {
            _mm_mfence();
        }
        return ok;
    }

    void UnlockWrite() {
        VolInt_14035f430 zero(0);
        _mm_mfence();
        _InterlockedExchange(&lock, zero.v);
    }

    static void InsertIntoTable(Entry_14035f430** table, uint32_t cap, Entry_14035f430* entry) {
        uint32_t mask = cap - 1;
        uint32_t idx = entry->id.uiFile & mask;
        uint32_t probes = mask;
        do {
            if (!table[idx]) {
                table[idx] = entry;
                probes = 1;
            } else {
                idx = (idx * 5 + 1) & mask;
            }
        } while (--probes != 0);
    }

    Entry_14035f430* Acquire(const ID_14035f430& arID, void (&arFunctor)(const Entry_14035f430&));
};

// Acquires or creates a cached resource entry by ID, growing or purging tombstones as needed.
// src: PC_PDB_2019 0x14035f430
Entry_14035f430* REntryCache_14035f430::Acquire(const ID_14035f430& arID, void (&arFunctor)(const Entry_14035f430&)) {
    Entry_14035f430* pEntry = 0;
    struct { uint32_t n; } uiSpins = { 0 };

    do {
        LockRead(uiSpins.n);
        Entry_14035f430** ppSlot = BSResource_REntryCache_Search(this, arID, &DAT_1436d4358);
        if (ppSlot) {
            Entry_14035f430* pFound = *ppSlot;
            uint32_t bTombstone = (pFound == (Entry_14035f430*)&DAT_1436d4358);
            if (!bTombstone && pFound) {
                _InterlockedIncrement(&pFound->refCount);
                pEntry = pFound;
                _mm_mfence();
                _InterlockedDecrement(&lock);
                continue;
            }
            if (uiCount + 1 < uiGrowThreshold) {
                if (UpgradeToWrite(uiSpins.n)) {
                    pEntry = BSResource_REntryCache_Create(this, arID);
                    arFunctor(*pEntry);
                    if (uiCapacity > 0x20 && uiTombstones > (uiCapacity >> 1)) {
                        BSResource_REntryCache_RemoveTombstones(this);
                        InsertIntoTable(pTable, uiCapacity, pEntry);
                        ++uiCount;
                        ++uiTotalAllocated;
                    } else {
                        *ppSlot = pEntry;
                        uiTombstones -= bTombstone;
                        ++uiCount;
                        ++uiTotalAllocated;
                    }
                    UnlockWrite();
                }
                continue;
            }
        }

        if (UpgradeToWrite(uiSpins.n)) {
            uint32_t oldCap = uiCapacity;
            uint32_t newCap = oldCap + oldCap;
            Entry_14035f430** newTable = (Entry_14035f430**)BSResource_DAP_Allocate(newCap * 8);
            memset(newTable, 0, (size_t)newCap * 8);
            for (uint32_t i = 0; i < uiCapacity; ++i) {
                Entry_14035f430* e = pTable[i];
                if (e && e != (Entry_14035f430*)&DAT_1436d4358) {
                    InsertIntoTable(newTable, newCap, e);
                }
            }
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            Entry_14035f430* e = (Entry_14035f430*)MemoryManager_Allocate(DAT_1438cc980, sizeof(Entry_14035f430), 0, false);
            if (e) {
                BSResource_EntryBase_ctor(e, arID);
                e->pData18 = 0;
                e->pData20 = 0;
                e->uiFlags28 = 0;
                pEntry = e;
            } else {
                pEntry = 0;
            }
            arFunctor(*pEntry);
            InsertIntoTable(newTable, newCap, pEntry);
            BSResource_DAP_Deallocate(pTable);
            uiCapacity = newCap;
            pTable = newTable;
            uiTombstones = 0;
            uint32_t newThresh = (newCap * 2) / 3;
            if (newThresh < 16) {
                newThresh = 16;
            }
            ++uiCount;
            ++uiTotalAllocated;
            uiGrowThreshold = newThresh;
            UnlockWrite();
        }
    } while (!pEntry);

    return pEntry;
}

} // namespace BSResource
}   // namespace f4m_14035f430

// @f4 0x14035f7b0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryD   bsresourceentrycache.h:415
namespace f4m_14035f7c0 {
namespace BSResource {

struct FileID_14035f7c0 {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID_14035f7c0 : public FileID_14035f7c0 {
    uint32_t uiDir;
};

struct Entry_14035f7c0 {
    ID_14035f7c0 id;
    volatile long refCount;
    uint64_t pad10;
    void* pData18;
    void* pData20;
    void* pData28;
    uint32_t uiFlags30;
    uint32_t pad34;
};

struct VolInt_14035f7c0 {
    volatile long v;
    explicit VolInt_14035f7c0(long x) : v(x) {}
};

} // namespace BSResource

extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern uint32_t DAT_1436d4354;
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

extern BSResource::Entry_14035f7c0* BSResource_REntryCache_Create_2(void* self, const BSResource::ID_14035f7c0& arID);
extern void BSResource_REntryCache_RemoveTombstones_2(void* self);
extern BSResource::Entry_14035f7c0** BSResource_REntryCache_Search_2(void* self, const BSResource::ID_14035f7c0& arID, void* sentinel);
extern void* MemoryManager_Allocate(void* memMgr, uint64_t size, uint32_t align, bool aligned);
extern void MemoryManager_UpdateInitState(void* memMgr, uint32_t* fence);
extern void BSResource_EntryBase_ctor(void* entry, const BSResource::ID_14035f7c0& arID);
extern void* BSResource_DAP_Allocate(uint32_t size);
extern void BSResource_DAP_Deallocate(void* ptr);

namespace BSResource {

struct REntryCache_14035f7c0 {
    volatile long lock;
    uint32_t pad04;
    Entry_14035f7c0** pTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiGrowThreshold;
    uint32_t uiTotalAllocated;

    void LockRead(uint32_t& spins) {
        int32_t cur = lock & 0x7FFFFFFF;
        VolInt_14035f7c0 expected(cur);
        VolInt_14035f7c0 desired(cur + 1);
        long prev = _InterlockedCompareExchange(&lock, desired.v, expected.v);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            VolInt_14035f7c0 exp2(cur);
            VolInt_14035f7c0 des2(cur + 1);
            prev = _InterlockedCompareExchange(&lock, des2.v, exp2.v);
        }
    }

    bool UpgradeToWrite(uint32_t& spins) {
        VolInt_14035f7c0 desired((long)0x80000000);
        VolInt_14035f7c0 expected(1);
        bool ok = (_InterlockedCompareExchange(&lock, desired.v, expected.v) == 1);
        if (!ok) {
            _InterlockedDecrement(&lock);
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } else {
            _mm_mfence();
        }
        return ok;
    }

    void UnlockWrite() {
        VolInt_14035f7c0 zero(0);
        _mm_mfence();
        _InterlockedExchange(&lock, zero.v);
    }

    static void InsertIntoTable(Entry_14035f7c0** table, uint32_t cap, Entry_14035f7c0* entry) {
        uint32_t mask = cap - 1;
        uint32_t idx = entry->id.uiFile & mask;
        uint32_t probes = mask;
        do {
            if (!table[idx]) {
                table[idx] = entry;
                probes = 1;
            } else {
                idx = (idx * 5 + 1) & mask;
            }
        } while (--probes != 0);
    }

    Entry_14035f7c0* Acquire(const ID_14035f7c0& arID, void (&arFunctor)(const Entry_14035f7c0&));
};

// Acquires or creates a cached resource entry by ID, growing or purging tombstones as needed.
// src: PC_PDB_2019 0x14035f7c0
Entry_14035f7c0* REntryCache_14035f7c0::Acquire(const ID_14035f7c0& arID, void (&arFunctor)(const Entry_14035f7c0&)) {
    Entry_14035f7c0* pEntry = 0;
    struct { uint32_t n; } uiSpins = { 0 };

    do {
        LockRead(uiSpins.n);
        Entry_14035f7c0** ppSlot = BSResource_REntryCache_Search_2(this, arID, &DAT_1436d4354);
        if (ppSlot) {
            Entry_14035f7c0* pFound = *ppSlot;
            uint32_t bTombstone = (pFound == (Entry_14035f7c0*)&DAT_1436d4354);
            if (!bTombstone && pFound) {
                _InterlockedIncrement(&pFound->refCount);
                pEntry = pFound;
                _mm_mfence();
                _InterlockedDecrement(&lock);
                continue;
            }
            if (uiCount + 1 < uiGrowThreshold) {
                if (UpgradeToWrite(uiSpins.n)) {
                    pEntry = BSResource_REntryCache_Create_2(this, arID);
                    arFunctor(*pEntry);
                    if (uiCapacity > 0x20 && uiTombstones > (uiCapacity >> 1)) {
                        BSResource_REntryCache_RemoveTombstones_2(this);
                        InsertIntoTable(pTable, uiCapacity, pEntry);
                        ++uiCount;
                        ++uiTotalAllocated;
                    } else {
                        *ppSlot = pEntry;
                        uiTombstones -= bTombstone;
                        ++uiCount;
                        ++uiTotalAllocated;
                    }
                    UnlockWrite();
                }
                continue;
            }
        }

        if (UpgradeToWrite(uiSpins.n)) {
            uint32_t oldCap = uiCapacity;
            uint32_t newCap = oldCap + oldCap;
            Entry_14035f7c0** newTable = (Entry_14035f7c0**)BSResource_DAP_Allocate(newCap * 8);
            memset(newTable, 0, (size_t)newCap * 8);
            for (uint32_t i = 0; i < uiCapacity; ++i) {
                Entry_14035f7c0* e = pTable[i];
                if (e && e != (Entry_14035f7c0*)&DAT_1436d4354) {
                    InsertIntoTable(newTable, newCap, e);
                }
            }
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            Entry_14035f7c0* e = (Entry_14035f7c0*)MemoryManager_Allocate(DAT_1438cc980, sizeof(Entry_14035f7c0), 0, false);
            if (e) {
                BSResource_EntryBase_ctor(e, arID);
                e->pData18 = 0;
                e->pData20 = 0;
                e->pData28 = 0;
                e->uiFlags30 = 0;
                pEntry = e;
            } else {
                pEntry = 0;
            }
            arFunctor(*pEntry);
            InsertIntoTable(newTable, newCap, pEntry);
            BSResource_DAP_Deallocate(pTable);
            uiCapacity = newCap;
            pTable = newTable;
            uiTombstones = 0;
            uint32_t newThresh = (newCap * 2) / 3;
            if (newThresh < 16) {
                newThresh = 16;
            }
            ++uiCount;
            ++uiTotalAllocated;
            uiGrowThreshold = newThresh;
            UnlockWrite();
        }
    } while (!pEntry);

    return pEntry;
}

} // namespace BSResource
}   // namespace f4m_14035f7c0

// @f4 0x14035fb40
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryD   bsresourceentrycache.h:415
namespace f4m_14035fb50 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager *, int *);
void *BSResource_DAP_Allocate(unsigned);
void BSResource_DAP_Deallocate(void *);

template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void releaseWriter(T desired) {
    _mm_mfence();
    _InterlockedExchange((long *)&value, desired);
  }
  void decrement() { _InterlockedDecrement((long *)&value); }
  void increment() { _InterlockedIncrement((long *)&value); }
};
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool BSResource_SDirectory2_Retrieve(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void BSResource_EntryBase_ctor(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { BSResource_EntryBase_ctor(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> struct Entry : EntryBase {
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> struct EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> struct REntryCache {
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
class NiNode;
template <class T> struct NiPointer {
  T *ptr;
  NiPointer() : ptr(0) {}
};
namespace BGSCombinedCellGeometryDB {
class LoadTask;
namespace ModelDB {
struct DBTraits {
  struct StorageType {
    NiPointer<NiNode> spNode;
    NiPointer<LoadTask> spOwner;
  };
};
} // namespace ModelDB
} // namespace BGSCombinedCellGeometryDB
namespace BSResource {
typedef EntryCacheTraits<
    BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,
    EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,
                  EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
template <class E> struct CursorInitializer {
  SDirectory2::Cursor *&cursor;
  void operator()(E &entry) const {
    SDirectory2::BSResource_SDirectory2_Retrieve(*cursor, entry.pStream);
  }
};
extern ResourceEntry DAT_1436d4354;
ResourceEntry **BSResource_REntryCache_Search_2(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create_2(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones_2(Cache *);

// src: PC_PDB_2019 0x14035fb50
template <>
template <>
ResourceEntry *Cache::Acquire<CursorInitializer<ResourceEntry>>(
    const ID &arID, const CursorInitializer<ResourceEntry> &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search_2(this, arID, &DAT_1436d4354);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &DAT_1436d4354;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create_2(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones_2(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &DAT_1436d4354)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      BSResource_DAP_Deallocate(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace f4m_14035fb50

// @f4 0x14035fef0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTr   bsresourceentrycache.h:415
namespace f4m_14035ff00 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager *, int *);
void *BSResource_DAP_Allocate(unsigned);
void BSResource_DAP_Deallocate(void *);

template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void releaseWriter(T desired) {
    _mm_mfence();
    _InterlockedExchange((long *)&value, desired);
  }
  void decrement() { _InterlockedDecrement((long *)&value); }
  void increment() { _InterlockedIncrement((long *)&value); }
};
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool BSResource_SDirectory2_Retrieve(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void BSResource_EntryBase_ctor(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { BSResource_EntryBase_ctor(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> struct Entry : EntryBase {
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> struct EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> struct REntryCache {
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
namespace BGSCombinedCellGeometryDB {
struct DBTraits;
struct Data;
} // namespace BGSCombinedCellGeometryDB
namespace BSResource {
typedef EntryCacheTraits<
    BGSCombinedCellGeometryDB::Data *,
    EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,
                  EntryDB<BGSCombinedCellGeometryDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
template <class E> struct CursorInitializer {
  SDirectory2::Cursor *&cursor;
  void operator()(E &entry) const {
    SDirectory2::BSResource_SDirectory2_Retrieve(*cursor, entry.pStream);
  }
};
extern ResourceEntry DAT_1436d4358;
ResourceEntry **BSResource_REntryCache_Search(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones(Cache *);

// src: PC_PDB_2019 0x14035ff00
template <>
template <>
ResourceEntry *Cache::Acquire<CursorInitializer<ResourceEntry>>(
    const ID &arID, const CursorInitializer<ResourceEntry> &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search(this, arID, &DAT_1436d4358);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &DAT_1436d4358;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &DAT_1436d4358)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      BSResource_DAP_Deallocate(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace f4m_14035ff00

// @f4 0x1403602a0
// BSTObjectArena<BSTTuple<BGSCombinedCellGeometryDB::CDXInfoKey,NiPointer<BGSCombinedCellGeometryDB::LoadTask> >,BSTObjectArenaScrapAlloc,32>::Add<BGSCombinedCellGeometryDB::CDXInfoKey,BGSCombinedCellGe   bstobjectarena.h:207
namespace f4m_1403602b0 {
// addr: 0x1403602b0
// src: reasoned; arena add of a key and a counted task pointer, inferred from the access pattern

class LoadTask1403602b0
{
public:
    virtual ~LoadTask1403602b0();
    char unk08[0x30 - 0x08];
    volatile long refCount;   // 30
};

class KeyInfo1403602b0
{
public:
    KeyInfo1403602b0(const KeyInfo1403602b0& o) : a(o.a), b(o.b) {}
    uint64_t a;
    uint64_t b;
};

class TaskPtr1403602b0
{
public:
    TaskPtr1403602b0(LoadTask1403602b0* p) : m_pObject(p)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->refCount);
    }
    TaskPtr1403602b0(const TaskPtr1403602b0& o) : m_pObject(o.m_pObject)
    {
        if (o.m_pObject)
            _InterlockedIncrement(&o.m_pObject->refCount);
        m_pObject = o.m_pObject;
    }
    ~TaskPtr1403602b0()
    {
        if (m_pObject) {
            if (_InterlockedDecrement(&m_pObject->refCount) == 0)
                delete m_pObject;
        }
    }
    LoadTask1403602b0* m_pObject;
};

struct Tuple1403602b0
{
    Tuple1403602b0(const KeyInfo1403602b0& a, const TaskPtr1403602b0& b) : key(a), task(b) {}
    KeyInfo1403602b0 key;
    TaskPtr1403602b0 task;
};

struct Arena1403602b0
{
    unsigned int BSTObjectArena_Add(KeyInfo1403602b0 k, LoadTask1403602b0* t);
    void* BSTObjectArena_Reserve();
    char unk00[0x38];
    unsigned int count;   // 38
};

unsigned int Arena1403602b0::BSTObjectArena_Add(KeyInfo1403602b0 k, LoadTask1403602b0* t)
{
    void* p;
    (p = BSTObjectArena_Reserve()) ? new (p) Tuple1403602b0(k, t) : 0;
    return count - 1;
}
}   // namespace f4m_1403602b0

// @f4 0x140360380
// BSCRC32::CRC<BSGeometry *>   bscrc32.h:107
namespace f4m_140360390 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140360390

// @f4 0x1403603a0
// BSCRC32::CRC<BSGeometry *>   bscrc32.h:96
namespace f4m_1403603b0 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_1403603b0

// @f4 0x1403603d0
// BSTBTreePolicy<TESBoundObject *,TESBoundObject *,BSTScrapSet<TESBoundObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearEachImpl<BSTBTreePolicy<TESBoundObject *,TESBoundObject *,BSTScrapSet<TESBou   bstbtree.h:359
namespace f4m_1403603e0 {
// A node in the B-tree policy.  // src: PDB 1.10.155
struct BTreePolicyNode
{
    void* Entries[6];
    BTreePolicyNode* pNodes[7];
    unsigned int uiUsedEntries;
};

// BSTBTreePolicy<TESBoundObject*,TESBoundObject*,BSTScrapSet<TESBoundObject*>::Entry,BSTObjectArenaScrapAlloc,128,0>.  // src: PDB 1.10.155
struct BTreePolicy
{
    void* pScrapHeap;
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    BTreePolicyNode* pRoot;
    BTreePolicyNode* pAvailNodes;
};

struct NoOpFunctor  // src: PDB 1.10.155
{
};

void BSTBTreePolicy_ClearNode(BTreePolicy*, BTreePolicyNode**, NoOpFunctor*, bool);
void BSTObjectArenaScrapAlloc_Deallocate(BTreePolicy*, void*);

// BSTBTreePolicy<...>::ClearEachImpl<NoOpFunctor>  // src: PDB 1.10.155
void BSTBTreePolicy_ClearEachImpl(BTreePolicy* policy, NoOpFunctor* arFunctor, bool abFreeMemory)
{
    BSTBTreePolicy_ClearNode(policy, &policy->pRoot, arFunctor, abFreeMemory);
    if (abFreeMemory)
    {
        BTreePolicyNode* pAvailNodes = policy->pAvailNodes;
        while (pAvailNodes)
        {
            BTreePolicyNode* node = pAvailNodes;
            pAvailNodes = pAvailNodes->pNodes[0];
            BSTObjectArenaScrapAlloc_Deallocate(policy, node);
        }
    }
    policy->uiActiveEntry = 0;
}
}   // namespace f4m_1403603e0

// @f4 0x140360430
// BSTBTreePolicy<TESBoundObject *,TESBoundObject *,BSTScrapSet<TESBoundObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearNode<BSTBTreePolicy<TESBoundObject *,TESBoundObject *,BSTScrapSet<TESBoundOb   bstbtree.h:1145
namespace f4m_140360440 {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode(owner, child, context, release);
        }
        if (release) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *slot = 0;
}
}   // namespace f4m_140360440

// @f4 0x140360510
// BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager,BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey,BGSCombinedCellGeometryDB::CDXInfoKey,4096>,3>::CursorClearEach<BSBTreeFile::BPTree   bstbtreefile.h:1129
namespace f4m_140360520 {
// src: PC_PDB_2019 0x140360520

namespace BSBTreeFile {

class MemoryPager {
public:
    void DeallocatePage(void* page);
};

template <class Value, class Key, int PageSize>
struct PGFSEDL {};

template <class FilePolicy, class Layout, int MaxDepth>
class BPTree : public Layout {
    
    struct Record {
        unsigned __int64 uiKey;
        unsigned __int64 uiValue;
    };

    struct Page {
        union {
            unsigned char records[255 * sizeof(Record)];
            struct {
                unsigned char keys[0xaa0];
                Page* children[171];
            } branch;
        } data;
        unsigned pageState;
        unsigned countFlags;

        Page* AsBranch()
        {
            return countFlags & 0x80000000u ? 0 : this;
        }

        void ClearLeaf()
        {
            const unsigned count = countFlags & 0x7fffffffu;
            Record* records = reinterpret_cast<Record*>(data.records);
            for (unsigned i = 0; i < count; ++i)
                records[i].~Record();
            countFlags = 0x80000000u;
        }
    };

    typedef Page* PagePtr;
    FilePolicy* pFPol;
    PagePtr pRoot;
    unsigned __int64 uiRootPageIndex;
    unsigned uiActive;
    unsigned uiDepth;

public:
    struct Cursor {
        struct PageEntry {
            PagePtr page;
            unsigned __int64 pageIndex;

            void Assign(PagePtr const& child)
            {
                page = child;
                pageIndex = reinterpret_cast<unsigned __int64>(child);
            }

            void Clear()
            {
                page = 0;
                pageIndex = 0;
            }
        };

        PageEntry PageA[MaxDepth];
        unsigned uiPosA[MaxDepth];
        unsigned uiDepth;
    };

    struct NOOPFunctor {};

    template <class Functor>
    void CursorClearEach(Cursor& arCursor, Functor& arFunctor);
};

}

namespace BGSCombinedCellGeometryDB {

class CDXInfoKey;

namespace CDX {
class Pager : public BSBTreeFile::MemoryPager {};
}

}

typedef BSBTreeFile::BPTree<
    BGSCombinedCellGeometryDB::CDX::Pager,
    BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>,
    3> CDXTree;


template <>
template <>
void CDXTree::CursorClearEach<CDXTree::NOOPFunctor>(Cursor& arCursor, NOOPFunctor&)
{
    static_assert(sizeof(Page) == 4096, "page size");
    static_assert(offsetof(Page, data.branch.children) == 0xaa0, "children");
    static_assert(offsetof(Page, countFlags) == 0xffc, "count");
    static_assert(offsetof(Cursor, uiDepth) == 0x3c, "cursor depth");
    static_assert(offsetof(CDXTree, pRoot) == 8, "root");
    static_assert(offsetof(CDXTree, uiRootPageIndex) == 0x10, "root index");
    static_assert(offsetof(CDXTree, uiDepth) == 0x1c, "tree depth");
    if (uiDepth > 1) {
        unsigned level = 0;
        if (arCursor.PageA[0].page != pRoot) {
            arCursor.PageA[0].page = pRoot;
            arCursor.PageA[0].pageIndex = uiRootPageIndex;
        }

        do {
            Page* branch = arCursor.PageA[level].page->AsBranch();
            if (branch) {
                arCursor.uiPosA[level] = 0;
                ++level;
                if (arCursor.PageA[level].pageIndex != reinterpret_cast<unsigned __int64>(branch->data.branch.children[0])) {
                    arCursor.PageA[level].page = branch->data.branch.children[0];
                    arCursor.PageA[level].pageIndex = reinterpret_cast<unsigned __int64>(branch->data.branch.children[0]);
                }
            } else {
                arCursor.uiPosA[level] = 0;
                ++level;
            }
        } while (level < uiDepth);
        --level;

        bool finished = false;
        while (!finished) {
            Cursor::PageEntry& leaf = arCursor.PageA[level];
            leaf.page->ClearLeaf();
            pFPol->DeallocatePage(leaf.page);
            leaf.Clear();

            bool descended = false;
            --level;
            do {
                unsigned next = arCursor.uiPosA[level] + 1;
                Page* page = arCursor.PageA[level].page;
                if (next <= page->countFlags) {
                    Page* branch = page->AsBranch();
                    unsigned depth = level;
                    do {
                        arCursor.uiPosA[depth] = next;
                        ++depth;
                        arCursor.PageA[depth].Assign(branch->data.branch.children[next]);
                        branch = arCursor.PageA[depth].page->AsBranch();
                        next = 0;
                    } while (branch);
                    level = depth;
                    descended = true;
                } else {
                    if (level == 0) {
                        finished = true;
                        break;
                    }
                    Cursor::PageEntry& parent = arCursor.PageA[level];
                    page->countFlags = 0;
                    pFPol->DeallocatePage(parent.page);
                    parent.Clear();
                    --level;
                }
            } while (!descended);
        }

        unsigned i = 1;
        do {
            arCursor.PageA[i].pageIndex = 0;
            arCursor.uiPosA[i] = 0;
        } while (++i < uiDepth);
    } else {
        pRoot->ClearLeaf();
    }

    pRoot->countFlags = 0x80000000u;
    arCursor.uiDepth = 1;
    uiDepth = 1;
    uiActive = 0;
}
}   // namespace f4m_140360520

// @f4 0x1403606d0
// BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>::DemandUserCreate<<lambda_58464e6e30f5ff8d353d1599f83a6e5e> >   bsresourceentrydb.h:1641
namespace f4m_1403606e0 {
extern "C" int BSResource_EntryDBBaseUtil_DemandUserCreateAction(void* self);
extern "C" void* BGSCombinedCellGeometryDB_LoadTask_CreateData(void* self);
extern "C" void BSResource_EntryDBBaseUtil_PostDemandEntryAction(void* self);

struct Cls_1403606e0 {
    uint8_t unk00[0x20];
    void* unk20;
};

extern "C" bool BSResource_EntryDB_DemandUserCreate(void* a, Cls_1403606e0** b, void** c)
{
    void* p = *reinterpret_cast<void**>(b);
    if (p != nullptr && BSResource_EntryDBBaseUtil_DemandUserCreateAction(p) == 1) {
        void* r = BGSCombinedCellGeometryDB_LoadTask_CreateData(*c);
        (*b)->unk20 = r;
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(*b);
        return true;
    }
    return false;
}
}   // namespace f4m_1403606e0

// @f4 0x140360730
// BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>::DemandUserCreate<<lambda_8624987c54e848cfa2e8961a216f1424> >   bsresourceentrydb.h:1641
namespace f4m_140360740 {
struct SourceObject;

// Object that caches a resolved pointer at +0x20.
struct CachedTarget
{
    uint8_t header[0x20];
    void* resolved;  // 0x20
};

int BSResource_EntryDBBaseUtil_DemandUserCreateAction(CachedTarget* target);
void* BGSCombinedCellGeometryDB_LoadTask_CreateData(SourceObject* source);
void BSResource_EntryDBBaseUtil_PostDemandEntryAction(CachedTarget* target);

struct TargetResolver
{
    bool BSResource_EntryDB_DemandUserCreate_2(CachedTarget** target, SourceObject** source);
};

// When the target is in state 1, stores the value resolved from the source in it and finishes it.
bool TargetResolver::BSResource_EntryDB_DemandUserCreate_2(CachedTarget** target, SourceObject** source)
{
    if (*target && BSResource_EntryDBBaseUtil_DemandUserCreateAction(*target) == 1)
    {
        (*target)->resolved = BGSCombinedCellGeometryDB_LoadTask_CreateData(*source);
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(*target);
        return true;
    }
    return false;
}
}   // namespace f4m_140360740

// @f4 0x140360890
// BSTBTreePolicy<TESBoundObject *,TESBoundObject *,BSTScrapSet<TESBoundObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<TESBoundObject *,TESBoundObject *,BSTScrapSet<TESBound   bstbtree.h:531
namespace f4m_1403608a0 {
struct ScrapKey;
namespace PointerScrapSet {
typedef ScrapKey *Key;
struct Entry {
  Key key;
  Entry() {}
  Entry(const Entry &o) : key(o.key) {}
  Entry(Key v) : key(v) {}
  operator Key() const { return key; }
};
struct TreeNode {
  Entry keys[6];
  TreeNode *children[7];
  unsigned size;
  void BSTBTreePolicy_ShiftRight(unsigned, unsigned);
  void BSTBTreePolicy_MoveToNode(unsigned, TreeNode *, unsigned, unsigned);
};
struct Promotion {
  Entry key;
  TreeNode *right;
  void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(TreeNode *, unsigned);
};
struct ExistingValue {
  void *visitor;
  unsigned countAdded;
};
struct ScrapTree {
  TreeNode *BSTBTreePolicy_NewNode();
  bool BSTBTreePolicy_InsertEntry(TreeNode *, unsigned &, Promotion &, const Entry &, void *,
                     ExistingValue &, bool);
};
bool ScrapTree::BSTBTreePolicy_InsertEntry(TreeNode *node, unsigned &split,
                              Promotion &result, const Entry &key, void *value,
                              ExistingValue &existing, bool unique) {
  unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    unsigned mid = (lo + hi) >> 1;
    if (key.key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi] == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  Promotion incoming;
  incoming.right = 0;
  TreeNode *child = node->children[hi];
  if (child) {
    bool ok =
        BSTBTreePolicy_InsertEntry(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.key = key;
    split = 1;
  }
  if (size < 6) {
    node->BSTBTreePolicy_ShiftRight(hi, size);
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  TreeNode *right = BSTBTreePolicy_NewNode();
  if (hi < 3) {
    result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry(node, 2);
    unsigned n = 2 - hi;
    if (n) {
      size_t bytes = n * sizeof(Key);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = n * sizeof(TreeNode *);
      memmove_s(node->children + hi + 2, bytes, node->children + hi + 1, bytes);
    }
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, sizeof(Key) * 3, node->keys + 3, sizeof(Key) * 3);
    memcpy_s(right->children + 1, sizeof(TreeNode *) * 3, node->children + 4,
             sizeof(TreeNode *) * 3);
  } else {
    unsigned dest = 0;
    unsigned shift = hi - 3;
    if (shift) {
      result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry(node, 3);
      unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode(0, node, 4, prefix);
      new (right->keys + prefix) Entry(incoming.key);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.key.key = incoming.key.key;
      result.right = incoming.right;
    }
    if (dest < 3)
      right->BSTBTreePolicy_MoveToNode(dest, node, 3 + dest, 3 - dest);
  }
  node->size = 3;
  right->size = 3;
  right->children[0] = result.right;
  result.right = right;
  return true;
}

} // namespace PointerScrapSet
}   // namespace f4m_1403608a0

// @f4 0x140360b70
// BSTBTreePolicy<TESBoundObject *,TESBoundObject *,BSTScrapSet<TESBoundObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<TESBoundObject *,TESBoundObject *,BSTScrapSet<TESBound   bstbtree.h:461
namespace f4m_140360b80 {
// Stand-ins (Q5 flagged until include/ has these).
struct Node140360b80 {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node140360b80* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls140360b80 {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node140360b80* f18;   // +0x18
};

struct A140360b80 {
    void* f0;
    void* f8;
};

struct S140360b80 {
    uint64_t f0;
    int f8;
};

extern bool BSTBTreePolicy_InsertEntry(Cls140360b80*, Node140360b80*, int*, A140360b80*, void*, void*, S140360b80*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(Cls140360b80*, int);

bool BSTBTreePolicy_InsertEntry_2(Cls140360b80* self, Node140360b80** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node140360b80* cur = *pp;
    A140360b80 a;
    a.f8 = 0;
    int status = 0;
    S140360b80 s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = BSTBTreePolicy_InsertEntry(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node140360b80* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node140360b80*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = a.f0;
        n->f38 = a.f8;
        *pp = n;
    }
    self->f8 += s.f8;
    return ok;
}
}   // namespace f4m_140360b80

// @f4 0x140360c50
// BSTBTreePolicy<TESBoundObject *,TESBoundObject *,BSTScrapSet<TESBoundObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntryAtRoot<BSTBTreePolicy<TESBoundObject *,TESBoundObject *,BSTScrapSet<TE   bstbtree.h:507
namespace f4m_140360c60 {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_2(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_2(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_140360c60

// @f4 0x140360cf0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::Entr   bstintrusiverbtree.h:45
namespace f4m_140360d00 {
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt28(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[3]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[2]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[2]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[5] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[2] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[5] & ~uintptr_t(1));
            }
        }
    }
    return result;
}
}   // namespace f4m_140360d00

// @f4 0x140360d60
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<NiNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:962
namespace f4m_140360d70 {
extern MemoryManager DAT_1438cc980;  // the memory manager
extern int DAT_1438cce00;            // its initialisation state (2 once set up)
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The memory manager, set up on first use.
inline MemoryManager& GetMemoryManager_140360d70()
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return DAT_1438cc980;
}

// A reference-counted object (count at +8) that deletes itself through its second virtual.
class RefObject_140360d70
{
public:
	virtual ~RefObject_140360d70();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;  // 08
};

// A counted pointer that releases its object when destroyed.
struct RefPointer_140360d70
{
	RefObject_140360d70* m_object;

	~RefPointer_140360d70()
	{
		if (m_object)
			m_object->DecRefCount();
	}
};

// One entry of the hash map: key, counted value, next entry in its chain (null when the slot is free).
struct HashMapEntry_140360d70
{
	void* m_key;                        // 00
	RefPointer_140360d70 m_value;       // 08
	HashMapEntry_140360d70* m_next;     // 10
};

// A hash map of counted values whose entries come from the memory manager.
struct HashMap_140360d70
{
	uint32_t m_unk00;                   // 00
	uint32_t m_capacity;                // 04
	uint32_t m_free;                    // 08
	uint32_t m_good;                    // 0C
	const void* m_sentinel;             // 10
	void* m_allocator;                  // 18
	HashMapEntry_140360d70* m_entries;  // 20

	void BSTScatterTableBase_KillTable(void (*a_visit)(HashMapEntry_140360d70*, RefPointer_140360d70*), bool a_freeEntries);
};

// Empties the map: every used entry is handed to a_visit, unlinked and its value released; with a_freeEntries the
// entry array goes back to the memory manager and the capacity becomes zero. The free and good counts are reset.
void HashMap_140360d70::BSTScatterTableBase_KillTable(void (*a_visit)(HashMapEntry_140360d70*, RefPointer_140360d70*), bool a_freeEntries)
{
	if (m_entries)
	{
		HashMapEntry_140360d70* entry = m_entries;
		for (uint32_t count = m_capacity; count; ++entry)
		{
			--count;
			if (entry->m_next)
			{
				a_visit(entry, &entry->m_value);
				RefObject_140360d70* object = entry->m_value.m_object;
				entry->m_next = 0;
				if (object)
					object->DecRefCount();
			}
		}
		if (a_freeEntries)
		{
			HashMapEntry_140360d70* entries = m_entries;
			GetMemoryManager_140360d70().Deallocate(entries, false);
			m_capacity = 0;
			m_entries = 0;
		}
	}
	else
		m_capacity = 0;
	m_free = m_capacity;
	m_good = m_capacity;
}
}   // namespace f4m_140360d70

// @f4 0x140360e30
// BSTScatterTableBase<BSTScatterTableTraits<BSGeometry *,NiPointer<BSFadeNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGeometry *>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:962
namespace f4m_140360e40 {
extern MemoryManager DAT_1438cc980;  // the memory manager
extern int DAT_1438cce00;            // its initialisation state (2 once set up)
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The memory manager, set up on first use.
inline MemoryManager& GetMemoryManager_140360e40()
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return DAT_1438cc980;
}

// A reference-counted object (count at +8) that deletes itself through its second virtual.
class RefObject_140360e40
{
public:
	virtual ~RefObject_140360e40();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;  // 08
};

// A counted pointer that releases its object when destroyed.
struct RefPointer_140360e40
{
	RefObject_140360e40* m_object;

	~RefPointer_140360e40()
	{
		if (m_object)
			m_object->DecRefCount();
	}
};

// One entry of the hash map: key, counted value, next entry in its chain (null when the slot is free).
struct HashMapEntry_140360e40
{
	void* m_key;                        // 00
	RefPointer_140360e40 m_value;       // 08
	HashMapEntry_140360e40* m_next;     // 10
};

// A hash map of counted values whose entries come from the memory manager.
struct HashMap_140360e40
{
	uint32_t m_unk00;                   // 00
	uint32_t m_capacity;                // 04
	uint32_t m_free;                    // 08
	uint32_t m_good;                    // 0C
	const void* m_sentinel;             // 10
	void* m_allocator;                  // 18
	HashMapEntry_140360e40* m_entries;  // 20

	void BSTScatterTableBase_KillTable_2(void (*a_visit)(HashMapEntry_140360e40*, RefPointer_140360e40*), bool a_freeEntries);
};

// Empties the map: every used entry is handed to a_visit, unlinked and its value released; with a_freeEntries the
// entry array goes back to the memory manager and the capacity becomes zero. The free and good counts are reset.
void HashMap_140360e40::BSTScatterTableBase_KillTable_2(void (*a_visit)(HashMapEntry_140360e40*, RefPointer_140360e40*), bool a_freeEntries)
{
	if (m_entries)
	{
		HashMapEntry_140360e40* entry = m_entries;
		for (uint32_t count = m_capacity; count; ++entry)
		{
			--count;
			if (entry->m_next)
			{
				a_visit(entry, &entry->m_value);
				RefObject_140360e40* object = entry->m_value.m_object;
				entry->m_next = 0;
				if (object)
					object->DecRefCount();
			}
		}
		if (a_freeEntries)
		{
			HashMapEntry_140360e40* entries = m_entries;
			GetMemoryManager_140360e40().Deallocate(entries, false);
			m_capacity = 0;
			m_entries = 0;
		}
	}
	else
		m_capacity = 0;
	m_free = m_capacity;
	m_good = m_capacity;
}
}   // namespace f4m_140360e40

// @f4 0x140360f00
// BSResource::EntryBucketQueue<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryDB<BGSC   bsresourceentryqueue.h:275
namespace f4m_140360f10 {
extern "C" __declspec(dllimport) void Sleep(unsigned long);

struct Node_140360f10
{
    char pad[0x18];
    Node_140360f10* next;               // 0x18
};

struct Bucket_140360f10
{
    volatile long lock;                 // 0x00
    Node_140360f10* head;               // 0x08
    Node_140360f10** tail;              // 0x10
};

struct Queue_140360f10
{
    Bucket_140360f10 buckets[4];        // 0x00
    volatile long cursor;               // 0x60
};

struct Target_140360f10
{
    void* object;
};

void BSResource_EntryDBBase_ReleaseEntry(void* object, Node_140360f10* node, uint32_t index) throw();

void BSResource_EntryBucketQueue_Process(Queue_140360f10* queue, Target_140360f10* target)
{
    uint32_t index;
    do
    {
        index = (uint32_t)queue->cursor;
    } while (_InterlockedCompareExchange(&queue->cursor, (index + 1) & 3, index) != index);

    Bucket_140360f10* bucket = &queue->buckets[index];
    Node_140360f10* node = 0;
    bool more;
    do
    {
        unsigned spins = 0;
        while (_InterlockedCompareExchange(&bucket->lock, 1, 0) != 0)
        {
            if (spins < 10000)
            {
                ++spins;
                Sleep(0);
            }
            else
                Sleep(1);
        }
        _mm_mfence();
        Node_140360f10* first = bucket->head;
        if (first)
        {
            node = first;
            bucket->head = first->next;
            first->next = 0;
            more = true;
            if (bucket->head == 0)
                bucket->tail = &bucket->head;
        }
        else
            more = false;
        _mm_mfence();
        _InterlockedExchange(&bucket->lock, 0);
        if (more)
            BSResource_EntryDBBase_ReleaseEntry(target->object, node, index);
    } while (more);
}
}   // namespace f4m_140360f10

// @f4 0x140360ff0
// BSResource::EntryBucketQueue<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>    bsresourceentryqueue.h:275
namespace f4m_140361000 {
// An intrusive work item queued on a per-bucket list.  src: reasoned name (the
// list unlinks an item whose forward link lives at offset 0x18).
struct TaskItem {
    uint8_t reserved[0x18];
    TaskItem* next;
};

// One of the 128 locked buckets in the dispatch table.
struct TaskBucket {
    volatile long lock;
    uint32_t reserved;
    TaskItem* head;
    TaskItem** tail;
};

// The dispatch table: buckets followed by the round-robin bucket selector.
struct TaskQueue {
    TaskBucket buckets[128];
    volatile long selector;
};

// First field of the completion context is the object handed to the callback.
struct TaskContext {
    void* receiver;
};

extern "C" void BSResource_EntryDBBase_ReleaseEntry_2(void* receiver, TaskItem* item, uint32_t index);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern "C" void BSResource_EntryBucketQueue_Process_2(TaskQueue* queue, TaskContext* context)
{
    uint32_t index;
    do {
        index = (uint32_t)queue->selector;
    } while (_InterlockedCompareExchange(&queue->selector, (long)((index + 1) & 0x7f), (long)index) != (long)index);

    TaskBucket* bucket = &queue->buckets[index];
    TaskItem* item = nullptr;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(&bucket->lock, 1, 0) != 0) {
            if (spins < 10000u) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }

        _mm_mfence();
        TaskItem* current = bucket->head;
        uint8_t found = (uint8_t)(uintptr_t)current;
        if (current != nullptr) {
            bucket->head = current->next;
            current->next = nullptr;
            item = current;
            found = 1;
            if (bucket->head == nullptr) {
                bucket->tail = &bucket->head;
            }
        }
        _mm_mfence();
        _InterlockedExchange(&bucket->lock, 0);

        if (found == 0) {
            break;
        }
        BSResource_EntryDBBase_ReleaseEntry_2(context->receiver, item, index);
    }
}
}   // namespace f4m_140361000

// @f4 0x140361180
// BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>::ProcessBusyHandles<<lambda_b6433731229dfb31fb439b39b43d46eb> >   bsqueuedresourcecollection.h:192
namespace f4m_140361190 {
struct RefTarget {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

struct Slot {
    RefTarget* target;
    uint32_t field_08;
    uint32_t field_0c;
    uint32_t next;
    uint32_t field_14;
};

struct SlotArray {
    uint32_t capacity;
    Slot* heapSlots;

    Slot* at(uint32_t index)
    {
        Slot* base = (capacity & 0x80000000) ? reinterpret_cast<Slot*>(&heapSlots) : heapSlots;
        return base + index;
    }
};

struct SlotTable {
    uint8_t field_00[0x78];
    int32_t count;
    uint8_t field_7c[0xc];
    SlotArray slots;
    uint8_t field_98[0x30];
    uint32_t firstUsed;
};

extern char* DAT_1458d08a8;
void BSResource_EntryDBBase_ForceLoadEntry_2(void* owner, RefTarget* target);

// Releases every used slot of the table in chain order and returns the remaining count.
int BSQueuedResourceCollection_ProcessBusyHandles(SlotTable* table)
{
    uint32_t& head = table->firstUsed;
    uint32_t index = head;
    if (index != 0xffffffff) {
        do {
            RefTarget* first = table->slots.at(index)->target;
            if (first) {
                uint32_t firstKind = first->flags & 0x70000000;
                if (firstKind == 0x10000000 || firstKind == 0x20000000) {
                    RefTarget* target = table->slots.at(index)->target;
                    char* owner = DAT_1458d08a8;
                    uint32_t kind = target->flags & 0x70000000;
                    if (kind == 0x10000000 || kind == 0x20000000) {
                        BSResource_EntryDBBase_ForceLoadEntry_2(owner + 0x100, target);
                        target->flags;
                    }
                }
            }
            index = table->slots.at(index)->next;
            head = index;
            --table->count;
        } while (index != 0xffffffff);
    }
    return table->count;
}
}   // namespace f4m_140361190

// @f4 0x140361280
// BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>::ProcessBusyHandles<<lambda_f095721bbc687f31d22cc47226107e81> >   bsqueuedresourcecollection.h:192
namespace f4m_140361290 {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void BSResource_Streamer_RescheduleEntry_3(void*, void*, uint32_t);
}
extern void* DAT_1458d08a8;

struct Element141c9e280 {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item141c9e280 {
    char pad[0xc];
    uint32_t state;
};

struct Group141c9e280 {
    char pad1[0x78];
    uint32_t count;
    char pad2[0xc];
    uint32_t flags;
    void* array;
    char pad3[0x30];
    uint32_t index;
};

uint32_t BSQueuedResourceCollection_ProcessBusyHandles_2(Group141c9e280* self, uint32_t* value)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element141c9e280* d1 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item141c9e280*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d2 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    BSResource_Streamer_RescheduleEntry_3((char*)DAT_1458d08a8 + 0x200, item2, *value);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d3 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element141c9e280* d4 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace f4m_140361290

// @f4 0x140361410
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::Entr   bstintrusiverbtree.h:547
namespace f4m_140361420 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_2(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(root, *parent);
        sibling = (*parent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_2(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_140361420

// @f4 0x140361550
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::Entr   bstintrusiverbtree.h:547
namespace f4m_140361560 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_2(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_2(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateRight(root, *parent);
        sibling = (*parent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_2(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_140361560

// @f4 0x140361690
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::Entr   bstintrusiverbtree.h:491
namespace f4m_1403616a0 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_1403616a0

// @f4 0x1403617e0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::Entr   bstintrusiverbtree.h:491
namespace f4m_1403617f0 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_2(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_right;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace f4m_1403617f0

// @f4 0x140361930
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::Entr   bstintrusiverbtree.h:436
namespace f4m_140361940 {
struct TreeNode
{
    uintptr_t key;
    void* value;
    TreeNode* left;
    TreeNode* right;
    void* payload;
    uintptr_t parentAndColor;

    TreeNode* Parent() const
    {
        return reinterpret_cast<TreeNode*>(parentAndColor & ~uintptr_t(1));
    }

    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uintptr_t>(parent);
    }
};

struct RedBlackTree
{
    TreeNode* root;
};

void BSTIntrusiveRBTree_Rotate_2(RedBlackTree* tree, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* parent = node->Parent();
    TreeNode* innerChild = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = innerChild;
    if (innerChild)
    {
        innerChild->SetParent(node);
    }
    if (!parent)
    {
        tree->root = pivot;
    }
    else if (parent->left == node)
    {
        parent->left = pivot;
    }
    else
    {
        parent->right = pivot;
    }
    pivot->SetParent(parent);
}
}   // namespace f4m_140361940

// @f4 0x1403619a0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::Entr   bstintrusiverbtree.h:436
namespace f4m_1403619b0 {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt28_1403619b0(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[2]);
    const uintptr_t oldParentAndColor = node[5];
    const uintptr_t moved = pivot[3];
    pivot[3] = reinterpret_cast<uintptr_t>(node);
    node[5] = (node[5] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[2] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[5] = (child[5] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[3] == original) {
        parent[3] = replacement;
    } else {
        parent[2] = replacement;
    }
    pivot[5] = (pivot[5] & 1) | oldParent;
}
}   // namespace f4m_1403619b0

// @f4 0x140361a10
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<NiNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:438
namespace f4m_140361a20 {
struct NiRefObj_140361a20 {
    virtual ~NiRefObj_140361a20();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_140361a20 {
    NiRefObj_140361a20* ptr;

    __forceinline NiPtr_140361a20& operator=(const NiPtr_140361a20& other) {
        NiRefObj_140361a20* old = ptr;
        NiRefObj_140361a20* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr_140361a20(const NiPtr_140361a20& other) : ptr(other.ptr) {
        NiRefObj_140361a20* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_140361a20 {
    uint32_t key;
    NiPtr_140361a20 value;
    ScatterEntry_140361a20* next;

    ScatterEntry_140361a20(const uint32_t& newKey, const NiPtr_140361a20& newValue, ScatterEntry_140361a20* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140361a20;
extern ScatterEntry_140361a20* BSTScatterTableKernel_GetNewEntry(ScatterTable_140361a20* table, ScatterEntry_140361a20* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140361a20 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140361a20* sentinel;

    bool SetAt(ScatterEntry_140361a20* entries, uint32_t hash, const uint32_t* key, const NiPtr_140361a20* value);
};

// src: PC_PDB_2019 0x140361a20
bool ScatterTable_140361a20::SetAt(ScatterEntry_140361a20* entries, uint32_t hash, const uint32_t* key, const NiPtr_140361a20* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140361a20* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140361a20(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140361a20* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140361a20* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_140361a20* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140361a20(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140361a20), entry, sizeof(ScatterEntry_140361a20));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140361a20(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140361a20

// @f4 0x140361be0
// BSTScatterTableKernel<BSTScatterTableTraits<BSGeometry *,NiPointer<BSFadeNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGeometry *>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:438
namespace f4m_140361bf0 {
struct NiRefObj_140361bf0 {
    virtual ~NiRefObj_140361bf0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_140361bf0 {
    NiRefObj_140361bf0* ptr;

    __forceinline NiPtr_140361bf0& operator=(const NiPtr_140361bf0& other) {
        NiRefObj_140361bf0* old = ptr;
        NiRefObj_140361bf0* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr_140361bf0(const NiPtr_140361bf0& other) : ptr(other.ptr) {
        NiRefObj_140361bf0* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_140361bf0 {
    uint64_t key;
    NiPtr_140361bf0 value;
    ScatterEntry_140361bf0* next;

    ScatterEntry_140361bf0(const uint64_t& newKey, const NiPtr_140361bf0& newValue, ScatterEntry_140361bf0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140361bf0;
extern ScatterEntry_140361bf0* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_140361bf0* table, ScatterEntry_140361bf0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140361bf0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140361bf0* sentinel;

    bool SetAt(ScatterEntry_140361bf0* entries, uint32_t hash, const uint64_t* key, const NiPtr_140361bf0* value);
};

// src: PC_PDB_2019 0x140361bf0
bool ScatterTable_140361bf0::SetAt(ScatterEntry_140361bf0* entries, uint32_t hash, const uint64_t* key, const NiPtr_140361bf0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140361bf0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140361bf0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140361bf0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140361bf0* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_140361bf0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140361bf0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140361bf0), entry, sizeof(ScatterEntry_140361bf0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140361bf0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140361bf0

// @f4 0x140361db0
// BSTBTreePolicy<TESBoundObject *,TESBoundObject *,BSTScrapSet<TESBoundObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtIfNotPresentImpl<BSTBTreePolicy<TESBoundObject *,TESBoundObject *,BSTScrapSe   bstbtree.h:280
namespace f4m_140361dc0 {
void BSTBTreePolicy_InsertEntryAtRoot(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTBTreePolicy_SetAtIfNotPresentImpl(void* first, void* second, void* third, void* fourth)
{
    BSTBTreePolicy_InsertEntryAtRoot(first, second, third, fourth, 1);
}
}   // namespace f4m_140361dc0

// @f4 0x140361dd0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<NiNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1058
namespace f4m_140361de0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_140361de0

// @f4 0x140361e60
// BSTScatterTableBase<BSTScatterTableTraits<BSGeometry *,NiPointer<BSFadeNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGeometry *>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:1058
namespace f4m_140361e70 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_140361e70

// @f4 0x140361f10
// BSResource::TraverseNameTextList<<lambda_f75173361261fecfe4646eacd19d6132> >   bsresourceutil.h:156
namespace f4m_140361f20 {
extern void* DAT_1458e3f88;
void BGSCombinedCellGeometryDB_CDX_Register(void* owner, const char* token, uint64_t value);

enum ListState {
    SkipBlanks,
    CopyName,
    Finished
};

// Splits a comma-separated list of names, skipping leading blanks and tabs, and reports each name.
void BSResource_TraverseNameTextList(const char* text, uint64_t** index)
{
    char buffer[260];
    char* out = 0;
    int c = 0;
    int state = SkipBlanks;

    while (state != Finished) {
        switch (state) {
        case SkipBlanks:
            c = *text++;
            if (c == 0) {
                state = Finished;
                break;
            }
            if (c == '\t' || c == ' ')
                break;
            state = CopyName;
            out = buffer;
            break;
        case CopyName:
            if (c == 0) {
                *out = 0;
                BGSCombinedCellGeometryDB_CDX_Register(DAT_1458e3f88, buffer, **index);
                ++**index;
                state = Finished;
                break;
            }
            if (c != ',') {
                *out++ = static_cast<char>(c);
                c = *text++;
                break;
            }
            *out = 0;
            BGSCombinedCellGeometryDB_CDX_Register(DAT_1458e3f88, buffer, **index);
            ++**index;
            state = SkipBlanks;
            break;
        }
    }
}
}   // namespace f4m_140361f20

// @f4 0x140361fe0
// BSVisit::TraverseScenegraphGeometries<<lambda_1fdfd57842a6e6bc8ee9d2d490e05701> >   bsnodevisitation.h:130
namespace f4m_140361ff0 {
// BSVisit::TraverseScenegraphGeometries<<lambda_1fdfd57842a6e6bc8ee9d2d490e05701> >
// src: PC_PDB_2019 0x140361ff0
class NiNode;
class BSGeometry;
class BSTriShape;

class NiAVObject
{
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual NiNode* IsNode();          // slot 4
    virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual BSGeometry* IsGeometry();  // slot 8
    virtual void vf09();
    virtual BSTriShape* IsTriShape();  // slot 10
};

class BSGeometry : public NiAVObject {};

template <class T> class NiTObjectArray
{
public:
    T* m_pBase;                    // +0x00
    unsigned short m_usMaxSize;    // +0x08
    unsigned short m_usSize;       // +0x0a
    unsigned short m_usESize;      // +0x0c
    unsigned short m_usGrowBy;     // +0x0e
    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int i) const { return m_pBase[i]; }
};

template <class T> class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class NiNode : public NiAVObject
{
public:
    char pad008[0x128 - 0x8];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren; // +0x128
};

namespace BGSCombinedCellGeometryDB {
class LoadTask
{
public:
    void ProcessTriShape(BSTriShape* apTriShape);
    char pad00[0x34];
    int iState; // +0x34
};
}

namespace BSVisit {
enum BSVisitControl { kContinue = 0, kStop = 1 };

template <class F> BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, F& visitor)
{
    BSVisitControl eResult = kContinue;
    if (apAVObject)
    {
        BSGeometry* pGeometry = apAVObject->IsGeometry();
        if (pGeometry)
        {
            eResult = visitor(pGeometry);
        }
        else
        {
            NiNode* pNode = apAVObject->IsNode();
            if (pNode)
            {
                unsigned int uiCount = pNode->m_kChildren.GetSize();
                for (unsigned int i = 0; i < uiCount && eResult != kStop; ++i)
                    eResult = TraverseScenegraphGeometries(pNode->m_kChildren.GetAt(i), visitor);
            }
        }
    }
    return eResult;
}
}

struct Lambda_140361ff0
{
    BGSCombinedCellGeometryDB::LoadTask* pTask_;
    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry) const
    {
        BGSCombinedCellGeometryDB::LoadTask* pTask = pTask_;
        if (pTask->iState != 6)
        {
            BSTriShape* pTriShape = apGeometry->IsTriShape();
            if (pTriShape)
                pTask->ProcessTriShape(pTriShape);
        }
        BSVisit::BSVisitControl eResult = BSVisit::kContinue;
        if (pTask->iState == 6)
            eResult = BSVisit::kStop;
        return eResult;
    }
};

template BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<Lambda_140361ff0>(NiAVObject*, Lambda_140361ff0&);
}   // namespace f4m_140361ff0

// @f4 0x140362140
// BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager,BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey,BGSCombinedCellGeometryDB::CDXInfoKey,4096>,3>::BPTree<BGSCombinedCellGeometryDB::C   bstbtreefile.h:784
namespace f4m_140362150 {
// src: reasoned name
struct Owner;

// A 0x1000-byte block whose last dword holds flags.  src: reasoned name
struct Block {
    char unknown000[0xffc];
    uint32_t flags;
};

bool BSBTreeFile_MemoryPager_AcquireRoot(Owner* owner, Block** block, void** cursor, uint32_t* isNew);

// The walk position.  src: reasoned name
struct WalkState {
    Block* block;
    void* cursor;
    WalkState() : block(0) {}
};

// Walks an owner's blocks.  src: reasoned name
struct BlockWalker {
    Owner* owner;
    WalkState state;
    uint32_t index;
    uint32_t count;

    BlockWalker(Owner* owner);
};

BlockWalker::BlockWalker(Owner* owner)
    : owner(owner), index(0), count(0)
{
    state.cursor = 0;
    Block* first = 0;
    uint32_t isNew = 0;
    bool found = BSBTreeFile_MemoryPager_AcquireRoot(this->owner, &first, &state.cursor, &isNew);
    state.block = first;
    if (isNew)
        first->flags = 0x80000000;
    count += found;
}
}   // namespace f4m_140362150

// @f4 0x1403621b0
// BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>::BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>   bsqueuedresourcecollection.h:134
namespace f4m_1403621c0 {
// BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>, 2>: queued resource collection (primary vtable
// at +0, BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct BSQueuedResourceCollection_BGSCombinedCellGeometryDB_ModelDB {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    uint32_t unk88;
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
};

// vtables of the collection and of its PostFlushNotify subobject (src: RTTI)
extern const void* const DAT_142c82398[];
extern const void* const DAT_142c82450[];
// base-class constructor
void BSQueuedResourceCollectionBase_ctor(BSQueuedResourceCollection_BGSCombinedCellGeometryDB_ModelDB* collection);
// BSTArrayBase constructor
void BSTArrayBase_ctor(uint32_t* arrayBase);

// src: RTTI: constructor of BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>, 2>
BSQueuedResourceCollection_BGSCombinedCellGeometryDB_ModelDB* ConstructBSQueuedResourceCollection_BGSCombinedCellGeometryDB_ModelDB(BSQueuedResourceCollection_BGSCombinedCellGeometryDB_ModelDB* collection)
{
    BSQueuedResourceCollectionBase_ctor(collection);
    collection->vtable = DAT_142c82398;
    collection->postFlushNotifyVtable = DAT_142c82450;
    collection->unk88 = 0x80000000;
    BSTArrayBase_ctor(&collection->queueSize);
    collection->unkc8 = -1;
    return collection;
}
}   // namespace f4m_1403621c0

// @f4 0x140362200
// BSTArray<unsigned int,BSTArrayHeapAllocator>::BSTArray<unsigned int,BSTArrayHeapAllocator>   bstarray.inl:102
namespace f4m_140362210 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140362210Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Unknown140362210;

void BSTArrayHeapAllocator_ctor(Unknown140362210* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown140362210Functor& functor, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown140362210Iterator {
public:
    explicit Unknown140362210Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140362210Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140362210Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of 32-bit values on the heap allocator.
class Unknown140362210 {
public:
    Unknown140362210(const Unknown140362210& other);

    Unknown140362210Iterator<const uint32_t> begin() const
    {
        const uint32_t* first = nullptr;
        if (base.size) {
            first = static_cast<const uint32_t*>(allocator.data);
        }
        return Unknown140362210Iterator<const uint32_t>(first);
    }
    Unknown140362210Iterator<const uint32_t> end() const
    {
        const uint32_t* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const uint32_t*>(allocator.data) + base.size;
        }
        return Unknown140362210Iterator<const uint32_t>(last);
    }

    void Reserve(uint32_t count)
    {
        Unknown140362210Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, 4);
        functor.vtable = DAT_142c496c8;
    }

    void Push(const uint32_t& item)
    {
        Unknown140362210Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 4);
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (static_cast<uint32_t*>(allocator.data) + index) uint32_t(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies another array: reserves its count, then adds its items one by one.
Unknown140362210::Unknown140362210(const Unknown140362210& other)
{
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(&base);
    Reserve(other.base.size);
    for (auto& item : other) {
        Push(item);
    }
}
}   // namespace f4m_140362210

// @f4 0x1403622f0
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>::HandleEntry,BSTSmallArrayHeapAllocator<48> >::BSTArray<BSQueuedResourceCollection<BSResource::   bstarray.inl:43
namespace f4m_140362300 {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTArray_ctor(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace f4m_140362300

// @f4 0x140362340
// BSTBTree<TESBoundObject *,TESBoundObject *,BSTScrapSet<TESBoundObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTree<TESBoundObject *,TESBoundObject *,BSTScrapSet<TESBoundObject *>::Entry,BSTObje   bstbtree.h:1214
namespace f4m_140362350 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_140362350

// @f4 0x140362390
// BSTBTreePolicy<TESBoundObject *,TESBoundObject *,BSTScrapSet<TESBoundObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTreePolicy<TESBoundObject *,TESBoundObject *,BSTScrapSet<TESBoundObject *>::E   bstbtree.h:227
namespace f4m_1403623a0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1403623a0

// @f4 0x1403623e0
// BSTCommonStaticMessageQueue<BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest,1024>::BSTCommonStaticMessageQueue<BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest,1024>   bstmessagequeue.h:237
namespace f4m_1403623f0 {
extern "C" void* DAT_142c82768;
extern "C" void BSTLocklessQueue_ObjQueueBase_ctor(void* self);

struct BSTCommonStaticMessageQueue_1403623f0 {
    void* vtable;
    uint8_t unk08[0xe478];
    void* fieldE480;
};

extern "C" BSTCommonStaticMessageQueue_1403623f0* BSTCommonStaticMessageQueue_ctor(BSTCommonStaticMessageQueue_1403623f0* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* sub = p + 0x80;
    self->vtable = &DAT_142c82768;
    if (sub != nullptr) {
        BSTLocklessQueue_ObjQueueBase_ctor(sub);
        self->fieldE480 = sub;
    } else {
        self->fieldE480 = nullptr;
    }
    return self;
}
}   // namespace f4m_1403623f0

// @f4 0x140362440
// BSTCommonStaticMessageQueue<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,8192>::BSTCommonStaticMessageQueue<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,8192>   bstmessagequeue.h:237
namespace f4m_140362450 {
uint64_t BSTLocklessQueue_ObjQueueBase_ctor_2(uint64_t);

extern unsigned char DAT_142c827e0[];

uint64_t BSTCommonStaticMessageQueue_ctor_2(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c827e0);
    if (!(arg1 + 0x80 == 0)) {
        BSTLocklessQueue_ObjQueueBase_ctor_2(arg1 + 0x80);
        *reinterpret_cast<uint64_t*>(arg1 + 0x60480) = arg1 + 0x80;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x60480) = 0;
    return arg1;
}
}   // namespace f4m_140362450

// @f4 0x1403624a0
// BSTDefaultScatterTable<unsigned int,NiPointer<NiNode> >::BSTDefaultScatterTable<unsigned int,NiPointer<NiNode> >   bstscattertable.h:1679
namespace f4m_1403624b0 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1403624b0

// @f4 0x1403624e0
// BSTHashMap<unsigned int,NiPointer<NiNode>,BSTDefaultScatterTable>::BSTHashMap<unsigned int,NiPointer<NiNode>,BSTDefaultScatterTable>   bsthashmap.h:455
namespace f4m_1403624f0 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMap_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_1403624f0

// @f4 0x140362520
// BSTHashMapBase<BSTHashMapTraits<unsigned int,NiPointer<NiNode>,BSTDefaultScatterTable<unsigned int,NiPointer<NiNode> > > >::BSTHashMapBase<BSTHashMapTraits<unsigned int,NiPointer<NiNode>,BSTDefaultSca   bsthashmap.h:153
namespace f4m_140362530 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMapBase_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_140362530

// @f4 0x140362560
// BSTHashMapBase<BSTHashMapTraits<TESBoundObject *,TESBoundObject *,BSTBTreePolicy<TESBoundObject *,TESBoundObject *,BSTScrapSet<TESBoundObject *>::Entry,BSTObjectArenaScrapAlloc,128,0> > >::BSTHashMapB   bsthashmap.h:153
namespace f4m_140362570 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_2(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_140362570

// @f4 0x1403625d0
// BSTObjectArena<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs> *,BS   bstobjectarena.h:145
namespace f4m_1403625e0 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1403625e0

// @f4 0x140362610
// BSTObjectArena<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeo   bstobjectarena.h:145
namespace f4m_140362620 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_2(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140362620

// @f4 0x140362650
// BSTObjectArena<BSTTuple<BGSCombinedCellGeometryDB::CDXInfoKey,NiPointer<BGSCombinedCellGeometryDB::LoadTask> >,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSTTuple<BGSCombinedCellGeometryDB::CDXInfoK   bstobjectarena.h:145
namespace f4m_140362660 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_3(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140362660

// @f4 0x140362690
// BSTScatterTable<unsigned int,NiPointer<NiNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator,8>::BSTScatterTable<unsigned int,NiPointer<NiNode>,BSTScatt   bstscattertable.h:1593
namespace f4m_1403626a0 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_1403626a0

// @f4 0x1403626d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<NiNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1012
namespace f4m_1403626e0 {
extern char DAT_1436e7ab0;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* manager, void* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* BSTScatterTableBase_ctor(Table* table, uint32_t requested)
{
    uint32_t capacity;
    if (requested != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requested) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &DAT_1436e7ab0;
    Entry* entries;
    if (requested != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<Entry*>(MemoryManager_Allocate(&DAT_1438cc980, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (requested != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace f4m_1403626e0

// @f4 0x140362920
// BSTScrapSet<TESBoundObject *>::BSTScrapSet<TESBoundObject *>   bstscrapset.h:49
namespace f4m_140362930 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_140362930

// @f4 0x140362b00
// BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>::HandleEntry,2>::BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedC   bstsmallarray.inl:129
namespace f4m_140362b10 {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTSmallArray_ctor(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace f4m_140362b10

// @f4 0x140362b80
// BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>::Entry<BGSCombinedC   bsresourceentry.h:140
namespace f4m_140362b90 {
void BSResource_EntryBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* BSResource_Entry_ctor(void* apArg1)
{
    BSResource_EntryBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace f4m_140362b90

// @f4 0x140362bb0
// BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelD   bsresourceentry.h:140
namespace f4m_140362bc0 {
struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned int u30;
};
void BSResource_EntryBase_ctor(Object* apThis);

Object* BSResource_Entry_ctor_2(Object* apThis)
{
	BSResource_EntryBase_ctor(apThis);
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace f4m_140362bc0

// @f4 0x140362c60
// BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>::EntryDB<BGSCombinedCellGeometryDB::DBTraits>   bsresourceentrydb.h:1385
namespace f4m_140362c70 {
extern "C" void BSResource_IEntryDB_ctor(void* self);
extern "C" void BSResource_EntryDBBase_ctor(void* self);
extern "C" void* DAT_1458e3f80;
extern "C" void* DAT_142c82550;

struct EntryDB_BGSCombinedCellGeometryDB {
    void* vtable;
    uint8_t unk08[0xF8];
    uint8_t unk100[0x1500];
    uint8_t unk1600;
};

extern "C" EntryDB_BGSCombinedCellGeometryDB* BSResource_EntryDB_ctor(EntryDB_BGSCombinedCellGeometryDB* self)
{
    BSResource_IEntryDB_ctor(self);
    BSResource_EntryDBBase_ctor(&self->unk100[0]);
    uint8_t* p = &self->unk1600;
    if (p != nullptr) {
        DAT_1458e3f80 = p - 0x1600;
    } else {
        DAT_1458e3f80 = nullptr;
    }
    self->vtable = &DAT_142c82550;
    return self;
}
}   // namespace f4m_140362c70

// @f4 0x140362cd0
// BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>   bsresourceentrydb.h:1385
namespace f4m_140362ce0 {
extern "C" void __fastcall BSResource_IEntryDB_ctor(void* p);
extern "C" void __fastcall BSResource_EntryDBBase_ctor_2(void* p);
extern "C" uint8_t DAT_142c82358[];

struct _140362ce0_Derived;
extern "C" _140362ce0_Derived* DAT_1458d08a8;

struct _140362ce0_Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    _140362ce0_Base0() { BSResource_IEntryDB_ctor(this); }
};

struct _140362ce0_Base1 {
    uint8_t pad[0x90680];
    _140362ce0_Base1() { BSResource_EntryDBBase_ctor_2(this); }
};

struct _140362ce0_Base2 {
    uint64_t val;
};

struct _140362ce0_Derived : public _140362ce0_Base0, public _140362ce0_Base1, public _140362ce0_Base2 {
    // src: reasoned name
    _140362ce0_Derived();
};

_140362ce0_Derived::_140362ce0_Derived() {
    _140362ce0_Base2* b = (_140362ce0_Base2*)((char*)this + 0x90780);
    DAT_1458d08a8 = b ? (_140362ce0_Derived*)((char*)b - 0x90780) : 0;
    vtbl = DAT_142c82358;
}
}   // namespace f4m_140362ce0

// @f4 0x140362d40
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> > >::EntryDBBase<BSResource::EntryDBTraits<BGSCombinedCel   bsresourceentrydb.h:486
namespace f4m_140362d50 {
void* BSResource_DAP_Allocate(uint32_t size);

struct Atomic32_140362d50
{
    volatile uint32_t v;
    Atomic32_140362d50& operator=(const Atomic32_140362d50& o) { v = o.v; return *this; }
};

struct Cell_140362d50
{
    Cell_140362d50() throw() : tag(0), next(0), self(&next) {}
    uint32_t tag;
    uint64_t next;
    void* self;
};

struct Sub_FUN_140363a10
{
    Sub_FUN_140363a10() throw();
    char storage[0x780];
};

struct CellArray_140362d50
{
    CellArray_140362d50() throw() {}
    Cell_140362d50 cells[128];
};

#pragma pack(push, 4)
struct Pool_140362d50
{
    Pool_140362d50* BSResource_EntryDBBase_ctor();

    void* head;                     // 0x00
    uint32_t v8;                    // 0x08
    uint8_t flag;                   // 0x0c
    char pad0d[0x80 - 0xd];
    Atomic32_140362d50 lock;        // 0x80
    char pad84[4];
    void* buffer;                   // 0x88
    uint64_t cap90;                 // 0x90
    uint32_t v98;                   // 0x98
    uint64_t v9c;                   // 0x9c
    char padA4[0x100 - 0xa4];
    Sub_FUN_140363a10 sub;        // 0x100
    CellArray_140362d50 cells;      // 0x880
    uint32_t tail;                  // 0x1480
};
#pragma pack(pop)

Pool_140362d50* Pool_140362d50::BSResource_EntryDBBase_ctor()
{
    v8 = 8;
    head = 0;
    flag = 0;
    Atomic32_140362d50 zeroLock; zeroLock.v = 0;
    lock = zeroLock;
    void* mem = BSResource_DAP_Allocate(0x200);
    cap90 = 0x40;
    v98 = 0;
    buffer = mem;
    v9c = 0x10;
    memset(mem, 0, 0x200);
    sub.Sub_FUN_140363a10::Sub_FUN_140363a10();
    cells.CellArray_140362d50::CellArray_140362d50();
    tail = 0;
    return this;
}
}   // namespace f4m_140362d50

// @f4 0x140362e00
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> > >::EntryDBBase<BSResource::EntryDBTra   bsresourceentrydb.h:486
namespace f4m_140362e10 {
// src: PC_PDB_2019 0x140362e10
// BSResource::EntryDBBase<EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, ...> >::EntryDBBase()
// (Shared/TESForms/World/BGSCombinedCellGeometryDB.cpp): builds the entry cache, the streamer and the release queue.

// The cache lock: one volatile 4-byte word, zero when free (reasoned name).
class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock(volatile uint32_t init = 0) : lock(init) {}
    volatile uint32_t lock;
};

namespace BGSCombinedCellGeometryDB {
namespace ModelDB {
struct DBTraits {
    struct StorageType {
    };
};
}
}

namespace BSResource {

struct DAP {
    static void* Allocate(uint32_t size);
};

struct EntryDBBaseUtil {
    EntryDBBaseUtil(bool abStopped) : head(0), maxQueued(8), stopped(abStopped) {}
    void* head;           // +0x00
    uint32_t maxQueued;   // +0x08
    bool stopped;         // +0x0c
};

template <class Traits> class EntryDB;

template <class DBT, class DB>
struct EntryDBTraits {
    struct CArgs {
    };
};

template <class T, class CArgs>
class Entry {
};

template <class EntryT, class DB>
class RHandleType {
};

template <class HandleT, uint32_t SIZE>
class Streamer {
public:
    Streamer();
    char storage[0x90500];
};

template <class T, class CArgs, class Allocator, uint32_t SIZE>
struct EntryCacheTraits {
};

template <class Traits>
class REntryCache;

template <class T, class CArgs, class Allocator, uint32_t SIZE>
class REntryCache<EntryCacheTraits<T, CArgs, Allocator, SIZE> > {
public:
    REntryCache() : table(static_cast<void**>(Allocator::Allocate(SIZE * sizeof(void*)))), capacity(SIZE), mask(0), count(0), loadFactor(16), used(0)
    {
        memset(table, 0, SIZE * sizeof(void*));
    }
    BSNonReentrantSpinLock lock;   // +0x00
    void** table;                  // +0x08
    uint32_t capacity;             // +0x10
    uint32_t mask;                 // +0x14
    uint32_t count;                // +0x18
    uint32_t loadFactor;           // +0x1c
    uint32_t used;                 // +0x20
};

template <class EntryT, uint32_t SIZE>
class EntryBucketQueue {
public:
    struct Bucket {
        void Clear() { count = 0; tail = &head; *tail = 0; }
        uint32_t count;
        EntryT* head;
        EntryT** tail;
    };
    EntryBucketQueue()
    {
        for (uint32_t i = 0; i < SIZE; ++i)
            buckets[i].Clear();
        current = 0;
    }
    Bucket buckets[SIZE];
    uint32_t current;
};

template <class Traits>
class EntryDBBase : public EntryDBBaseUtil, public BGSCombinedCellGeometryDB::ModelDB::DBTraits {
public:
    typedef typename Traits::CArgs CArgs;
    typedef Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, CArgs> EntryType;
protected:
    EntryDBBase();
public:
    __declspec(align(128)) REntryCache<EntryCacheTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, CArgs, DAP, 64> > ECache;
    __declspec(align(128)) Streamer<RHandleType<EntryType, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >, 4096> EStreamer;
    __declspec(align(128)) EntryBucketQueue<EntryType, 4> ReleaseQueue;
};

template <class Traits>
EntryDBBase<Traits>::EntryDBBase() : EntryDBBaseUtil(true)
{
}

template class EntryDBBase<EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> > >;

}
}   // namespace f4m_140362e10

// @f4 0x140362fc0
// BSTLocklessQueue::ObjMultiProdCons<BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest,1024,0>::ObjMultiProdCons<BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest,1024,0>
namespace f4m_140362fd0 {
void BSTLocklessQueue_ObjQueueBase_ctor(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140362fd0

// @f4 0x140362fe0
// BSTLocklessQueue::ObjMultiProdCons<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,8192,0>::ObjMultiProdCons<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,8192,0>
namespace f4m_140362ff0 {
void BSTLocklessQueue_ObjQueueBase_ctor_2(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_2(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_140362ff0

// @f4 0x140363000
// BSTLocklessQueue::ObjMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,
namespace f4m_140363010 {
void BSTLocklessQueue_ObjQueueBase_ctor_3(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_3(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_3(apThis);
	return apThis;
}
}   // namespace f4m_140363010

// @f4 0x140363020
// BSTLocklessQueue::ObjMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedC
namespace f4m_140363030 {
void BSTLocklessQueue_ObjQueueBase_ctor_4(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_4(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_4(apThis);
	return apThis;
}
}   // namespace f4m_140363030

// @f4 0x140363040
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest,2048,0>,BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest,1024,0>::ObjQueu   bstlocklessqueue.h:386
namespace f4m_140363050 {
namespace BGSCombinedCellGeometryDB {
class LoadTask;
struct CDXInfoKey {
    uint64_t uiKeyA;
    uint64_t uiKeyB;
};
class PreloadTask {
public:
    struct PreloadRequest {
        PreloadRequest() {
            CellKey.uiKeyA = 0;
            CellKey.uiKeyB = 0;
            spLoadTask = 0;
        }
        CDXInfoKey CellKey;
        LoadTask* spLoadTask;
    };
};
}  // namespace BGSCombinedCellGeometryDB
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x140363050
template <>
ObjQueueBase<
    PtrMultiProdCons<BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest, 2048, 0>,
    BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest,
    1024,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 1024; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace f4m_140363050

// @f4 0x140363200
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,16384,0>,BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,8192,0>::   bstlocklessqueue.h:386
namespace f4m_140363210 {
class NiNode;
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};
namespace BGSCombinedCellGeometryDB {
class LoadTask;
namespace ModelDB {
struct DBTraits {
    struct StorageType {
        NiPointer<NiNode> spNode;
        NiPointer<LoadTask> spOwner;
    };
};
}  // namespace ModelDB
}  // namespace BGSCombinedCellGeometryDB
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x140363210
template <>
ObjQueueBase<
    PtrMultiProdCons<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, 16384, 0>,
    BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,
    8192,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 8192; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace f4m_140363210

// @f4 0x1403633c0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCo   bstlocklessqueue.h:386
namespace f4m_1403633d0 {
struct StreamRequest {
    uint64_t keyHigh, keyLow;
    StreamRequest* left;
    StreamRequest* right;
    StreamRequest** root;
    uintptr_t parentAndBlack;
    StreamRequest** tableSlot;
    void* entry;

    StreamRequest() : keyHigh(~uint64_t(0)), keyLow(~uint64_t(0)), left(0), right(0),
                      root(0), parentAndBlack(0), tableSlot(0), entry(0) {}
};

// Each cursor occupies a separate 128-byte region.
struct PointerQueue {
    __declspec(align(64)) StreamRequest* slots[4];
    char slotIsolation[96];
    volatile unsigned start;
    char startIsolation[124];
    volatile unsigned fetched;
    char fetchedIsolation[124];
    volatile unsigned end;
    char endIsolation[124];
    volatile unsigned allocated;
    char allocatedIsolation[124];

    PointerQueue& reset() {
        memset(slots, 0, sizeof(slots));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
        return *this;
    }
};
extern void BSTLocklessQueue_PtrMultiProdCons_Add(PointerQueue*, StreamRequest*);

struct StreamRequestPool {
    StreamRequest items[2];
    PointerQueue queued, free;
    StreamRequestPool();
};

// src: reasoned from the resource streamer and its free request queue.
StreamRequestPool::StreamRequestPool() {
    queued.reset();
    free.reset();
    for (unsigned i = 0; i < 2; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add(&free, &items[i]);
}
}   // namespace f4m_1403633d0

// @f4 0x1403635e0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResou   bstlocklessqueue.h:386
namespace f4m_1403635f0 {
struct _1403635f0_Entry {
    int64_t f00;
    int64_t f08;
    uint64_t f10[6];
    _1403635f0_Entry() : f00(-1), f08(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

struct _1403635f0_Ring {
    void* buf[8192];
    volatile long f10000;
    uint8_t pad0[0x7c];
    volatile long f10080;
    uint8_t pad1[0x7c];
    volatile long f10100;
    uint8_t pad2[0x7c];
    volatile long f10180;
    uint8_t pad3[0x7c];

    _1403635f0_Ring() {
        memset(buf, 0, sizeof(buf));
        f10000 = 0;
        f10100 = 0;
        f10080 = 0;
        f10180 = 0;
    }
};

extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_2(_1403635f0_Ring* r, _1403635f0_Entry* e);

struct LockFreeEntryMap_1403635f0 {
    _1403635f0_Entry entries[4096];
    _1403635f0_Ring ring1;
    _1403635f0_Ring ring2;

    LockFreeEntryMap_1403635f0();
};

// Initializes the lock-free entry map and enqueues all 4096 free entries.
// src: reasoned name
LockFreeEntryMap_1403635f0::LockFreeEntryMap_1403635f0() {
    for (int i = 0; i < 4096; ++i) {
        BSTLocklessQueue_PtrMultiProdCons_Add_2(&ring2, &entries[i]);
    }
}
}   // namespace f4m_1403635f0

// @f4 0x1403637d0
// BSTLocklessQueue::PtrMultiProdCons<BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest,2048,0>::PtrMultiProdCons<BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest,2048,0>   bstlocklessqueue.h:193
namespace f4m_1403637e0 {
// src: REASONED clears the ring storage and resets its indices.
uint32_t* ClearRingStorage4000And4Indices(uint32_t* fields) {
    memset(fields, 0, 0x4000);
    fields[4096] = 0;
    fields[4160] = 0;
    fields[4128] = 0;
    fields[4192] = 0;
    return fields;
}
}   // namespace f4m_1403637e0

// @f4 0x140363810
// BSTLocklessQueue::PtrMultiProdCons<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,16384,0>::PtrMultiProdCons<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,16384,0>   bstlocklessqueue.h:193
namespace f4m_140363820 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x20000];
    uint32_t count20000;
    char unknown20004[0x7c];
    uint32_t count20080;
    char unknown20084[0x7c];
    uint32_t count20100;
    char unknown20104[0x7c];
    uint32_t count20180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor()
{
    memset(data, 0, sizeof(data));
    count20000 = 0;
    count20100 = 0;
    count20080 = 0;
    count20180 = 0;
    return this;
}
}   // namespace f4m_140363820

// @f4 0x140363880
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedC   bstlocklessqueue.h:193
namespace f4m_140363890 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x10000];
    uint32_t count10000;
    char unknown10004[0x7c];
    uint32_t count10080;
    char unknown10084[0x7c];
    uint32_t count10100;
    char unknown10104[0x7c];
    uint32_t count10180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_2();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_2()
{
    memset(data, 0, sizeof(data));
    count10000 = 0;
    count10100 = 0;
    count10080 = 0;
    count10180 = 0;
    return this;
}
}   // namespace f4m_140363890

// @f4 0x1403638c0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTr   bsresourceentrycache.h:341
namespace f4m_1403638d0 {
void* BSResource_DAP_Allocate(uint64_t size);

// src: reasoned name
struct CounterInit {
    volatile uint32_t value;
    CounterInit(uint32_t v) : value(v) {}
};
// A counter shared between threads.  src: reasoned name
struct Counter {
    volatile uint32_t value;
    Counter(const CounterInit& init) : value(init.value) {}
};
// A table of 0x40 eight-byte slots.  src: reasoned name
struct SlotTable {
    Counter counter;
    void** slots;
    uint32_t capacity;
    uint32_t unknown014;
    uint32_t count;
    uint32_t growBy;
    uint32_t unknown020;

    SlotTable();
};

SlotTable::SlotTable()
    : counter(CounterInit(0))
{
    slots = (void**)BSResource_DAP_Allocate(0x200);
    capacity = 0x40;
    unknown014 = 0;
    count = 0;
    growBy = 0x10;
    unknown020 = 0;
    memset(slots, 0, 0x200);
}
}   // namespace f4m_1403638d0

// @f4 0x140363920
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryD   bsresourceentrycache.h:341
namespace f4m_140363930 {
void* BSResource_DAP_Allocate(uint32_t size);

// A 32-bit value shared between threads; assignment hands back the stored value.
struct AtomicValue {
    volatile uint32_t value;

    AtomicValue(uint32_t initial) : value(initial) {}
    uint32_t operator=(const AtomicValue& other)
    {
        value = other.value;
        return value;
    }
};

struct BucketTable {
    AtomicValue lock;
    void** buckets;
    uint32_t bucketCount;
    uint32_t count;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;

    BucketTable* BSResource_REntryCache_ctor();
};

// Sets up an empty table of 64 cleared buckets.
BucketTable* BucketTable::BSResource_REntryCache_ctor()
{
    lock = AtomicValue(0);
    buckets = static_cast<void**>(BSResource_DAP_Allocate(0x200));
    bucketCount = 0x40;
    count = 0;
    unk18 = 0;
    unk1C = 0x10;
    unk20 = 0;
    memset(buckets, 0, 0x200);
    return this;
}
}   // namespace f4m_140363930

// @f4 0x140363a00
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeomet   bsresourcestreamer.h:441
namespace f4m_140363a10 {
class BSFixedString {public:const char* pData;BSFixedString();};
class BGSCombinedCellGeometryDB {public:class Data;struct DBTraits {struct ArgsType {};};};
template<class T>struct BSTAtomicValue {T Value;BSTAtomicValue(T value):Value(value){}operator T()const{return Value;}};
struct BSNonReentrantSpinLock {unsigned int value;BSNonReentrantSpinLock():value(0){}};
namespace BSTLocklessQueue {
template<class T,unsigned int N,unsigned int Flag>class __declspec(align(128)) PtrMultiProdCons {
 T* QueueA[N];
 // bscore/bstlocklessqueue.h:191 PC_PDB_2019 measured volatile queue counter.
 __declspec(align(128)) volatile unsigned int uiQueueStart;
 // bscore/bstlocklessqueue.h:191 PC_PDB_2019 measured volatile queue counter.
 __declspec(align(128)) volatile unsigned int uiQueueFetched;
 // bscore/bstlocklessqueue.h:191 PC_PDB_2019 measured volatile queue counter.
 __declspec(align(128)) volatile unsigned int uiQueueEnd;
 // bscore/bstlocklessqueue.h:191 PC_PDB_2019 measured volatile queue counter.
 __declspec(align(128)) volatile unsigned int uiQueueAlloced;
};
template<class Queue,class T,unsigned int N,unsigned int Flag>class ObjQueueBase {T ObjectA[N];Queue Queued,Free;ObjQueueBase();template<class,unsigned int,unsigned int>friend class ObjMultiProdCons;};
template<class T,unsigned int N,unsigned int Flag>class ObjMultiProdCons:public ObjQueueBase<PtrMultiProdCons<T,N*2,Flag>,T,N,Flag> {};
}
namespace BSResource {
class Location;
struct EntryDBBaseUtil {Location* pRootLocation;unsigned int ResourcePriorityBase;bool bAllowDeadLoadSkipping;EntryDBBaseUtil():pRootLocation(0),ResourcePriorityBase(8),bAllowDeadLoadSkipping(false){}};
template<class T>class EntryDB;
template<class T,class DB>struct EntryDBTraits {struct CArgs {typename T::ArgsType UserArgs;BSFixedString NameText;CArgs():UserArgs(),NameText(){}};};
template<class T,class Args>class Entry;
template<class E,class DB>class RHandleType;
struct DAP {static void* Allocate(unsigned int);};
template<class T,class Args,class Alloc,unsigned int Count>struct EntryCacheTraits {typedef Entry<T,Args> EntryType;};
template<class Traits>class __declspec(align(128)) REntryCache {
public:
 // bsresource/bsresourceentrycache.h:64 PC_PDB_2019 measured Ctrl type.
 BSTAtomicValue<volatile unsigned int> Ctrl;typename Traits::EntryType** ppTable;unsigned int TableSize,TombstoneCount,Active,MaxActive,Misses;
 REntryCache():Ctrl(0){ppTable=static_cast<typename Traits::EntryType**>(DAP::Allocate(64*sizeof(void*)));TableSize=64;TombstoneCount=0;Active=0;MaxActive=16;Misses=0;std::memset(ppTable,0,64*sizeof(void*));}
};
template<class Handle,unsigned int N>struct StreamerTraits;
template<class T,class Args,class DB,unsigned int N>struct StreamerTraits<RHandleType<Entry<T,Args>,DB>,N> {
 struct StreamRequest {unsigned __int64 KeyHigh,KeyLow;StreamRequest* pLeft;StreamRequest* pRight;StreamRequest** ppRoot;unsigned __int64 ParentAndBlack;StreamRequest** ppTableSlot;Entry<T,Args>* pEntry;StreamRequest():KeyHigh(~0ull),KeyLow(~0ull),pLeft(0),pRight(0),ppRoot(0),ParentAndBlack(0),ppTableSlot(0),pEntry(0){}};
};
template<class Handle,unsigned int N>class Streamer;
template<class T,class Args,class DB,unsigned int N>class __declspec(align(128)) Streamer<RHandleType<Entry<T,Args>,DB>,N> {
 typedef typename StreamerTraits<RHandleType<Entry<T,Args>,DB>,N>::StreamRequest Request;
 Request* pTableA[N*2];
 BSTLocklessQueue::ObjMultiProdCons<Request,N,0> Queue;
 Args CArgsA[N];
 __declspec(align(128)) BSNonReentrantSpinLock SchedProtect;
 __declspec(align(64)) Request RescheduleSearchRequest;
 __declspec(align(128)) BSTAtomicValue<unsigned int> IDGen;
 Request* pRoot;Request* pLowest;Request* pTombstone;unsigned int TableActive;
public:Streamer();
};
extern unsigned char DAT_1436e7ab4;
// src: PC_PDB_2019 0x140363a10
template<>
Streamer<RHandleType<Entry<BGSCombinedCellGeometryDB::Data*,EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,EntryDB<BGSCombinedCellGeometryDB::DBTraits>>::CArgs>,EntryDB<BGSCombinedCellGeometryDB::DBTraits>>,2>::Streamer():IDGen(0),pRoot(0),pLowest(0),pTombstone(reinterpret_cast<Request*>(&DAT_1436e7ab4)),TableActive(0) {
 RescheduleSearchRequest.KeyHigh=0;
 RescheduleSearchRequest.KeyLow=0;
 std::memset(pTableA,0,sizeof(pTableA));
}
static_assert(sizeof(Streamer<RHandleType<Entry<BGSCombinedCellGeometryDB::Data*,EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,EntryDB<BGSCombinedCellGeometryDB::DBTraits>>::CArgs>,EntryDB<BGSCombinedCellGeometryDB::DBTraits>>,2>)==1920,"Combined streamer layout");
}
}   // namespace f4m_140363a10

// @f4 0x140363bf0
// BSSemaphore::BSSemaphore   bssemaphore.h:61
namespace f4m_140363c00 {
// Reference: saved FNV semaphore creation wrapper; target IAT identifies CreateSemaphoreA.
struct Semaphore {HANDLE handle;Semaphore* BSSemaphore_ctor(long,long);};
Semaphore* Semaphore::BSSemaphore_ctor(long initialCount,long maximumCount){handle=CreateSemaphoreA(0,initialCount,maximumCount,0);return this;}
}   // namespace f4m_140363c00

// @f4 0x140363c10
// BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:432
namespace f4m_140363c20 {
extern void BSFixedString_ctor(void *);

uint8_t * EntryDBTraits_CArgs_ctor(uint8_t *argument1)
{
  memset(argument1, 0, sizeof(uint8_t));
  BSFixedString_ctor(argument1 + 8);
  return argument1;
}
}   // namespace f4m_140363c20

// @f4 0x140363c30
// BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:436
namespace f4m_140363c40 {
uint64_t DBTraits_ArgsType_ctor_2(uint64_t, uint64_t);
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);

uint64_t EntryDBTraits_CArgs_ctor_2(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    DBTraits_ArgsType_ctor_2(arg1, arg3);
    BSFixedString_ctor_2(arg1 + 0x18, arg2);
    return arg1;
}
}   // namespace f4m_140363c40

// @f4 0x140363c70
// BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:440
namespace f4m_140363c80 {
uint64_t DBTraits_ArgsType_ctor_2();
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);

uint64_t EntryDBTraits_CArgs_ctor_3(uint64_t arg1, uint64_t arg2)
{
    DBTraits_ArgsType_ctor_2();
    BSFixedString_ctor_2(arg1 + 0x18, arg2 + 0x18);
    return arg1;
}
}   // namespace f4m_140363c80

// @f4 0x140363ca0
// BGSCombinedCellGeometryDB::CDX::CDX   bgscombinedcellgeometrydb.cpp:541
namespace f4m_140363cb0 {
// Not a PairOfUInt32: the PDB (PC_PDB_2019) shows BGSCombinedCellGeometryDB::CDX here. A plain pair until the real type is written.
struct PairOfUInt32 {
    uint32_t first;
    uint32_t second;
};

// src: RTTI — the vftables stamped into the object identify the CDX view of
// BGSCombinedCellGeometryDB, built over a BSTEventSink<ClearRegistryEvent>.
extern "C" char DAT_142c57290[];
extern "C" char DAT_142c825c0[];
extern "C" void* DAT_1458e3f88;
extern "C" void* BSReadWriteLock_ctor(void* self);
extern "C" void BSBTreeFile_MemoryPager_ctor(void* self, uint32_t count, uint32_t itemSize);
extern "C" uint8_t BSBTreeFile_MemoryPager_AcquireRoot(void* data, void** out, void* field28, uint32_t* flag);

typedef void* volatile observed_ptr;

struct CombinedCellGeometryView {
    void* vtable;           // 0x00
    uint32_t unk08;         // 0x08
    uint32_t unk0c;         // 0x0c
    uint32_t unk10;         // 0x10
    uint32_t unk14;         // 0x14
    void* volatile field18; // 0x18
    void* volatile field20; // 0x20
    void* field28;          // 0x28
    PairOfUInt32 lock30;      // 0x30
};

void* ConstructCombinedCellGeometryView(CombinedCellGeometryView* self)
{
    self->vtable = &DAT_142c57290;

    void* base = &self->unk08;
    DAT_1458e3f88 = base ? (char*)base - 8 : 0;

    self->vtable = &DAT_142c825c0;
    void* made = BSReadWriteLock_ctor(&self->unk0c);
    void* store = &self->unk14;
    void* observed = *(observed_ptr*)made;
    (void)observed;
    BSBTreeFile_MemoryPager_ctor(store, 1, 0x1000);

    self->field18 = store;
    self->field20 = 0;
    self->lock30.first = 0;
    self->lock30.second = 0;
    void* out;
    uint32_t flag;
    out = 0;
    self->field28 = 0;
    flag = 0;
    uint8_t added = BSBTreeFile_MemoryPager_AcquireRoot(self->field18, &out, &self->field28, &flag);

    self->field20 = out;
    if (flag)
        ((uint32_t*)out)[0x3ff] = 0x80000000u;
    self->lock30.second += added;
    return self;
}
}   // namespace f4m_140363cb0

// @f4 0x140363da0
// BGSCombinedCellGeometryDB::CDXInfoKey::CDXInfoKey   bgscombinedcellgeometrydb.cpp:294
namespace f4m_140363db0 {
extern int BGSCombinedCellGeometryDB_CDXInfoKey_ExtToType(uint32_t value);

struct PackedPair16 {
    uint64_t lo;
    uint64_t hi;
};

struct PackedSrc12 {
    uint32_t lo;
    uint32_t mid;
    uint32_t hi;
};

PackedPair16 *BGSCombinedCellGeometryDB_CDXInfoKey_ctor(PackedPair16 *out, const uint64_t *flags, const PackedSrc12 *src)
{
    out->lo = (uint64_t)(int64_t)BGSCombinedCellGeometryDB_CDXInfoKey_ExtToType(src->mid) | (*flags & 0xffffffffffffff80ULL);
    out->hi = (uint64_t)src->lo | ((uint64_t)src->hi << 32);
    return out;
}
}   // namespace f4m_140363db0

// @f4 0x140363e30
// BGSCombinedCellGeometryDB::CDXInfoKey::CDXInfoKey   bgscombinedcellgeometrydb.cpp:299
namespace f4m_140363e40 {
extern "C" uint32_t TESObjectCELL_GetDataX(void* self);
extern "C" uint32_t TESObjectCELL_GetDataY(void* self);

struct Cls_140363e40 {
    uint64_t value;
    uint64_t unk08;
};

struct Arg_140363e40 {
    uint8_t unk00[0x14];
    uint32_t unk14;
    uint8_t unk18[0x28];
    uint8_t flags40;
    uint8_t unk41[0x87];
    void* unk_c8;
};

extern "C" Cls_140363e40* BGSCombinedCellGeometryDB_CDXInfoKey_ctor_2(Cls_140363e40* self, Arg_140363e40* arg)
{
    self->unk08 = 0;
    if (arg->flags40 & 1) {
        uint64_t v = static_cast<uint64_t>(arg->unk14) << 32;
        v |= 0x80ULL;
        self->value = v;
        return self;
    }
    void* p = arg->unk_c8;
    if (p != nullptr) {
        uint32_t ebx = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x14);
        uint32_t a = TESObjectCELL_GetDataX(arg);
        uint64_t rdi = (static_cast<uint64_t>(ebx) << 12) | (a & 0xfffU);
        rdi <<= 12;
        uint32_t b = TESObjectCELL_GetDataY(arg);
        uint64_t r = (rdi) | (b & 0xfffU);
        self->value = r << 8;
        return self;
    }
    self->value = 0;
    return self;
}
}   // namespace f4m_140363e40

// @f4 0x140363fa0
// BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>::HandleEntry::HandleEntry   bsqueuedresourcecollection.h:109
namespace f4m_140363fb0 {
struct Object
{
    uint64_t unknown000;
    uint8_t unknown008[0x8];
    uint32_t unknown010;
};

void BSFixedString_ctor_3(uint8_t* destination, uint8_t* source);

Object* BSQueuedResourceCollection_HandleEntry_ctor(Object* destination, Object* source)
{
    destination->unknown000 = source->unknown000;
    source->unknown000 = 0;
    BSFixedString_ctor_3(destination->unknown008, source->unknown008);
    destination->unknown010 = source->unknown010;
    source->unknown010 = 0xffffffff;
    return destination;
}
}   // namespace f4m_140363fb0

// @f4 0x140363ff0
// BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>::HandleEntry::HandleEntry   bsqueuedresourcecollection.h:104
namespace f4m_140364000 {
void BSFixedString_ctor_3(void* apThis, void* apArg);

void** BSQueuedResourceCollection_HandleEntry_ctor_2(void** apThis, void** apOther, void* apArg)
{
	apThis[0] = *apOther;
	*apOther = 0;
	BSFixedString_ctor_3(apThis + 1, apArg);
	*reinterpret_cast<int*>(apThis + 2) = -1;
	return apThis;
}
}   // namespace f4m_140364000

// @f4 0x140364380
// BGSCombinedCellGeometryDB::CDX::Pager::Pager   bgscombinedcellgeometrydb.cpp:423
namespace f4m_140364390 {
void BSBTreeFile_MemoryPager_ctor(void*, void*, int);

void* CDX_Pager_ctor(void* apArg1, void* apArg2)
{
    BSBTreeFile_MemoryPager_ctor(apArg1, apArg2, 0x1000);
    return apArg1;
}
}   // namespace f4m_140364390

// @f4 0x140364420
// BGSCombinedCellGeometryDB::PreloadTask::PreloadTask   bgscombinedcellgeometrydb.cpp:1652
namespace f4m_140364430 {
uint64_t IOSystemTask_ctor();
uint64_t BSTLocklessQueue_ObjQueueBase_ctor(uint64_t);

extern unsigned char DAT_142c82798[];
extern unsigned char DAT_142c82768[];

uint64_t BGSCombinedCellGeometryDB_PreloadTask_ctor(uint64_t arg1)
{
    IOSystemTask_ctor();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c82798);
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = reinterpret_cast<uintptr_t>(DAT_142c82768);
    if (!(arg1 + 0x100 == 0)) {
        BSTLocklessQueue_ObjQueueBase_ctor(arg1 + 0x100);
        *reinterpret_cast<uint64_t*>(arg1 + 0xe500) = arg1 + 0x100;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0xe500) = 0;
    return arg1;
}
}   // namespace f4m_140364430

// @f4 0x140364490
// BGSCombinedCellGeometryDB::CDX::PsgBatchIter::PsgBatchIter   bgscombinedcellgeometrydb.cpp:447
namespace f4m_1403644a0 {
extern uint32_t BSStaticTriShapeDB_ExtC;
extern uint32_t DAT_145c0c3fc;
extern uint32_t DAT_145c0c400;

int32_t BGSCombinedCellGeometryDB_CDXInfoKey_ExtToType(uint32_t a);
bool BSResource_EnableSignalOnPrefetch(bool a);
void BSBTreeFile_BPTree_CursorGoto(void* a, void* b, void* c);

struct Pair {
    uint64_t a;
    uint32_t lo;
    uint32_t hi;
};

namespace BGSCombinedCellGeometryDB {
namespace CDX {

class PsgBatchIter {
public:
    virtual void Dummy();
    PsgBatchIter(const Pair* src, void* p1, void* p2);

    Pair first;
    Pair second;
    void* ptr1;
    void* ptr2;
    bool flag;
};

static inline void InitPair(Pair* p, const Pair* src)
{
    p->a = (src->a & ~0x7fULL) | BGSCombinedCellGeometryDB_CDXInfoKey_ExtToType(DAT_145c0c3fc);
    *(uint64_t*)((uint8_t*)p + 8) = ((uint64_t)DAT_145c0c400 << 32) | BSStaticTriShapeDB_ExtC;
}

static inline void CopyPair(Pair* dst, const Pair* src)
{
    dst->a = src->a;
    *(uint64_t*)((uint8_t*)dst + 8) = *(const uint64_t*)((const uint8_t*)src + 8);
}

PsgBatchIter::PsgBatchIter(const Pair* src, void* p1, void* p2)
{
    InitPair(&first, src);
    CopyPair(&second, &first);
    ptr1 = p1;
    ptr2 = p2;
    flag = BSResource_EnableSignalOnPrefetch(true);
    BSBTreeFile_BPTree_CursorGoto(ptr1, ptr2, &first);
}

}
}
}   // namespace f4m_1403644a0

// @f4 0x140364570
// BSTextureDB::TextureIDs::TextureIDs   bstexturedb.h:47
namespace f4m_140364580 {
extern "C" void BSResource_ID_ctor(void* self, const char* str);
extern "C" char DAT_142c4bb83;

struct Cls_140364580 {
    uint8_t unk00[0xc];
    uint8_t unk0c[0xc];
    uint8_t unk18[0xc];
    uint8_t unk24[0xc];
};

extern "C" Cls_140364580* BSTextureDB_TextureIDs_ctor(Cls_140364580* self)
{
    BSResource_ID_ctor(self, ".dds");
    BSResource_ID_ctor(self->unk0c, ".ddx");
    BSResource_ID_ctor(self->unk18, ".btx");
    BSResource_ID_ctor(self->unk24, &DAT_142c4bb83);
    return self;
}
}   // namespace f4m_140364580

// @f4 0x1403645c0
// BGSCombinedCellGeometryDB::Unpacker::Thread::Thread   bgscombinedcellgeometrydb.cpp:1818
namespace f4m_1403645d0 {
extern const void* const DAT_142c82810[];
extern uint8_t* BSThread_ctor(uint8_t*);

// src: REASONED invokes the base constructor, installs the class dispatch identified by RTTI, and clears the state.
uint8_t* InitializeBGSCombinedCellGeometryDBUnpackerThread(uint8_t* fields) {
    BSThread_ctor(fields);
    *reinterpret_cast<const void* const**>(fields) = DAT_142c82810;
    *reinterpret_cast<uint64_t*>(fields + 0x50) = 0;
    return fields;
}
}   // namespace f4m_1403645d0

// @f4 0x140364700
// BGSCombinedCellGeometryDB::Unpacker::Unpacker   bgscombinedcellgeometrydb.cpp:1893
namespace f4m_140364710 {
extern "C" void BSThread_ctor(void* self);
extern "C" void Unpacker_ThreadData_ctor(void* self);
extern "C" void BSThread_Initialize(void* self, uint32_t a, const char* name);
extern "C" void BSThread_SetThreadPriority(void* self, uint32_t a);
extern "C" void* DAT_1458e3f90;
extern "C" void* DAT_142c82810;

struct Cls_140364710 {
    uint8_t unk00[8];
    uint8_t unk08[0x78];
    uint8_t unk80[0x58];
};

extern "C" Cls_140364710* BGSCombinedCellGeometryDB_Unpacker_ctor(Cls_140364710* self)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 8;
    DAT_1458e3f90 = self;
    BSThread_ctor(rbx);
    uint8_t* rsi = reinterpret_cast<uint8_t*>(self) + 0x80;
    *reinterpret_cast<void**>(rbx) = &DAT_142c82810;
    *reinterpret_cast<void**>(rbx + 0x50) = nullptr;
    Unpacker_ThreadData_ctor(rsi);
    uint8_t* rbp = rbx + 0x58;
    if (rbx != rbp) {
        do {
            *reinterpret_cast<void**>(rbx + 0x50) = rsi;
            BSThread_Initialize(rbx, 0x10000, "UnpackTrishapeThread");
            BSThread_SetThreadPriority(rbx, 0);
            rbx += 0x58;
        } while (rbx != rbp);
    }
    return self;
}
}   // namespace f4m_140364710

// @f4 0x1403647c0
// BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>::~BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>
namespace f4m_1403647d0 {
// The QueuedFile base (vtable ??_7QueuedFile@@6B@ installed by its teardown QueuedFile_dtor): a reference-counted
// object at +0x48 and an owned allocation at +0x50 are the fields that teardown names.
class QueuedFile
{
public:
	virtual ~QueuedFile();

	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
	void* m_unk38;
	void* m_unk40;
	void* m_object;   // 48
	void* m_buffer;   // 50
	void* m_unk58;
};

void QueuedFile_dtor(QueuedFile* a_file);

// The member at +0x60 (0x28 bytes), torn down by IEntryDB_PostFlushNotify_dtor.
struct QueuedFileMember60
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
};

// The member at +0x88 (0x38 bytes), cleared by BSTArray_Clear.
struct QueuedFileMember88
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
};

// The member at +0xc0, whose teardown BSTArrayBase_dtor does nothing.
struct QueuedFileMemberC0
{
	void* m_unk00;
};

void BSTArray_Clear(QueuedFileMember88* a_member, bool a_release);
void BSTArrayBase_dtor(QueuedFileMemberC0* a_member);
void IEntryDB_PostFlushNotify_dtor(QueuedFileMember60* a_member);

// The block at +0x60: three members, cleared and torn down together.
struct QueuedFileParts
{
	QueuedFileMember60 m_member60;   // 00
	QueuedFileMember88 m_member88;   // 28
	QueuedFileMemberC0 m_memberC0;   // 60

	void Teardown()
	{
		BSTArray_Clear(&m_member88, true);
		BSTArrayBase_dtor(&m_memberC0);
		IEntryDB_PostFlushNotify_dtor(&m_member60);
	}
};

class QueuedFile_1403647d0 : public QueuedFile
{
public:
	QueuedFileParts m_parts;   // 60

	void BSQueuedResourceCollection_dtor();
};

// Teardown: clears the member at +0x88, tears down the members at +0xc0 and +0x60, then the QueuedFile base.
void QueuedFile_1403647d0::BSQueuedResourceCollection_dtor()
{
	m_parts.Teardown();
	QueuedFile_dtor(this);
}
}   // namespace f4m_1403647d0

// @f4 0x140364810
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>::HandleEntry,BSTSmallArrayHeapAllocator<48> >::~BSTArray<BSQueuedResourceCollection<BSResource:   bstarray.inl:155
namespace f4m_140364820 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_dtor(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace f4m_140364820

// @f4 0x140364860
// BSTBTreePolicy<TESBoundObject *,TESBoundObject *,BSTScrapSet<TESBoundObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::~BSTBTreePolicy<TESBoundObject *,TESBoundObject *,BSTScrapSet<TESBoundObject *>::   bstbtree.h:237
namespace f4m_140364870 {
struct Node_140364870 {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node_140364870* next;
    };
    uint32_t count;
};

struct Tree_140364870;
extern "C" void BSTBTreePolicy_ClearNode(Tree_140364870* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree_140364870* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree_140364870* self);

struct Tree_140364870 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_140364870* root;
    Node_140364870* freeList;

    void BSTBTreePolicy_dtor();
};

void Tree_140364870::BSTBTreePolicy_dtor() {
    Node_140364870* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_140364870* cur = freeList; cur != nullptr; ) {
        Node_140364870* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_140364870

// @f4 0x1403649f0
// BSTObjectArena<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs> *,BS   bstobjectarena.h:149
namespace f4m_140364a00 {
struct QueueBlock {
    void* items[128];
    QueueBlock* next; // +0x400
};

struct BlockQueue;
void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);
void BSTObjectArenaScrapAllocBase_dtor(BlockQueue* queue);

struct BlockQueue {
    void ReleaseBlock(QueueBlock* block)
    {
        QueueBlock* next = block->next;
        if (block == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, block);
        head = next;
    }

    void ReleaseHead()
    {
        QueueBlock* next = head->next;
        if (head == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }

    void* allocator;        // +0x00
    QueueBlock* head;       // +0x08
    QueueBlock** tailLink;  // +0x10
    QueueBlock* tail;       // +0x18
    QueueBlock* freeBlocks; // +0x20
    void* readBlock;        // +0x28
    char* cursor;           // +0x30
    uint32_t count;         // +0x38
};

void BSTObjectArena_dtor(BlockQueue* queue)
{
    while (queue->count) {
        QueueBlock* block = queue->head;
        queue->cursor += 8;
        if (queue->cursor >= (char*)&block->next)
            queue->ReleaseBlock(block);
        --queue->count;
    }
    while (queue->head)
        queue->ReleaseHead();
    queue->tail = 0;
    queue->readBlock = 0;
    queue->cursor = 0;
    queue->tailLink = &queue->head;
    while (queue->freeBlocks) {
        QueueBlock* next = queue->freeBlocks->next;
        BSTObjectArenaScrapAlloc_Deallocate(queue, queue->freeBlocks);
        queue->freeBlocks = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(queue);
}
}   // namespace f4m_140364a00

// @f4 0x140364b10
// BSTObjectArena<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeo   bstobjectarena.h:149
namespace f4m_140364b20 {
struct QueueBlock {
    void* items[128];
    QueueBlock* next; // +0x400
};

struct BlockQueue;
void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);
void BSTObjectArenaScrapAllocBase_dtor(BlockQueue* queue);

struct BlockQueue {
    void ReleaseBlock(QueueBlock* block)
    {
        QueueBlock* next = block->next;
        if (block == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, block);
        head = next;
    }

    void ReleaseHead()
    {
        QueueBlock* next = head->next;
        if (head == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }

    void* allocator;        // +0x00
    QueueBlock* head;       // +0x08
    QueueBlock** tailLink;  // +0x10
    QueueBlock* tail;       // +0x18
    QueueBlock* freeBlocks; // +0x20
    void* readBlock;        // +0x28
    char* cursor;           // +0x30
    uint32_t count;         // +0x38
};

void BSTObjectArena_dtor_2(BlockQueue* queue)
{
    while (queue->count) {
        QueueBlock* block = queue->head;
        queue->cursor += 8;
        if (queue->cursor >= (char*)&block->next)
            queue->ReleaseBlock(block);
        --queue->count;
    }
    while (queue->head)
        queue->ReleaseHead();
    queue->tail = 0;
    queue->readBlock = 0;
    queue->cursor = 0;
    queue->tailLink = &queue->head;
    while (queue->freeBlocks) {
        QueueBlock* next = queue->freeBlocks->next;
        BSTObjectArenaScrapAlloc_Deallocate(queue, queue->freeBlocks);
        queue->freeBlocks = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(queue);
}
}   // namespace f4m_140364b20

// @f4 0x140364c30
// BSTObjectArena<BSTTuple<BGSCombinedCellGeometryDB::CDXInfoKey,NiPointer<BGSCombinedCellGeometryDB::LoadTask> >,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSTTuple<BGSCombinedCellGeometryDB::CDXInfo   bstobjectarena.h:149
namespace f4m_140364c40 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);
struct RefObj_140364c40 {
    virtual void ReleaseThis(uint32_t flags) = 0;
    uint8_t pad08[0x28];
    long refCount;
    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&refCount);
        if (r == 0) ReleaseThis(1);
        return r;
    }
};
struct SmartPtr_140364c40 {
    RefObj_140364c40* ptr;
    ~SmartPtr_140364c40() { if (ptr) ptr->DecRef(); }
};
struct Item_140364c40 {
    uint64_t pad00[2];
    SmartPtr_140364c40 obj;
};
struct Page_140364c40 { Item_140364c40 items[32]; Page_140364c40* next; };
struct ChunkQueue_140364c40 {
    uint64_t unk00; Page_140364c40* head; Page_140364c40** tailNext; Page_140364c40* tail;
    Page_140364c40* freeList; Item_140364c40* headPtr; Item_140364c40* curItem; uint32_t count;
    void PopFront() {
        Page_140364c40* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, head); head = next;
    }
    ~ChunkQueue_140364c40();
};

// Releases remaining queued smart-pointer items and frees active and free-list pages.
// src: reasoned name
ChunkQueue_140364c40::~ChunkQueue_140364c40() {
    while (count != 0) { curItem->~Item_140364c40(); ++curItem; if (curItem >= &head->items[32]) PopFront(); --count; }
    while (head != NULL) { PopFront(); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page_140364c40* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_140364c40

// @f4 0x140364d80
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<NiNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1024
namespace f4m_140364d90 {
// addr: 0x140364e60
// src: reasoned from PC_PDB_2019 0x140364e60 (BSTScatterTableBase destructor, BSGeometry to NiPointer of BSFadeNode)

// src: reasoned from PC_PDB_2019 0x140364e60
class RefObj_140364e60
{
public:
    virtual ~RefObj_140364e60();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Entry_140364e60
{
    void* key;
    RefObj_140364e60* value;
    Entry_140364e60* pNext;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Table_140364e60
{
    unsigned int m_unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    unsigned long long m_unk10;
    unsigned long long m_unk18;
    Entry_140364e60* pTable;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
void BSTScatterTableKernel_NoOpFunctor(Entry_140364e60* apEntry, RefObj_140364e60** apValue);
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);
void MemoryManager_Deallocate(char* apMgr, void* apMemory, bool abAligned);

// src: reasoned from PC_PDB_2019 0x140364e60
void BSTScatterTableBase_dtor(Table_140364e60* apThis)
{
    if (apThis->pTable)
    {
        Entry_140364e60* pEntry = apThis->pTable;
        for (unsigned int i = apThis->uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor(pEntry, &pEntry->value);
                RefObj_140364e60* pObj = pEntry->value;
                pEntry->pNext = 0;
                if (pObj)
                {
                    long count = _InterlockedDecrement(&pObj->m_uiRefCount);
                    if (count == 0)
                        pObj->DeleteThis();
                }
            }
            ++pEntry;
        }
        pEntry = apThis->pTable;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, pEntry, false);
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->pTable = 0;
        apThis->uiLastFree = 0;
    }
    else
    {
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->uiLastFree = 0;
    }
}
}   // namespace f4m_140364d90

// @f4 0x140364e50
// BSTScatterTableBase<BSTScatterTableTraits<BSGeometry *,NiPointer<BSFadeNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGeometry *>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:1024
namespace f4m_140364e60 {
// addr: 0x140364e60
// src: reasoned from PC_PDB_2019 0x140364e60 (BSTScatterTableBase destructor, BSGeometry to NiPointer of BSFadeNode)

// src: reasoned from PC_PDB_2019 0x140364e60
class RefObj_140364e60
{
public:
    virtual ~RefObj_140364e60();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Entry_140364e60
{
    void* key;
    RefObj_140364e60* value;
    Entry_140364e60* pNext;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Table_140364e60
{
    unsigned int m_unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    unsigned long long m_unk10;
    unsigned long long m_unk18;
    Entry_140364e60* pTable;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
void BSTScatterTableKernel_NoOpFunctor_2(Entry_140364e60* apEntry, RefObj_140364e60** apValue);
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);
void MemoryManager_Deallocate(char* apMgr, void* apMemory, bool abAligned);

// src: reasoned from PC_PDB_2019 0x140364e60
void BSTScatterTableBase_dtor_2(Table_140364e60* apThis)
{
    if (apThis->pTable)
    {
        Entry_140364e60* pEntry = apThis->pTable;
        for (unsigned int i = apThis->uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor_2(pEntry, &pEntry->value);
                RefObj_140364e60* pObj = pEntry->value;
                pEntry->pNext = 0;
                if (pObj)
                {
                    long count = _InterlockedDecrement(&pObj->m_uiRefCount);
                    if (count == 0)
                        pObj->DeleteThis();
                }
            }
            ++pEntry;
        }
        pEntry = apThis->pTable;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, pEntry, false);
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->pTable = 0;
        apThis->uiLastFree = 0;
    }
    else
    {
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->uiLastFree = 0;
    }
}
}   // namespace f4m_140364e60

// @f4 0x1403650d0
// BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>::HandleEntry,2>::~BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BGSCombined
namespace f4m_1403650e0 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTSmallArray_dtor(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace f4m_1403650e0

// @f4 0x140365150
// BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>::~EntryDB<BGSCombinedCellGeometryDB::DBTraits>   bsresourceentrydb.h:1388
namespace f4m_140365160 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0xf8];
    unsigned char m100;
};

struct Object2
{
    uint8_t pad0[0x880];
    unsigned char m880;
};

struct Object3
{
    uint8_t pad0[0x80];
    unsigned char m80;
    uint8_t pad81[0x7];
    void* m88;
    uint8_t pad90[0x698];
    unsigned char m728;
};

struct Object4
{
    void* m0;
    void* m8;
};

extern __int64 DAT_1458e3f80;
extern unsigned char DAT_142c82550[];
void BSResource_EntryBucketQueue_Process_2(void*, void*);
void BSResource_REntryCache_Clear(void*);
void BSResource_EntryDBBase_EmptyLoadQueue(void*);
void BSFixedString_dtor(void*);
void BSResource_IEntryDB_dtor(Object*);
void BSResource_DAP_Deallocate(void*);

void BSResource_EntryDB_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c82550;
    BSResource_EntryDBBase_EmptyLoadQueue(&apArg1->m100);
    Object3* sub2 = (Object3*)&apArg1->m100;
    __int64 cur;
    {
        void* tmp;
        tmp = sub2;
        cur = 0x80;
        do
        {
            Object2* sub = (Object2*)sub2;
            BSResource_EntryBucketQueue_Process_2(&sub->m880, &tmp);
            cur = cur - 1;
        } while ((cur) != 0);
    }
    DAT_1458e3f80 = cur;
    int cur3 = (int)cur + 1;
    Object4* cur2 = (Object4*)&sub2->m728;
    do
    {
        --cur2;
        BSFixedString_dtor(cur2);
        cur3 = cur3 - 1;
    } while ((cur3) >= 0);
    BSResource_REntryCache_Clear(&sub2->m80);
    BSResource_DAP_Deallocate(sub2->m88);
    BSResource_IEntryDB_dtor(apArg1);
}
}   // namespace f4m_140365160

// @f4 0x140365210
// BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>::~EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>   bsresourceentrydb.h:1388
namespace f4m_140365220 {
// The derived entry-database vtable.  src: RTTI
extern "C" uint8_t DAT_142c82358[];
// The process-wide entry-database pointer cleared on teardown.  src: reasoned name
extern "C" uint64_t DAT_1458d08a8;

// Releases the payload's member object at +0.  src: traced callee
extern "C" void BSResource_EntryDBBase_EmptyLoadQueue_2(void* object);
// Flushes one of the payload's four streams.  src: traced callee
extern "C" void BSResource_EntryBucketQueue_Process(void* stream, void** cursor);
// Releases the payload's string table.  src: traced callee
extern "C" void BSResource_EntryDBBase_dtor(void* object);
// Sets the base entry-database vtable (the base destructor).  src: traced callee
extern "C" void BSResource_IEntryDB_dtor(void* object);

// The entry-database payload at +0x100 of the store.
// src: reasoned name
struct EntryDBPayload
{
    uint8_t m_kMember00[0x90600];  // 0x00000
    uint8_t m_kStreams[1];         // 0x90600
};

// The combined-cell-geometry store.  src: RTTI (class key
// ??_7?$EntryDB@UDBTraits@BGSCombinedCellGeometryDB@@@BSResource@@6B@)
struct CombinedEntryDB
{
    void* m_pVtable;             // 0x0000
    uint8_t m_auGap0008[0xF8];   // 0x0008
    EntryDBPayload m_kPayload;   // 0x0100
};

// src: reasoned name — releases the store's streams, member and string table.
void BSResource_EntryDB_dtor_2(CombinedEntryDB* self)
{
    self->m_pVtable = DAT_142c82358;

    EntryDBPayload* base = &self->m_kPayload;

    BSResource_EntryDBBase_EmptyLoadQueue_2(base->m_kMember00);

    {
        void* cursor = base;
        for (uint32_t i = 0; i < 4; ++i)
            BSResource_EntryBucketQueue_Process(base->m_kStreams, &cursor);
    }

    DAT_1458d08a8 = 0;

    BSResource_EntryDBBase_dtor(base);

    return BSResource_IEntryDB_dtor(self);
}
}   // namespace f4m_140365220

// @f4 0x1403652a0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> > >::~EntryDBBase<BSResource::EntryDBTraits<BGSCombinedCe   bsresourceentrydb.h:488
namespace f4m_1403652b0 {
// Releases the two 16-byte entries at +0x708 (last first), then the member at +0x80 and the pointer at +0x88.

struct Entry16
{
	void BSFixedString_dtor();

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
};

struct Member80
{
	void BSResource_REntryCache_Clear();

	uint64_t unk00;  // 00
};

void BSResource_DAP_Deallocate(void* a_ptr);

struct Object1403652b0
{
	void BSResource_EntryDBBase_dtor_2();

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	Member80 unk80;     // 080
	void* unk88;        // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	uint64_t unk200;  // 200
	uint64_t unk208;  // 208
	uint64_t unk210;  // 210
	uint64_t unk218;  // 218
	uint64_t unk220;  // 220
	uint64_t unk228;  // 228
	uint64_t unk230;  // 230
	uint64_t unk238;  // 238
	uint64_t unk240;  // 240
	uint64_t unk248;  // 248
	uint64_t unk250;  // 250
	uint64_t unk258;  // 258
	uint64_t unk260;  // 260
	uint64_t unk268;  // 268
	uint64_t unk270;  // 270
	uint64_t unk278;  // 278
	uint64_t unk280;  // 280
	uint64_t unk288;  // 288
	uint64_t unk290;  // 290
	uint64_t unk298;  // 298
	uint64_t unk2A0;  // 2A0
	uint64_t unk2A8;  // 2A8
	uint64_t unk2B0;  // 2B0
	uint64_t unk2B8;  // 2B8
	uint64_t unk2C0;  // 2C0
	uint64_t unk2C8;  // 2C8
	uint64_t unk2D0;  // 2D0
	uint64_t unk2D8;  // 2D8
	uint64_t unk2E0;  // 2E0
	uint64_t unk2E8;  // 2E8
	uint64_t unk2F0;  // 2F0
	uint64_t unk2F8;  // 2F8
	uint64_t unk300;  // 300
	uint64_t unk308;  // 308
	uint64_t unk310;  // 310
	uint64_t unk318;  // 318
	uint64_t unk320;  // 320
	uint64_t unk328;  // 328
	uint64_t unk330;  // 330
	uint64_t unk338;  // 338
	uint64_t unk340;  // 340
	uint64_t unk348;  // 348
	uint64_t unk350;  // 350
	uint64_t unk358;  // 358
	uint64_t unk360;  // 360
	uint64_t unk368;  // 368
	uint64_t unk370;  // 370
	uint64_t unk378;  // 378
	uint64_t unk380;  // 380
	uint64_t unk388;  // 388
	uint64_t unk390;  // 390
	uint64_t unk398;  // 398
	uint64_t unk3A0;  // 3A0
	uint64_t unk3A8;  // 3A8
	uint64_t unk3B0;  // 3B0
	uint64_t unk3B8;  // 3B8
	uint64_t unk3C0;  // 3C0
	uint64_t unk3C8;  // 3C8
	uint64_t unk3D0;  // 3D0
	uint64_t unk3D8;  // 3D8
	uint64_t unk3E0;  // 3E0
	uint64_t unk3E8;  // 3E8
	uint64_t unk3F0;  // 3F0
	uint64_t unk3F8;  // 3F8
	uint64_t unk400;  // 400
	uint64_t unk408;  // 408
	uint64_t unk410;  // 410
	uint64_t unk418;  // 418
	uint64_t unk420;  // 420
	uint64_t unk428;  // 428
	uint64_t unk430;  // 430
	uint64_t unk438;  // 438
	uint64_t unk440;  // 440
	uint64_t unk448;  // 448
	uint64_t unk450;  // 450
	uint64_t unk458;  // 458
	uint64_t unk460;  // 460
	uint64_t unk468;  // 468
	uint64_t unk470;  // 470
	uint64_t unk478;  // 478
	uint64_t unk480;  // 480
	uint64_t unk488;  // 488
	uint64_t unk490;  // 490
	uint64_t unk498;  // 498
	uint64_t unk4A0;  // 4A0
	uint64_t unk4A8;  // 4A8
	uint64_t unk4B0;  // 4B0
	uint64_t unk4B8;  // 4B8
	uint64_t unk4C0;  // 4C0
	uint64_t unk4C8;  // 4C8
	uint64_t unk4D0;  // 4D0
	uint64_t unk4D8;  // 4D8
	uint64_t unk4E0;  // 4E0
	uint64_t unk4E8;  // 4E8
	uint64_t unk4F0;  // 4F0
	uint64_t unk4F8;  // 4F8
	uint64_t unk500;  // 500
	uint64_t unk508;  // 508
	uint64_t unk510;  // 510
	uint64_t unk518;  // 518
	uint64_t unk520;  // 520
	uint64_t unk528;  // 528
	uint64_t unk530;  // 530
	uint64_t unk538;  // 538
	uint64_t unk540;  // 540
	uint64_t unk548;  // 548
	uint64_t unk550;  // 550
	uint64_t unk558;  // 558
	uint64_t unk560;  // 560
	uint64_t unk568;  // 568
	uint64_t unk570;  // 570
	uint64_t unk578;  // 578
	uint64_t unk580;  // 580
	uint64_t unk588;  // 588
	uint64_t unk590;  // 590
	uint64_t unk598;  // 598
	uint64_t unk5A0;  // 5A0
	uint64_t unk5A8;  // 5A8
	uint64_t unk5B0;  // 5B0
	uint64_t unk5B8;  // 5B8
	uint64_t unk5C0;  // 5C0
	uint64_t unk5C8;  // 5C8
	uint64_t unk5D0;  // 5D0
	uint64_t unk5D8;  // 5D8
	uint64_t unk5E0;  // 5E0
	uint64_t unk5E8;  // 5E8
	uint64_t unk5F0;  // 5F0
	uint64_t unk5F8;  // 5F8
	uint64_t unk600;  // 600
	uint64_t unk608;  // 608
	uint64_t unk610;  // 610
	uint64_t unk618;  // 618
	uint64_t unk620;  // 620
	uint64_t unk628;  // 628
	uint64_t unk630;  // 630
	uint64_t unk638;  // 638
	uint64_t unk640;  // 640
	uint64_t unk648;  // 648
	uint64_t unk650;  // 650
	uint64_t unk658;  // 658
	uint64_t unk660;  // 660
	uint64_t unk668;  // 668
	uint64_t unk670;  // 670
	uint64_t unk678;  // 678
	uint64_t unk680;  // 680
	uint64_t unk688;  // 688
	uint64_t unk690;  // 690
	uint64_t unk698;  // 698
	uint64_t unk6A0;  // 6A0
	uint64_t unk6A8;  // 6A8
	uint64_t unk6B0;  // 6B0
	uint64_t unk6B8;  // 6B8
	uint64_t unk6C0;  // 6C0
	uint64_t unk6C8;  // 6C8
	uint64_t unk6D0;  // 6D0
	uint64_t unk6D8;  // 6D8
	uint64_t unk6E0;  // 6E0
	uint64_t unk6E8;  // 6E8
	uint64_t unk6F0;  // 6F0
	uint64_t unk6F8;  // 6F8
	uint64_t unk700;  // 700
	Entry16 unk708[2];  // 708
};

void Object1403652b0::BSResource_EntryDBBase_dtor_2()
{
	int32_t i = 1;
	Entry16* entry = unk708 + 2;
	for (; i >= 0; --i) {
		--entry;
		entry->BSFixedString_dtor();
	}
	unk80.BSResource_REntryCache_Clear();
	BSResource_DAP_Deallocate(unk88);
}
}   // namespace f4m_1403652b0

// @f4 0x140365300
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> > >::~EntryDBBase<BSResource::EntryDBTr   bsresourceentrydb.h:488
namespace f4m_140365310 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

void BSResource_REntryCache_Clear_2(void* member) throw();
void BSResource_DAP_Deallocate(void* value) throw();

class RefCounted_140365310
{
public:
    virtual ~RefCounted_140365310() throw();
    char pad08[0x28];
    volatile long refCount;     // 0x30
};

struct Ref_140365310
{
    ~Ref_140365310() throw()
    {
        RefCounted_140365310* p = ptr;
        if (p && AtomicDecrement(&p->refCount) == 0)
            delete p;
    }

    RefCounted_140365310* ptr;
};

struct Slot_140365310
{
    Ref_140365310 ref;              // 0x00
    BSFixedString name;             // 0x08
    char pad10[0x10];
};

class Cache_140365310
{
public:
    ~Cache_140365310() throw();

    char pad00[0x80];
    char member80[8];               // 0x80
    void* value88;                  // 0x88
    char pad90[0x70510 - 0x90];
    char slotStorage[sizeof(Slot_140365310) * 0x1000];   // 0x70510
};

Cache_140365310::~Cache_140365310() throw()
{
    int i = 0xfff;
    Slot_140365310* slot = (Slot_140365310*)slotStorage + 0x1000;
    for (; i >= 0; --i)
    {
        --slot;
        slot->~Slot_140365310();
    }
    BSResource_REntryCache_Clear_2(member80);
    BSResource_DAP_Deallocate(value88);
}
}   // namespace f4m_140365310

// @f4 0x1403653f0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest,2048,0>,BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest,1024,0>::~ObjQue
namespace f4m_140365400 {
struct RefObject {
    virtual void Destroy(unsigned flags);
    char pad8[0x28];
    volatile long refCount;
};

struct Slot {
    RefObject* object;
    char pad[0x10];
};

struct SlotTable {
    char header[0x10];
    Slot slots[0x400];
};

void BSTLocklessQueue_ObjQueueBase_dtor(SlotTable* self) {
    int i = 0x3ff;
    Slot* slot = self->slots + 0x400;
    for (; i >= 0; i--) {
        --slot;
        RefObject* object = slot->object;
        if (object) {
            long count = _InterlockedDecrement(&object->refCount);
            if (count == 0)
                object->Destroy(1);
        }
    }
}
}   // namespace f4m_140365400

// @f4 0x140365440
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,16384,0>,BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,8192,0>::
namespace f4m_140365450 {
// Destructor of a table of 0x2000 entries (class name unknown). Each entry holds a Gamebryo NiPointer and a
// counted pointer to an object with its own reference count at +0x30 (deleted through its virtual destructor).

// src: Gamebryo (NiRefObject)
class NiRefObject140365450
{
public:
    virtual ~NiRefObject140365450();
    virtual void DeleteThis();

    void DecRefCount() throw()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;   // 08
};

class CountedObject140365450
{
public:
    virtual ~CountedObject140365450();

    char unk08[0x30 - 0x08];
    volatile long refCount;   // 30
};

// src: Gamebryo (NiPointer<T>)
template <class T>
class NiPointer140365450
{
public:
    ~NiPointer140365450() throw()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

template <class T>
class CountedPtr140365450
{
public:
    ~CountedPtr140365450() throw()
    {
        T* p = object;
        if (p) {
            uint32_t n = _InterlockedDecrement(&p->refCount);
            if (n == 0)
                delete p;
        }
    }

    T* object;
};

struct Entry140365450
{
    NiPointer140365450<NiRefObject140365450> node;      // 00
    CountedPtr140365450<CountedObject140365450> data;   // 08
};

struct Table140365450
{
    void BSTLocklessQueue_ObjQueueBase_dtor_2();

    char entries[0x2000 * sizeof(Entry140365450)];
};

// addr: 0x140365450
// src: reasoned; Gamebryo-style reference-counted table, inferred from the access pattern
// The entries live in raw storage and are destroyed explicitly, last first.
void Table140365450::BSTLocklessQueue_ObjQueueBase_dtor_2()
{
    Entry140365450* entry = (Entry140365450*)entries + 0x2000;
    for (int i = 0x1fff; i >= 0; --i) {
        --entry;
        entry->~Entry140365450();
    }
}
}   // namespace f4m_140365450

// @f4 0x1403654c0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTr   bsresourceentrycache.h:346
namespace f4m_1403654d0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void BSResource_REntryCache_Clear(NiAVObject* object);
void BSResource_DAP_Deallocate(void* unk8);

void BSResource_REntryCache_dtor(NiAVObject* object)
{
    BSResource_REntryCache_Clear(object);
    BSResource_DAP_Deallocate(object->unk8);
}
}   // namespace f4m_1403654d0

// @f4 0x1403654e0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryD   bsresourceentrycache.h:346
namespace f4m_1403654f0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void BSResource_REntryCache_Clear_2(NiAVObject* object);
void BSResource_DAP_Deallocate(void* unk8);

void BSResource_REntryCache_dtor_2(NiAVObject* object)
{
    BSResource_REntryCache_Clear_2(object);
    BSResource_DAP_Deallocate(object->unk8);
}
}   // namespace f4m_1403654f0

// @f4 0x140365500
// BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CA   bsresourceentrydb.h:351
namespace f4m_140365510 {
// src: PC_PDB_2019 0x140365510

struct Item;
struct RingSlot { char unknown000[0x18]; };
struct RingOwner {
    char unknown000[0x980];
    RingSlot slots[0x80];
    volatile uint32_t index;
};
struct ItemHolder { Item* item; };

extern RingOwner* DAT_1458e3f80;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Item* item);
void BSResource_EntryQueue_Push(RingSlot* slot, Item* item);

void BSResource_RHandleType_dtor(ItemHolder* holder) {
    Item* item = holder->item;
    if (item) {
        RingOwner* owner = DAT_1458e3f80;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(item)) {
            uint32_t idx = owner->index + 0x7f;
            idx &= 0x7f;
            BSResource_EntryQueue_Push(&owner->slots[idx], item);
        }
    }
}
}   // namespace f4m_140365510

// @f4 0x140365560
// BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTr   bsresourceentrydb.h:351
namespace f4m_140365570 {
struct EntryNode_140365570 {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode_140365570* apEntry);
extern "C" void BSResource_EntryQueue_Push_2(void* apQueue, EntryNode_140365570* apEntry);

struct QueueSlot_140365570 {
    EntryNode_140365570* pHead;
    EntryNode_140365570** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_140365570* apEntry) {
        BSResource_EntryQueue_Push_2(this, apEntry);
    }
};

struct BucketQueue_140365570 {
    QueueSlot_140365570 Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_140365570* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_140365570 {
    uint64_t aHeader[1248];
    BucketQueue_140365570 ReleaseQueue;
};

extern "C" EntryDBMgr_140365570* DAT_145975e20;

struct RHandle_140365570 {
    EntryNode_140365570* pEntry;
    ~RHandle_140365570();
};

// src: PC_PDB_2019 0x140365570
RHandle_140365570::~RHandle_140365570() {
    EntryNode_140365570* entry = pEntry;
    if (entry) {
        EntryDBMgr_140365570* db = DAT_145975e20;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace f4m_140365570

// @f4 0x1403655c0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeomet   bsresourcestreamer.h:449
namespace f4m_1403655d0 {
extern "C" void BSFixedString_dtor(void* self);

extern "C" void BSResource_Streamer_dtor(void* self)
{
    int32_t count = 1;
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x628;
    do {
        p -= 0x10;
        BSFixedString_dtor(p);
        --count;
    } while (count >= 0);
}
}   // namespace f4m_1403655d0

// @f4 0x140365670
// BGSCombinedCellGeometryDB::CDX::~CDX   bgscombinedcellgeometrydb.cpp:543
namespace f4m_140365680 {
struct Object;

struct Member14_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0xc];
	Member14_Object k14;
};

extern unsigned __int64 DAT_1458e3f88;
extern void* DAT_142c825c0[];
extern void* DAT_142c57290[];
void BSBTreeFile_MemoryPager_dtor(void*);

void BGSCombinedCellGeometryDB_CDX_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142c825c0;
	BSBTreeFile_MemoryPager_dtor(&apThis->k14);
	DAT_1458e3f88 = 0;
	apThis->pVtable = DAT_142c57290;
}
}   // namespace f4m_140365680

// @f4 0x1403656f0
// BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>::HandleEntry::~HandleEntry   bsqueuedresourcecollection.h:117
namespace f4m_140365700 {
// addr: 0x140365700
// src: reasoned name

// src: reasoned name
struct Item_140365700 {
    char unknown000[1];
};

// One slot of the deferred ring.  src: reasoned name
struct RingSlot_140365700 {
    char unknown000[0x18];
};

// A manager with a ring of 4 deferred slots and the current slot index.  src: reasoned name
struct RingOwner_140365700 {
    char unknown000[0x90700];
    RingSlot_140365700 slots[4];
    volatile uint32_t index;
};

// src: reasoned name
struct Part_140365700 {
    char unknown000[1];
};

// An object holding an item, then a part at +0x8.  src: reasoned name
struct ItemHolder_140365700 {
    Item_140365700* item;
    Part_140365700 part;

    void BSQueuedResourceCollection_HandleEntry_dtor();
};

extern RingOwner_140365700* DAT_1458d08a8;
void BSFixedString_dtor(Part_140365700* part);
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Item_140365700* item);
void BSResource_EntryQueue_Push_3(RingSlot_140365700* slot, Item_140365700* item);

// Tears the part down, then queues the item into the previous ring slot when requested.
void ItemHolder_140365700::BSQueuedResourceCollection_HandleEntry_dtor()
{
    BSFixedString_dtor(&part);
    Item_140365700* held = item;
    if (held) {
        RingOwner_140365700* owner = DAT_1458d08a8;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(held)) {
            uint32_t prev = owner->index + 3;
            BSResource_EntryQueue_Push_3(&owner->slots[prev & 3], held);
        }
    }
}
}   // namespace f4m_140365700

// @f4 0x1403659d0
// BSTextureDB::TextureIDs::~TextureIDs   bstexturedb.h:48
namespace f4m_1403659e0 {
// Does nothing (an empty override or callback).
void BSTextureDB_TextureIDs_dtor()
{
}
}   // namespace f4m_1403659e0

// @f4 0x1403659e0
// BGSCombinedCellGeometryDB::Unpacker::Thread::~Thread
namespace f4m_1403659f0 {
void BSThread_dtor();

void Unpacker_Thread_dtor(void)
{
    BSThread_dtor();
    return;
}
}   // namespace f4m_1403659f0

// @f4 0x1403659f0
// BGSCombinedCellGeometryDB::Unpacker::ThreadData::~ThreadData
namespace f4m_140365a00 {
// Win32 critical section (RTL_CRITICAL_SECTION, 0x28 bytes).
struct CriticalSection
{
    void* debugInfo;
    long lockCount;
    long recursionCount;
    void* owningThread;
    void* lockSemaphore;
    uint64_t spinCount;
};

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CriticalSection* section);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

struct BGSCombinedCellGeometryDB
{
    struct ModelDB
    {
        struct DBTraits
        {
            struct StorageType;
        };
    };
};

// Queue of messages of one type.
template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue() {}
};

typedef BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType StorageType;

// Fixed-size message queue with its own events and lock.
class StorageMessageQueue : public BSTMessageQueue<StorageType>
{
public:
    void Unpacker_ThreadData_dtor();

    uint8_t storage[0x60478];
    void* pending;          // 0x60480
    uint8_t pad60488[0x78];
    void* events[4];        // 0x60500
    CriticalSection lock;   // 0x60520
};

// Destructor: releases the lock and the four event handles, then tears down to the queue base.
void StorageMessageQueue::Unpacker_ThreadData_dtor()
{
    DeleteCriticalSection(&lock);
    CloseHandle(events[3]);
    CloseHandle(events[2]);
    CloseHandle(events[1]);
    CloseHandle(events[0]);
    pending = 0;
    this->BSTMessageQueue<StorageType>::~BSTMessageQueue();
}
}   // namespace f4m_140365a00

// @f4 0x140365a60
// BGSCombinedCellGeometryDB::Unpacker::~Unpacker   bgscombinedcellgeometrydb.cpp:1915
namespace f4m_140365a70 {
typedef void* Handle;

struct CriticalSection
{
    void* debugInfo;
    int32_t lockCount;
    int32_t recursionCount;
    Handle owningThread;
    Handle lockSemaphore;
    size_t spinCount;
};

extern "C" __declspec(dllimport) int ReleaseSemaphore(Handle semaphore, long releaseCount, long* previousCount);
extern "C" __declspec(dllimport) void Sleep(unsigned long milliseconds);

struct BSThreadState
{
    void* vtable;
    CriticalSection handleLock;
    Handle threadHandle;
    uint32_t threadId;
    uint32_t affinityMask;
    const char* name;
    bool running;
};

struct GeometryMessageQueue
{
    void* vtable;
    unsigned char messageStorage[0x604f8];
    Handle messageSemaphore;
    Handle writeEvent;
    Handle idleEvent;
    Handle stopEvent;
    CriticalSection queueLock;
};

struct CombinedCellGeometryWorker
{
    void* vtable;
    BSThreadState thread;
    uint8_t threadNameStorage[0x28];
    GeometryMessageQueue queue;
    volatile uint32_t running;
    uint32_t pendingCount;
    uint32_t wakeCount;
    bool acceptingMessages;
    volatile bool stopping;
};

extern CombinedCellGeometryWorker* DAT_1458e3f90;

void Unpacker_ThreadData_dtor(GeometryMessageQueue* queue);
void BSThread_dtor(BSThreadState* thread);

void BGSCombinedCellGeometryDB_Unpacker_dtor(CombinedCellGeometryWorker* worker)
{
    worker->stopping = true;
    ReleaseSemaphore(worker->queue.messageSemaphore, 1, 0);
    uint32_t yieldCount = 0;
    while (worker->running)
    {
        if (yieldCount < 10000)
        {
            ++yieldCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    Unpacker_ThreadData_dtor(&worker->queue);
    BSThread_dtor(&worker->thread);
    DAT_1458e3f90 = 0;
}
}   // namespace f4m_140365a70

// @f4 0x140365af0
// BSTSmartPointer<BGSCombinedCellGeometryDB::PreloadTask,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140365b00 {
// src: reasoned name. Reference-counted object with a virtual destructor first in its
// vtable and an interlocked reference count right after the vtable pointer.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            delete this;
    }

    volatile long refCount;  // 08
};

// src: reasoned name. Intrusive smart pointer holding a RefCountedObject.
class RefCountedObjectPtr
{
public:
    RefCountedObjectPtr& operator=(RefCountedObject* object);

    RefCountedObject* ptr;  // 00
};

RefCountedObjectPtr& RefCountedObjectPtr::operator=(RefCountedObject* object)
{
    RefCountedObject* old = ptr;
    if (object != old)
    {
        if (object)
            object->IncRef();
        ptr = object;
        if (old)
            old->DecRef();
    }
    return *this;
}
}   // namespace f4m_140365b00

// @f4 0x140365b30
// NiPointer<BSFadeNode>::operator=   nismartpointer.h:143
namespace f4m_140365b40 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_140365b40

// @f4 0x140365b70
// NiPointer<BGSCombinedCellGeometryDB::LoadTask>::operator=   nismartpointer.h:143
namespace f4m_140365b80 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_op_assign_2(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apThis = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_140365b80

// @f4 0x140365bb0
// NiPointer<BGSCombinedCellGeometryDB::LoadTask>::operator=   nismartpointer.h:155
namespace f4m_140365bc0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_op_assign_3(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_140365bc0

// @f4 0x140365c00
// BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CA   bsresourceentrydb.h:353
namespace f4m_140365c10 {
struct Item;

// One 0x18-byte ring entry.  src: reasoned name
struct RingSlot {
    char unknown000[0x18];
};

// A manager holding a ring of 128 entries and its write index.  src: reasoned name
struct RingOwner {
    char unknown000[0x980];
    RingSlot slots[0x80];
    volatile uint32_t index;
};

extern RingOwner* DAT_1458e3f80;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Item* item);
void BSResource_EntryQueue_Push(RingSlot* slot, Item* item);

// A pointer that hands its old item to the ring when replaced.  src: reasoned name
struct ItemPtr {
    Item* item;

    ItemPtr& BSResource_RHandleType_op_assign(Item* other);
};

// Replaces the item, recording the old one in the most recent ring entry.
ItemPtr& ItemPtr::BSResource_RHandleType_op_assign(Item* other)
{
    Item* old = item;
    if (other != old) {
        item = other;
        if (old) {
            RingOwner* owner = DAT_1458e3f80;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(old)) {
                uint32_t idx = owner->index + 0x7f;
                idx &= 0x7f;
                BSResource_EntryQueue_Push(&owner->slots[idx], old);
            }
        }
    }
    return *this;
}
}   // namespace f4m_140365c10

// @f4 0x140365c80
// BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryDB<BGSCombin   bsresourceentrydb.h:353
namespace f4m_140365c90 {
// src: PC_PDB_2019 0x140365c90

namespace BGSCombinedCellGeometryDB { namespace ModelDB { struct DBTraits { struct StorageType {}; }; } }

namespace BSResource {

struct EntryBase {
    uint32_t uiNameFile;
    uint32_t uiNameExt;
    uint32_t uiNameDir;
    uint32_t uiCtrl;
    void* pStream;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class CArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    T Data;
    uint32_t UserFlags;
};

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* apEntry);
    EntryT* pHead;
    EntryT** ppTail;
    uint64_t uiLock;
};

template <class EntryT, uint32_t N>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[N];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (N - 1U);
        Buckets[s & (N - 1U)].Push(apEntry);
    }
};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

struct StreamerSlot16 {
    uint64_t aWords[2];
};

class IEntryDB {
public:
    virtual ~IEntryDB();
    StreamerSlot16 aNotifyState[15];
    uint64_t uiNotifyTail;
};

template <class Traits>
class EntryDB : public IEntryDB {
public:
    typedef Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[36960];
    EntryBucketQueue<EntryType, 4> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>* DAT_1458d08a8;

namespace BSResource {

template <>
RHandleType<
    Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs>,
    EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>
>& RHandleType<
    Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs>,
    EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>
>::operator=(Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>* db = DAT_1458d08a8;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace f4m_140365c90

// @f4 0x140365d00
// BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs::operator=   bsresourceentrydb.h:444
namespace f4m_140365d10 {
void BSFixedString_op_assign(void*, void*);

void* EntryDBTraits_CArgs_op_assign(void* apArg1, void* apArg2)
{
    void* ptr1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    void* ptr2 = reinterpret_cast<uint8_t*>(apArg2) + 8;
    BSFixedString_op_assign(ptr1, ptr2);
    return apArg1;
}
}   // namespace f4m_140365d10

// @f4 0x140365dc0
// BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest::operator=
namespace f4m_140365dd0 {
struct Cls_140365dd0 {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct RefCounted_140365dd0 {
    virtual void FUN_140365dd0_vt0(uint32_t flags);
    uint8_t unk08[0x28];
    volatile long refCount;
};

extern "C" Cls_140365dd0* PreloadTask_PreloadRequest_op_assign(Cls_140365dd0* self, Cls_140365dd0* src)
{
    self->unk00 = src->unk00;
    self->unk08 = src->unk08;
    void* oldPtr = self->unk10;
    void* newPtr = src->unk10;
    if (oldPtr != newPtr) {
        if (newPtr != nullptr) {
            _InterlockedIncrement(&static_cast<RefCounted_140365dd0*>(newPtr)->refCount);
        }
        self->unk10 = newPtr;
        if (oldPtr != nullptr) {
            if (_InterlockedDecrement(&static_cast<RefCounted_140365dd0*>(oldPtr)->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(oldPtr);
                reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0])(oldPtr, 1);
            }
        }
    }
    return self;
}
}   // namespace f4m_140365dd0

// @f4 0x140366400
// BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>::`scalar deleting destructor'
namespace f4m_140366410 {
// src: PC_PDB_2019 0x140366410
// BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>::`scalar deleting destructor'

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* allocator, int* lockState) throw();
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned) throw();
void BSTArray_Clear(void* state, bool flag) throw();
void BSTArrayBase_dtor(void* array) throw();
void IEntryDB_PostFlushNotify_dtor(void* subObject) throw();
void QueuedFile_dtor(void* object) throw();

// src: RTTI QueuedFile
struct QueuedFile {
    ~QueuedFile() throw() { QueuedFile_dtor(this); }
    void* vtable;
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
};

// src: RTTI BSResource::IEntryDB::PostFlushNotify
struct PostFlushNotify {
    ~PostFlushNotify() throw() { IEntryDB_PostFlushNotify_dtor(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: PC_PDB_2019 HandlesA
struct HandleArray {
    ~HandleArray() throw() {
        BSTArray_Clear(this, true);
        BSTArrayBase_dtor(&count);
    }
    uint64_t slot00;
    uint64_t slot08;
    uint64_t slot10;
    uint64_t slot18;
    uint64_t slot20;
    uint64_t slot28;
    uint64_t slot30;
    uint32_t count;
};

// // src: PC_PDB_2019 0x140366410
struct QueuedCollection : QueuedFile, PostFlushNotify {
    __forceinline ~QueuedCollection() throw() {}
    HandleArray handles;
    uint32_t busyList;
};

static inline void HeapFree(void* block) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}

// Destroys the queued collection and, when asked, returns its memory to the heap.
QueuedCollection* BSQueuedResourceCollection_scalar_deleting_destructor(QueuedCollection* self, unsigned int flags) {
    self->~QueuedCollection();
    if (flags & 1)
        HeapFree(self);
    return self;
}
}   // namespace f4m_140366410

// @f4 0x140366490
// BSTCommonStaticMessageQueue<BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest,1024>::`scalar deleting destructor'
namespace f4m_1403664a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c82738[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTCommonStaticMessageQueue_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[7312] = nullptr;
    self[0] = DAT_142c82738;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1403664a0

// @f4 0x1403664f0
// BSTCommonStaticMessageQueue<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,8192>::`scalar deleting destructor'
namespace f4m_140366500 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c827b0[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTCommonStaticMessageQueue_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    self[49296] = nullptr;
    self[0] = DAT_142c827b0;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140366500

// @f4 0x140366550
// BSTMessageQueue<BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest>::`scalar deleting destructor'
namespace f4m_140366560 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c82738;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTMessageQueue_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c82738;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140366560

// @f4 0x1403665a0
// BSTMessageQueue<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType>::`scalar deleting destructor'
namespace f4m_1403665b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c827b0;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTMessageQueue_scalar_deleting_destructor_2(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c827b0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1403665b0

// @f4 0x1403665f0
// BSTScatterTableEntry<unsigned int,NiPointer<NiNode>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140366600 {
// Deleting destructor: clears +0x10, releases the intrusive reference at +0x08 and, when bit 0 of the flags is set,
// frees the object to the game heap; returns the object.

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

class BSIntrusiveRefCounted
{
public:
	virtual void Unk00();
	virtual void DeleteThis();  // 08

	long refCount;  // 08
};

struct Holder140366600
{
	Holder140366600* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t a_flags);

	uint64_t unk00;                // 00
	BSIntrusiveRefCounted* object; // 08
	void* unk10;                   // 10
};

Holder140366600* Holder140366600::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t a_flags)
{
	unk10 = 0;
	BSIntrusiveRefCounted* held = object;
	if (held && _InterlockedDecrement(&held->refCount) == 0)
		held->DeleteThis();
	if (a_flags & 1) {
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
		DAT_1438cc980.MemoryManager_Deallocate(this, false);
	}
	return this;
}
}   // namespace f4m_140366600

// @f4 0x140366660
// BSTScatterTableEntry<BSGeometry *,NiPointer<BSFadeNode>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140366670 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    self[2] = nullptr;
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(ref + 1)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140366670

// @f4 0x1403666d0
// BSTTuple<BGSCombinedCellGeometryDB::CDXInfoKey,NiPointer<BGSCombinedCellGeometryDB::LoadTask> >::`scalar deleting destructor'
namespace f4m_1403666e0 {
extern "C" void MemoryManager_UpdateInitState(void* lock, void* a);
extern "C" void MemoryManager_Deallocate(void* memoryManager, void* ptr, bool flag);
extern "C" uint8_t DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;

struct RefCounted_1403666e0 {
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    volatile long refCount;
};

struct Object_1403666e0 {
    uint64_t unk00;
    uint64_t unk08;
    RefCounted_1403666e0* ptr;
};

extern "C" Object_1403666e0* BSTTuple_scalar_deleting_destructor(Object_1403666e0* self, uint32_t flags)
{
    RefCounted_1403666e0* obj = self->ptr;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            typedef void (*DtorFunc)(RefCounted_1403666e0*, int);
            DtorFunc dtor = reinterpret_cast<DtorFunc>(obj->vtable[0]);
            dtor(obj, 1);
        }
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1403666e0

// @f4 0x140366740
// BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>::`scalar deleting destructor'
namespace f4m_140366750 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSResource_EntryDB_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSResource_EntryDB_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSResource_EntryDB_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140366750

// @f4 0x1403667a0
// BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>::`scalar deleting destructor'
namespace f4m_1403667b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSResource_EntryDB_dtor_2(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSResource_EntryDB_scalar_deleting_destructor_2(void* object, uint32_t flags)
{
    BSResource_EntryDB_dtor_2(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403667b0

// @f4 0x140366800
// BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs::`scalar deleting destructor'
namespace f4m_140366810 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* EntryDBTraits_CArgs_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_140366810

// @f4 0x140366860
// BGSCombinedCellGeometryDB::CDX::`scalar deleting destructor'
namespace f4m_140366870 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace BSResource
{
    namespace Archive2
    {
        struct ClearRegistryEvent;
    }
}

// src: RTTI
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

struct Member_141b59da0
{
    void BSBTreeFile_MemoryPager_dtor(); // destructor
};

class BGSCombinedCellGeometryDB
{
public:
    class CDX;
};

extern BGSCombinedCellGeometryDB::CDX* DAT_1458e3f88; // the singleton

// src: RTTI
class BGSCombinedCellGeometryDB::CDX : public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>
{
public:
    CDX() {}
    virtual ~CDX() {}

    CDX* BGSCombinedCellGeometryDB_CDX_scalar_deleting_destructor(uint32_t flags);

    uint8_t          unk08[0xC];
    Member_141b59da0 member; // 0x14
};

// Deleting destructor: destroys the member, clears the singleton, runs the sink destructor and frees when bit 0 is set.
BGSCombinedCellGeometryDB::CDX* BGSCombinedCellGeometryDB::CDX::BGSCombinedCellGeometryDB_CDX_scalar_deleting_destructor(uint32_t flags)
{
    // A destructor first reinstalls its own vtable; the trivial constructor does exactly that.
    this->CDX::CDX();
    member.BSBTreeFile_MemoryPager_dtor();
    DAT_1458e3f88 = NULL;
    this->BSTEventSink<BSResource::Archive2::ClearRegistryEvent>::~BSTEventSink();
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_140366870

// @f4 0x1403668e0
// BGSCombinedCellGeometryDB::Data::`scalar deleting destructor'
namespace f4m_1403668f0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Intrusively counted object; DeleteThis runs on the last release.
class CountedObject
{
public:
    virtual ~CountedObject();
    virtual void DeleteThis();

    volatile long refCount;  // 0x08
};

// Object with two owned containers and a counted reference.
struct OwnedLists
{
    void* vtable;
    uint8_t first[0x30];   // 0x08
    uint8_t second[0x28];  // 0x38
    CountedObject* shared;  // 0x60

    OwnedLists* BGSCombinedCellGeometryDB_Data_scalar_deleting_destructor(uint32_t flags);
};

void BSTScatterTableBase_dtor(void* list);
void BSTScatterTableBase_dtor_2(void* list);

// Deleting destructor: drops the reference, destroys both containers and frees the object when asked to.
OwnedLists* OwnedLists::BGSCombinedCellGeometryDB_Data_scalar_deleting_destructor(uint32_t flags)
{
    CountedObject* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        object->DeleteThis();
    BSTScatterTableBase_dtor(second);
    BSTScatterTableBase_dtor_2(first);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1403668f0

// @f4 0x140366960
// BSTScrapSet<TESBoundObject *>::Entry::`scalar deleting destructor'
namespace f4m_140366970 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_140366970

// @f4 0x1403669b0
// BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>::HandleEntry::`scalar deleting destructor'
namespace f4m_1403669c0 {
struct Bucket_1403669c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Registry_1403669c0 {
    uint8_t unk00[0x90700];
    Bucket_1403669c0 buckets[4];
    volatile uint32_t nextIndex;
};

extern Registry_1403669c0* DAT_1458d08a8;
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

extern "C" void BSFixedString_dtor(void* apString);
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* apObject);
extern "C" void BSResource_EntryQueue_Push_3(void* apBucket, void* apObject);
extern "C" void MemoryManager_UpdateInitState(uint64_t* apBuffer, int* apFence);
extern "C" void MemoryManager_Deallocate(uint64_t* apBuffer, void* apObject, bool abFlag);

struct NativeClosure_1403669c0 {
    void* data;
    uint64_t name;

    void* BSQueuedResourceCollection_HandleEntry_scalar_deleting_destructor(uint32_t flags);
};

void* NativeClosure_1403669c0::BSQueuedResourceCollection_HandleEntry_scalar_deleting_destructor(uint32_t flags)
{
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(this) + 8);

    void* object = data;
    if (object != 0) {
        Registry_1403669c0* registry = DAT_1458d08a8;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(object)) {
            uint32_t index = registry->nextIndex + 3;
            index &= 3;
            BSResource_EntryQueue_Push_3(&registry->buckets[index], object);
        }
    }

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }

    return this;
}
}   // namespace f4m_1403669c0

// @f4 0x140366a60
// BGSCombinedCellGeometryDB::LoadTask::`scalar deleting destructor'
namespace f4m_140366a70 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSCombinedCellGeometryDB_LoadTask_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSCombinedCellGeometryDB_LoadTask_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSCombinedCellGeometryDB_LoadTask_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140366a70

// @f4 0x140366ac0
// BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest::`scalar deleting destructor'
namespace f4m_140366ad0 {
struct MemoryManager;
struct SharedResource;

struct SharedResourceVTable
{
    void (*Destroy)(SharedResource* resource, uint32_t flags);
};

struct SharedResource
{
    const SharedResourceVTable* vtable;
    uint64_t resourceState[5];
    long referenceCount;
};

struct ResourceOwner
{
    void* vtable;
    void* owner;
    SharedResource* resource;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

ResourceOwner* PreloadTask_PreloadRequest_scalar_deleting_destructor(ResourceOwner* owner, uint32_t flags)
{
    SharedResource* resource = owner->resource;
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0)
    {
        resource->vtable->Destroy(resource, 1);
    }

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, owner, false);
    }
    return owner;
}
}   // namespace f4m_140366ad0

// @f4 0x140366b30
// BGSCombinedCellGeometryDB::PreloadTask::`scalar deleting destructor'
namespace f4m_140366b40 {
// BGSCombinedCellGeometryDB_PreloadTask_scalar_deleting_destructor: BGSCombinedCellGeometryDB::PreloadTask, virtual function slot 0 (the deleting
// destructor). Drops the pending request, tears down the request queue and the BSTask base, then
// returns the object to its pool when bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue() {}

    unsigned char pad08[0xe478];
};

namespace BGSCombinedCellGeometryDB
{
    class PreloadTask;
}

void IOSystemTask_dtor(BGSCombinedCellGeometryDB::PreloadTask* a_task);

namespace BGSCombinedCellGeometryDB
{
    class PreloadTask
    {
    public:
        struct PreloadRequest
        {
            void* unk00;
        };

        virtual ~PreloadTask() {}

        PreloadTask* BGSCombinedCellGeometryDB_PreloadTask_scalar_deleting_destructor(unsigned int a_flags);

        unsigned char pad08[0x78];
        BSTMessageQueue<PreloadRequest> requests;
        void* pending;
    };
}

BGSCombinedCellGeometryDB::PreloadTask* BGSCombinedCellGeometryDB::PreloadTask::BGSCombinedCellGeometryDB_PreloadTask_scalar_deleting_destructor(unsigned int a_flags)
{
    this->PreloadTask::~PreloadTask();
    pending = 0;
    requests.BSTMessageQueue<PreloadRequest>::~BSTMessageQueue();
    IOSystemTask_dtor(this);
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140366b40

// @f4 0x140366bb0
// BGSCombinedCellGeometryDB::ModelDB::QueuedHandles::`scalar deleting destructor'
namespace f4m_140366bc0 {
// The queue's vtables (primary, then the notify base's).  src: RTTI BGSCombinedCellGeometryDB::ModelDB::QueuedHandles
extern void* DAT_142c82478[];
extern void* DAT_142c82530[];

struct QueueBase;
struct LockBase;
struct HandleArray;
struct ArrayBase;
void QueuedFile_dtor(QueueBase* base) throw();
void IEntryDB_PostFlushNotify_dtor(LockBase* lock) throw();
void BSTArray_Clear(HandleArray* array, bool freeMemory) throw();   // BSTArray<...>::Clear
void BSTArrayBase_dtor(ArrayBase* base) throw();

// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned) throw();

// src: RTTI QueuedFile
struct QueueBase {
    ~QueueBase() { QueuedFile_dtor(this); }
    void** vtable;
    char unknown008[0x58];
};

// src: RTTI BSResource::IEntryDB<PostFlushNotify>
struct LockBase {
    ~LockBase() { IEntryDB_PostFlushNotify_dtor(this); }
    void** vtable;
    char unknown008[0x20];
};

// The count half of an array.  src: BSTArray.h note
struct ArrayBase {
    ~ArrayBase() { BSTArrayBase_dtor(this); }
    uint32_t size;
    char unknown004[4];
};

// The inline-storage half.  src: reasoned name
struct SmallAllocator {
    char unknown000[0x38];
};

// A small array of handles.  src: reasoned name
struct HandleArray {
    ~HandleArray() { BSTArray_Clear(this, true); }
    SmallAllocator allocator;
    ArrayBase base;
};

// src: RTTI BGSCombinedCellGeometryDB::ModelDB::QueuedHandles
struct QueuedHandles : QueueBase, LockBase {
    __forceinline ~QueuedHandles()
    {
        QueueBase::vtable = DAT_142c82478;
        LockBase::vtable = DAT_142c82530;
    }
    HandleArray handles;
};

// Destroys the queue and, when asked, frees its memory.
QueuedHandles* ModelDB_QueuedHandles_scalar_deleting_destructor(QueuedHandles* self, uint32_t flags)
{
    self->~QueuedHandles();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140366bc0

// @f4 0x140366c60
// BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType::`scalar deleting destructor'
namespace f4m_140366c70 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* DBTraits_StorageType_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        long count0 = _InterlockedDecrement((long*)&apArg1->m8->m30);
        if (count0 == 0)
        {
            value->vf0(1);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object3* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value2->vf1();
        }
    }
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
}   // namespace f4m_140366c70

// @f4 0x140366cf0
// BGSCombinedCellGeometryDB::Unpacker::Thread::`scalar deleting destructor'
namespace f4m_140366d00 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSThread_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* Unpacker_Thread_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSThread_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140366d00

// @f4 0x140366d50
// BGSCombinedCellGeometryDB::Unpacker::`scalar deleting destructor'
namespace f4m_140366d60 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSCombinedCellGeometryDB_Unpacker_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSCombinedCellGeometryDB_Unpacker_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSCombinedCellGeometryDB_Unpacker_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140366d60

// @f4 0x140366e20
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeomet   bsresourcestreamer.h:365
namespace f4m_140366e30 {
extern "C" void BSFixedString_op_assign(void* a, void* b);

extern "C" void* BSResource_Streamer_AcquireEntry(void* self, void* a2, void* a3)
{
    uint8_t* p2 = static_cast<uint8_t*>(a2);
    void* saved = *reinterpret_cast<void**>(p2 + 0x38);
    uint8_t* slot = p2 + 0x38;
    uint8_t* p1 = static_cast<uint8_t*>(self);
    int64_t diff = static_cast<int64_t>(reinterpret_cast<uintptr_t>(a2) - reinterpret_cast<uintptr_t>(self));
    diff += -0x80;
    diff >>= 6;
    uint32_t idx = static_cast<uint32_t>(diff);
    uint8_t* dst = p1 + 0x608 + static_cast<uint64_t>(idx) * 0x10;
    BSFixedString_op_assign(reinterpret_cast<uint8_t*>(a3) + 8, dst);
    *reinterpret_cast<void**>(slot) = nullptr;
    return saved;
}
}   // namespace f4m_140366e30

// @f4 0x140366e70
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTr   bsresourceentrycache.h:534
namespace f4m_140366e80 {
struct _140366e80_VolInt {
    volatile long v;
    _140366e80_VolInt() {}
    explicit _140366e80_VolInt(long x) : v(x) {}
};

static __forceinline long _140366e80_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _140366e80_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfAvailImpl(_140366e80_Lock* self, void* arg);
}


struct _140366e80_Lock {
    _140366e80_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _140366e80_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _140366e80_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_140366e80(void* arg);
};


void _140366e80_Lock::WithReadLock_140366e80(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfAvailImpl(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_140366e80

// @f4 0x140366f20
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTr   bsresourceentrycache.h:254
namespace f4m_140366f30 {
struct _140366f30_Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const _140366f30_Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t DAT_1436d4358[];
_140366f30_Key** BSResource_REntryCache_Search(void* self, const _140366f30_Key* key, void* sentinel);
uint32_t BSResource_Entry_ReplicateIfAvailable(void* node);
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
uint32_t LookupAndApply_140366f30(void* self, const _140366f30_Key* key) {
    _140366f30_Key** p = BSResource_REntryCache_Search(self, key, DAT_1436d4358);
    if (p && *p && *p != (_140366f30_Key*)DAT_1436d4358) {
        if (*key == **p) {
            return BSResource_Entry_ReplicateIfAvailable(*p);
        }
    }
    return 0;
}
}   // namespace f4m_140366f30

// @f4 0x140366fa0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTr   bsresourceentrycache.h:548
namespace f4m_140366fb0 {
struct _140366fb0_VolInt {
    volatile long v;
    _140366fb0_VolInt() {}
    explicit _140366fb0_VolInt(long x) : v(x) {}
};

static __forceinline long _140366fb0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _140366fb0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfAvailOrBusyImpl(_140366fb0_Lock* self, void* arg);
}


struct _140366fb0_Lock {
    _140366fb0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _140366fb0_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _140366fb0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_140366fb0(void* arg);
};


void _140366fb0_Lock::WithReadLock_140366fb0(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfAvailOrBusyImpl(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_140366fb0

// @f4 0x140367050
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTr   bsresourceentrycache.h:275
namespace f4m_140367060 {
struct _140367060_Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const _140367060_Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t DAT_1436d4358[];
_140367060_Key** BSResource_REntryCache_Search(void* self, const _140367060_Key* key, void* sentinel);
uint32_t BSResource_Entry_ReplicateIfAvailableOrBusy(void* node);
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
uint32_t LookupAndApply_140367060(void* self, const _140367060_Key* key) {
    _140367060_Key** p = BSResource_REntryCache_Search(self, key, DAT_1436d4358);
    if (p && *p && *p != (_140367060_Key*)DAT_1436d4358) {
        if (*key == **p) {
            return BSResource_Entry_ReplicateIfAvailableOrBusy(*p);
        }
    }
    return 0;
}
}   // namespace f4m_140367060

// @f4 0x1403670d0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTr   bsresourceentrycache.h:562
namespace f4m_1403670e0 {
struct _1403670e0_VolInt {
    volatile long v;
    _1403670e0_VolInt() {}
    explicit _1403670e0_VolInt(long x) : v(x) {}
};

static __forceinline long _1403670e0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1403670e0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl(_1403670e0_Lock* self, void* arg);
}


struct _1403670e0_Lock {
    _1403670e0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1403670e0_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _1403670e0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1403670e0(void* arg);
};


void _1403670e0_Lock::WithReadLock_1403670e0(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfExistImpl(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1403670e0

// @f4 0x140367180
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryD   bsresourceentrycache.h:562
namespace f4m_140367190 {
struct _140367190_VolInt {
    volatile long v;
    _140367190_VolInt() {}
    explicit _140367190_VolInt(long x) : v(x) {}
};

static __forceinline long _140367190_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _140367190_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl_2(_140367190_Lock* self, void* arg);
}


struct _140367190_Lock {
    _140367190_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _140367190_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _140367190_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_140367190(void* arg);
};


void _140367190_Lock::WithReadLock_140367190(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfExistImpl_2(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_140367190

// @f4 0x140367230
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTr   bsresourceentrycache.h:296
namespace f4m_140367240 {
struct Key
{
    uint32_t lo;    // 00
    uint32_t hi;    // 04
    uint32_t extra; // 08

    uint64_t Wide() const { return ((uint64_t)hi << 32) | lo; }
    bool operator==(const Key& a_rhs) const { return (Wide() == a_rhs.Wide()) & (extra == a_rhs.extra); }
};

struct Entry
{
    Key key;                // 00
    volatile long refCount; // 0C
};

extern Entry DAT_1436d4358;

Entry** BSResource_REntryCache_Search(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search(a_map, a_key, &DAT_1436d4358);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &DAT_1436d4358 && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace f4m_140367240

// @f4 0x1403672b0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryD   bsresourceentrycache.h:296
namespace f4m_1403672c0 {
struct Key
{
    uint32_t lo;    // 00
    uint32_t hi;    // 04
    uint32_t extra; // 08

    uint64_t Wide() const { return ((uint64_t)hi << 32) | lo; }
    bool operator==(const Key& a_rhs) const { return (Wide() == a_rhs.Wide()) & (extra == a_rhs.extra); }
};

struct Entry
{
    Key key;                // 00
    volatile long refCount; // 0C
};

extern Entry DAT_1436d4354;

Entry** BSResource_REntryCache_Search_2(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl_2(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search_2(a_map, a_key, &DAT_1436d4354);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &DAT_1436d4354 && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace f4m_1403672c0

// @f4 0x140367330
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTr   bsresourceentrycache.h:92
namespace f4m_140367340 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void BSResource_REntryCache_AcquireReadCtrl(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	long iExpected = apCtrl->iValue & 0x7fffffff;
	long iOld;
	while ((iOld = apCtrl->CompareExchange(iExpected, iExpected + 1)) != iExpected)
	{
		if (iOld < 0)
		{
			arSleep.Wait();
			iExpected = apCtrl->iValue;
		}
		else
			iExpected = iOld;
		iExpected &= 0x7fffffff;
	}
}
}   // namespace f4m_140367340

// @f4 0x1403673c0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryD   bsresourceentrycache.h:92
namespace f4m_1403673d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void BSResource_REntryCache_AcquireReadCtrl_2(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	long iExpected = apCtrl->iValue & 0x7fffffff;
	long iOld;
	while ((iOld = apCtrl->CompareExchange(iExpected, iExpected + 1)) != iExpected)
	{
		if (iOld < 0)
		{
			arSleep.Wait();
			iExpected = apCtrl->iValue;
		}
		else
			iExpected = iOld;
		iExpected &= 0x7fffffff;
	}
}
}   // namespace f4m_1403673d0

// @f4 0x140367450
// BGSCombinedCellGeometryDB::Unpacker::AcquireUpdate   bgscombinedcellgeometrydb.cpp:1950
namespace f4m_140367460 {
typedef struct _CRITICAL_SECTION_X { void* opaque[5]; } CRITICAL_SECTION_X;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_X*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_X*);
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void*);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void*, long, long*);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void*, unsigned long, int);

struct CritSecGuard_140367460
{
    CRITICAL_SECTION_X* cs;
    CritSecGuard_140367460(CRITICAL_SECTION_X* c) : cs(c) { EnterCriticalSection(cs); }
    ~CritSecGuard_140367460() { if (cs) LeaveCriticalSection(cs); }
};

namespace BGSCombinedCellGeometryDB {
class Unpacker
{
public:
    void AcquireUpdate();

    unsigned char pad0[0x60580];
    void* hSemaphore;
    unsigned char pad1[0x60590 - 0x60588];
    void* hWaitEvent;
    void* hResetEvent;
    CRITICAL_SECTION_X lock;
    void* pad2;
    volatile long count;
    volatile bool flag;  // cross-thread "update pending" flag, cleared by the worker in ReleaseUpdate (0x14036e840)
};

// src: PC_PDB_2019 0x140367460
void Unpacker::AcquireUpdate()
{
    {
        CritSecGuard_140367460 guard(&lock);
        if (!flag)
        {
            ResetEvent(hResetEvent);
            flag = true;
            ReleaseSemaphore(hSemaphore, 1, 0);
        }
    }
    _InterlockedIncrement(&count);
    WaitForSingleObjectEx(hWaitEvent, 0xFFFFFFFF, 0);
}
}
}   // namespace f4m_140367460

// @f4 0x1403674e0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTr   bsresourceentrycache.h:167
namespace f4m_1403674f0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void BSResource_REntryCache_AcquireWriteCtrl(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace f4m_1403674f0

// @f4 0x140367560
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryD   bsresourceentrycache.h:167
namespace f4m_140367570 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void BSResource_REntryCache_AcquireWriteCtrl_2(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace f4m_140367570

// @f4 0x1403676e0
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>::HandleEntry,BSTSmallArrayHeapAllocator<48> >::Add   bstarray.inl:602
namespace f4m_1403676f0 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c5bf48[];
extern const void* DAT_142c496c8[];

// The allocator of a BSTSmallArray with room for 48 bytes in place: the top bit of the capacity word says the items
// are in the local buffer.  src: RTTI (BSTSmallArrayHeapAllocator)
struct Unknown1403676f0Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint64_t localData[6];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>>, its vtable set by hand.
struct Unknown1403676f0Functor {
    const void* const* vtable;
    Unknown1403676f0Allocator* allocator;
};

struct Unknown1403676f0Field {
    void* unk00;
};

void BSFixedString_ctor_3(Unknown1403676f0Field* field, Unknown1403676f0Field* other) throw();

// An item of the array; moving it leaves the source empty.
struct Unknown1403676f0Item {
    Unknown1403676f0Item(Unknown1403676f0Item&& other)
    {
        unk00 = other.unk00;
        other.unk00 = nullptr;
        BSFixedString_ctor_3(&unk08, &other.unk08);
        unk10 = other.unk10;
        other.unk10 = 0xffffffff;
    }

    void* unk00;
    Unknown1403676f0Field unk08;
    uint32_t unk10;
};

// A BSTSmallArray of 24-byte items.
class Unknown1403676f0 {
public:
    Unknown1403676f0Item* Data()
    {
        void* items;
        if (allocator.capacity & 0x80000000) {
            items = &allocator.heapData;
        } else {
            items = allocator.heapData;
        }
        return static_cast<Unknown1403676f0Item*>(items);
    }

    uint32_t BSTArray_Add(Unknown1403676f0Item& item);

    Unknown1403676f0Allocator allocator;
    BSTArrayBase base;
};

// Adds an item at the end, moving it in; returns its index.
uint32_t Unknown1403676f0::BSTArray_Add(Unknown1403676f0Item& item)
{
    Unknown1403676f0Functor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, 24);
    functor.vtable = DAT_142c496c8;
    new (Data() + index) Unknown1403676f0Item(static_cast<Unknown1403676f0Item&&>(item));
    return index;
}
}   // namespace f4m_1403676f0

// @f4 0x140367790
// BSTObjectArena<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs> *,BS   bstobjectarena.h:176
namespace f4m_1403677a0 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_Reserve_2(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add_2(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve_2(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_1403677a0

// @f4 0x1403677c0
// BSTObjectArena<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeo   bstobjectarena.h:176
namespace f4m_1403677d0 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_Reserve_3(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add_3(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve_3(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_1403677d0

// @f4 0x1403677f0
// BSTLocklessQueue::PtrMultiProdCons<BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest,2048,0>::Add   bstlocklessqueue.h:218
namespace f4m_140367800 {
struct LockFreeQueue_140367800 {
    void* items[0x800];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_3(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_140367800::BSTLocklessQueue_PtrMultiProdCons_Add_3(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7ff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7ff] = item;
    long tail = writeTail;
    if (items[tail & 0x7ff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7ff]);
    }
}
}   // namespace f4m_140367800

// @f4 0x1403678c0
// BSTLocklessQueue::PtrMultiProdCons<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,16384,0>::Add   bstlocklessqueue.h:218
namespace f4m_1403678d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueEntry;

struct QueueCursor
{
    __declspec(align(128)) volatile long position;
};

struct WorkQueue
{
    enum { capacity = 0x4000, indexMask = capacity - 1 };

    QueueEntry* entries[capacity];
    QueueCursor reservedRead;
    QueueCursor committedRead;
    QueueCursor committedWrite;
    QueueCursor reservedWrite;
};

void BSTLocklessQueue_PtrMultiProdCons_Add_4(WorkQueue* queue, QueueEntry* entry)
{
    long write = queue->reservedWrite.position;
    for (;;)
    {
        const long nextWrite = static_cast<long>(static_cast<uint32_t>(write) + 1);
        if (((queue->committedRead.position ^ nextWrite) & WorkQueue::indexMask) == 0)
            Sleep(0);
        else if (_InterlockedCompareExchange(&queue->reservedWrite.position, nextWrite, write) == write)
            break;
        write = queue->reservedWrite.position;
    }

    queue->entries[write & WorkQueue::indexMask] = entry;
    long committed = queue->committedWrite.position;
    while (queue->entries[committed & WorkQueue::indexMask] &&
           queue->committedWrite.position != queue->reservedWrite.position &&
           _InterlockedCompareExchange(&queue->committedWrite.position,
               static_cast<long>(static_cast<uint32_t>(committed) + 1), committed) == committed)
    {
        committed = queue->committedWrite.position;
    }
}
}   // namespace f4m_1403678d0

// @f4 0x140367990
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,   bstlocklessqueue.h:218
namespace f4m_1403679a0 {
struct LockFreeQueue_1403679a0 {
    void* items[0x4];
    uint64_t gap0_00;
    uint64_t gap0_01;
    uint64_t gap0_02;
    uint64_t gap0_03;
    uint64_t gap0_04;
    uint64_t gap0_05;
    uint64_t gap0_06;
    uint64_t gap0_07;
    uint64_t gap0_08;
    uint64_t gap0_09;
    uint64_t gap0_10;
    uint64_t gap0_11;
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_1403679a0::BSTLocklessQueue_PtrMultiProdCons_Add(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x3) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x3] = item;
    long tail = writeTail;
    if (items[tail & 0x3]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x3]);
    }
}
}   // namespace f4m_1403679a0

// @f4 0x140367a60
// BGSCombinedCellGeometryDB::PreloadTask::AddRequest   bgscombinedcellgeometrydb.cpp:1669
namespace f4m_140367a70 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class IOManager {
public:
	void ForceSignal();
};

extern IOManager* pIOManager;

struct SpinWait {
	SpinWait() : uiCount(0) {}
	void Wait()
	{
		if (uiCount < 10000) {
			++uiCount;
			Sleep(0);
		} else {
			Sleep(1);
		}
	}
	unsigned int uiCount;
};

namespace BGSCombinedCellGeometryDB {

class CDXInfoKey {
public:
	unsigned __int64 HighBits;
	unsigned __int64 LowBits;
};

class LoadTask {
public:
	virtual void DeleteThis(unsigned int auiFlags);
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	uint64_t unk28;
	volatile long lRefCount;
};

class PreloadTask {
public:
	struct PreloadRequest {
		CDXInfoKey Key;
		LoadTask* pTask;
	};

	class RequestQueue {
	public:
		virtual void Unk00();
		virtual void Unk08();
		virtual bool TryPush(PreloadRequest* apRequest);
	};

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
	RequestQueue Queue;

	void AddRequest(const CDXInfoKey& aCellKey, LoadTask* apLoadTask);
};

// src: PC_PDB_2019 0x140367a70
void PreloadTask::AddRequest(const CDXInfoKey& aCellKey, LoadTask* apLoadTask)
{
	LoadTask* pPending = apLoadTask;
	SpinWait kWait;

	for (;;) {
		PreloadRequest kRequest;
		kRequest.pTask = pPending;
		kRequest.Key = aCellKey;

		if (pPending)
			_InterlockedIncrement(&pPending->lRefCount);

		bool bFailed = !Queue.TryPush(&kRequest);

		LoadTask* pReleased = kRequest.pTask;
		if (pReleased) {
			long lRemaining = _InterlockedDecrement(&pReleased->lRefCount);
			if (lRemaining == 0)
				pReleased->DeleteThis(1);
		}

		pIOManager->ForceSignal();

		if (!bFailed)
			return;

		kWait.Wait();
	}
}

}
}   // namespace f4m_140367a70

// @f4 0x140367b20
// BGSCombinedCellGeometryDB::Unpacker::AddTask   bgscombinedcellgeometrydb.cpp:1940
namespace f4m_140367b30 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* a_handle, unsigned long a_milliseconds);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* a_semaphore, long a_releaseCount, long* a_previousCount);

// BGSCombinedCellGeometryDB_Unpacker_AddTask: blocking push. Waits on the free-slot semaphore until the queue accepts
// a_item, then signals the item semaphore once.

struct PreloadRequest
{
    void* unk00;
};

class RequestQueue
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual bool TryPush(const PreloadRequest& a_item);
};

struct RequestQueueOwner
{
    void BGSCombinedCellGeometryDB_Unpacker_AddTask(const PreloadRequest& a_item);

    unsigned char pad00000[0x80];
    RequestQueue queue;
    unsigned char pad00088[0x604f8];
    void* itemSemaphore;
    void* freeSemaphore;
};

void RequestQueueOwner::BGSCombinedCellGeometryDB_Unpacker_AddTask(const PreloadRequest& a_item)
{
    do {
        WaitForSingleObject(freeSemaphore, 0xffffffff);
    } while (!queue.TryPush(a_item));
    ReleaseSemaphore(itemSemaphore, 1, 0);
}
}   // namespace f4m_140367b30

// @f4 0x140367c10
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>::HandleEntry,BSTSmallArrayHeapAllocator<48> >::AddUninitialized   bstarray.inl:731
namespace f4m_140367c20 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x30> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace f4m_140367c20

// @f4 0x140367c50
// BSTBTreePolicy<TESBoundObject *,TESBoundObject *,BSTScrapSet<TESBoundObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::EntryAccum::AdoptNodeEntry   bstbtree.h:151
namespace f4m_140367c60 {
// Copies the indexed 8-byte slot of the source table and the entry after it into the destination pair.
void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(void* dest, void* src, uint32_t index)
{
    memcpy_s(dest, 8, (char*)src + (uint64_t)index * 8, 8);
    uint64_t value = *(uint64_t*)((char*)src + 0x30 + (uint64_t)(index + 1) * 8);
    *(uint64_t*)((char*)dest + 8) = value;
}
}   // namespace f4m_140367c60

// @f4 0x140367cd0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,NiPointer<NiNode>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140367ce0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, NiPointer<NiNode>>: one slot of the hash table.
struct UintNiPointerNiNodeEntry {
    uint32_t key;
    void* value;
    UintNiPointerNiNodeEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, NiPointer<NiNode>>>
struct UintNiPointerNiNodeEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintNiPointerNiNodeEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(UintNiPointerNiNodeEntry), 0, false);
}
}   // namespace f4m_140367ce0

// @f4 0x140367d20
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSGeometry *,NiPointer<BSFadeNode>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140367d30 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSGeometry*, NiPointer<BSFadeNode>>: one slot of the hash table.
struct BSGeometryNiPointerBSFadeNodeEntry {
    void* key;
    void* value;
    BSGeometryNiPointerBSFadeNodeEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSGeometry*, NiPointer<BSFadeNode>>>
struct BSGeometryNiPointerBSFadeNodeEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_2(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSGeometryNiPointerBSFadeNodeEntryAllocator::BSTScatterTableHeapAllocator_Allocate_2(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BSGeometryNiPointerBSFadeNodeEntry), 0, false);
}
}   // namespace f4m_140367d30

// @f4 0x140367d70
// BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey,BGSCombinedCellGeometryDB::CDXInfoKey,4096>::BalancedInsert   bstbtreefile.h:1894
namespace f4m_140367d80 {
struct LeafEntry {
    unsigned __int64 first;
    unsigned __int64 second;
    LeafEntry(const LeafEntry& other) : first(other.first), second(other.second) {}
};

struct TreeLeaf {
    enum { capacity = 254 };
    LeafEntry entries[capacity];
    unsigned char pageMetadata[28];
    unsigned countAndType;

    unsigned count() const { return countAndType & 0x7fffffff; }
    void setCount(unsigned size) { countAndType = 0x80000000u | size; }

    void copy(unsigned dest, const TreeLeaf& source, unsigned first, unsigned count) {
        if (count != 0) {
            unsigned bytes = count * static_cast<unsigned>(sizeof(LeafEntry));
            memcpy_s(entries + dest, bytes, source.entries + first, bytes);
        }
    }

    void openSlot(unsigned index, unsigned count) {
        if (count) {
            unsigned bytes = count * static_cast<unsigned>(sizeof(LeafEntry));
            memmove_s(entries + index + 1, bytes, entries + index, bytes);
        }
    }

    void move(unsigned dest, unsigned first, unsigned count) {
        if (first != dest && count) {
            unsigned bytes = count * static_cast<unsigned>(sizeof(LeafEntry));
            memmove_s(entries + dest, bytes, entries + first, bytes);
        }
    }
};

struct LeafSplit {
    unsigned middle;
    unsigned transfer;
};

struct InteriorPage {
    LeafEntry keys[170];
};

enum RebalancedSide { Neither, MovedLeft, MovedRight };

bool BSBTreeFile_PGFSEDL_BalancedInsert(TreeLeaf* left, TreeLeaf* right, TreeLeaf* leaf, const LeafEntry& entry,
                   unsigned index, InteriorPage* parent, unsigned child, RebalancedSide& changed)
{
    const unsigned capacity = TreeLeaf::capacity;
    enum { leftSibling, rightSibling };
    unsigned sizes[2];
    const unsigned leftSize = left ? left->count() : capacity;
    sizes[leftSibling] = leftSize;
    sizes[rightSibling] = right ? right->count() : capacity;

    bool success;
    if (sizes[rightSibling] < capacity) {
        LeafSplit split;
        split.middle = (sizes[rightSibling] + capacity) / 2;
        split.transfer = capacity - split.middle;
        right->move(split.transfer, 0, sizes[rightSibling]);
        if (index <= split.middle) {
            right->copy(0, *leaf, split.middle, split.transfer);
            leaf->openSlot(index, split.middle - index);
            new (leaf->entries + index) LeafEntry(entry);
        } else {
            unsigned suffixStart = index - split.middle;
            unsigned rightIndex = suffixStart - 1;
            right->copy(0, *leaf, split.middle + 1, rightIndex);
            new (right->entries + rightIndex) LeafEntry(entry);
            right->copy(suffixStart, *leaf, index, capacity - index);
        }
        unsigned siblingSize = sizes[rightSibling] + split.transfer;
        leaf->setCount(split.middle + 1);
        right->setCount(siblingSize);
        parent->keys[child] = leaf->entries[split.middle];
        changed = MovedRight;
        success = true;
    } else if (sizes[leftSibling] < sizes[rightSibling]) {
        LeafSplit split;
        split.middle = (sizes[leftSibling] + capacity) / 2;
        split.transfer = capacity - split.middle;
        if (split.transfer <= index) {
            left->copy(sizes[leftSibling], *leaf, 0, split.transfer);
            unsigned dest = index - split.transfer;
            leaf->move(0, split.transfer, dest);
            new (leaf->entries + index - split.transfer) LeafEntry(entry);
            leaf->move(dest + 1, index, capacity - index);
        } else {
            left->copy(sizes[leftSibling], *leaf, 0, index);
            unsigned remaining = split.transfer - index;
            unsigned dest = sizes[leftSibling] + index;
            new (left->entries + dest) LeafEntry(entry);
            --remaining;
            left->copy(dest + 1, *leaf, index, remaining);
            leaf->move(0, remaining + index, split.middle + 1);
        }
        unsigned siblingSize = sizes[leftSibling] + split.transfer;
        leaf->setCount(split.middle + 1);
        left->setCount(siblingSize);
        parent->keys[child - 1] = left->entries[siblingSize - 1];
        changed = MovedLeft;
        success = true;
    } else {
        success = false;
        changed = Neither;
    }
    return success;
}
}   // namespace f4m_140367d80

// @f4 0x140368140
// BSTObjectArena<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs> *,BS   bstobjectarena.h:554
namespace f4m_140368150 {
struct StorageBlock
{
    uint8_t data[0x400];
    uint8_t* continuation;
};

struct Cursor
{
    const uint8_t* position;
    const StorageBlock* block;

    explicit Cursor(const uint8_t* end) : position(end), block(nullptr) {}
    Cursor(const uint8_t* begin, const StorageBlock* storage)
        : position(storage ? begin : nullptr), block(storage) {}
};

struct SegmentedStorage
{
    void* allocator;
    StorageBlock* firstBlock;
    StorageBlock* writeBlock;
    StorageBlock* lastBlock;
    size_t size;
    uint8_t* end;
    uint8_t* begin;

    Cursor BSTObjectArena_Begin() const;
};

inline const uint8_t* EndPosition(const StorageBlock* block, const uint8_t* position)
{
    if (block && position >= block->data + sizeof(block->data))
    {
        const uint8_t* continuation = block->continuation;
        if (continuation)
            position = continuation;
    }
    return position;
}

Cursor SegmentedStorage::BSTObjectArena_Begin() const
{
    const uint8_t* first = begin;
    const uint8_t* last = end;
    return first == last ? Cursor(EndPosition(lastBlock, last)) : Cursor(first, firstBlock);
}
}   // namespace f4m_140368150

// @f4 0x1403681b0
// BSTObjectArena<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeo   bstobjectarena.h:554
namespace f4m_1403681c0 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x400;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin_2(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1403681c0

// @f4 0x140368220
// BSTObjectArena<BSTTuple<BGSCombinedCellGeometryDB::CDXInfoKey,NiPointer<BGSCombinedCellGeometryDB::LoadTask> >,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_140368230 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary300(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x300) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x300);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_140368230

// @f4 0x1403682d0
// BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>::CachedGetAt   bsresourceentrydb.h:1664
namespace f4m_1403682e0 {
struct Geometry;
struct GeometryTask;
struct GeometryHandle
{
    Geometry* geometry;
};
struct GeometryQueue
{
    uint32_t state;
};
struct GeometryWorker
{
    uint8_t workerState[0x180];
    GeometryQueue queue;
};

Geometry* BSResource_REntryCache_AcquireIfAvailOrBusy(GeometryQueue* queue, GeometryTask* task);
Geometry* BSResource_REntryCache_AcquireIfAvail(GeometryQueue* queue, GeometryTask* task);
void BSResource_RHandleType_op_assign(GeometryHandle* handle, Geometry* geometry);

bool BSResource_EntryDB_CachedGetAt(GeometryWorker* worker, GeometryTask* task, GeometryHandle* handle, bool synchronized)
{
    GeometryQueue* queue = &worker->queue;
    Geometry* geometry = synchronized ? BSResource_REntryCache_AcquireIfAvailOrBusy(queue, task) : BSResource_REntryCache_AcquireIfAvail(queue, task);
    const bool found = geometry != 0;
    if (handle->geometry == geometry)
    {
        BSResource_RHandleType_op_assign(handle, 0);
    }
    BSResource_RHandleType_op_assign(handle, geometry);
    return found;
}
}   // namespace f4m_1403682e0

// @f4 0x140368340
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> > >::CachedGetAt   bsresourceentrydb.h:830
namespace f4m_140368350 {
// BSResource_EntryDBBase_CachedGetAt: finds the object for a key in the owner's table (BSResource_REntryCache_AcquireIfAvailOrBusy or, when the flag is clear,
// BSResource_REntryCache_AcquireIfAvail), stores it through the given pointer and returns whether there is one. The owner, its table and the
// object are private stand-ins in own words.

struct FoundObject;

struct ObjectTable
{
    FoundObject* BSResource_REntryCache_AcquireIfAvailOrBusy(void* key);
    FoundObject* BSResource_REntryCache_AcquireIfAvail(void* key);

    uint8_t unknown000[0x8];
};

struct TableOwner
{
    bool BSResource_EntryDBBase_CachedGetAt(void* key, FoundObject*& found, bool second);

    uint8_t unknown000[0x80];
    ObjectTable table;
};

bool TableOwner::BSResource_EntryDBBase_CachedGetAt(void* key, FoundObject*& found, bool second)
{
    found = second ? table.BSResource_REntryCache_AcquireIfAvailOrBusy(key) : table.BSResource_REntryCache_AcquireIfAvail(key);
    return found != 0;
}
}   // namespace f4m_140368350

// @f4 0x1403683b0
// BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>::Cancel   bsresourceentrydb.h:1744
namespace f4m_1403683c0 {
struct EntryNode_1403683c0 {
    uint64_t fields[4];
};

struct RHandle_1403683c0 {
    EntryNode_1403683c0* pEntry;
};

extern "C" int32_t BSResource_EntryDBBaseUtil_TryFailEntryAction(EntryNode_1403683c0* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_1403683c0* apEntry);
extern "C" void BSResource_RHandleType_op_assign(RHandle_1403683c0* apHandle, EntryNode_1403683c0* apVal);

struct QueueSlot_1403683c0 {
    EntryNode_1403683c0* pHead;
    EntryNode_1403683c0** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1403683c0* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_1403683c0 {
    QueueSlot_1403683c0 Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1403683c0* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDB_1403683c0 {
    uint64_t aHeader[304];
    BucketQueue_1403683c0 CancelQueue;

    void Cancel(RHandle_1403683c0& arHandle);
};

// src: PC_PDB_2019 0x1403683c0
void EntryDB_1403683c0::Cancel(RHandle_1403683c0& arHandle) {
    EntryNode_1403683c0* pEntry = arHandle.pEntry;
    if (pEntry) {
        if (BSResource_EntryDBBaseUtil_TryFailEntryAction(pEntry) == 1) {
            CancelQueue.Push(pEntry);
        }
        BSResource_RHandleType_op_assign(&arHandle, 0);
    }
}
}   // namespace f4m_1403683c0

// @f4 0x140368420
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> > >::CancelEntry   bsresourceentrydb.h:1227
namespace f4m_140368430 {
namespace BSResource
{
    struct EntryBase
    {
        char pad00[0x10];
    };

    class EntryDBBaseUtil
    {
    public:
        enum TryFailAction
        {
            TFA_NONE = 0,
            TFA_RELEASE = 1
        };

        static TryFailAction TryFailEntryAction(EntryBase* apEntry);

        char pad00[0x10];
    };

    template <class T, class CArgs>
    class Entry : public EntryBase
    {
    };

    template <class Traits>
    class EntryDB;

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class E>
    class EntryQueue
    {
    public:
        void Push(E* apEntry);

        E* pHead;
        E* pTail;
        uint32_t uiCount;
    };

    template <class E, int N>
    class EntryBucketQueue
    {
    public:
        void PushPrevious(E* apEntry)
        {
            uint32_t uiBucket = uiCurrentBucket + N - 1;
            uiBucket %= N;
            Buckets[uiBucket].Push(apEntry);
        }

        EntryQueue<E> Buckets[N];
        volatile uint32_t uiCurrentBucket;
    };
}

struct BGSCombinedCellGeometryDB
{
    class Data;
    struct DBTraits
    {
        char pad00[0x70];
    };
};

namespace BSResource
{
    template <class Traits>
    struct EntryDBBase;
}

namespace BSResource
{
    typedef EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::DBTraits> > CCGTraits;
    typedef Entry<BGSCombinedCellGeometryDB::Data*, CCGTraits::CArgs> CCGEntry;

    template <>
    struct EntryDBBase<CCGTraits> : public EntryDBBaseUtil, public BGSCombinedCellGeometryDB::DBTraits
    {
        void CancelEntry(CCGEntry* apEntry);

        char pad80[0x800];                              // 0x080 ECache, EStreamer
        EntryBucketQueue<CCGEntry, 128> ReleaseQueue;   // 0x880
    };
}

// src: PC_PDB_2019 0x140368430
void BSResource::EntryDBBase<BSResource::CCGTraits>::CancelEntry(CCGEntry* apEntry)
{
    if (TryFailEntryAction(apEntry) == TFA_RELEASE)
        ReleaseQueue.PushPrevious(apEntry);
}
}   // namespace f4m_140368430

// @f4 0x140368470
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> > >::CancelEntry   bsresourceentrydb.h:1227
namespace f4m_140368480 {
struct QueuedTask
{
    int BSResource_EntryDBBaseUtil_TryFailEntryAction();
};

// One frame's queue of pending tasks (lock word first).
struct FrameTaskQueue
{
    uint32_t lock;
    uint32_t unk04;
    void* unk08;
    void* unk10;

    void BSResource_EntryQueue_Push_3(QueuedTask* task);
};

// The four per-frame task queues and the current frame's index.
struct FrameTaskQueues
{
    FrameTaskQueue queues[4];
    uint32_t frame;
};

struct TaskQueueOwner
{
    FrameTaskQueues& GetFrameQueues()
    {
        return *reinterpret_cast<FrameTaskQueues*>(reinterpret_cast<uint8_t*>(this) + 0x90600);
    }

    void BSResource_EntryDBBase_CancelEntry(QueuedTask* task);
};

// Queues the task on the previous frame's queue once it reports state 1.
void TaskQueueOwner::BSResource_EntryDBBase_CancelEntry(QueuedTask* task)
{
    if (task->BSResource_EntryDBBaseUtil_TryFailEntryAction() == 1)
    {
        FrameTaskQueues& frames = GetFrameQueues();
        unsigned int previous = frames.frame + 3;
        const unsigned int* index = &previous;
        frames.queues[*index & 3].BSResource_EntryQueue_Push_3(task);
    }
}
}   // namespace f4m_140368480

// @f4 0x1403684c0
// BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>::CancelLoads   bsresourceentrydb.h:1688
namespace f4m_1403684d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSResource_EntryDBBase_EmptyLoadQueue(void*);

void BSResource_EntryDB_CancelLoads(Object* apArg1)
{
    BSResource_EntryDBBase_EmptyLoadQueue(&apArg1->m100);
}
}   // namespace f4m_1403684d0

// @f4 0x1403684d0
// BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>::CancelLoads   bsresourceentrydb.h:1688
namespace f4m_1403684e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSResource_EntryDBBase_EmptyLoadQueue_2(void*);

void BSResource_EntryDB_CancelLoads_2(Object* apArg1)
{
    BSResource_EntryDBBase_EmptyLoadQueue_2(&apArg1->m100);
}
}   // namespace f4m_1403684e0

// @f4 0x1403684e0
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>::HandleEntry,BSTSmallArrayHeapAllocator<48> >::Clear   bstarray.inl:1188
namespace f4m_1403684f0 {
// addr: 0x1403684f0
// src: PC_PDB_2019 0x1403684f0
// src: public symbol name, PC_PDB_2019 0x1403684f0

// BSFixedString
struct BSFixedString_1403684f0
{
    const char* pData;

    ~BSFixedString_1403684f0() { BSFixedString_dtor(); }

    // release
    void BSFixedString_dtor() throw();
};

// BSResource::EntryBase
struct EntryBase_1403684f0;

// BSResource::EntryDBBaseUtil::ReleaseEntryAction
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase_1403684f0* apEntry) throw();

// BSResource::EntryQueue
struct EntryQueue_1403684f0
{
    EntryBase_1403684f0* pHead;
    EntryBase_1403684f0* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    // Push
    void BSResource_EntryQueue_Push_3(EntryBase_1403684f0* apEntry) throw();
};

// BSResource::EntryDB for combined cell geometry models
struct EntryDB_1403684f0
{
    uint8_t pad00000[0x90700];
    EntryQueue_1403684f0 queues[4];
    uint32_t uiQueueIndex;
};

extern EntryDB_1403684f0* DAT_1458d08a8;

// BSResource::RHandleType
struct RHandle_1403684f0
{
    EntryBase_1403684f0* pEntry;

    ~RHandle_1403684f0()
    {
        EntryBase_1403684f0* pOld = pEntry;
        if (pOld)
        {
            EntryDB_1403684f0* pDB = DAT_1458d08a8;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pOld))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 3;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~3u);
                ((EntryQueue_1403684f0*)&((void**)pDB->queues)[uiSlot + uiSlot * 2])->BSResource_EntryQueue_Push_3(pOld);
            }
        }
    }
};

// BSQueuedResourceCollection::HandleEntry
struct HandleEntry_1403684f0
{
    RHandle_1403684f0 hHandle;
    BSFixedString_1403684f0 name;
    uint64_t uiState;
};

class BSTSmallArrayHeapAllocatorCore_1403684f0
{
public:
    // Deallocate
    void BSTSmallArrayHeapAllocatorCore_Deallocate() throw();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator_1403684f0 : public BSTSmallArrayHeapAllocatorCore_1403684f0
{
public:
    union
    {
        void* pHeap;
        char Local[N];
    };
};

template <class T, class Allocator>
class BSTArray_1403684f0 : public Allocator
{
public:
    // Clear
    void BSTArray_Clear(bool abFreeMemory);

    uint32_t uiSize;
};

template <class T, class Allocator>
void BSTArray_1403684f0<T, Allocator>::BSTArray_Clear(bool abFreeMemory)
{
    if (this->bLocal ? (void*)this->Local : this->pHeap)
    {
        uint32_t uiCount = uiSize;
        T* pItems = (T*)(this->bLocal ? (void*)this->Local : this->pHeap);
        for (uint32_t i = 0; i < uiCount; ++i)
            pItems[i].~T();
        if (abFreeMemory)
            this->BSTSmallArrayHeapAllocatorCore_Deallocate();
        uiSize = 0;
    }
}

template class BSTArray_1403684f0<HandleEntry_1403684f0, BSTSmallArrayHeapAllocator_1403684f0<48> >;
}   // namespace f4m_1403684f0

// @f4 0x1403685b0
// BSTObjectArena<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs> *,BS   bstobjectarena.h:367
namespace f4m_1403685c0 {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_1403685c0

// @f4 0x140368700
// BSTObjectArena<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeo   bstobjectarena.h:367
namespace f4m_140368710 {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear_2(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_140368710

// @f4 0x140368850
// BSTObjectArena<BSTTuple<BGSCombinedCellGeometryDB::CDXInfoKey,NiPointer<BGSCombinedCellGeometryDB::LoadTask> >,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_140368860 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct RefObj_140368860 {
    virtual ~RefObj_140368860();
    uint8_t pad08[0x28];
    long refCount;

    uint32_t DecRef() {
        uint32_t r = _InterlockedDecrement(&refCount);
        if (r == 0) {
            delete this;
        }
        return r;
    }
};

struct Item_140368860 {
    uint64_t unk00[2];
    RefObj_140368860* ptr;

    ~Item_140368860() {
        RefObj_140368860* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page_140368860 {
    Item_140368860 items[32];
    Page_140368860* next;
};

struct ChunkQueue_140368860 {
    uint64_t unk00;
    Page_140368860* head;
    Page_140368860** tailNext;
    Page_140368860* tail;
    Page_140368860* freeList;
    Item_140368860* headPtr;
    Item_140368860* curItem;
    uint32_t count;

    void PopFrontPage(Page_140368860* cur, Page_140368860* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining smart-pointer items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_140368860::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_140368860();
        Page_140368860* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_140368860* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_140368860

// @f4 0x1403689c0
// BSTLocklessQueue::PtrMultiProdCons<BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest,2048,0>::Clear   bstlocklessqueue.h:202
namespace f4m_1403689d0 {
// BSTLocklessQueue_PtrMultiProdCons_Clear: clears the object's 0x4000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_1403689d0 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_1403689d0 {
    void BSTLocklessQueue_PtrMultiProdCons_Clear();

    uint64_t       table[0x800];  // 0
    Bucket_1403689d0 buckets[4];    // 4000
};

void Object_1403689d0::BSTLocklessQueue_PtrMultiProdCons_Clear()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_1403689d0

// @f4 0x140368a00
// BSTLocklessQueue::PtrMultiProdCons<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,16384,0>::Clear   bstlocklessqueue.h:202
namespace f4m_140368a10 {
// BSTLocklessQueue_PtrMultiProdCons_Clear_2: clears the object's 0x20000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_140368a10 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_140368a10 {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_2();

    uint64_t       table[0x4000];  // 0
    Bucket_140368a10 buckets[4];    // 20000
};

void Object_140368a10::BSTLocklessQueue_PtrMultiProdCons_Clear_2()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_140368a10

// @f4 0x140368a70
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedC   bstlocklessqueue.h:202
namespace f4m_140368a80 {
// BSTLocklessQueue_PtrMultiProdCons_Clear_3: clears the object's 0x10000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_140368a80 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_140368a80 {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_3();

    uint64_t       table[0x2000];  // 0
    Bucket_140368a80 buckets[4];    // 10000
};

void Object_140368a80::BSTLocklessQueue_PtrMultiProdCons_Clear_3()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_140368a80

// @f4 0x140368ab0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTr   bsresourceentrycache.h:756
namespace f4m_140368ac0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void BSResource_REntryCache_Clear(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace f4m_140368ac0

// @f4 0x140368b70
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryD   bsresourceentrycache.h:756
namespace f4m_140368b80 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock word value while a writer holds the lock.
const long kWriteLocked = static_cast<long>(0x80000000u);

// Interlocked helpers on a 32-bit lock word; both operands are read back from memory.
inline long AtomicCompareExchange(volatile long* target, volatile long comparand, volatile long value)
{
    return _InterlockedCompareExchange(target, value, comparand);
}

inline long AtomicExchange(volatile long* target, volatile long value)
{
    return _InterlockedExchange(target, value);
}

// Back-off for a contended lock: yields the time slice 10000 times, then sleeps 1 ms per retry.
struct SpinWait {
    uint32_t count;

    void Wait()
    {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

// Write-locked slot table: lock word, slot array, slot count and two counters.
struct LockedSlotTable {
    volatile long lock; // +0x00
    uint64_t* slots;    // +0x08
    uint32_t slotCount; // +0x10
    uint32_t unk14;     // +0x14
    uint32_t unk18;     // +0x18

    void BSResource_REntryCache_Clear_2();
};

// Takes the write lock, zeroes every slot and both counters, then releases the lock.
void LockedSlotTable::BSResource_REntryCache_Clear_2()
{
    SpinWait spin = { 0 };
    if (AtomicCompareExchange(&lock, 0, kWriteLocked) != 0) {
        do {
            spin.Wait();
        } while (AtomicCompareExchange(&lock, 0, kWriteLocked) != 0);
    }
    _mm_mfence();
    for (uint32_t i = 0; i < slotCount; ++i) {
        slots[i] = 0;
    }
    unk14 = 0;
    unk18 = 0;
    _mm_mfence();
    AtomicExchange(&lock, 0);
}
}   // namespace f4m_140368b80

// @f4 0x140368c30
// BSTObjectArena<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs> *,BS   bstobjectarena.h:346
namespace f4m_140368c40 {
// BSTObjectArena_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[128];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_140368c40

// @f4 0x140368cc0
// BSTObjectArena<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeo   bstobjectarena.h:346
namespace f4m_140368cd0 {
// BSTObjectArena_ClearFront_2: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[128];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront_2(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront_2(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_140368cd0

// @f4 0x140368d50
// BSTObjectArena<BSTTuple<BGSCombinedCellGeometryDB::CDXInfoKey,NiPointer<BGSCombinedCellGeometryDB::LoadTask> >,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_140368d60 {
uint64_t BSTObjectArena_RemoveHeadPage(uint64_t, uint32_t);
struct InterlockedWord4At30 {
    uint8_t precedingFields[48];
    volatile long value;
};
class DispatchInterface140368d60_2b {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t BSTObjectArena_ClearFront_3(uint64_t arg1, uint8_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    const uint64_t value201 = *reinterpret_cast<const uint64_t*>(value101 + 0x10);
    if (!(value201 == 0)) {
        const uint32_t atomicValue291 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At30*>(value201)->value));
        if (!(atomicValue291 != 0)) {
            const uint64_t value351 = *reinterpret_cast<const uint64_t*>(value201);
            reinterpret_cast<DispatchInterface140368d60_2b*>(value201)->Invoke(1);
        }
    }
    const uint64_t value451 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x30) + 0x18);
    const uint64_t value601 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (value601 < (value451 + 0x300)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) - 1);
        return (value451 + 0x300);
    } else {
        const uint64_t callResult731 = BSTObjectArena_RemoveHeadPage(arg1, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(arg2))));
        *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) - 1);
        return callResult731;
    }
}
}   // namespace f4m_140368d60

// @f4 0x140368db0
// BSTBTreePolicy<TESBoundObject *,TESBoundObject *,BSTScrapSet<TESBoundObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearImpl   bstbtree.h:401
namespace f4m_140368dc0 {
extern void BSTBTreePolicy_ClearNode(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_140368dc0

// @f4 0x140369040
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTr   bsresourceentrycache.h:770
namespace f4m_140369050 {
struct HeapObject {
    uint8_t field_00[0x18];
    void* field_18;
    void* field_20;
    uint32_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(char* heap, int* state);
void* MemoryManager_Allocate(char* heap, size_t size, uint32_t alignment, bool flag);
void BSResource_EntryBase_ctor(HeapObject* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
HeapObject* BSResource_REntryCache_Create(void* owner, void* argument)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    HeapObject* object = static_cast<HeapObject*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(HeapObject), 0, false));
    if (object) {
        BSResource_EntryBase_ctor(object, argument);
        object->field_18 = 0;
        object->field_20 = 0;
        object->field_28 = 0;
        return object;
    }
    return 0;
}
}   // namespace f4m_140369050

// @f4 0x1403690c0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryD   bsresourceentrycache.h:770
namespace f4m_1403690d0 {
struct Result1;

struct Result1
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned int u30;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);
void BSResource_EntryBase_ctor(Result1*, unsigned __int64);

Result1* BSResource_REntryCache_Create_2(void*, unsigned __int64 auiArg1)
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x38, 0, false));
	if (r1)
	{
	BSResource_EntryBase_ctor(r1, auiArg1);
	r1->u18 = 0;
	r1->u20 = 0;
	r1->u28 = 0;
	r1->u30 = 0;
	return r1;
	}
	return r1;
}
}   // namespace f4m_1403690d0

// @f4 0x1403693b0
// BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager,BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey,BGSCombinedCellGeometryDB::CDXInfoKey,4096>,3>::CursorBalancedInsert   bstbtreefile.h:1271
namespace f4m_1403693c0 {
bool BSBTreeFile_BPTree_CursorTrySiblingOverflow(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags);
void BSBTreeFile_BPTree_CursorInsertSplitNonRoot(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags);

void BSBTreeFile_BPTree_CursorBalancedInsert(uint64_t object, uint64_t source, uint64_t value, uint64_t context, uint32_t count, uint32_t flags)
{
    if (!BSBTreeFile_BPTree_CursorTrySiblingOverflow(object, source, value, context, count, flags))
        BSBTreeFile_BPTree_CursorInsertSplitNonRoot(object, source, value, context, count, flags);
}
}   // namespace f4m_1403693c0

// @f4 0x140369490
// BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager,BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey,BGSCombinedCellGeometryDB::CDXInfoKey,4096>,3>::CursorGoto   bstbtreefile.h:809
namespace f4m_1403694a0 {
// src: PC_PDB_2019 0x1403694a0

namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
    unsigned __int64 HighBits;
    unsigned __int64 LowBits;

    bool operator==(const CDXInfoKey& o) const { return (HighBits == o.HighBits) & (LowBits == o.LowBits); }
    bool operator<(const CDXInfoKey& o) const { return ((LowBits < o.LowBits) & (HighBits == o.HighBits)) | (HighBits < o.HighBits); }
};
namespace CDX {
class Pager;
}
}

// The tree, its pages and cursor are private stand-ins for the templated game types.
struct CellPage {
    BGSCombinedCellGeometryDB::CDXInfoKey keys[170];
    unsigned __int64 children[170];
    unsigned uiPad[3];
    unsigned uiCount;
};

struct CellLeafNode;

bool BSBTreeFile_PGFSEDL_Search(const CellLeafNode* apLeaf, const BGSCombinedCellGeometryDB::CDXInfoKey& arKey, unsigned& auiPosOut);

struct CellPageEntry {
    CellPage* pPage;
    unsigned __int64 uiPageIndex;
};

struct CellCursor {
    CellPageEntry PageA[3];
    unsigned uiPosA[3];
    unsigned uiDepth;
};

struct CellBPTree {
    void* pFPol;
    CellPage* pRoot;
    unsigned __int64 uiRootPageIndex;
    unsigned uiActive;
    unsigned uiDepth;
};

bool BSBTreeFile_BPTree_CursorGoto(const CellBPTree* self, CellCursor& arCursor, const BGSCombinedCellGeometryDB::CDXInfoKey& arKey)
{
    unsigned i = 0;
    bool found = false;
    if (arCursor.PageA[0].pPage != self->pRoot) {
        arCursor.PageA[0].pPage = self->pRoot;
        arCursor.PageA[0].uiPageIndex = self->uiRootPageIndex;
    }
    do {
        CellPage* pPage = arCursor.PageA[i].pPage;
        CellPage* pNode = (pPage->uiCount & 0x80000000) ? 0 : pPage;
        if (pNode) {
            unsigned lo = 0;
            unsigned hi = pNode->uiCount;
            while (lo < hi) {
                unsigned mid = (lo + hi) >> 1;
                const BGSCombinedCellGeometryDB::CDXInfoKey& k = pNode->keys[mid];
                if (arKey == k) {
                    hi = mid;
                    break;
                }
                if (arKey < k) {
                    hi = mid;
                } else {
                    lo = mid + 1;
                }
            }
            arCursor.uiPosA[i] = hi;
            ++i;
            const unsigned __int64& child = pNode->children[hi];
            if (arCursor.PageA[i].uiPageIndex != child) {
                arCursor.PageA[i].pPage = (CellPage*)child;
                arCursor.PageA[i].uiPageIndex = child;
            }
        } else {
            found = BSBTreeFile_PGFSEDL_Search((const CellLeafNode*)pPage, arKey, arCursor.uiPosA[i]);
            ++i;
        }
    } while (i < self->uiDepth);
    arCursor.uiDepth = i;
    return found;
}
}   // namespace f4m_1403694a0

// @f4 0x1403695f0
// BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager,BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey,BGSCombinedCellGeometryDB::CDXInfoKey,4096>,3>::CursorInsertAt   bstbtreefile.h:1012
namespace f4m_140369600 {
// Source: disassembly of 0x140369600 + library pdb_class (BPTree<...,3>, Cursor, Cursor::PageEntry, PagePtr, CDXInfoKey, PGFSEDL::LeafNode, PageBasics::InteriorNode, MemoryPager, CDX::Pager, BSIntToType<1>) + pdb_function 0x140369600 (params arCursor/arEntry/arPrevious/abKeyFound, locals uinewPage/keysplit) + map callee names

// bscoretypes.h
template <int N>
struct BSIntToType {
};

// Layouts below: PC_PDB_2019 class layouts (bgscombinedcellgeometrydb.cpp, bstbtreefile.h)
namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
    CDXInfoKey() : HighBits(0), LowBits(0) {}
    // src: reasoned (member-wise copy as the disasm of 0x140369600 shows; Q14: a user copy-assign keeps the game's register seats)
    CDXInfoKey& operator=(const CDXInfoKey& arKey)
    {
        HighBits = arKey.HighBits;
        LowBits = arKey.LowBits;
        return *this;
    }

    uint64_t HighBits;   // 0x00
    uint64_t LowBits;    // 0x08
};
}

namespace BSBTreeFile {
class MemoryPager {
public:
    bool AllocatePage(void*& apPage, uint64_t& auiPageIndex);

    uint32_t uiPageSize;   // 0x00
};

template <class Key, unsigned int PageSize>
struct PageBasics {
    struct InteriorNode;
};

template <class Key, class Value, unsigned int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize> {
    struct LeafNode {
        Value EntryA[PageSize / 16 - 2];   // 0x000 (4064 bytes)
    };

    static bool TryInsertAt(LeafNode* apNode, const Key& arEntry, uint32_t auiPos);
    static void InsertSplit(LeafNode* __restrict apNewNode, LeafNode* __restrict apNode, const Key& arEntry, uint32_t auiPos, Key& akeysplit);
};

template <class Pager, class Policy, unsigned int Depth>
class BPTree : public Policy {
public:
    class PagePtr {
    public:
        union {
            typename Policy::InteriorNode* pIN;
            typename Policy::LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;          // 0x00
            uint64_t uiPageIndex;   // 0x08
        };

        PageEntry PageA[Depth];     // 0x00
        uint32_t uiPosA[Depth];     // 0x30
        uint32_t uiDepth;           // 0x3c
    };

    bool CursorInsertAt(Cursor& arCursor, const BGSCombinedCellGeometryDB::CDXInfoKey& arEntry, BGSCombinedCellGeometryDB::CDXInfoKey& arPrevious, bool abKeyFound);

private:
    bool CursorBalancedInsert(Cursor& arCursor, typename Policy::LeafNode* apNode, const BGSCombinedCellGeometryDB::CDXInfoKey& arEntry, uint32_t auiPos, uint32_t auiLevel, BSIntToType<1>);
    void NewRoot(const BGSCombinedCellGeometryDB::CDXInfoKey& akeysplit, uint64_t auiPageIndex);

    Pager* pFPol;                 // 0x00
    PagePtr pRoot;                // 0x08
    uint64_t uiRootPageIndex;     // 0x10
    uint32_t uiActive;            // 0x18
    uint32_t uiDepth;             // 0x1c
};
}

namespace BGSCombinedCellGeometryDB {
class CDX {
public:
    class Pager : public BSBTreeFile::MemoryPager {
    };
};
}

// src: reasoned (alias for the PDB class BPTree<CDX::Pager, PGFSEDL<CDXInfoKey, CDXInfoKey, 4096>, 3>)
typedef BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager, BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>, 3> CDXTree;

// src: PC_PDB_2019 0x140369600
template <>
bool CDXTree::CursorInsertAt(Cursor& arCursor, const BGSCombinedCellGeometryDB::CDXInfoKey& arEntry, BGSCombinedCellGeometryDB::CDXInfoKey& arPrevious, bool abKeyFound)
{
    bool bResult = false;
    if (arCursor.uiDepth == uiDepth) {
        uint32_t uiLevel = arCursor.uiDepth - 1;
        PagePtr pPage = arCursor.PageA[uiLevel].pPage;
        uint32_t uiPos = arCursor.uiPosA[uiLevel];
        if (abKeyFound) {
            arPrevious = pPage.pLN->EntryA[uiPos];
            pPage.pLN->EntryA[uiPos] = arEntry;
            bResult = true;
        } else {
            bResult = TryInsertAt(pPage.pLN, arEntry, uiPos);
            if (!bResult) {
                if (uiLevel) {
                    bResult = CursorBalancedInsert(arCursor, pPage.pLN, arEntry, uiPos, uiLevel - 1, BSIntToType<1>());
                } else {
                    BGSCombinedCellGeometryDB::CDXInfoKey keysplit;
                    uint64_t uinewPage = 0;
                    void* pNewPage = 0;
                    if (pFPol->AllocatePage(pNewPage, uinewPage)) {
                        InsertSplit(static_cast<LeafNode*>(pNewPage), pPage.pLN, arEntry, uiPos, keysplit);
                        NewRoot(keysplit, uinewPage);
                        bResult = true;
                    }
                }
            }
            if (bResult)
                ++uiActive;
        }
    }
    return bResult;
}
}   // namespace f4m_140369600

// @f4 0x140369770
// BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager,BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey,BGSCombinedCellGeometryDB::CDXInfoKey,4096>,3>::CursorInsertSplitNonRoot   bstbtreefile.h:1339
namespace f4m_140369780 {
struct TreeKey {
  unsigned __int64 first, second;
  TreeKey() : first(0), second(0) {}
  TreeKey(const TreeKey &k) : first(k.first), second(k.second) {}
};

struct InteriorPage;
typedef InteriorPage *PageLink;
struct InteriorPage {
  TreeKey keys[170];
  PageLink children[171];
  unsigned pageMetadata;
  unsigned count;
  void shiftRight(unsigned index, unsigned end) {
    unsigned moved = end - index;
    if (moved) {
      unsigned keyBytes = moved * sizeof(TreeKey),
               childBytes = moved * sizeof(PageLink);
      memmove_s(keys + index + 1, keyBytes, keys + index, keyBytes);
      memmove_s(children + index + 2, childBytes, children + index + 1,
                childBytes);
    }
  }
  bool insert(const TreeKey &key, PageLink child, unsigned index) {
    unsigned size = count;
    bool fits = size < 170;
    if (fits) {
      shiftRight(index, size);
      new (keys + index) TreeKey(key);
      children[index + 1] = child;
      count = size + 1;
    }
    return fits;
  }
};
typedef InteriorPage TreePage;

struct PageHandle {
  TreePage *page;
  unsigned __int64 pageIndex;
};
struct TreePath {
  PageHandle nodes[3];
  unsigned slots[3];
  unsigned depth;
};
struct PagePtr {
  TreePage *page;
  operator TreePage *() const { return page; }
  TreePage *operator->() const { return page; }
};
struct ChildIndex {
  unsigned __int64 index;
  operator PageLink() const { return (PageLink)index; }
};
struct PageAllocator;
struct Leaf;
struct LeafRecord;
struct ResourceTree {
  PageAllocator *allocator;
  TreePage *root;
  unsigned __int64 rootIndex;
  unsigned records, height;
};
extern bool BSBTreeFile_MemoryPager_AllocatePage(PageAllocator *, TreePage *&, PageLink &);
extern void BSBTreeFile_PGFSEDL_InsertSplit(TreePage *, Leaf *, const LeafRecord &, unsigned,
                          TreeKey &);
extern bool BSBTreeFile_PageBasics_TryOverflowRight(PageLink, TreePage *, const TreeKey &, PageLink,
                          unsigned, TreePage *, unsigned);
extern bool BSBTreeFile_PageBasics_TryOverflowLeft(PageLink, TreePage *, const TreeKey &, PageLink,
                          unsigned, TreePage *, unsigned);
extern void BSBTreeFile_PageBasics_InsertSplit(TreePage *, TreePage *, TreeKey &, PageLink,
                          unsigned);
namespace BGSCombinedCellGeometryDB
{
    class CDXInfoKey
    {
    public:
        unsigned __int64 first, second;
        CDXInfoKey() : first(0), second(0) {}
        CDXInfoKey(const CDXInfoKey& k) : first(k.first), second(k.second) {}
    };

    namespace CDX
    {
        class Pager
        {
        public:
            char pad00[8];
        };
    }
}

namespace BSBTreeFile
{
    template <class TKey, class TValue, int N>
    struct PGFSEDL
    {
        struct LeafNode;

        BGSCombinedCellGeometryDB::CDX::Pager* allocator;
        PagePtr root;
        unsigned __int64 rootIndex;
        unsigned records, height;
    };

    template <class TPager, class TTree, int N>
    class BPTree : public TTree
    {
    public:
        struct Cursor
        {
            PageHandle nodes[3];
            unsigned slots[3];
            unsigned depth;
        };

    private:
        bool CursorInsertSplitNonRoot(Cursor& arCursor, typename TTree::LeafNode* apLeaf,
            const BGSCombinedCellGeometryDB::CDXInfoKey& arEntry,
            unsigned int auiLeafPos, unsigned int auiParentIndex);
    };
}

// src: PC_PDB_2019 0x140369780
bool BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager, BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>, 3>::CursorInsertSplitNonRoot(
    Cursor& arCursor, PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>::LeafNode* apLeaf,
    const BGSCombinedCellGeometryDB::CDXInfoKey& arEntry, unsigned int auiLeafPos, unsigned int auiParentIndex) {
  TTree *self = this;
  PageLink handle = 0;
  TreePage *newPage = 0;
  bool success = BSBTreeFile_MemoryPager_AllocatePage((PageAllocator*)self->allocator, newPage, handle);
  if (success) {
    BGSCombinedCellGeometryDB::CDXInfoKey key;
    unsigned pending = 1;
    unsigned remainingLevels = auiParentIndex + 1;
    PageLink child = handle;
    BSBTreeFile_PGFSEDL_InsertSplit(newPage, (Leaf*)apLeaf, (const LeafRecord&)arEntry, auiLeafPos, (TreeKey&)key);
    do {
      TreePage *page = arCursor.nodes[auiParentIndex].page;
      unsigned index = arCursor.slots[auiParentIndex];
      if (page->insert((const TreeKey&)key, child, index))
        pending = false;
      else {
        if (auiParentIndex) {
          unsigned parentLevel = auiParentIndex - 1;
          TreePage *parent = arCursor.nodes[parentLevel].page;
          unsigned branch = arCursor.slots[parentLevel];
          if (branch + 1 <= parent->count &&
              BSBTreeFile_PageBasics_TryOverflowRight(parent->children[branch + 1], page, (const TreeKey&)key, child,
                            index, parent, branch))
            pending = false;
          if (pending && branch &&
              BSBTreeFile_PageBasics_TryOverflowLeft(parent->children[branch - 1], page, (const TreeKey&)key, child,
                            index, parent, branch))
            pending = false;
        }
        if (pending) {
          TreePage *right = 0;
          if (BSBTreeFile_MemoryPager_AllocatePage((PageAllocator*)self->allocator, right, handle)) {
            BSBTreeFile_PageBasics_InsertSplit(right, page, (TreeKey&)key, child, index);
            child = handle;
            remainingLevels = auiParentIndex--;
          }
        }
      }
      if (!remainingLevels) {
        if (pending) {
          PageLink left = 0;
          TreePage *copy = 0;
          if (BSBTreeFile_MemoryPager_AllocatePage((PageAllocator*)self->allocator, copy, left)) {
            memcpy_s(copy, sizeof(TreePage), (TreePage*)self->root, sizeof(TreePage));
            PagePtr root = self->root;
            ChildIndex leftChild = { (unsigned __int64)left };
            new (root->keys) TreeKey((const TreeKey&)key);
            root->children[0] = leftChild;
            root->children[1] = child;
            root->count = 1;
            ++self->height;
          }
        }
        return true;
      }
    } while (pending);
    return true;
  }
  return false;
}
}   // namespace f4m_140369780

// @f4 0x140369aa0
// BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager,BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey,BGSCombinedCellGeometryDB::CDXInfoKey,4096>,3>::CursorNext   bstbtreefile.h:871
namespace f4m_140369ab0 {
namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
    unsigned __int64 HighBits;
    unsigned __int64 LowBits;
};
class CDX {
public:
    class Pager;
};
}

namespace BSBTreeFile {
template<class Key, int PageSize>
struct PageBasics {
    static const unsigned* QFlagsAddr(const void* page) {
        return static_cast<const unsigned*>(page) + PageSize / sizeof(unsigned) - 1;
    }

    struct InteriorNode {
        Key KeyA[170];
        unsigned __int64 uiPageIndexA[171];
    };

    static const InteriorNode* QInteriorNode(const void* page) {
        return (*QFlagsAddr(page) & 0x80000000) ? 0 : static_cast<const InteriorNode*>(page);
    }
};

template<class Entry, class Key, int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize> {
    struct LeafNode {
        Entry EntryA[254];
    };

    static bool GetAt(LeafNode* node, unsigned pos, Entry& entry) {
        bool valid = pos < (*PageBasics<Key, PageSize>::QFlagsAddr(node) & 0x7fffffff);
        if (valid)
            entry = node->EntryA[pos];
        return valid;
    }
};

template<class Pager, class Policy, int MaxDepth>
class BPTree : public Policy {
public:
    class PagePtr {
    public:
        operator typename Policy::LeafNode*() const { return pLN; }
        union {
            typename Policy::InteriorNode* pIN;
            typename Policy::LeafNode* pLN;
            void* pV;
        };
    };

    struct Cursor {
        struct PageEntry {
            PagePtr pPage;
            unsigned __int64 uiPageIndex;
        };
        PageEntry PageA[MaxDepth];
        unsigned uiPosA[MaxDepth];
        unsigned uiDepth;
    };

    bool CursorGetAt(const Cursor& cursor, BGSCombinedCellGeometryDB::CDXInfoKey& entry) const {
        return cursor.uiDepth == uiDepth &&
               Policy::GetAt(cursor.PageA[uiDepth - 1].pPage, cursor.uiPosA[uiDepth - 1], entry);
    }

    bool CursorNext(Cursor& arCursor, BGSCombinedCellGeometryDB::CDXInfoKey& arEntry) const;

    Pager* pFPol;
    PagePtr pRoot;
    unsigned __int64 uiRootPageIndex;
    unsigned uiActive;
    unsigned uiDepth;
};

typedef BGSCombinedCellGeometryDB::CDXInfoKey Key;
typedef PGFSEDL<Key, Key, 4096> Policy;
typedef BPTree<BGSCombinedCellGeometryDB::CDX::Pager, Policy, 3> Tree;

// src: PC_PDB_2019 0x140369ab0
template<> bool Tree::CursorNext(Cursor& arCursor, Key& arEntry) const
{
    bool found = GetAt(arCursor.PageA[uiDepth - 1].pPage, arCursor.uiPosA[uiDepth - 1], arEntry);

    if (found) {
        ++arCursor.uiPosA[arCursor.uiDepth - 1];
    } else if (uiDepth > 1) {
        unsigned level = arCursor.uiDepth - 2;
        for (;;) {
            unsigned next = arCursor.uiPosA[level] + 1;
            PagePtr page = arCursor.PageA[level].pPage;
            if (next <= *QFlagsAddr(arCursor.PageA[level].pPage.pIN)) {
                const Policy::InteriorNode* node = QInteriorNode(page.pV);
                do {
                    arCursor.uiPosA[level++] = next;
                    page.pV = reinterpret_cast<void*>(node->uiPageIndexA[next]);
                    arCursor.PageA[level].pPage = page;
                    arCursor.PageA[level].uiPageIndex = node->uiPageIndexA[next];
                    node = QInteriorNode(page.pV);
                    next = 0;
                } while (node);

                arCursor.uiPosA[level] = 0;
                found = CursorGetAt(arCursor, arEntry);
                ++arCursor.uiPosA[level];
                if (found)
                    break;
            } else if (level) {
                --level;
                continue;
            } else {
                break;
            }
        }
    }
    return found;
}
}
}   // namespace f4m_140369ab0

// @f4 0x140369c50
// BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager,BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey,BGSCombinedCellGeometryDB::CDXInfoKey,4096>,3>::CursorTrySiblingOverflow   bstbtreefile.h:1296
namespace f4m_140369c60 {
namespace BGSCombinedCellGeometryDB
{
    class CDXInfoKey
    {
    public:
        uint64_t first;
        uint64_t second;
    };
    namespace CDX
    {
        class Pager;
    }
}

namespace BSBTreeFile
{
    template <class TKey, unsigned int PAGE_SIZE>
    struct PageBasics
    {
        struct InteriorNode
        {
            TKey KeyA[170];
            void* ChildA[171];
            uint32_t uiReserved;
            uint32_t uiKeyCount;
        };
    };

    template <class TEntry, class TKey, unsigned int PAGE_SIZE>
    struct PGFSEDL
    {
        typedef typename PageBasics<TKey, PAGE_SIZE>::InteriorNode InteriorNode;

        struct LeafNode;

        static bool BalancedInsert(
            LeafNode* __restrict apLeft,
            LeafNode* __restrict apRight,
            LeafNode* __restrict apLeaf,
            const TEntry& arEntry,
            unsigned int auiLeafPos,
            InteriorNode* __restrict apParent,
            unsigned int auiParentPos,
            unsigned int& aruiDirtyMask);
    };

    template <class TPager, class TPageLayout, unsigned int MAX_DEPTH>
    class BPTree : public TPageLayout
    {
    public:
        typedef typename TPageLayout::LeafNode LeafNode;
        typedef typename TPageLayout::InteriorNode InteriorNode;

        struct PagePtr
        {
            PagePtr() : pPage(0) {}
            PagePtr(void* apPage) : pPage(apPage) {}
            void* pPage;
        };

        struct Cursor
        {
            struct PageEntry
            {
                InteriorNode* pPage;
                uint64_t uiPageIndex;
            };

            PageEntry PageA[MAX_DEPTH];
            unsigned int uiPosA[MAX_DEPTH];
            unsigned int uiDepth;
        };

    private:
        bool CursorTrySiblingOverflow(
            const Cursor& arCursor,
            LeafNode* apLeaf,
            const BGSCombinedCellGeometryDB::CDXInfoKey& arEntry,
            unsigned int auiLeafPos,
            unsigned int auiParentIndex) const;

        TPager* pFPol;
        PagePtr pRoot;
        uint64_t uiRootPageIndex;
        unsigned int uiActive;
        unsigned int uiDepth;
    };
}

// src: PC_PDB_2019 0x140369c60
template <>
bool BSBTreeFile::BPTree<
    BGSCombinedCellGeometryDB::CDX::Pager,
    BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey, BGSCombinedCellGeometryDB::CDXInfoKey, 4096>,
    3>::CursorTrySiblingOverflow(
    const Cursor& arCursor,
    LeafNode* apLeaf,
    const BGSCombinedCellGeometryDB::CDXInfoKey& arEntry,
    unsigned int auiLeafPos,
    unsigned int auiParentIndex) const
{
    InteriorNode* pParent = arCursor.PageA[auiParentIndex].pPage;
    PagePtr kLeft;
    PagePtr kRight;
    unsigned int uiParentPos = arCursor.uiPosA[auiParentIndex];

    unsigned int uiSiblings = (uiParentPos != 0)
        ? (kLeft.pPage = pParent->ChildA[uiParentPos - 1], true)
        : false;
    uiSiblings += (uiParentPos + 1 <= pParent->uiKeyCount)
        ? (kRight.pPage = pParent->ChildA[uiParentPos + 1], true)
        : false;
    if (uiSiblings != 0)
    {
        unsigned int uidirtyMask;
        return BalancedInsert(
            static_cast<LeafNode*>(kLeft.pPage),
            static_cast<LeafNode*>(kRight.pPage),
            apLeaf,
            arEntry,
            auiLeafPos,
            pParent,
            uiParentPos,
            uidirtyMask);
    }

    return false;
}
}   // namespace f4m_140369c60

// @f4 0x140369d00
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,NiPointer<NiNode>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140369d10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140369d10

// @f4 0x140369d40
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSGeometry *,NiPointer<BSFadeNode>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140369d50 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140369d50

// @f4 0x140369d90
// BSTBTreePolicy<TESBoundObject *,TESBoundObject *,BSTScrapSet<TESBoundObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::DeleteNode   bstbtree.h:1122
namespace f4m_140369da0 {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_140369da0

// @f4 0x140369e40
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>::HandleEntry,BSTSmallArrayHeapAllocator<48> >::DestructItems   bstarray.inl:1452
namespace f4m_140369e50 {
extern "C" unsigned __int64 DAT_1458d08a8;

extern "C" void BSResource_EntryQueue_Push_3(void* bucket, void* entry);  // EntryQueue::Push  // src: PDB 1.10.155
extern "C" void BSFixedString_dtor(void* string);               // BSFixedString::~BSFixedString  // src: PDB 1.10.155
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);                // ReleaseEntryAction  // src: PDB 1.10.155

// A handle kept in the queued resource collection.  // src: PDB 1.10.155
struct ResourceHandle
{
    void* pExternal;  // +0x00
    void* name;       // +0x08  (BSFixedString)
    void* unk;        // +0x10
};

// Storage of a BSTArray with a small inline buffer.  // src: PDB 1.10.155
struct SmallArrayStorage
{
    uint32_t uiCapacity : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union
    {
        void* pExternal;
        char internalBuffer[48];
    } Buffer;
};

// One bucket of the release queue.  // src: PDB 1.10.155
struct ReleaseBucket
{
    void* first;
    char pad[16];
};

// Singleton database that owns the release queue.  // src: PDB 1.10.155
struct EntryDb
{
    char pad[0x90700];
    ReleaseBucket releaseQueue[4];  // +0x90700
    volatile uint32_t uiStep;       // +0x90760
};

// BSTArray<BSQueuedResourceCollection<...>::HandleEntry, BSTSmallArrayHeapAllocator<48> >::DestructItems
// src: PDB 1.10.155
void BSTArray_DestructItems(SmallArrayStorage* pArray, unsigned int aiStartIndex, unsigned int aiCount)
{
    void* pStorage = pArray->uiUsingInternalBuffer ? (void*)&pArray->Buffer : (void*)pArray->Buffer.pExternal;
    ResourceHandle* pItems = (ResourceHandle*)pStorage;

    ResourceHandle* pItem = pItems + aiStartIndex;
    if (aiCount != 0)
    {
        unsigned __int64 remaining = aiCount;
        do
        {
            BSFixedString_dtor(&pItem->name);
            void* pExternal = pItem->pExternal;
            if (pExternal != nullptr)
            {
                EntryDb* pDb = (EntryDb*)DAT_1458d08a8;
                if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pExternal))
                {
                    unsigned int uiIndex = pDb->uiStep + 3;
                    uiIndex &= 3;
                    BSResource_EntryQueue_Push_3(&pDb->releaseQueue[uiIndex], pExternal);
                }
            }
            ++pItem;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_140369e50

// @f4 0x140369ee0
// BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>::DoClearHandles   bsqueuedresourcecollection.h:237
namespace f4m_140369ef0 {
void BSTArray_Clear(void*, bool);

void BSQueuedResourceCollection_DoClearHandles(void* apArg1)
{
    BSTArray_Clear((uint8_t*)apArg1 + 0x88, true);
}
}   // namespace f4m_140369ef0

// @f4 0x140369ff0
// BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>::DoForceLoad   bsqueuedresourcecollection.h:260
namespace f4m_14036a000 {
void BSQueuedResourceCollection_ProcessBusyHandles(void* apThis, void* apOut);

void BSQueuedResourceCollection_DoForceLoad(char* apThis)
{
	char acBuffer[8];
	BSQueuedResourceCollection_ProcessBusyHandles(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace f4m_14036a000

// @f4 0x14036a010
// BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>::DoGetBusyHandleCount   bsqueuedresourcecollection.h:234
namespace f4m_14036a020 {
struct UnkTarget_14036a020
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    volatile unsigned int flags;  // 0x0C, state in bits 28-30
};

struct UnkSlot_14036a020
{
    UnkTarget_14036a020* target;  // 0x00
    void* data;         // 0x08
    unsigned int next;  // 0x10, 0xFFFFFFFF ends the chain
};

// Small array: bit 31 of capacity set means the slots are stored in place.
struct UnkSlotArray_14036a020
{
    unsigned int capacity;  // 0x00
    UnkSlot_14036a020* heapSlots;     // 0x08

    UnkSlot_14036a020* Slots()
    {
        return (capacity & 0x80000000) ? reinterpret_cast<UnkSlot_14036a020*>(&heapSlots) : heapSlots;
    }
};

struct UnkSlotList_14036a020
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    int count;                // 0x78
    unsigned int unk7C;
    unsigned long long unk80;
    UnkSlotArray_14036a020 slots;       // 0x88
    unsigned long long unk98;
    unsigned long long unkA0;
    unsigned long long unkA8;
    unsigned long long unkB0;
    unsigned long long unkB8;
    unsigned long long unkC0;
    unsigned int head;        // 0xC8
};

// Unlinks every slot whose target is missing or not in state 1 or 2; returns the remaining count.
int BSQueuedResourceCollection_DoGetBusyHandleCount(UnkSlotList_14036a020* list)
{
    unsigned int* link = &list->head;
    for (unsigned int index = list->head; index != 0xFFFFFFFF; index = *link)
    {
        UnkTarget_14036a020* target = list->slots.Slots()[index].target;
        if (target)
        {
            unsigned int state = target->flags & 0x70000000;
            if (state == 0x10000000 || state == 0x20000000)
            {
                link = &list->slots.Slots()[index].next;
                continue;
            }
        }
        *link = list->slots.Slots()[index].next;
        --list->count;
    }
    return list->count;
}
}   // namespace f4m_14036a020

// @f4 0x14036a0b0
// BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>::DoLoadIfSameOrBetter   bsresourceentrydb.h:1371
namespace f4m_14036a0c0 {
extern "C" void BSResource_EntryDBBase_PopIfSameOrBetter(char*, int, unsigned char);
void BSResource_EntryDB_DoLoadIfSameOrBetter(char* self, int a) { BSResource_EntryDBBase_PopIfSameOrBetter(self + 0x100, a, 1); }
}   // namespace f4m_14036a0c0

// @f4 0x14036a0c0
// BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>::DoLoadIfSameOrBetter   bsresourceentrydb.h:1371
namespace f4m_14036a0d0 {
extern "C" void BSResource_EntryDBBase_PopIfSameOrBetter_2(char*, int, unsigned char);
void BSResource_EntryDB_DoLoadIfSameOrBetter_2(char* self, int a) { BSResource_EntryDBBase_PopIfSameOrBetter_2(self + 0x100, a, 1); }
}   // namespace f4m_14036a0d0

// @f4 0x14036a0d0
// BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>::DoMergeLoadsFromTo   bsresourceentrydb.h:1369
namespace f4m_14036a0e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSResource_Streamer_Reschedule(void*);

void BSResource_EntryDB_DoMergeLoadsFromTo(Object* apArg1)
{
    BSResource_Streamer_Reschedule(&apArg1->m200);
}
}   // namespace f4m_14036a0e0

// @f4 0x14036a0e0
// BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>::DoMergeLoadsFromTo   bsresourceentrydb.h:1369
namespace f4m_14036a0f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSResource_Streamer_Reschedule_2(void*);

void BSResource_EntryDB_DoMergeLoadsFromTo_2(Object* apArg1)
{
    BSResource_Streamer_Reschedule_2(&apArg1->m200);
}
}   // namespace f4m_14036a0f0

// @f4 0x14036a0f0
// BGSCombinedCellGeometryDB::LoadTask::DoOnCanceled   bgscombinedcellgeometrydb.cpp:1036
namespace f4m_14036a100 {
namespace BGSCombinedCellGeometryDB{class Data;struct DBTraits;}
namespace BSResource{
struct EntryBase{};
class EntryDBBaseUtil{public:enum TryFailAction{QueueFailure=1};static TryFailAction TryFailEntryAction(EntryBase*);};
template<class T>class EntryDB;
template<class T,class DB>struct EntryDBTraits{struct CArgs;};
template<class T,class A>class Entry:public EntryBase{};
template<class T,class DB>class RHandleType{public:T* pEntry;RHandleType& operator=(T*);};
template<class T>class EntryQueue{public:unsigned char queueState[24];void Push(T*);};
template<class T,unsigned int N>struct EntryBucketQueue{EntryQueue<T> Buckets[N];volatile unsigned int uiStep;void Push(T* entry){unsigned int index=uiStep+N-1;index&=N-1;Buckets[index].Push(entry);}};
}
typedef BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> CombinedDB;
typedef BSResource::Entry<BGSCombinedCellGeometryDB::Data*,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,CombinedDB>::CArgs> CombinedEntry;
struct CombinedDBABI{unsigned char priorDatabaseState[0x980];BSResource::EntryBucketQueue<CombinedEntry,128> FailureQueue;};
extern CombinedDBABI* DAT_1458e3f80;
template<class T>class BSTAtomicValue{public:T Value;};
namespace BGSCombinedCellGeometryDB{
class LoadTask{protected:virtual void DoOnCanceled();
 BSResource::RHandleType<CombinedEntry,CombinedDB>& DataHandle(){return *reinterpret_cast<BSResource::RHandleType<CombinedEntry,CombinedDB>*>(reinterpret_cast<char*>(this)+280);}
 const BSTAtomicValue<unsigned int>& QueuedTasks()const{return *reinterpret_cast<const BSTAtomicValue<unsigned int>*>(reinterpret_cast<const char*>(this)+300);}
};
// src: PC_PDB_2019 0x14036a100
void LoadTask::DoOnCanceled(){CombinedEntry* entry=DataHandle().pEntry;CombinedDBABI* database=DAT_1458e3f80;
 if(entry){if(BSResource::EntryDBBaseUtil::TryFailEntryAction(entry)==BSResource::EntryDBBaseUtil::QueueFailure)database->FailureQueue.Push(entry);DataHandle()=static_cast<CombinedEntry*>(0);}
 unsigned int spins=0;while(QueuedTasks().Value!=0){if(spins<10000){++spins;Sleep(0);}else Sleep(1);}
}
}
}   // namespace f4m_14036a100

// @f4 0x14036a1a0
// BGSCombinedCellGeometryDB::LoadTask::DoOnCollectionFinished   bgscombinedcellgeometrydb.cpp:1022
namespace f4m_14036a1b0 {
struct Object;

struct Member118_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xc0];
	unsigned int uc0;
	char padc4[0x54];
	Member118_Object k118;
};

extern unsigned __int64 pIOManager;
extern unsigned __int64 DAT_1458e3f80;
void IOManager_AddPostProcessTask(unsigned __int64, Object*);
void BSResource_EntryDB_Cancel(unsigned __int64, void*);

void BGSCombinedCellGeometryDB_LoadTask_DoOnCollectionFinished(Object* apThis)
{
	if (apThis->uc0)
	{
	unsigned __int64 v0 = pIOManager;
	IOManager_AddPostProcessTask(v0, apThis);
	return;
	}
	BSResource_EntryDB_Cancel(DAT_1458e3f80, &apThis->k118);
}
}   // namespace f4m_14036a1b0

// @f4 0x14036a1d0
// BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>::DoOnRequeue   bsqueuedresourcecollection.h:213
namespace f4m_14036a1e0 {
void BSQueuedResourceCollection_ProcessBusyHandles_2(void* apThis, int* apValue);

void BSQueuedResourceCollection_DoOnRequeue(void* apThis, void* apUnused, int aiValue)
{
	int iValue = aiValue;
	BSQueuedResourceCollection_ProcessBusyHandles_2(apThis, &iValue);
}
}   // namespace f4m_14036a1e0

// @f4 0x14036a1f0
// BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>::DoRegisterPostFlush   bsqueuedresourcecollection.h:230
namespace f4m_14036a200 {
struct Object
{
    uint8_t unknown000[0xf];
    uint8_t unknown00f;
    uint8_t unknown010[0x50];
    uint8_t unknown060;
};

extern void* DAT_1458d08a8;

void BSResource_IEntryDB_RegisterPostFlushNotify(void* manager, void* field, uint8_t flag);

void BSQueuedResourceCollection_DoRegisterPostFlush(Object* object)
{
    void* field = object ? &object->unknown060 : nullptr;
    BSResource_IEntryDB_RegisterPostFlushNotify(DAT_1458d08a8, field, object->unknown00f);
}
}   // namespace f4m_14036a200

// @f4 0x14036a210
// BGSCombinedCellGeometryDB::LoadTask::DoRequestHandles   bgscombinedcellgeometrydb.cpp:970
namespace f4m_14036a220 {
// A plugin file; its name follows the header data.
struct TESFile
{
    uint32_t unk000;
    uint32_t unk004;
    uint32_t unk008;
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t unk014;
    uint32_t unk018;
    uint32_t unk01C;
    uint32_t unk020;
    uint32_t unk024;
    uint32_t unk028;
    uint32_t unk02C;
    uint32_t unk030;
    uint32_t unk034;
    uint32_t unk038;
    uint32_t unk03C;
    uint32_t unk040;
    uint32_t unk044;
    uint32_t unk048;
    uint32_t unk04C;
    uint32_t unk050;
    uint32_t unk054;
    uint32_t unk058;
    uint32_t unk05C;
    uint32_t unk060;
    uint32_t unk064;
    uint32_t unk068;
    uint32_t unk06C;
    char fileName[0x104];
};

struct TESDataHandler
{
    uint32_t unk000;
    uint32_t unk004;
    uint32_t unk008;
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t unk014;
    uint32_t unk018;
    uint32_t unk01C;
    uint32_t unk020;
    uint32_t unk024;
    uint32_t unk028;
    uint32_t unk02C;
    uint32_t unk030;
    uint32_t unk034;
    uint32_t unk038;
    uint32_t unk03C;
    uint32_t unk040;
    uint32_t unk044;
    uint32_t unk048;
    uint32_t unk04C;
    uint32_t unk050;
    uint32_t unk054;
    uint32_t unk058;
    uint32_t unk05C;
    uint32_t unk060;
    uint32_t unk064;
    uint32_t unk068;
    uint32_t unk06C;
    uint32_t unk070;
    uint32_t unk074;
    uint32_t unk078;
    uint32_t unk07C;
    uint32_t unk080;
    uint32_t unk084;
    uint32_t unk088;
    uint32_t unk08C;
    uint32_t unk090;
    uint32_t unk094;
    uint32_t unk098;
    uint32_t unk09C;
    uint32_t unk0A0;
    uint32_t unk0A4;
    uint32_t unk0A8;
    uint32_t unk0AC;
    uint32_t unk0B0;
    uint32_t unk0B4;
    uint32_t unk0B8;
    uint32_t unk0BC;
    uint32_t unk0C0;
    uint32_t unk0C4;
    uint32_t unk0C8;
    uint32_t unk0CC;
    uint32_t unk0D0;
    uint32_t unk0D4;
    uint32_t unk0D8;
    uint32_t unk0DC;
    uint32_t unk0E0;
    uint32_t unk0E4;
    uint32_t unk0E8;
    uint32_t unk0EC;
    uint32_t unk0F0;
    uint32_t unk0F4;
    uint32_t unk0F8;
    uint32_t unk0FC;
    uint32_t unk100;
    uint32_t unk104;
    uint32_t unk108;
    uint32_t unk10C;
    uint32_t unk110;
    uint32_t unk114;
    uint32_t unk118;
    uint32_t unk11C;
    uint32_t unk120;
    uint32_t unk124;
    uint32_t unk128;
    uint32_t unk12C;
    uint32_t unk130;
    uint32_t unk134;
    uint32_t unk138;
    uint32_t unk13C;
    uint32_t unk140;
    uint32_t unk144;
    uint32_t unk148;
    uint32_t unk14C;
    uint32_t unk150;
    uint32_t unk154;
    uint32_t unk158;
    uint32_t unk15C;
    uint32_t unk160;
    uint32_t unk164;
    uint32_t unk168;
    uint32_t unk16C;
    uint32_t unk170;
    uint32_t unk174;
    uint32_t unk178;
    uint32_t unk17C;
    uint32_t unk180;
    uint32_t unk184;
    uint32_t unk188;
    uint32_t unk18C;
    uint32_t unk190;
    uint32_t unk194;
    uint32_t unk198;
    uint32_t unk19C;
    uint32_t unk1A0;
    uint32_t unk1A4;
    uint32_t unk1A8;
    uint32_t unk1AC;
    uint32_t unk1B0;
    uint32_t unk1B4;
    uint32_t unk1B8;
    uint32_t unk1BC;
    uint32_t unk1C0;
    uint32_t unk1C4;
    uint32_t unk1C8;
    uint32_t unk1CC;
    uint32_t unk1D0;
    uint32_t unk1D4;
    uint32_t unk1D8;
    uint32_t unk1DC;
    uint32_t unk1E0;
    uint32_t unk1E4;
    uint32_t unk1E8;
    uint32_t unk1EC;
    uint32_t unk1F0;
    uint32_t unk1F4;
    uint32_t unk1F8;
    uint32_t unk1FC;
    uint32_t unk200;
    uint32_t unk204;
    uint32_t unk208;
    uint32_t unk20C;
    uint32_t unk210;
    uint32_t unk214;
    uint32_t unk218;
    uint32_t unk21C;
    uint32_t unk220;
    uint32_t unk224;
    uint32_t unk228;
    uint32_t unk22C;
    uint32_t unk230;
    uint32_t unk234;
    uint32_t unk238;
    uint32_t unk23C;
    uint32_t unk240;
    uint32_t unk244;
    uint32_t unk248;
    uint32_t unk24C;
    uint32_t unk250;
    uint32_t unk254;
    uint32_t unk258;
    uint32_t unk25C;
    uint32_t unk260;
    uint32_t unk264;
    uint32_t unk268;
    uint32_t unk26C;
    uint32_t unk270;
    uint32_t unk274;
    uint32_t unk278;
    uint32_t unk27C;
    uint32_t unk280;
    uint32_t unk284;
    uint32_t unk288;
    uint32_t unk28C;
    uint32_t unk290;
    uint32_t unk294;
    uint32_t unk298;
    uint32_t unk29C;
    uint32_t unk2A0;
    uint32_t unk2A4;
    uint32_t unk2A8;
    uint32_t unk2AC;
    uint32_t unk2B0;
    uint32_t unk2B4;
    uint32_t unk2B8;
    uint32_t unk2BC;
    uint32_t unk2C0;
    uint32_t unk2C4;
    uint32_t unk2C8;
    uint32_t unk2CC;
    uint32_t unk2D0;
    uint32_t unk2D4;
    uint32_t unk2D8;
    uint32_t unk2DC;
    uint32_t unk2E0;
    uint32_t unk2E4;
    uint32_t unk2E8;
    uint32_t unk2EC;
    uint32_t unk2F0;
    uint32_t unk2F4;
    uint32_t unk2F8;
    uint32_t unk2FC;
    uint32_t unk300;
    uint32_t unk304;
    uint32_t unk308;
    uint32_t unk30C;
    uint32_t unk310;
    uint32_t unk314;
    uint32_t unk318;
    uint32_t unk31C;
    uint32_t unk320;
    uint32_t unk324;
    uint32_t unk328;
    uint32_t unk32C;
    uint32_t unk330;
    uint32_t unk334;
    uint32_t unk338;
    uint32_t unk33C;
    uint32_t unk340;
    uint32_t unk344;
    uint32_t unk348;
    uint32_t unk34C;
    uint32_t unk350;
    uint32_t unk354;
    uint32_t unk358;
    uint32_t unk35C;
    uint32_t unk360;
    uint32_t unk364;
    uint32_t unk368;
    uint32_t unk36C;
    uint32_t unk370;
    uint32_t unk374;
    uint32_t unk378;
    uint32_t unk37C;
    uint32_t unk380;
    uint32_t unk384;
    uint32_t unk388;
    uint32_t unk38C;
    uint32_t unk390;
    uint32_t unk394;
    uint32_t unk398;
    uint32_t unk39C;
    uint32_t unk3A0;
    uint32_t unk3A4;
    uint32_t unk3A8;
    uint32_t unk3AC;
    uint32_t unk3B0;
    uint32_t unk3B4;
    uint32_t unk3B8;
    uint32_t unk3BC;
    uint32_t unk3C0;
    uint32_t unk3C4;
    uint32_t unk3C8;
    uint32_t unk3CC;
    uint32_t unk3D0;
    uint32_t unk3D4;
    uint32_t unk3D8;
    uint32_t unk3DC;
    uint32_t unk3E0;
    uint32_t unk3E4;
    uint32_t unk3E8;
    uint32_t unk3EC;
    uint32_t unk3F0;
    uint32_t unk3F4;
    uint32_t unk3F8;
    uint32_t unk3FC;
    uint32_t unk400;
    uint32_t unk404;
    uint32_t unk408;
    uint32_t unk40C;
    uint32_t unk410;
    uint32_t unk414;
    uint32_t unk418;
    uint32_t unk41C;
    uint32_t unk420;
    uint32_t unk424;
    uint32_t unk428;
    uint32_t unk42C;
    uint32_t unk430;
    uint32_t unk434;
    uint32_t unk438;
    uint32_t unk43C;
    uint32_t unk440;
    uint32_t unk444;
    uint32_t unk448;
    uint32_t unk44C;
    uint32_t unk450;
    uint32_t unk454;
    uint32_t unk458;
    uint32_t unk45C;
    uint32_t unk460;
    uint32_t unk464;
    uint32_t unk468;
    uint32_t unk46C;
    uint32_t unk470;
    uint32_t unk474;
    uint32_t unk478;
    uint32_t unk47C;
    uint32_t unk480;
    uint32_t unk484;
    uint32_t unk488;
    uint32_t unk48C;
    uint32_t unk490;
    uint32_t unk494;
    uint32_t unk498;
    uint32_t unk49C;
    uint32_t unk4A0;
    uint32_t unk4A4;
    uint32_t unk4A8;
    uint32_t unk4AC;
    uint32_t unk4B0;
    uint32_t unk4B4;
    uint32_t unk4B8;
    uint32_t unk4BC;
    uint32_t unk4C0;
    uint32_t unk4C4;
    uint32_t unk4C8;
    uint32_t unk4CC;
    uint32_t unk4D0;
    uint32_t unk4D4;
    uint32_t unk4D8;
    uint32_t unk4DC;
    uint32_t unk4E0;
    uint32_t unk4E4;
    uint32_t unk4E8;
    uint32_t unk4EC;
    uint32_t unk4F0;
    uint32_t unk4F4;
    uint32_t unk4F8;
    uint32_t unk4FC;
    uint32_t unk500;
    uint32_t unk504;
    uint32_t unk508;
    uint32_t unk50C;
    uint32_t unk510;
    uint32_t unk514;
    uint32_t unk518;
    uint32_t unk51C;
    uint32_t unk520;
    uint32_t unk524;
    uint32_t unk528;
    uint32_t unk52C;
    uint32_t unk530;
    uint32_t unk534;
    uint32_t unk538;
    uint32_t unk53C;
    uint32_t unk540;
    uint32_t unk544;
    uint32_t unk548;
    uint32_t unk54C;
    uint32_t unk550;
    uint32_t unk554;
    uint32_t unk558;
    uint32_t unk55C;
    uint32_t unk560;
    uint32_t unk564;
    uint32_t unk568;
    uint32_t unk56C;
    uint32_t unk570;
    uint32_t unk574;
    uint32_t unk578;
    uint32_t unk57C;
    uint32_t unk580;
    uint32_t unk584;
    uint32_t unk588;
    uint32_t unk58C;
    uint32_t unk590;
    uint32_t unk594;
    uint32_t unk598;
    uint32_t unk59C;
    uint32_t unk5A0;
    uint32_t unk5A4;
    uint32_t unk5A8;
    uint32_t unk5AC;
    uint32_t unk5B0;
    uint32_t unk5B4;
    uint32_t unk5B8;
    uint32_t unk5BC;
    uint32_t unk5C0;
    uint32_t unk5C4;
    uint32_t unk5C8;
    uint32_t unk5CC;
    uint32_t unk5D0;
    uint32_t unk5D4;
    uint32_t unk5D8;
    uint32_t unk5DC;
    uint32_t unk5E0;
    uint32_t unk5E4;
    uint32_t unk5E8;
    uint32_t unk5EC;
    uint32_t unk5F0;
    uint32_t unk5F4;
    uint32_t unk5F8;
    uint32_t unk5FC;
    uint32_t unk600;
    uint32_t unk604;
    uint32_t unk608;
    uint32_t unk60C;
    uint32_t unk610;
    uint32_t unk614;
    uint32_t unk618;
    uint32_t unk61C;
    uint32_t unk620;
    uint32_t unk624;
    uint32_t unk628;
    uint32_t unk62C;
    uint32_t unk630;
    uint32_t unk634;
    uint32_t unk638;
    uint32_t unk63C;
    uint32_t unk640;
    uint32_t unk644;
    uint32_t unk648;
    uint32_t unk64C;
    uint32_t unk650;
    uint32_t unk654;
    uint32_t unk658;
    uint32_t unk65C;
    uint32_t unk660;
    uint32_t unk664;
    uint32_t unk668;
    uint32_t unk66C;
    uint32_t unk670;
    uint32_t unk674;
    uint32_t unk678;
    uint32_t unk67C;
    uint32_t unk680;
    uint32_t unk684;
    uint32_t unk688;
    uint32_t unk68C;
    uint32_t unk690;
    uint32_t unk694;
    uint32_t unk698;
    uint32_t unk69C;
    uint32_t unk6A0;
    uint32_t unk6A4;
    uint32_t unk6A8;
    uint32_t unk6AC;
    uint32_t unk6B0;
    uint32_t unk6B4;
    uint32_t unk6B8;
    uint32_t unk6BC;
    uint32_t unk6C0;
    uint32_t unk6C4;
    uint32_t unk6C8;
    uint32_t unk6CC;
    uint32_t unk6D0;
    uint32_t unk6D4;
    uint32_t unk6D8;
    uint32_t unk6DC;
    uint32_t unk6E0;
    uint32_t unk6E4;
    uint32_t unk6E8;
    uint32_t unk6EC;
    uint32_t unk6F0;
    uint32_t unk6F4;
    uint32_t unk6F8;
    uint32_t unk6FC;
    uint32_t unk700;
    uint32_t unk704;
    uint32_t unk708;
    uint32_t unk70C;
    uint32_t unk710;
    uint32_t unk714;
    uint32_t unk718;
    uint32_t unk71C;
    uint32_t unk720;
    uint32_t unk724;
    uint32_t unk728;
    uint32_t unk72C;
    uint32_t unk730;
    uint32_t unk734;
    uint32_t unk738;
    uint32_t unk73C;
    uint32_t unk740;
    uint32_t unk744;
    uint32_t unk748;
    uint32_t unk74C;
    uint32_t unk750;
    uint32_t unk754;
    uint32_t unk758;
    uint32_t unk75C;
    uint32_t unk760;
    uint32_t unk764;
    uint32_t unk768;
    uint32_t unk76C;
    uint32_t unk770;
    uint32_t unk774;
    uint32_t unk778;
    uint32_t unk77C;
    uint32_t unk780;
    uint32_t unk784;
    uint32_t unk788;
    uint32_t unk78C;
    uint32_t unk790;
    uint32_t unk794;
    uint32_t unk798;
    uint32_t unk79C;
    uint32_t unk7A0;
    uint32_t unk7A4;
    uint32_t unk7A8;
    uint32_t unk7AC;
    uint32_t unk7B0;
    uint32_t unk7B4;
    uint32_t unk7B8;
    uint32_t unk7BC;
    uint32_t unk7C0;
    uint32_t unk7C4;
    uint32_t unk7C8;
    uint32_t unk7CC;
    uint32_t unk7D0;
    uint32_t unk7D4;
    uint32_t unk7D8;
    uint32_t unk7DC;
    uint32_t unk7E0;
    uint32_t unk7E4;
    uint32_t unk7E8;
    uint32_t unk7EC;
    uint32_t unk7F0;
    uint32_t unk7F4;
    uint32_t unk7F8;
    uint32_t unk7FC;
    uint32_t unk800;
    uint32_t unk804;
    uint32_t unk808;
    uint32_t unk80C;
    uint32_t unk810;
    uint32_t unk814;
    uint32_t unk818;
    uint32_t unk81C;
    uint32_t unk820;
    uint32_t unk824;
    uint32_t unk828;
    uint32_t unk82C;
    uint32_t unk830;
    uint32_t unk834;
    uint32_t unk838;
    uint32_t unk83C;
    uint32_t unk840;
    uint32_t unk844;
    uint32_t unk848;
    uint32_t unk84C;
    uint32_t unk850;
    uint32_t unk854;
    uint32_t unk858;
    uint32_t unk85C;
    uint32_t unk860;
    uint32_t unk864;
    uint32_t unk868;
    uint32_t unk86C;
    uint32_t unk870;
    uint32_t unk874;
    uint32_t unk878;
    uint32_t unk87C;
    uint32_t unk880;
    uint32_t unk884;
    uint32_t unk888;
    uint32_t unk88C;
    uint32_t unk890;
    uint32_t unk894;
    uint32_t unk898;
    uint32_t unk89C;
    uint32_t unk8A0;
    uint32_t unk8A4;
    uint32_t unk8A8;
    uint32_t unk8AC;
    uint32_t unk8B0;
    uint32_t unk8B4;
    uint32_t unk8B8;
    uint32_t unk8BC;
    uint32_t unk8C0;
    uint32_t unk8C4;
    uint32_t unk8C8;
    uint32_t unk8CC;
    uint32_t unk8D0;
    uint32_t unk8D4;
    uint32_t unk8D8;
    uint32_t unk8DC;
    uint32_t unk8E0;
    uint32_t unk8E4;
    uint32_t unk8E8;
    uint32_t unk8EC;
    uint32_t unk8F0;
    uint32_t unk8F4;
    uint32_t unk8F8;
    uint32_t unk8FC;
    uint32_t unk900;
    uint32_t unk904;
    uint32_t unk908;
    uint32_t unk90C;
    uint32_t unk910;
    uint32_t unk914;
    uint32_t unk918;
    uint32_t unk91C;
    uint32_t unk920;
    uint32_t unk924;
    uint32_t unk928;
    uint32_t unk92C;
    uint32_t unk930;
    uint32_t unk934;
    uint32_t unk938;
    uint32_t unk93C;
    uint32_t unk940;
    uint32_t unk944;
    uint32_t unk948;
    uint32_t unk94C;
    uint32_t unk950;
    uint32_t unk954;
    uint32_t unk958;
    uint32_t unk95C;
    uint32_t unk960;
    uint32_t unk964;
    uint32_t unk968;
    uint32_t unk96C;
    uint32_t unk970;
    uint32_t unk974;
    uint32_t unk978;
    uint32_t unk97C;
    uint32_t unk980;
    uint32_t unk984;
    uint32_t unk988;
    uint32_t unk98C;
    uint32_t unk990;
    uint32_t unk994;
    uint32_t unk998;
    uint32_t unk99C;
    uint32_t unk9A0;
    uint32_t unk9A4;
    uint32_t unk9A8;
    uint32_t unk9AC;
    uint32_t unk9B0;
    uint32_t unk9B4;
    uint32_t unk9B8;
    uint32_t unk9BC;
    uint32_t unk9C0;
    uint32_t unk9C4;
    uint32_t unk9C8;
    uint32_t unk9CC;
    uint32_t unk9D0;
    uint32_t unk9D4;
    uint32_t unk9D8;
    uint32_t unk9DC;
    uint32_t unk9E0;
    uint32_t unk9E4;
    uint32_t unk9E8;
    uint32_t unk9EC;
    uint32_t unk9F0;
    uint32_t unk9F4;
    uint32_t unk9F8;
    uint32_t unk9FC;
    uint32_t unkA00;
    uint32_t unkA04;
    uint32_t unkA08;
    uint32_t unkA0C;
    uint32_t unkA10;
    uint32_t unkA14;
    uint32_t unkA18;
    uint32_t unkA1C;
    uint32_t unkA20;
    uint32_t unkA24;
    uint32_t unkA28;
    uint32_t unkA2C;
    uint32_t unkA30;
    uint32_t unkA34;
    uint32_t unkA38;
    uint32_t unkA3C;
    uint32_t unkA40;
    uint32_t unkA44;
    uint32_t unkA48;
    uint32_t unkA4C;
    uint32_t unkA50;
    uint32_t unkA54;
    uint32_t unkA58;
    uint32_t unkA5C;
    uint32_t unkA60;
    uint32_t unkA64;
    uint32_t unkA68;
    uint32_t unkA6C;
    uint32_t unkA70;
    uint32_t unkA74;
    uint32_t unkA78;
    uint32_t unkA7C;
    uint32_t unkA80;
    uint32_t unkA84;
    uint32_t unkA88;
    uint32_t unkA8C;
    uint32_t unkA90;
    uint32_t unkA94;
    uint32_t unkA98;
    uint32_t unkA9C;
    uint32_t unkAA0;
    uint32_t unkAA4;
    uint32_t unkAA8;
    uint32_t unkAAC;
    uint32_t unkAB0;
    uint32_t unkAB4;
    uint32_t unkAB8;
    uint32_t unkABC;
    uint32_t unkAC0;
    uint32_t unkAC4;
    uint32_t unkAC8;
    uint32_t unkACC;
    uint32_t unkAD0;
    uint32_t unkAD4;
    uint32_t unkAD8;
    uint32_t unkADC;
    uint32_t unkAE0;
    uint32_t unkAE4;
    uint32_t unkAE8;
    uint32_t unkAEC;
    uint32_t unkAF0;
    uint32_t unkAF4;
    uint32_t unkAF8;
    uint32_t unkAFC;
    uint32_t unkB00;
    uint32_t unkB04;
    uint32_t unkB08;
    uint32_t unkB0C;
    uint32_t unkB10;
    uint32_t unkB14;
    uint32_t unkB18;
    uint32_t unkB1C;
    uint32_t unkB20;
    uint32_t unkB24;
    uint32_t unkB28;
    uint32_t unkB2C;
    uint32_t unkB30;
    uint32_t unkB34;
    uint32_t unkB38;
    uint32_t unkB3C;
    uint32_t unkB40;
    uint32_t unkB44;
    uint32_t unkB48;
    uint32_t unkB4C;
    uint32_t unkB50;
    uint32_t unkB54;
    uint32_t unkB58;
    uint32_t unkB5C;
    uint32_t unkB60;
    uint32_t unkB64;
    uint32_t unkB68;
    uint32_t unkB6C;
    uint32_t unkB70;
    uint32_t unkB74;
    uint32_t unkB78;
    uint32_t unkB7C;
    uint32_t unkB80;
    uint32_t unkB84;
    uint32_t unkB88;
    uint32_t unkB8C;
    uint32_t unkB90;
    uint32_t unkB94;
    uint32_t unkB98;
    uint32_t unkB9C;
    uint32_t unkBA0;
    uint32_t unkBA4;
    uint32_t unkBA8;
    uint32_t unkBAC;
    uint32_t unkBB0;
    uint32_t unkBB4;
    uint32_t unkBB8;
    uint32_t unkBBC;
    uint32_t unkBC0;
    uint32_t unkBC4;
    uint32_t unkBC8;
    uint32_t unkBCC;
    uint32_t unkBD0;
    uint32_t unkBD4;
    uint32_t unkBD8;
    uint32_t unkBDC;
    uint32_t unkBE0;
    uint32_t unkBE4;
    uint32_t unkBE8;
    uint32_t unkBEC;
    uint32_t unkBF0;
    uint32_t unkBF4;
    uint32_t unkBF8;
    uint32_t unkBFC;
    uint32_t unkC00;
    uint32_t unkC04;
    uint32_t unkC08;
    uint32_t unkC0C;
    uint32_t unkC10;
    uint32_t unkC14;
    uint32_t unkC18;
    uint32_t unkC1C;
    uint32_t unkC20;
    uint32_t unkC24;
    uint32_t unkC28;
    uint32_t unkC2C;
    uint32_t unkC30;
    uint32_t unkC34;
    uint32_t unkC38;
    uint32_t unkC3C;
    uint32_t unkC40;
    uint32_t unkC44;
    uint32_t unkC48;
    uint32_t unkC4C;
    uint32_t unkC50;
    uint32_t unkC54;
    uint32_t unkC58;
    uint32_t unkC5C;
    uint32_t unkC60;
    uint32_t unkC64;
    uint32_t unkC68;
    uint32_t unkC6C;
    uint32_t unkC70;
    uint32_t unkC74;
    uint32_t unkC78;
    uint32_t unkC7C;
    uint32_t unkC80;
    uint32_t unkC84;
    uint32_t unkC88;
    uint32_t unkC8C;
    uint32_t unkC90;
    uint32_t unkC94;
    uint32_t unkC98;
    uint32_t unkC9C;
    uint32_t unkCA0;
    uint32_t unkCA4;
    uint32_t unkCA8;
    uint32_t unkCAC;
    uint32_t unkCB0;
    uint32_t unkCB4;
    uint32_t unkCB8;
    uint32_t unkCBC;
    uint32_t unkCC0;
    uint32_t unkCC4;
    uint32_t unkCC8;
    uint32_t unkCCC;
    uint32_t unkCD0;
    uint32_t unkCD4;
    uint32_t unkCD8;
    uint32_t unkCDC;
    uint32_t unkCE0;
    uint32_t unkCE4;
    uint32_t unkCE8;
    uint32_t unkCEC;
    uint32_t unkCF0;
    uint32_t unkCF4;
    uint32_t unkCF8;
    uint32_t unkCFC;
    uint32_t unkD00;
    uint32_t unkD04;
    uint32_t unkD08;
    uint32_t unkD0C;
    uint32_t unkD10;
    uint32_t unkD14;
    uint32_t unkD18;
    uint32_t unkD1C;
    uint32_t unkD20;
    uint32_t unkD24;
    uint32_t unkD28;
    uint32_t unkD2C;
    uint32_t unkD30;
    uint32_t unkD34;
    uint32_t unkD38;
    uint32_t unkD3C;
    uint32_t unkD40;
    uint32_t unkD44;
    uint32_t unkD48;
    uint32_t unkD4C;
    uint32_t unkD50;
    uint32_t unkD54;
    uint32_t unkD58;
    uint32_t unkD5C;
    uint32_t unkD60;
    uint32_t unkD64;
    uint32_t unkD68;
    uint32_t unkD6C;
    uint32_t unkD70;
    uint32_t unkD74;
    uint32_t unkD78;
    uint32_t unkD7C;
    uint32_t unkD80;
    uint32_t unkD84;
    uint32_t unkD88;
    uint32_t unkD8C;
    uint32_t unkD90;
    uint32_t unkD94;
    uint32_t unkD98;
    uint32_t unkD9C;
    uint32_t unkDA0;
    uint32_t unkDA4;
    uint32_t unkDA8;
    uint32_t unkDAC;
    uint32_t unkDB0;
    uint32_t unkDB4;
    uint32_t unkDB8;
    uint32_t unkDBC;
    uint32_t unkDC0;
    uint32_t unkDC4;
    uint32_t unkDC8;
    uint32_t unkDCC;
    uint32_t unkDD0;
    uint32_t unkDD4;
    uint32_t unkDD8;
    uint32_t unkDDC;
    uint32_t unkDE0;
    uint32_t unkDE4;
    uint32_t unkDE8;
    uint32_t unkDEC;
    uint32_t unkDF0;
    uint32_t unkDF4;
    uint32_t unkDF8;
    uint32_t unkDFC;
    uint32_t unkE00;
    uint32_t unkE04;
    uint32_t unkE08;
    uint32_t unkE0C;
    uint32_t unkE10;
    uint32_t unkE14;
    uint32_t unkE18;
    uint32_t unkE1C;
    uint32_t unkE20;
    uint32_t unkE24;
    uint32_t unkE28;
    uint32_t unkE2C;
    uint32_t unkE30;
    uint32_t unkE34;
    uint32_t unkE38;
    uint32_t unkE3C;
    uint32_t unkE40;
    uint32_t unkE44;
    uint32_t unkE48;
    uint32_t unkE4C;
    uint32_t unkE50;
    uint32_t unkE54;
    uint32_t unkE58;
    uint32_t unkE5C;
    uint32_t unkE60;
    uint32_t unkE64;
    uint32_t unkE68;
    uint32_t unkE6C;
    uint32_t unkE70;
    uint32_t unkE74;
    uint32_t unkE78;
    uint32_t unkE7C;
    uint32_t unkE80;
    uint32_t unkE84;
    uint32_t unkE88;
    uint32_t unkE8C;
    uint32_t unkE90;
    uint32_t unkE94;
    uint32_t unkE98;
    uint32_t unkE9C;
    uint32_t unkEA0;
    uint32_t unkEA4;
    uint32_t unkEA8;
    uint32_t unkEAC;
    uint32_t unkEB0;
    uint32_t unkEB4;
    uint32_t unkEB8;
    uint32_t unkEBC;
    uint32_t unkEC0;
    uint32_t unkEC4;
    uint32_t unkEC8;
    uint32_t unkECC;
    uint32_t unkED0;
    uint32_t unkED4;
    uint32_t unkED8;
    uint32_t unkEDC;
    uint32_t unkEE0;
    uint32_t unkEE4;
    uint32_t unkEE8;
    uint32_t unkEEC;
    uint32_t unkEF0;
    uint32_t unkEF4;
    uint32_t unkEF8;
    uint32_t unkEFC;
    uint32_t unkF00;
    uint32_t unkF04;
    uint32_t unkF08;
    uint32_t unkF0C;
    uint32_t unkF10;
    uint32_t unkF14;
    uint32_t unkF18;
    uint32_t unkF1C;
    uint32_t unkF20;
    uint32_t unkF24;
    uint32_t unkF28;
    uint32_t unkF2C;
    uint32_t unkF30;
    uint32_t unkF34;
    uint32_t unkF38;
    uint32_t unkF3C;
    uint32_t unkF40;
    uint32_t unkF44;
    uint32_t unkF48;
    uint32_t unkF4C;
    uint32_t unkF50;
    uint32_t unkF54;
    uint32_t unkF58;
    uint32_t unkF5C;
    uint32_t unkF60;
    uint32_t unkF64;
    uint32_t unkF68;
    uint32_t unkF6C;
    uint32_t unkF70;
    uint32_t unkF74;
    uint32_t unkF78;
    uint32_t unkF7C;
    uint32_t unkF80;
    uint32_t unkF84;
    uint32_t unkF88;
    uint32_t unkF8C;
    uint32_t unkF90;
    uint32_t unkF94;
    uint32_t unkF98;
    uint32_t unkF9C;
    uint32_t unkFA0;
    uint32_t unkFA4;
    uint32_t unkFA8;
    uint32_t unkFAC;
    uint32_t unkFB0;
    uint32_t unkFB4;
    uint32_t unkFB8;
    uint32_t unkFBC;
    TESFile** files;
    uint64_t fileCapacity;
    uint32_t fileCount;
    uint32_t unkFD4;
    TESFile** smallFiles;
    uint64_t smallFileCapacity;
    uint32_t smallFileCount;

    // The plugin a form identifier belongs to, or null.
    TESFile* GetFile(uint32_t formID)
    {
        uint32_t fileIndex = formID >> 24;
        if (fileIndex == 0xfe)
        {
            uint32_t smallIndex = (formID >> 12) & 0xfff;
            if (smallIndex < smallFileCount)
                return smallFiles[smallIndex];
        }
        else if (fileIndex < fileCount)
        {
            return files[fileIndex];
        }
        return 0;
    }
};

extern TESDataHandler* DAT_1458cf080;
extern const char DAT_142c4bc50[]; // path separator

int BSsprintf(char* buffer, size_t bufferSize, const char* format, ...);

// Identifiers of the combined meshes of a cell.
struct CombinedIdList
{
    uint32_t* entries;
    uint64_t capacity;
    uint32_t count;

    // Walks the identifiers in order.
    struct Iterator
    {
        uint32_t* position;

        explicit Iterator(uint32_t* start) : position(start) {}
        Iterator(const Iterator& other) : position(other.position) {}
        uint32_t& operator*() const { return *position; }
        Iterator& operator++()
        {
            ++position;
            return *this;
        }
        bool operator!=(const Iterator& other) const { return position != other.position; }
    };

    Iterator begin()
    {
        uint32_t* start = 0;
        if (count)
            start = entries;
        return Iterator(start);
    }
    Iterator end() { return Iterator(count ? entries + count : 0); }

    // Calls the function on every identifier from the given position to the end.
    template <class Function> void ForEachFrom(Iterator first, Function function)
    {
        for (Iterator last = end(); first != last; ++first)
            function(*first);
    }
};

struct PrecombinedCell;

// Options passed with every mesh request; holds a counted reference to the cell.
struct MeshRequest
{
    uint32_t unk00;
    uint32_t priority;
    uint8_t queued : 1;
    uint8_t blocking : 1;
    uint8_t keepLoaded : 1;
    uint8_t precombined : 1;
    uint8_t physicsOnly : 1;
    uint8_t notify : 1;
    PrecombinedCell* cell;
};

struct PrecombinedCell
{
    // Destroys the cell, freeing its memory when asked.
    virtual void Destroy(uint32_t flags);

    uint32_t unk008;

    uint32_t unk00C;

    uint32_t unk010;

    uint32_t unk014;

    uint32_t unk018;

    uint32_t unk01C;

    uint32_t unk020;

    uint32_t unk024;

    uint32_t unk028;

    uint32_t unk02C;
    volatile long referenceCount;
    uint32_t unk034;
    uint32_t unk038;
    uint32_t unk03C;
    uint32_t unk040;
    uint32_t unk044;
    uint32_t unk048;
    uint32_t unk04C;
    uint32_t unk050;
    uint32_t unk054;
    uint32_t unk058;
    uint32_t unk05C;
    uint32_t unk060;
    uint32_t unk064;
    uint32_t unk068;
    uint32_t unk06C;
    uint32_t unk070;
    uint32_t unk074;
    uint32_t unk078;
    uint32_t unk07C;
    uint32_t unk080;
    uint32_t unk084;
    uint32_t unk088;
    uint32_t unk08C;
    uint32_t unk090;
    uint32_t unk094;
    uint32_t unk098;
    uint32_t unk09C;
    uint32_t unk0A0;
    uint32_t unk0A4;
    uint32_t unk0A8;
    uint32_t unk0AC;
    uint32_t unk0B0;
    uint32_t unk0B4;
    uint32_t unk0B8;
    uint32_t unk0BC;
    uint32_t unkC0;
    uint32_t unk0C4;
    uint32_t unk0C8;
    uint32_t unk0CC;
    uint32_t unk0D0;
    uint32_t unk0D4;
    uint32_t unk0D8;
    uint32_t unk0DC;
    uint32_t unk0E0;
    uint32_t unk0E4;
    uint32_t unk0E8;
    uint32_t unk0EC;
    uint32_t unk0F0;
    uint32_t unk0F4;
    uint32_t unk0F8;
    uint32_t unk0FC;
    CombinedIdList combinedIds;
    uint32_t unk118;
    uint32_t unk11C;
    uint32_t unk120;
    uint32_t unk124;
    uint32_t unk128;
    uint32_t unk12C;
    uint32_t unk130;
    uint32_t formID;
    int32_t pendingMeshes;

    void ModelDB_QueuedHandles_AddRequest(const char* path, MeshRequest* request);
    void BGSCombinedCellGeometryDB_LoadTask_DoRequestHandles();
};

// Requests every precombined mesh of the cell and its physics mesh.
void PrecombinedCell::BGSCombinedCellGeometryDB_LoadTask_DoRequestHandles()
{
    uint32_t objectID = formID;
    char directory[0x104];
    BSsprintf(directory, sizeof(directory), "PreCombined");
    if (formID & 0xff000000)
    {
        TESDataHandler* dataHandler = DAT_1458cf080;
        objectID &= 0xffffff;
        TESFile* file = dataHandler->GetFile(formID);
        if (file)
        {
            strcat_s(directory, sizeof(directory), DAT_142c4bc50);
            strcat_s(directory, sizeof(directory), file->fileName);
        }
    }

    MeshRequest request;
    request.unk00 = 0;
    request.queued = 1;
    request.blocking = 0;
    request.keepLoaded = 1;
    request.precombined = 1;
    request.physicsOnly = 0;
    request.notify = 1;
    _InterlockedIncrement(&referenceCount);
    request.cell = this;
    request.priority = 2;

    char path[0x104];
    combinedIds.ForEachFrom(combinedIds.begin(), [&, objectID](uint32_t id)
    {
        BSsprintf(path, sizeof(path), "%s\\%08X_%08X_OC.NIF", directory, objectID, id);
        ModelDB_QueuedHandles_AddRequest(path, &request);
    });
    BSsprintf(path, sizeof(path), "%s\\%08X_Physics.NIF", directory, objectID);
    ModelDB_QueuedHandles_AddRequest(path, &request);

    pendingMeshes = unkC0 - 1;

    if (request.cell && _InterlockedDecrement(&request.cell->referenceCount) == 0)
        request.cell->Destroy(1);
}
}   // namespace f4m_14036a220

// @f4 0x14036a680
// BGSCombinedCellGeometryDB::CDXInfoKey::ExtToType   bgscombinedcellgeometrydb.cpp:180
namespace f4m_14036a690 {
extern uint32_t DAT_145efe564;
extern uint32_t DAT_145efe574;
extern uint32_t DAT_145e4fcbc;
extern uint32_t DAT_145c0c3fc;
extern uint32_t DAT_14671ed74;

// Stand-in (Q5 flagged until include/ has the class).
struct Rt14036a690 {
    uint32_t f00;        // +0x00
    uint32_t f04;        // +0x04
};

extern Rt14036a690* BSTSingletonImplicit_QInstance();

int BGSCombinedCellGeometryDB_CDXInfoKey_ExtToType(int v)
{
    int r = 8;
    Rt14036a690* t = BSTSingletonImplicit_QInstance();
    if (v == (int)t->f04) {
        return r - 5;
    }
    if (v == (int)DAT_145efe564) {
        return 1;
    }
    if (v == (int)DAT_145efe574) {
        return 2;
    }
    if (v == (int)DAT_145e4fcbc) {
        return 5;
    }
    if (v == (int)DAT_145c0c3fc) {
        return 0;
    }
    if (v == (int)DAT_14671ed74) {
        r = 7;
    }
    return r;
}
}   // namespace f4m_14036a690

// @f4 0x14036a730
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> > >::FlushReleaseQueue   bsresourceentrydb.h:966
namespace f4m_14036a740 {
extern "C" void BSResource_EntryBucketQueue_Process_2(void* arg1, void* arg2);

extern "C" void BSResource_EntryDBBase_FlushReleaseQueue(void* self)
{
    void* ptr = self;
    BSResource_EntryBucketQueue_Process_2((uint8_t*)self + 0x880, &ptr);
}
}   // namespace f4m_14036a740

// @f4 0x14036a750
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> > >::FlushReleaseQueue   bsresourceentrydb.h:966
namespace f4m_14036a760 {
extern "C" void BSResource_EntryBucketQueue_Process(void* arg1, void* arg2);

extern "C" void BSResource_EntryDBBase_FlushReleaseQueue_2(void* self)
{
    void* ptr = self;
    BSResource_EntryBucketQueue_Process((uint8_t*)self + 0x90600, &ptr);
}
}   // namespace f4m_14036a760

// @f4 0x14036a770
// BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>::FlushReleases   bsresourceentrydb.h:1700
namespace f4m_14036a780 {
extern "C" void BSResource_EntryBucketQueue_Process_2(void* target, void** pptr);

struct _14036a780_Inner {
    uint8_t arr[0x880];
    uint64_t target;
};

struct _14036a780_Obj {
    uint8_t pad00[0x100];
    _14036a780_Inner inner;
};

// Flushes either all staged chunks or a single chunk from the inner buffer to the target sink.
// src: reasoned name
void FlushRange_14036a780(_14036a780_Obj* self, bool all) {
    if (all) {
        _14036a780_Inner* p = &self->inner;
        void* ptr = p->arr;
        for (int i = 0; i < 0x80; ++i) {
            BSResource_EntryBucketQueue_Process_2(&p->target, &ptr);
        }
    } else {
        _14036a780_Inner* p = &self->inner;
        void* ptr = p->arr;
        BSResource_EntryBucketQueue_Process_2(&p->target, &ptr);
    }
}
}   // namespace f4m_14036a780

// @f4 0x14036a7f0
// BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>::FlushReleases   bsresourceentrydb.h:1691
namespace f4m_14036a800 {
// BSResource_EntryDB_FlushReleases_3: BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>, virtual function
// slot 2. Posts the database's worker pool to the pool's own request queue.

struct RequestQueue
{
    void BSResource_EntryBucketQueue_Process_2(void** a_item);
};

struct WorkerPool
{
    unsigned char pad000[0x880];
    RequestQueue queue;
};

struct CellGeometryEntryDB
{
    virtual void Unk_00();

    void BSResource_EntryDB_FlushReleases_3();

    unsigned char pad008[0xf8];
    WorkerPool pool;
};

void CellGeometryEntryDB::BSResource_EntryDB_FlushReleases_3()
{
    WorkerPool* workers = &pool;
    void* item = workers;
    workers->queue.BSResource_EntryBucketQueue_Process_2(&item);
}
}   // namespace f4m_14036a800

// @f4 0x14036a820
// BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>::FlushReleases   bsresourceentrydb.h:1700
namespace f4m_14036a830 {
// src: reasoned name (texture/render-target stream flush helper).

extern "C" void BSResource_EntryBucketQueue_Process(void* stream, void** cursor);

void BSResource_EntryDB_FlushReleases_2(uint8_t* self, bool allMips)
{
    if (allMips)
    {
        uint8_t* cursor = self + 0x100;
        uint8_t* stream = cursor + 0x90600;
        for (int i = 0; i < 4; i++)
            BSResource_EntryBucketQueue_Process(stream, (void**)&cursor);
    }
    else
    {
        uint8_t* cursor = self + 0x100;
        BSResource_EntryBucketQueue_Process(cursor + 0x90600, (void**)&cursor);
    }
}
}   // namespace f4m_14036a830

// @f4 0x14036a8a0
// BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>::FlushReleases   bsresourceentrydb.h:1691
namespace f4m_14036a8b0 {
struct FUN_14036a8b0_Other
{
    uint8_t data[8];
};
struct FUN_14036a8b0_Part
{
    uint8_t             data[0x90600];
    FUN_14036a8b0_Other other; // +0x90600
};
void BSResource_EntryBucketQueue_Process(FUN_14036a8b0_Other* other, FUN_14036a8b0_Part** part);

// Reasoned: hands a pointer to the big part (0x100) to the part that follows it.
struct FUN_14036a8b0_Object
{
    void BSResource_EntryDB_FlushReleases_4();

    uint8_t             unk00[0x100];
    FUN_14036a8b0_Part  part;  // 0x100
};

void FUN_14036a8b0_Object::BSResource_EntryDB_FlushReleases_4()
{
    FUN_14036a8b0_Part* p = &part;
    BSResource_EntryBucketQueue_Process(&p->other, &p);
}
}   // namespace f4m_14036a8b0

// @f4 0x14036a8d0
// BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>::ForceLoad   bsqueuedresourcecollection.h:249
namespace f4m_14036a8e0 {
void BSQueuedResourceCollection_ProcessBusyHandles(void* apThis, void* apOut);

void BSQueuedResourceCollection_ForceLoad(char* apThis)
{
	char acBuffer[8];
	BSQueuedResourceCollection_ProcessBusyHandles(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace f4m_14036a8e0

// @f4 0x14036a8f0
// BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>::Forget   bsresourceentrydb.h:1737
namespace f4m_14036a900 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

void BSResource_REntryCache_Remove(unsigned __int64, unsigned __int64);
void BSResource_RHandleType_op_assign_2(Arg1*, unsigned int);

void BSResource_EntryDB_Forget(unsigned __int64 auiArg0, Arg1* apArg1)
{
	unsigned __int64 v0 = apArg1->u0;
	BSResource_REntryCache_Remove(auiArg0 + 0x180, v0);
	BSResource_RHandleType_op_assign_2(apArg1, 0);
}
}   // namespace f4m_14036a900

// @f4 0x14036a950
// BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>::GenerateKey   bsqueuedresourcecollection.h:182
namespace f4m_14036a960 {
extern volatile long IOTask_iStaticCounter;
extern volatile long IOTask_iStaticOffset;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

namespace BSResource { template<class Traits> class EntryDB; }
namespace BGSCombinedCellGeometryDB { namespace ModelDB { struct DBTraits; } }
template<class Database, unsigned Capacity>
class BSQueuedResourceCollection {
public:
    virtual void GenerateKey();
    QueueKey key;
};

// src: PC_PDB_2019 0x14036a960
template<>
void BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>, 2>::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&IOTask_iStaticCounter);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&IOTask_iStaticOffset);
    key.value = static_cast<unsigned short>(sequence) + ((uint64_t(2) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace f4m_14036a960

// @f4 0x14036a9a0
// BSTAtomicValue<unsigned int>::Get   bscoremath.h:160
namespace f4m_14036a9b0 {
// Stand-in for the object this getter reads; only its first field is known.
struct Unk14036A9B0 {
    int unk00;
};

// Returns the first field of the object.
int BSTAtomicValue_Get(Unk14036A9B0* obj) {
    return obj->unk00;
}
}   // namespace f4m_14036a9b0

// @f4 0x14036a9b0
// BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey,BGSCombinedCellGeometryDB::CDXInfoKey,4096>::GetAt   bstbtreefile.h:1798
namespace f4m_14036a9c0 {
struct Entry
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Container
{
    Entry unknown000[255];
    uint8_t unknownff0[0xc];
    uint32_t unknownffc;
};

bool BSBTreeFile_PGFSEDL_GetAt(Container* object, uint32_t index, Entry* result)
{
    bool valid = index < (object->unknownffc & 0x7FFFFFFFu);
    if (valid)
    {
        *result = object->unknown000[index];
    }
    return valid;
}
}   // namespace f4m_14036a9c0

// @f4 0x14036a9e0
// BGSCombinedCellGeometryDB::LoadTask::GetDataReady   bgscombinedcellgeometrydb.cpp:856
namespace f4m_14036a9f0 {
// BGSCombinedCellGeometryDB_LoadTask_GetDataReady: whether the 32-bit value at +0x12C is zero.
// src: reasoned (name unknown)
struct Object_14036a9f0 {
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
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint32_t unk128;  // 128
    uint32_t value;  // 12C

    bool BGSCombinedCellGeometryDB_LoadTask_GetDataReady();
};

bool Object_14036a9f0::BGSCombinedCellGeometryDB_LoadTask_GetDataReady()
{
    return value == 0;
}
}   // namespace f4m_14036a9f0

// @f4 0x14036a9f0
// BGSCombinedCellGeometryDB::LoadTask::GetDescription   bgscombinedcellgeometrydb.cpp:1285
namespace f4m_14036aa00 {
extern int FormatTextBuffer(char *destination, uint64_t capacity,
                            const char *format, ...);
// src: STRING CombineObjectLoadTask; reasoned load-task diagnostic name.
bool FormatCombinedGeometryLoadTaskName(const void *task, char *destination,
                                        uint32_t capacity) {
  const uint8_t *data = static_cast<const uint8_t *>(task);
  FormatTextBuffer(destination, capacity, "CombineObjectLoadTask(%08X)-%u NIFs",
      *reinterpret_cast<const uint32_t *>(data + 0x134),
      *reinterpret_cast<const uint32_t *>(data + 0x110));
  return true;
}
}   // namespace f4m_14036aa00

// @f4 0x14036aa30
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> > >::GetEntry   bsresourceentrydb.h:795
namespace f4m_14036aa40 {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* BSResource_REntryCache_Acquire(char* table, void* key, void (*callback)());
extern void BSResource_REntryCache_NoOpFunctor();
extern void* BSResource_REntryCache_AcquireIfExist(char* table, void* key);
extern void BSResource_SDirectory2_GetReader(Handle* handle);
extern bool BSResource_SDirectory2_Exists(void* value, void* key);
extern void* BSResource_REntryCache_Acquire_2(char* table, void* key, Handle** handle);
extern void SDirectory2_HandlePolicy_ReleaseReader(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool BSResource_EntryDBBase_GetEntry(Owner* owner, void* key, void** output, bool create)
{
    void* entry;
    if (create) {
        entry = BSResource_REntryCache_Acquire(&owner->table, key, BSResource_REntryCache_NoOpFunctor);
    } else {
        entry = BSResource_REntryCache_AcquireIfExist(&owner->table, key);
        if (!entry) {
            Handle handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle.value, key)) {
                Handle* pointer = &handle;
                entry = BSResource_REntryCache_Acquire_2(&owner->table, key, &pointer);
            }
            SDirectory2_HandlePolicy_ReleaseReader(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace f4m_14036aa40

// @f4 0x14036aae0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> > >::GetEntry   bsresourceentrydb.h:795
namespace f4m_14036aaf0 {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* BSResource_REntryCache_Acquire_3(char* table, void* key, void (*callback)());
extern void BSResource_REntryCache_NoOpFunctor_2();
extern void* BSResource_REntryCache_AcquireIfExist_2(char* table, void* key);
extern void BSResource_SDirectory2_GetReader(Handle* handle);
extern bool BSResource_SDirectory2_Exists(void* value, void* key);
extern void* BSResource_REntryCache_Acquire_4(char* table, void* key, Handle** handle);
extern void SDirectory2_HandlePolicy_ReleaseReader(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool BSResource_EntryDBBase_GetEntry_2(Owner* owner, void* key, void** output, bool create)
{
    void* entry;
    if (create) {
        entry = BSResource_REntryCache_Acquire_3(&owner->table, key, BSResource_REntryCache_NoOpFunctor_2);
    } else {
        entry = BSResource_REntryCache_AcquireIfExist_2(&owner->table, key);
        if (!entry) {
            Handle handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle.value, key)) {
                Handle* pointer = &handle;
                entry = BSResource_REntryCache_Acquire_4(&owner->table, key, &pointer);
            }
            SDirectory2_HandlePolicy_ReleaseReader(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace f4m_14036aaf0

// @f4 0x14036acc0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<NiNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:236
namespace f4m_14036acd0 {
// BSTScatterTableEntry<uint, NiPointer<NiNode>>: one slot of the hash table.
struct UintNiPointerNiNodeEntry {
    uint32_t key;
    void* value;
    UintNiPointerNiNodeEntry* next;
};

// BSTScatterTableKernel for keys uint and values NiPointer<NiNode>: the counts of a hash table.
struct UintNiPointerNiNodeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintNiPointerNiNodeEntry* BSTScatterTableKernel_GetNewEntry(UintNiPointerNiNodeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintNiPointerNiNodeEntry* UintNiPointerNiNodeEntryKernel::BSTScatterTableKernel_GetNewEntry(UintNiPointerNiNodeEntry* entries)
{
    UintNiPointerNiNodeEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14036acd0

// @f4 0x14036ad20
// BSTScatterTableKernel<BSTScatterTableTraits<BSGeometry *,NiPointer<BSFadeNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGeometry *>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:236
namespace f4m_14036ad30 {
// BSTScatterTableEntry<BSGeometry*, NiPointer<BSFadeNode>>: one slot of the hash table.
struct BSGeometryNiPointerBSFadeNodeEntry {
    void* key;
    void* value;
    BSGeometryNiPointerBSFadeNodeEntry* next;
};

// BSTScatterTableKernel for keys BSGeometry* and values NiPointer<BSFadeNode>: the counts of a hash table.
struct BSGeometryNiPointerBSFadeNodeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSGeometryNiPointerBSFadeNodeEntry* BSTScatterTableKernel_GetNewEntry_2(BSGeometryNiPointerBSFadeNodeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSGeometryNiPointerBSFadeNodeEntry* BSGeometryNiPointerBSFadeNodeEntryKernel::BSTScatterTableKernel_GetNewEntry_2(BSGeometryNiPointerBSFadeNodeEntry* entries)
{
    BSGeometryNiPointerBSFadeNodeEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14036ad30

// @f4 0x14036adf0
// BGSCombinedCellGeometryDB::CDXInfoKey::GetResourceID   bgscombinedcellgeometrydb.cpp:371
namespace f4m_14036ae00 {
// addr: 0x14036ae00
// src: reasoned name

// A packed pair of 32-bit halves with trailing storage in the return slot.
struct Res_14036ae00 {
    uint32_t lo : 32;
    uint32_t hi : 32;
    uint32_t reserved0;
    uint32_t reserved1;
};

// The two halves of the stored id.
struct Id_14036ae00 {
    uint32_t lo : 32;
    uint32_t hi : 32;
};

// Source object: flags at the front and a 64-bit id at +0x8.
struct Source_14036ae00 {
    uint32_t flags;
    uint32_t unk04;
    uint64_t id;
};

// Destination object: the id first, then an auxiliary value.
struct Key_14036ae00 {
    Id_14036ae00 id;
    uint32_t extra;
};

uint32_t BGSCombinedCellGeometryDB_CDXInfoKey_TypeToExt(uint32_t);
void BSResource_FileID_ctor(Res_14036ae00*, uint32_t, uint32_t);

// Builds the destination key from the source id and its flags.
void BGSCombinedCellGeometryDB_CDXInfoKey_GetResourceID(Source_14036ae00* src, Key_14036ae00* key) {
    uint32_t type = BGSCombinedCellGeometryDB_CDXInfoKey_TypeToExt(src->flags & 0x7f);
    uint32_t high = (uint32_t)(src->id >> 32);
    Res_14036ae00 res;
    BSResource_FileID_ctor(&res, (uint32_t)src->id, type);

    key->extra = high;
    uint64_t combined = ((uint64_t)res.hi << 32) | (uint32_t)res.lo;
    key->id.lo = (uint32_t)combined;
    key->id.hi = (uint32_t)(combined >> 32);
}
}   // namespace f4m_14036ae00

// @f4 0x14036aee0
// BSTScatterTableDefaultHashPolicy<BSGeometry *>::Hash   bstscattertable.h:1634
namespace f4m_14036aef0 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_14036aef0

// @f4 0x14036af70
// BSTSingletonSDM<BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_14036af80 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458e3f80;
extern SingletonSource DAT_1459747a0;
Singleton* BSResource_EntryDB_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM()
{
    if (!DAT_1458e3f80)
        DAT_1458e3f80 = BSResource_EntryDB_ctor(&DAT_1459747a0);
}
}   // namespace f4m_14036af80

// @f4 0x14036afa0
// BSTSingletonSDM<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_14036afb0 {
// Looks up and caches the shared entry from the registry the first time it is needed.

struct Registry
{
	void* BSResource_EntryDB_ctor_2();
};

extern Registry DAT_1458e3fa0;
extern void* DAT_1458d08a8;  // cached entry

void BSTSingletonSDM_InitSDM_2()
{
	if (!DAT_1458d08a8)
		DAT_1458d08a8 = DAT_1458e3fa0.BSResource_EntryDB_ctor_2();
}
}   // namespace f4m_14036afb0

// @f4 0x14036afd0
// BSTSingletonSDM<BGSCombinedCellGeometryDB::CDX,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_14036afe0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458e3f88;
extern SingletonSource DAT_145975e30;
Singleton* BGSCombinedCellGeometryDB_CDX_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_3()
{
    if (!DAT_1458e3f88)
        DAT_1458e3f88 = BGSCombinedCellGeometryDB_CDX_ctor(&DAT_145975e30);
}
}   // namespace f4m_14036afe0

// @f4 0x14036b000
// BSTSingletonSDM<BGSCombinedCellGeometryDB::Unpacker,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_14036b010 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458e3f90;
extern SingletonSource DAT_145975e70;
Singleton* BGSCombinedCellGeometryDB_Unpacker_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_4()
{
    if (!DAT_1458e3f90)
        DAT_1458e3f90 = BGSCombinedCellGeometryDB_Unpacker_ctor(&DAT_145975e70);
}
}   // namespace f4m_14036b010

// @f4 0x14036b030
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> > > >::InitSDM   bstsingleton.h:101
namespace f4m_14036b040 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458e3f80;
extern SingletonSource DAT_1459747a0;
Singleton* BSResource_EntryDB_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM()
{
    if (!DAT_1458e3f80)
        DAT_1458e3f80 = BSResource_EntryDB_ctor(&DAT_1459747a0);
}
}   // namespace f4m_14036b040

// @f4 0x14036b060
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> > > >   bstsingleton.h:101
namespace f4m_14036b070 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d08a8;
extern SingletonSource DAT_1458e3fa0;
Singleton* BSResource_EntryDB_ctor_2(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_2()
{
    if (!DAT_1458d08a8)
        DAT_1458d08a8 = BSResource_EntryDB_ctor_2(&DAT_1458e3fa0);
}
}   // namespace f4m_14036b070

// @f4 0x14036b090
// BSTSingletonSDMBase<BSTSDMTraits<BGSCombinedCellGeometryDB::CDX,BSTSingletonSDMOpStaticBuffer<BGSCombinedCellGeometryDB::CDX> > >::InitSDM   bstsingleton.h:101
namespace f4m_14036b0a0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458e3f88;
extern SingletonSource DAT_145975e30;
Singleton* BGSCombinedCellGeometryDB_CDX_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_3()
{
    if (!DAT_1458e3f88)
        DAT_1458e3f88 = BGSCombinedCellGeometryDB_CDX_ctor(&DAT_145975e30);
}
}   // namespace f4m_14036b0a0

// @f4 0x14036b0c0
// BSTSingletonSDMBase<BSTSDMTraits<BGSCombinedCellGeometryDB::Unpacker,BSTSingletonSDMOpStaticBuffer<BGSCombinedCellGeometryDB::Unpacker> > >::InitSDM   bstsingleton.h:101
namespace f4m_14036b0d0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458e3f90;
extern SingletonSource DAT_145975e70;
Singleton* BGSCombinedCellGeometryDB_Unpacker_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_4()
{
    if (!DAT_1458e3f90)
        DAT_1458e3f90 = BGSCombinedCellGeometryDB_Unpacker_ctor(&DAT_145975e70);
}
}   // namespace f4m_14036b0d0

// @f4 0x14036b160
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::Entr   bstintrusiverbtree.h:94
namespace f4m_14036b170 {
namespace BGSCombinedCellGeometryDB { class Data; struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BGSCombinedCellGeometryDB::Data*,
            BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits, BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >,
    2> Traits_14036b170;

extern "C" const Traits_14036b170::StreamRequest BSResource_StreamerTraits_MaxKeyValue;

template <>
inline Traits_14036b170::StreamRequestKey Traits_14036b170::RBTNodeAccess::GetKey(const Traits_14036b170::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x14036b170
template <>
void BSTIntrusiveRBTree<
    Traits_14036b170::StreamRequest,
    Traits_14036b170::StreamRequestKey,
    Traits_14036b170::RBTNodeAccess>::Insert(
    Traits_14036b170::StreamRequest*& arpTreeRoot,
    Traits_14036b170::StreamRequest* apInsertNode,
    Traits_14036b170::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits_14036b170::StreamRequest* pparent;
    Traits_14036b170::StreamRequest* pcurrent = arpTreeRoot;
    const Traits_14036b170::StreamRequestKey& insertKey = Traits_14036b170::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits_14036b170::StreamRequestKey& curKey = Traits_14036b170::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits_14036b170::StreamRequest* cur = apInsertNode;
        Traits_14036b170::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits_14036b170::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits_14036b170::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits_14036b170::StreamRequest* grandParent = Traits_14036b170::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_14036b170

// @f4 0x14036b350
// BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey,BGSCombinedCellGeometryDB::CDXInfoKey,4096>::InsertSplit   bstbtreefile.h:1857
namespace f4m_14036b360 {
namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
    uint64_t HighBits, LowBits;
public:
    CDXInfoKey(const CDXInfoKey& key) : HighBits(key.HighBits), LowBits(key.LowBits) {}
    CDXInfoKey& operator=(const CDXInfoKey& key) {
        HighBits = key.HighBits;
        LowBits = key.LowBits;
        return *this;
    }
};
}

namespace BSBTreeFile {
template<class Entry, class Key, unsigned PageBytes>
struct PGFSEDL {
    enum { Half = (PageBytes - sizeof(uint32_t)) / sizeof(Entry) / 2 };
    struct LeafNode {
        Entry EntryA[2 * Half];
        void SetCount(unsigned count) {
            reinterpret_cast<uint32_t*>(this)[PageBytes / sizeof(uint32_t) - 1] = 0x80000000u | count;
        }
    };
    static void CopyEntries(Entry* dest, const Entry* src, unsigned count) {
        if (count) {
            unsigned bytes = count * unsigned(sizeof(Entry));
            memcpy_s(dest, bytes, src, bytes);
        }
    }
    static void InsertSplit(LeafNode* __restrict dest, LeafNode* __restrict src, const Entry& entry, unsigned pos, Key& split);
};

typedef BGSCombinedCellGeometryDB::CDXInfoKey CDXKey;
// src: PC_PDB_2019 0x14036b360
template<>
void PGFSEDL<CDXKey, CDXKey, 4096>::InsertSplit(LeafNode* __restrict dest, LeafNode* __restrict src, const CDXKey& entry, unsigned pos, CDXKey& split)
{
    if (pos < Half) {
        CopyEntries(dest->EntryA, src->EntryA + Half, Half);
        const unsigned count = Half - pos;
        if (count) {
            size_t bytes = count * unsigned(sizeof(CDXKey));
            CDXKey* first = src->EntryA + pos;
            memmove_s(first + 1, bytes, first, bytes);
        }
        new (src->EntryA + pos) CDXKey(entry);
        src->SetCount(Half + 1);
        dest->SetCount(Half);
        split = src->EntryA[Half];
    } else {
        pos -= Half;
        CopyEntries(dest->EntryA, src->EntryA + Half, pos);
        new (dest->EntryA + pos) CDXKey(entry);
        const unsigned count = Half - pos;
        if (count) {
            size_t bytes = count * unsigned(sizeof(CDXKey));
            const CDXKey* first = src->EntryA + (pos + Half);
            memcpy_s(dest->EntryA + (pos + 1), bytes, first, bytes);
        }
        src->SetCount(Half);
        dest->SetCount(Half + 1);
        split = src->EntryA[Half - 1];
    }
}
}
}   // namespace f4m_14036b360

// @f4 0x14036b4b0
// BSBTreeFile::PageBasics<BGSCombinedCellGeometryDB::CDXInfoKey,4096>::InsertSplit   bstbtreefile.h:422
namespace f4m_14036b4c0 {
namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
	unsigned __int64 HighBits;
	unsigned __int64 LowBits;
	CDXInfoKey(const CDXInfoKey& key) : HighBits(key.HighBits), LowBits(key.LowBits) {}
	CDXInfoKey& operator=(const CDXInfoKey& key) {
		HighBits = key.HighBits;
		LowBits = key.LowBits;
		return *this;
	}
};
}

namespace BSBTreeFile {
template <class K, unsigned int PageSize>
struct PageBasics {
	struct InteriorNode {
		K KeyA[170];
		unsigned __int64 uiPageIndexA[171];
		unsigned int uiFlags;
		unsigned int uiCount;
	};
	static void MoveToNode(InteriorNode* __restrict apDest, unsigned int auiDest, InteriorNode* __restrict apSrc, unsigned int auiSrc, unsigned int auiCount);
	static void ShiftRight(InteriorNode* apNode, unsigned int auiPos, unsigned int auiCount);
	static void InsertSplit(InteriorNode* __restrict apDest, InteriorNode* __restrict apSrc, K& arKeySplit, unsigned __int64 auiPageIndex, unsigned int auiPos);
};

// src: PC_PDB_2019 0x14036b4c0
template <>
void PageBasics<BGSCombinedCellGeometryDB::CDXInfoKey, 4096>::InsertSplit(InteriorNode* __restrict apDest, InteriorNode* __restrict apSrc, BGSCombinedCellGeometryDB::CDXInfoKey& arKeySplit, unsigned __int64 auiPageIndex, unsigned int auiPos)
{
	typedef BGSCombinedCellGeometryDB::CDXInfoKey Key;
	unsigned __int64 firstIndex = auiPageIndex;
	if (auiPos < 85) {
		Key key = arKeySplit;
		arKeySplit = apSrc->KeyA[84];
		firstIndex = apSrc->uiPageIndexA[85];
		memcpy_s(apDest->KeyA, 0x550, &apSrc->KeyA[85], 0x550);
		memcpy_s(&apDest->uiPageIndexA[1], 0x2a8, &apSrc->uiPageIndexA[86], 0x2a8);
		ShiftRight(apSrc, auiPos, 84);
		new (&apSrc->KeyA[auiPos]) Key(key);
		apSrc->uiPageIndexA[auiPos + 1] = auiPageIndex;
		} else {
		unsigned int idx = 0;
		auiPos -= 85;
		if (auiPos != 0) {
			Key key = arKeySplit;
			arKeySplit = apSrc->KeyA[85];
			firstIndex = apSrc->uiPageIndexA[86];
			unsigned int n = auiPos - 1;
			MoveToNode(apDest, idx, apSrc, idx + 86, n);
			new (&apDest->KeyA[n]) Key(key);
			apDest->uiPageIndexA[n + 1] = auiPageIndex;
			idx = auiPos;
		}
		if (idx < 85)
			MoveToNode(apDest, idx, apSrc, idx + 85, 85 - idx);
	}
	apDest->uiCount = 85;
	apDest->uiPageIndexA[0] = firstIndex;
	apSrc->uiCount = 85;
}
}
}   // namespace f4m_14036b4c0

// @f4 0x14036b650
// BSTSingletonSDM<BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_14036b660 {
// BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraits();
};

extern BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraits* g_1458e3f80;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraitsSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraitsSingleton::KillSDM()
{
    if (g_1458e3f80) {
        g_1458e3f80->~BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraits();
        g_1458e3f80 = nullptr;
    }
}
}   // namespace f4m_14036b660

// @f4 0x14036b680
// BSTSingletonSDM<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_14036b690 {
// BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraits();
};

extern BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraits* g_1458d08a8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraitsSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraitsSingleton::KillSDM()
{
    if (g_1458d08a8) {
        g_1458d08a8->~BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraits();
        g_1458d08a8 = nullptr;
    }
}
}   // namespace f4m_14036b690

// @f4 0x14036b6b0
// BSTSingletonSDM<BGSCombinedCellGeometryDB::Unpacker,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_14036b6c0 {
extern void* DAT_1458e3f90;
void BGSCombinedCellGeometryDB_Unpacker_dtor(void*);

void BSTSingletonSDM_KillSDM()
{
    if (DAT_1458e3f90 != 0)
    {
        BGSCombinedCellGeometryDB_Unpacker_dtor(DAT_1458e3f90);
        DAT_1458e3f90 = 0;
    }
}
}   // namespace f4m_14036b6c0

// @f4 0x14036b6e0
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> > > >::KillSDM   bstsingleton.h:128
namespace f4m_14036b6f0 {
// BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraits();
};

extern BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraits* g_1458e3f80;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>>>>
struct BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraitsSDMBase::KillSDM()
{
    if (g_1458e3f80) {
        g_1458e3f80->~BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraits();
        g_1458e3f80 = nullptr;
    }
}
}   // namespace f4m_14036b6f0

// @f4 0x14036b710
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> > > >   bstsingleton.h:128
namespace f4m_14036b720 {
// BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraits();
};

extern BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraits* g_1458d08a8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>>>>
struct BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraitsSDMBase::KillSDM()
{
    if (g_1458d08a8) {
        g_1458d08a8->~BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraits();
        g_1458d08a8 = nullptr;
    }
}
}   // namespace f4m_14036b720

// @f4 0x14036b740
// BSTSingletonSDMBase<BSTSDMTraits<BGSCombinedCellGeometryDB::Unpacker,BSTSingletonSDMOpStaticBuffer<BGSCombinedCellGeometryDB::Unpacker> > >::KillSDM   bstsingleton.h:128
namespace f4m_14036b750 {
extern void* DAT_1458e3f90;
void BGSCombinedCellGeometryDB_Unpacker_dtor(void*);

void BSTSingletonSDMBase_KillSDM()
{
    if (DAT_1458e3f90 != 0)
    {
        BGSCombinedCellGeometryDB_Unpacker_dtor(DAT_1458e3f90);
        DAT_1458e3f90 = 0;
    }
}
}   // namespace f4m_14036b750

// @f4 0x14036ba30
// BSBTreeFile::PageBasics<BGSCombinedCellGeometryDB::CDXInfoKey,4096>::MoveRight   bstbtreefile.h:345
namespace f4m_14036ba40 {
// BSBTreeFile_PageBasics_MoveRight: shifts two parallel element arrays when an entry moves index.
void BSBTreeFile_PageBasics_MoveRight(char* base, uint32_t oldIndex, uint32_t newIndex, uint32_t count)
{
    if (newIndex == oldIndex)
        return;
    if (count == 0)
        return;

    uint32_t count16 = count * 16;
    uint32_t count8 = count * 8;
    memmove_s(base + (size_t)newIndex * 16, count16, base + (size_t)oldIndex * 16, count16);
    memmove_s(base + (size_t)newIndex * 8 + 0xaa8, count8, base + (size_t)oldIndex * 8 + 0xaa8, count8);
}
}   // namespace f4m_14036ba40

// @f4 0x14036bad0
// BSTBTreePolicy<TESBoundObject *,TESBoundObject *,BSTScrapSet<TESBoundObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::MoveToNode   bstbtree.h:952
namespace f4m_14036bae0 {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace f4m_14036bae0

// @f4 0x14036bb50
// BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey,BGSCombinedCellGeometryDB::CDXInfoKey,4096>::MoveToNode   bstbtreefile.h:2088
namespace f4m_14036bb60 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

extern "C" void BSBTreeFile_PGFSEDL_MoveToNode(void* dst, uint32_t dstIndex, const void* src, uint32_t srcIndex, uint32_t count)
{
    if (count == 0) {
        return;
    }
    uint32_t bytes = count << 4;
    memcpy_s(static_cast<uint8_t*>(dst) + (static_cast<uint64_t>(dstIndex) << 4), bytes,
             static_cast<const uint8_t*>(src) + (static_cast<uint64_t>(srcIndex) << 4), bytes);
}
}   // namespace f4m_14036bb60

// @f4 0x14036bba0
// BSBTreeFile::PageBasics<BGSCombinedCellGeometryDB::CDXInfoKey,4096>::MoveToNode   bstbtreefile.h:304
namespace f4m_14036bbb0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

extern "C" void BSBTreeFile_PageBasics_MoveToNode(void* self, uint32_t a2, void* a3, uint32_t a4, uint32_t count)
{
    if (count == 0) {
        return;
    }
    uint32_t eax = count << 4;
    uint32_t ebx = a4;
    uint32_t edi = a2;
    uint32_t r8d = a4;
    uint32_t ecx = edi;
    uint32_t edx = eax;
    uint64_t rcx = static_cast<uint64_t>(ecx) << 4;
    uint64_t r8 = static_cast<uint64_t>(r8d) << 4;
    uint32_t r9d = eax;
    rcx += reinterpret_cast<uint64_t>(self);
    r8 += reinterpret_cast<uint64_t>(a3);
    uint32_t esi = count * 8;
    memcpy_s(reinterpret_cast<void*>(rcx), edx, reinterpret_cast<void*>(r8), r9d);
    uint64_t rdi = static_cast<uint64_t>(edi) + 0x155;
    uint64_t r8b = static_cast<uint64_t>(ebx) * 8 + 0xaa8;
    uint64_t rcx2 = reinterpret_cast<uint64_t>(self) + rdi * 8;
    uint32_t edx2 = esi;
    uint32_t r9d2 = esi;
    r8b += reinterpret_cast<uint64_t>(a3);
    memcpy_s(reinterpret_cast<void*>(rcx2), edx2, reinterpret_cast<void*>(r8b), r9d2);
}
}   // namespace f4m_14036bbb0

// @f4 0x14036bc40
// BSTBTreePolicy<TESBoundObject *,TESBoundObject *,BSTScrapSet<TESBoundObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::NewNode   bstbtree.h:1100
namespace f4m_14036bc50 {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_14036bc50

// @f4 0x14036bc90
// BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager,BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey,BGSCombinedCellGeometryDB::CDXInfoKey,4096>,3>::NewPage   bstbtreefile.h:1619
namespace f4m_14036bca0 {
uint64_t BSBTreeFile_MemoryPager_AllocatePage(uint64_t, uint64_t);

uint64_t BSBTreeFile_BPTree_NewPage(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = 0;
    const uint64_t callResult1 = BSBTreeFile_MemoryPager_AllocatePage(value1, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value4 = outputValue1;
    *reinterpret_cast<uint64_t*>(arg2) = value4;
    return callResult1;
}
}   // namespace f4m_14036bca0

// @f4 0x14036bcc0
// BSBTreeFile::BPTree<BGSCombinedCellGeometryDB::CDX::Pager,BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey,BGSCombinedCellGeometryDB::CDXInfoKey,4096>,3>::NewRoot   bstbtreefile.h:1633
namespace f4m_14036bcd0 {
struct Object;
struct Local20;
struct Local8;
struct Arg1;
struct Type4_8;

struct Object
{
	unsigned __int64 u0;
	Type4_8* p8;
	char pad10[0xc];
	unsigned int u1c;
};

struct Local20
{
	unsigned __int64 u0;
};

struct Local8
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Type4_8
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	char pad10[0xa90];
	unsigned __int64 uaa0;
	unsigned __int64 uaa8;
	char padab0[0x54c];
	unsigned int uffc;
};

unsigned char BSBTreeFile_MemoryPager_AllocatePage(unsigned __int64, void*, void*);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

void BSBTreeFile_BPTree_NewRoot(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	Local8 kLocal8;
	Local20 kLocal20;
	unsigned __int64 v0 = apThis->u0;
	kLocal20.u0 = 0;
	kLocal8.u0 = 0;
	unsigned char r0 = BSBTreeFile_MemoryPager_AllocatePage(v0, &kLocal8, &kLocal20);
	if ((unsigned char)r0)
	{
	memcpy_s((void*)kLocal8.u0, 0x1000, apThis->p8, 0x1000);
	Type4_8* v1 = apThis->p8;
	unsigned __int64 v2 = kLocal20.u0;
	if (v1)
	{
	v1->u0 = apArg1->u0;
	unsigned __int64 v3 = apArg1->u8;
	v1->u8 = v3;
	}
	v1->uaa0 = v2;
	v1->uaa8 = auiArg2;
	v1->uffc = 1;
	++apThis->u1c;
	}
}
}   // namespace f4m_14036bcd0

// @f4 0x14036bd60
// BSTLocklessQueue::PtrMultiProdCons<BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest,2048,0>::Next   bstlocklessqueue.h:289
namespace f4m_14036bd70 {
struct RingQueueCursor14036bd70 {
    __declspec(align(128)) volatile long sequence;
};

struct PointerRingQueue14036bd70 {
    static const uint32_t capacity = 2048;
    void* slots[capacity];
    RingQueueCursor14036bd70 readClaimed;
    RingQueueCursor14036bd70 readCompleted;
    RingQueueCursor14036bd70 writeCompleted;
};

// src: reasoned name from claiming a readable ring slot and advancing the completed reads.
void* PopPointerRingQueue_14036bd70(PointerRingQueue14036bd70* queue)
{
    const uint32_t slotMask = PointerRingQueue14036bd70::capacity - 1;
    long claimed = queue->readClaimed.sequence;
    while (claimed != queue->writeCompleted.sequence) {
        const long next = static_cast<long>(static_cast<uint32_t>(claimed) + 1);
        if (_InterlockedCompareExchange(&queue->readClaimed.sequence, next, claimed) == claimed) {
            const uint32_t index = static_cast<uint32_t>(claimed) & slotMask;
            void*& slot = queue->slots[index];
            void* item = slot;
            slot = nullptr;

            long completed = queue->readCompleted.sequence;
            while (!queue->slots[static_cast<uint32_t>(queue->readCompleted.sequence) & slotMask]) {
                if (queue->readCompleted.sequence == queue->readClaimed.sequence) {
                    break;
                }
                const long nextCompleted = static_cast<long>(static_cast<uint32_t>(completed) + 1);
                if (_InterlockedCompareExchange(&queue->readCompleted.sequence, nextCompleted, completed) != completed) {
                    break;
                }
                completed = queue->readCompleted.sequence;
            }
            return item;
        }
        claimed = queue->readClaimed.sequence;
    }

    return nullptr;
}
}   // namespace f4m_14036bd70

// @f4 0x14036be20
// BSTLocklessQueue::PtrMultiProdCons<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,16384,0>::Next   bstlocklessqueue.h:289
namespace f4m_14036be30 {
struct LockFreeQueue_14036be30 {
    void* items[0x4000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeHead;

    void* BSTLocklessQueue_PtrMultiProdCons_Next();
};

// Pops the next item from a lock-free ring buffer and advances the read tail.
// src: reasoned name
void* LockFreeQueue_14036be30::BSTLocklessQueue_PtrMultiProdCons_Next() {
    for (;;) {
        long head = readHead;
        if (head == writeHead) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&readHead, head + 1, head) == head) {
            void* item = items[head & 0x3fff];
            items[head & 0x3fff] = nullptr;
            long tail = readTail;
            if (!items[readTail & 0x3fff]) {
                do {
                    if (readTail == readHead) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&readTail, tail + 1, tail) != tail) {
                        break;
                    }
                    tail = readTail;
                } while (!items[readTail & 0x3fff]);
            }
            return item;
        }
    }
}
}   // namespace f4m_14036be30

// @f4 0x14036bee0
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,   bstlocklessqueue.h:289
namespace f4m_14036bef0 {
struct QueueEntry;

struct ConcurrentQueue
{
    QueueEntry* entries[4];
    __declspec(align(128)) volatile long readIndex;
    __declspec(align(128)) volatile long retireIndex;
    __declspec(align(128)) volatile long publishIndex;
};

QueueEntry* BSTLocklessQueue_PtrMultiProdCons_Next_2(ConcurrentQueue* queue)
{
    long readIndex = queue->readIndex;
    while (readIndex != queue->publishIndex)
    {
        if (_InterlockedCompareExchange(&queue->readIndex, static_cast<long>(static_cast<unsigned long>(readIndex) + 1), readIndex) == readIndex)
        {
            goto claimed;
        }
        readIndex = queue->readIndex;
    }
    return 0;

claimed:

    size_t slot = static_cast<unsigned long>(readIndex) & 3;
    QueueEntry* entry = queue->entries[slot];
    queue->entries[slot] = 0;

    long retireIndex = queue->retireIndex;
    while (!queue->entries[static_cast<unsigned long>(queue->retireIndex) & 3])
    {
        if (queue->retireIndex == queue->readIndex)
        {
            break;
        }
        if (_InterlockedCompareExchange(&queue->retireIndex, static_cast<long>(static_cast<unsigned long>(retireIndex) + 1), retireIndex) != retireIndex)
        {
            break;
        }
        retireIndex = queue->retireIndex;
    }
    return entry;
}
}   // namespace f4m_14036bef0

// @f4 0x14036bf90
// BGSCombinedCellGeometryDB::CDX::PsgBatchIter::Next   bgscombinedcellgeometrydb.cpp:464
namespace f4m_14036bfa0 {
// addr: 0x14036bfa0
// src: reasoned name

struct FileId14036bfa0
{
    unsigned int uiFile;  // 00
    unsigned int uiExt;   // 04

    FileId14036bfa0& operator=(const FileId14036bfa0& o)
    {
        unsigned __int64 q = ((unsigned __int64)o.uiExt << 32) | o.uiFile;
        uiFile = (unsigned int)q;
        uiExt = (unsigned int)(q >> 32);
        return *this;
    }
};

struct OutId14036bfa0 : public FileId14036bfa0
{
    unsigned int uiDir;   // 08
};

struct Key14036bfa0
{
    unsigned __int64 HighBits;  // 00
    unsigned __int64 LowBits;   // 08
};

struct Iter14036bfa0
{
    void* vtbl;                 // 00
    Key14036bfa0 StartKey;      // 08
    Key14036bfa0 WorkingKey;    // 18
    void* pTr;                  // 28
    void* pCursor;              // 30
};

extern "C" bool BSBTreeFile_BPTree_CursorNext(void* tree, void* cursor, Key14036bfa0* key);
extern "C" unsigned int BGSCombinedCellGeometryDB_CDXInfoKey_TypeToExt(unsigned int type);
extern "C" void BSResource_FileID_ctor(FileId14036bfa0* self, unsigned int file, unsigned int ext);

bool CDX_PsgBatchIter_Next(Iter14036bfa0* self, OutId14036bfa0* out)
{
    Key14036bfa0& key = self->WorkingKey;
    bool bResult = false;
    if (BSBTreeFile_BPTree_CursorNext(self->pTr, self->pCursor, &key) && key.HighBits == self->StartKey.HighBits) {
        unsigned int uiExt = BGSCombinedCellGeometryDB_CDXInfoKey_TypeToExt((unsigned int)key.HighBits & 0x7F);
        unsigned int uiDir = (unsigned int)(key.LowBits >> 32);
        OutId14036bfa0 tmp;
        BSResource_FileID_ctor(&tmp, (unsigned int)key.LowBits, uiExt);
        tmp.uiDir = uiDir;
        bResult = true;
        out->uiDir = tmp.uiDir;
        out->FileId14036bfa0::operator=(tmp);
    }
    return bResult;
}
}   // namespace f4m_14036bfa0

// @f4 0x14036c030
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<NiNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:148
namespace f4m_14036c040 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14036c040

// @f4 0x14036c040
// BSTScatterTableKernel<BSTScatterTableTraits<BSGeometry *,NiPointer<BSFadeNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGeometry *>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:148
namespace f4m_14036c050 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_14036c050

// @f4 0x14036c050
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTr   bsresourceentrycache.h:69
namespace f4m_14036c060 {
// Does nothing (an empty override or callback).
void BSResource_REntryCache_NoOpFunctor()
{
}
}   // namespace f4m_14036c060

// @f4 0x14036c060
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryD   bsresourceentrycache.h:69
namespace f4m_14036c070 {
// Does nothing (an empty override or callback).
void BSResource_REntryCache_NoOpFunctor_2()
{
}
}   // namespace f4m_14036c070

// @f4 0x14036c070
// BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>::OnErrorImpl   bsqueuedresourcecollection.h:244
namespace f4m_14036c080 {
class QueuedCombinedCellModelCollection
{
public:
    void BSQueuedResourceCollection_OnErrorImpl();
};

void QueuedCombinedCellModelCollection::BSQueuedResourceCollection_OnErrorImpl()
{
}
}   // namespace f4m_14036c080

// @f4 0x14036c080
// BGSCombinedCellGeometryDB::LoadTask::OnUnpackComplete   bgscombinedcellgeometrydb.cpp:1051
namespace f4m_14036c090 {
// Reasoned: moves one job from pending (0x12c) to done (0x130), after a full fence.
struct FUN_14036c090_Counters
{
    void BGSCombinedCellGeometryDB_LoadTask_OnUnpackComplete();

    uint8_t       unk000[0x12c];
    volatile long pending; // 0x12c
    volatile long done;    // 0x130
};

void FUN_14036c090_Counters::BGSCombinedCellGeometryDB_LoadTask_OnUnpackComplete()
{
    _mm_mfence();
    _InterlockedIncrement(&done);
    _InterlockedDecrement(&pending);
}
}   // namespace f4m_14036c090

// @f4 0x14036c0a0
// BGSCombinedCellGeometryDB::LoadTask::OnUnpackTaskAdd   bgscombinedcellgeometrydb.cpp:965
namespace f4m_14036c0b0 {
struct Record_14036c0b0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned int unk128;
    long referenceCount;
};

void BGSCombinedCellGeometryDB_LoadTask_OnUnpackTaskAdd(Record_14036c0b0* record)
{
    _InterlockedIncrement(&record->referenceCount);
}
}   // namespace f4m_14036c0b0

// @f4 0x14036c0b0
// BSTObjectArena<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs> *,BS   bstobjectarena.h:66
namespace f4m_14036c0c0 {
void* BSTObjectArena_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_14036c0c0

// @f4 0x14036c0c0
// BSTObjectArena<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeo   bstobjectarena.h:66
namespace f4m_14036c0d0 {
void* BSTObjectArena_PageEnd_2(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_14036c0d0

// @f4 0x14036c0d0
// BSTObjectArena<BSTTuple<BGSCombinedCellGeometryDB::CDXInfoKey,NiPointer<BGSCombinedCellGeometryDB::LoadTask> >,BSTObjectArenaScrapAlloc,32>::PageEnd   bstobjectarena.h:66
namespace f4m_14036c0e0 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd_3(Obj* self) { return (Obj*)((char*)self + 0x300); }
}   // namespace f4m_14036c0e0

// @f4 0x14036c0e0
// BSTObjectArena<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs> *,BS   bstobjectarena.h:68
namespace f4m_14036c0f0 {
void* BSTObjectArena_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_14036c0f0

// @f4 0x14036c0f0
// BSTObjectArena<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeo   bstobjectarena.h:68
namespace f4m_14036c100 {
void* BSTObjectArena_PageEndT_2(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_14036c100

// @f4 0x14036c100
// BSTObjectArena<BSTTuple<BGSCombinedCellGeometryDB::CDXInfoKey,NiPointer<BGSCombinedCellGeometryDB::LoadTask> >,BSTObjectArenaScrapAlloc,32>::PageEndT   bstobjectarena.h:68
namespace f4m_14036c110 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEndT_3(Obj* self) { return (Obj*)((char*)self + 0x300); }
}   // namespace f4m_14036c110

// @f4 0x14036c110
// BSTCommonStaticMessageQueue<BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest,1024>::Pop   bstmessagequeue.h:298
namespace f4m_14036c120 {
void BSTCommonStaticMessageQueue_TryPop();

void BSTCommonStaticMessageQueue_Pop(void)
{
    BSTCommonStaticMessageQueue_TryPop();
    return;
}
}   // namespace f4m_14036c120

// @f4 0x14036c120
// BSTCommonStaticMessageQueue<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,8192>::Pop   bstmessagequeue.h:298
namespace f4m_14036c130 {
void BSTCommonStaticMessageQueue_TryPop_2();

void BSTCommonStaticMessageQueue_Pop_2(void)
{
    BSTCommonStaticMessageQueue_TryPop_2();
    return;
}
}   // namespace f4m_14036c130

// @f4 0x14036c130
// BSResource::EntryQueue<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CAr   bsresourceentryqueue.h:71
namespace f4m_14036c140 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t pad[0x18];
    QueueNode* next;
};

struct LockedQueue {
    long lock;
    uint32_t pad_04;
    QueueNode* head;
    QueueNode** tail;
};

// Pops the head of a lock-protected queue into *out; returns whether one was taken.
bool BSResource_EntryQueue_Pop(LockedQueue* queue, QueueNode** out)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&queue->lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool popped;
    QueueNode* node = queue->head;
    if (node) {
        *out = node;
        queue->head = node->next;
        node->next = 0;
        popped = true;
        if (queue->head == 0)
            queue->tail = &queue->head;
    } else {
        popped = false;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->lock, 0);
    return popped;
}
}   // namespace f4m_14036c140

// @f4 0x14036c1d0
// BSResource::EntryQueue<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryDB<BGSCombine   bsresourceentryqueue.h:71
namespace f4m_14036c1e0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t pad[0x18];
    QueueNode* next;
};

struct LockedQueue {
    long lock;
    uint32_t pad_04;
    QueueNode* head;
    QueueNode** tail;
};

// Pops the head of a lock-protected queue into *out; returns whether one was taken.
bool BSResource_EntryQueue_Pop_2(LockedQueue* queue, QueueNode** out)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&queue->lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool popped;
    QueueNode* node = queue->head;
    if (node) {
        *out = node;
        queue->head = node->next;
        node->next = 0;
        popped = true;
        if (queue->head == 0)
            queue->tail = &queue->head;
    } else {
        popped = false;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->lock, 0);
    return popped;
}
}   // namespace f4m_14036c1e0

// @f4 0x14036cb70
// BGSCombinedCellGeometryDB::LoadTask::PostProcess   bgscombinedcellgeometrydb.cpp:925
namespace f4m_14036cb80 {
extern void* pIOManager;

uint8_t BGSCombinedCellGeometryDB_LoadTask_TryFinish(void*);
void IOManager_AddPostProcessTask(void*, void*);

void BGSCombinedCellGeometryDB_LoadTask_PostProcess(void* object)
{
    if (BGSCombinedCellGeometryDB_LoadTask_TryFinish(object) == 0) {
        IOManager_AddPostProcessTask(pIOManager, object);
    }
}
}   // namespace f4m_14036cb80

// @f4 0x14036cba0
// BGSCombinedCellGeometryDB::CDX::ProcessEvent   bgscombinedcellgeometrydb.cpp:657
namespace f4m_14036cbb0 {
void BSReadWriteLock_LockForWrite(BSReadWriteLock* apLock) throw();
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* apLock) throw();

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) throw() : pLock(&arLock) { BSReadWriteLock_LockForWrite(pLock); }
    ~BSAutoWriteLock() throw() { if (pLock) BSReadWriteLock_UnlockWrite(pLock); }
    BSReadWriteLock* pLock;
};

struct CursorLevel
{
    void* pPage;
    uint64_t uiIndex;

    CursorLevel() throw() : pPage(0), uiIndex(0) {}
};

struct Cursor
{
    CursorLevel aLevels[3];
    uint32_t aIndices[3];
    uint32_t uiDepth;

    Cursor() throw() : uiDepth(0)
    {
        memset(aIndices, 0, sizeof(aIndices));
    }

    ~Cursor() throw()
    {
        if (uiDepth) {
            uint32_t i = uiDepth - 1;
            for (;;) {
                aLevels[i].uiIndex = 0;
                aIndices[i] = 0;
                uint32_t uiIdx = i;
                --i;
                if (uiIdx == 0)
                    break;
            }
        }
    }
};

struct NOOPFunctor
{
    char pad;
};

struct BPTree
{
    char pad[0x20];
};

void BSBTreeFile_BPTree_CursorClearEach(BPTree* apTree, Cursor* apCursor, NOOPFunctor* apFunctor) throw();

namespace BSResource {
    namespace Archive2 {
        struct ClearRegistryEvent;
    }
}

enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0
};

namespace BGSCombinedCellGeometryDB {
    class CDX : public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::ClearRegistryEvent& arEvent, BSTEventSource<BSResource::Archive2::ClearRegistryEvent>* apSource);

        unsigned int uiPad08;    // 0x8
        BSReadWriteLock RWLock;  // 0xc
        unsigned int uiPager;    // 0x14
        BPTree Tr;               // 0x18
    };
}

// src: PC_PDB_2019 0x14036cbb0
BSEventNotifyControl BGSCombinedCellGeometryDB::CDX::ProcessEvent(const BSResource::Archive2::ClearRegistryEvent&, BSTEventSource<BSResource::Archive2::ClearRegistryEvent>*)
{
    BSAutoWriteLock lock(RWLock);
    {
        Cursor cursor;
        NOOPFunctor functor;
        BSBTreeFile_BPTree_CursorClearEach(&Tr, &cursor, &functor);
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_14036cbb0

// @f4 0x14036cfa0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeomet   bsresourcestreamer.h:273
namespace f4m_14036cfb0 {
// StreamRequest node in the RB tree // src: PDB 1.10.155
struct StreamRequest {
    void            *pad_0;          // offset 0x00
    void            *pad_1;          // offset 0x08
    StreamRequest   *pLeft;          // offset 0x10
    StreamRequest   *pRight;         // offset 0x18
    void            *pad_2;          // offset 0x20
    __int64         ParentAndBlack;  // offset 0x28
    void            **ppTableSlot;   // offset 0x30
    void            *pEntry;         // offset 0x38
};

// Ctrl structure inside Entry // src: PDB 1.10.155
struct Ctrl {
    unsigned int Value;          // offset 0x0c within Entry
};

struct Entry {
    char         pad_0[0xc];
    Ctrl         Ctrl;
};

// The Streamer class (template instantiation) // src: PDB 1.10.155
struct Streamer {
    char         pad_0[0x710];
    StreamRequest *pLowest;      // offset 0x710
    void         *pTombstone;    // offset 0x718
    int          TableActive;    // offset 0x720
};

// BSTIntrusiveRBTree::Remove // src: PDB 1.10.155
void BSTIntrusiveRBTree_Remove(StreamRequest *node);

// PruneHeadProcessed: remove processed entries from the head of the priority queue // src: PDB 1.10.155
StreamRequest *BSResource_Streamer_PruneHeadProcessed(Streamer *pStreamer, StreamRequest **appDeadHead) {
    StreamRequest *pLowest = pStreamer->pLowest;
    StreamRequest *successor = nullptr;
    if (pLowest != nullptr) {
        do {
            Entry *pEntry = (Entry *)pLowest->pEntry;
            if (pEntry != nullptr) {
                unsigned int v6 = pEntry->Ctrl.Value & 0x70000000u;
                if (((v6 - 0x30000000) & 0xCFFFFFFFu) != 0 || v6 == 0x60000000u) {
                    break;
                }
            }
            StreamRequest *pRight = pLowest->pRight;
            __int64 pLowestAddr = (__int64)pLowest;
            successor = nullptr;
            if (pRight != nullptr) {
                successor = pLowest->pRight;
                for (StreamRequest *i = pRight->pLeft; i != nullptr; i = i->pLeft) {
                    successor = i;
                }
            } else {
                __int64 v11 = pLowest->ParentAndBlack & 0xFFFFFFFFFFFFFFFE;
                while (v11 != 0) {
                    if (successor != nullptr) {
                        break;
                    }
                    StreamRequest *pNode = (StreamRequest *)v11;
                    if (pNode->pLeft == (StreamRequest *)pLowestAddr) {
                        successor = pNode;
                    } else {
                        pLowestAddr = v11;
                        v11 = pNode->ParentAndBlack & 0xFFFFFFFFFFFFFFFE;
                    }
                }
            }
            if (pLowest == pStreamer->pLowest) {
                pStreamer->pLowest = successor;
            }
            BSTIntrusiveRBTree_Remove(pLowest);
            *pLowest->ppTableSlot = pStreamer->pTombstone;
            pLowest->ppTableSlot = nullptr;
            --pStreamer->TableActive;
            pLowest->pRight = *appDeadHead;
            *appDeadHead = pLowest;
            pLowest = successor;
        } while (successor != nullptr);
    }
    return pLowest;
}
}   // namespace f4m_14036cfb0

// @f4 0x14036d0d0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResour   bsresourcestreamer.h:273
namespace f4m_14036d0e0 {
struct TreeNode;

// The object a node refers to; bits 28-30 of its flags give its load state.
struct NodeTarget
{
    char unk00[0xc];
    uint32_t flags;
};

// Node of the pending tree; the parent link keeps a tag in its lowest bit.
struct TreeNode
{
    char unk00[0x10];
    TreeNode* sibling;
    TreeNode* child;
    void* unk20;
    uintptr_t parentAndTag;
    TreeNode** owner;
    NodeTarget* target;

    TreeNode* Parent() { return reinterpret_cast<TreeNode*>(parentAndTag & ~static_cast<uintptr_t>(1)); }

    void BSTIntrusiveRBTree_Remove_2();
};

struct NodeQueue
{
    char unk00000[0x90490];
    TreeNode* current;
    TreeNode* releasedOwnerValue;
    int32_t nodeCount;

    TreeNode* BSResource_Streamer_PruneHeadProcessed_2(TreeNode** freeList);
};

// Releases nodes from the current one onward while their targets are in a finished state, pushing them on the
// free list; returns the first node that must stay.
TreeNode* NodeQueue::BSResource_Streamer_PruneHeadProcessed_2(TreeNode** freeList)
{
    TreeNode* node = current;
    while (node)
    {
        NodeTarget* target = node->target;
        if (target)
        {
            uint32_t state = target->flags & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000)
                break;
        }

        TreeNode* previous = node;
        TreeNode* next = 0;
        TreeNode* child = node->child;
        if (child)
        {
            next = child;
            for (child = child->sibling; child; child = child->sibling)
                next = child;
        }
        else
        {
            TreeNode* parent = node->Parent();
            while (parent && !next)
            {
                if (parent->sibling == previous)
                {
                    next = parent;
                }
                else
                {
                    previous = parent;
                    parent = parent->Parent();
                }
            }
        }

        if (node == current)
            current = next;
        node->BSTIntrusiveRBTree_Remove_2();
        *node->owner = releasedOwnerValue;
        node->owner = 0;
        --nodeCount;
        node->child = *freeList;
        *freeList = node;
        node = next;
    }
    return node;
}
}   // namespace f4m_14036d0e0

// @f4 0x14036d200
// BSTCommonStaticMessageQueue<BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest,1024>::Push   bstmessagequeue.h:270
namespace f4m_14036d210 {
void BSTCommonStaticMessageQueue_TryPush();

void BSTCommonStaticMessageQueue_Push(void)
{
    BSTCommonStaticMessageQueue_TryPush();
    return;
}
}   // namespace f4m_14036d210

// @f4 0x14036d210
// BSTCommonStaticMessageQueue<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,8192>::Push   bstmessagequeue.h:270
namespace f4m_14036d220 {
void BSTCommonStaticMessageQueue_TryPush_2();

class CombinedCellModelMessageQueue
{
public:
    void BSTCommonStaticMessageQueue_Push_2();
};

void CombinedCellModelMessageQueue::BSTCommonStaticMessageQueue_Push_2()
{
    BSTCommonStaticMessageQueue_TryPush_2();
}
}   // namespace f4m_14036d220

// @f4 0x14036d220
// BSResource::EntryBucketQueue<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>    bsresourceentryqueue.h:266
namespace f4m_14036d230 {
struct Entry;

struct EntryQueue {
    uint64_t data[3];
};

extern "C" void BSResource_EntryQueue_Push(EntryQueue*, Entry*);

struct EntryBucketQueue {
    EntryQueue Buckets[128];
    volatile uint32_t uiStep;

    void BSResource_EntryBucketQueue_Push(Entry* apEntry, uint32_t auiStepDelay);
};

void EntryBucketQueue::BSResource_EntryBucketQueue_Push(Entry* apEntry, uint32_t auiStepDelay)
{
    uint32_t uiBucket = auiStepDelay;
    uiBucket += uiStep;
    uiBucket &= 0x7f;
    BSResource_EntryQueue_Push(&Buckets[uiBucket], apEntry);
}
}   // namespace f4m_14036d230

// @f4 0x14036d240
// BSResource::EntryBucketQueue<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB:   bsresourceentryqueue.h:266
namespace f4m_14036d250 {
extern "C" void BSResource_EntryQueue_Push_2(void*, void*);

struct Entry;

struct EntryQueue {
    uint64_t data[3];
};

struct EntryBucketQueue {
    EntryQueue Buckets[32];
    volatile uint32_t uiStep;

    void BSResource_EntryBucketQueue_Push_2(Entry* apEntry, uint32_t auiStepDelay);
};

void EntryBucketQueue::BSResource_EntryBucketQueue_Push_2(Entry* apEntry, uint32_t auiStepDelay)
{
    uint32_t uiBucket = auiStepDelay;
    uiBucket += uiStep;
    uiBucket &= 0x1f;
    BSResource_EntryQueue_Push_2(&Buckets[uiBucket], apEntry);
}
}   // namespace f4m_14036d250

// @f4 0x14036d260
// BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey,BGSCombinedCellGeometryDB::CDXInfoKey,4096>::QActiveCount   bstbtreefile.h:1748
namespace f4m_14036d270 {
// Reasoned: the word at 0xffc without its top (flag) bit.
struct FUN_14036d270_Object
{
    uint32_t BSBTreeFile_PGFSEDL_QActiveCount() const;

    uint8_t  unk000[0xffc];
    uint32_t value; // 0xffc
};

uint32_t FUN_14036d270_Object::BSBTreeFile_PGFSEDL_QActiveCount() const
{
    return value & 0x7FFFFFFF;
}
}   // namespace f4m_14036d270

// @f4 0x14036d270
// BSBTreeFile::PageBasics<BGSCombinedCellGeometryDB::CDXInfoKey,4096>::QActiveCount   bstbtreefile.h:256
namespace f4m_14036d280 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    long long unk180;
    long long unk188;
    long long unk190;
    long long unk198;
    long long unk1a0;
    long long unk1a8;
    long long unk1b0;
    long long unk1b8;
    long long unk1c0;
    long long unk1c8;
    long long unk1d0;
    long long unk1d8;
    long long unk1e0;
    long long unk1e8;
    long long unk1f0;
    long long unk1f8;
    long long unk200;
    long long unk208;
    long long unk210;
    long long unk218;
    long long unk220;
    long long unk228;
    long long unk230;
    long long unk238;
    long long unk240;
    long long unk248;
    long long unk250;
    long long unk258;
    long long unk260;
    long long unk268;
    long long unk270;
    long long unk278;
    long long unk280;
    long long unk288;
    long long unk290;
    long long unk298;
    long long unk2a0;
    long long unk2a8;
    long long unk2b0;
    long long unk2b8;
    long long unk2c0;
    long long unk2c8;
    long long unk2d0;
    long long unk2d8;
    long long unk2e0;
    long long unk2e8;
    long long unk2f0;
    long long unk2f8;
    long long unk300;
    long long unk308;
    long long unk310;
    long long unk318;
    long long unk320;
    long long unk328;
    long long unk330;
    long long unk338;
    long long unk340;
    long long unk348;
    long long unk350;
    long long unk358;
    long long unk360;
    long long unk368;
    long long unk370;
    long long unk378;
    long long unk380;
    long long unk388;
    long long unk390;
    long long unk398;
    long long unk3a0;
    long long unk3a8;
    long long unk3b0;
    long long unk3b8;
    long long unk3c0;
    long long unk3c8;
    long long unk3d0;
    long long unk3d8;
    long long unk3e0;
    long long unk3e8;
    long long unk3f0;
    long long unk3f8;
    long long unk400;
    long long unk408;
    long long unk410;
    long long unk418;
    long long unk420;
    long long unk428;
    long long unk430;
    long long unk438;
    long long unk440;
    long long unk448;
    long long unk450;
    long long unk458;
    long long unk460;
    long long unk468;
    long long unk470;
    long long unk478;
    long long unk480;
    long long unk488;
    long long unk490;
    long long unk498;
    long long unk4a0;
    long long unk4a8;
    long long unk4b0;
    long long unk4b8;
    long long unk4c0;
    long long unk4c8;
    long long unk4d0;
    long long unk4d8;
    long long unk4e0;
    long long unk4e8;
    long long unk4f0;
    long long unk4f8;
    long long unk500;
    long long unk508;
    long long unk510;
    long long unk518;
    long long unk520;
    long long unk528;
    long long unk530;
    long long unk538;
    long long unk540;
    long long unk548;
    long long unk550;
    long long unk558;
    long long unk560;
    long long unk568;
    long long unk570;
    long long unk578;
    long long unk580;
    long long unk588;
    long long unk590;
    long long unk598;
    long long unk5a0;
    long long unk5a8;
    long long unk5b0;
    long long unk5b8;
    long long unk5c0;
    long long unk5c8;
    long long unk5d0;
    long long unk5d8;
    long long unk5e0;
    long long unk5e8;
    long long unk5f0;
    long long unk5f8;
    long long unk600;
    long long unk608;
    long long unk610;
    long long unk618;
    long long unk620;
    long long unk628;
    long long unk630;
    long long unk638;
    long long unk640;
    long long unk648;
    long long unk650;
    long long unk658;
    long long unk660;
    long long unk668;
    long long unk670;
    long long unk678;
    long long unk680;
    long long unk688;
    long long unk690;
    long long unk698;
    long long unk6a0;
    long long unk6a8;
    long long unk6b0;
    long long unk6b8;
    long long unk6c0;
    long long unk6c8;
    long long unk6d0;
    long long unk6d8;
    long long unk6e0;
    long long unk6e8;
    long long unk6f0;
    long long unk6f8;
    long long unk700;
    long long unk708;
    long long unk710;
    long long unk718;
    long long unk720;
    long long unk728;
    long long unk730;
    long long unk738;
    long long unk740;
    long long unk748;
    long long unk750;
    long long unk758;
    long long unk760;
    long long unk768;
    long long unk770;
    long long unk778;
    long long unk780;
    long long unk788;
    long long unk790;
    long long unk798;
    long long unk7a0;
    long long unk7a8;
    long long unk7b0;
    long long unk7b8;
    long long unk7c0;
    long long unk7c8;
    long long unk7d0;
    long long unk7d8;
    long long unk7e0;
    long long unk7e8;
    long long unk7f0;
    long long unk7f8;
    long long unk800;
    long long unk808;
    long long unk810;
    long long unk818;
    long long unk820;
    long long unk828;
    long long unk830;
    long long unk838;
    long long unk840;
    long long unk848;
    long long unk850;
    long long unk858;
    long long unk860;
    long long unk868;
    long long unk870;
    long long unk878;
    long long unk880;
    long long unk888;
    long long unk890;
    long long unk898;
    long long unk8a0;
    long long unk8a8;
    long long unk8b0;
    long long unk8b8;
    long long unk8c0;
    long long unk8c8;
    long long unk8d0;
    long long unk8d8;
    long long unk8e0;
    long long unk8e8;
    long long unk8f0;
    long long unk8f8;
    long long unk900;
    long long unk908;
    long long unk910;
    long long unk918;
    long long unk920;
    long long unk928;
    long long unk930;
    long long unk938;
    long long unk940;
    long long unk948;
    long long unk950;
    long long unk958;
    long long unk960;
    long long unk968;
    long long unk970;
    long long unk978;
    long long unk980;
    long long unk988;
    long long unk990;
    long long unk998;
    long long unk9a0;
    long long unk9a8;
    long long unk9b0;
    long long unk9b8;
    long long unk9c0;
    long long unk9c8;
    long long unk9d0;
    long long unk9d8;
    long long unk9e0;
    long long unk9e8;
    long long unk9f0;
    long long unk9f8;
    long long unka00;
    long long unka08;
    long long unka10;
    long long unka18;
    long long unka20;
    long long unka28;
    long long unka30;
    long long unka38;
    long long unka40;
    long long unka48;
    long long unka50;
    long long unka58;
    long long unka60;
    long long unka68;
    long long unka70;
    long long unka78;
    long long unka80;
    long long unka88;
    long long unka90;
    long long unka98;
    long long unkaa0;
    long long unkaa8;
    long long unkab0;
    long long unkab8;
    long long unkac0;
    long long unkac8;
    long long unkad0;
    long long unkad8;
    long long unkae0;
    long long unkae8;
    long long unkaf0;
    long long unkaf8;
    long long unkb00;
    long long unkb08;
    long long unkb10;
    long long unkb18;
    long long unkb20;
    long long unkb28;
    long long unkb30;
    long long unkb38;
    long long unkb40;
    long long unkb48;
    long long unkb50;
    long long unkb58;
    long long unkb60;
    long long unkb68;
    long long unkb70;
    long long unkb78;
    long long unkb80;
    long long unkb88;
    long long unkb90;
    long long unkb98;
    long long unkba0;
    long long unkba8;
    long long unkbb0;
    long long unkbb8;
    long long unkbc0;
    long long unkbc8;
    long long unkbd0;
    long long unkbd8;
    long long unkbe0;
    long long unkbe8;
    long long unkbf0;
    long long unkbf8;
    long long unkc00;
    long long unkc08;
    long long unkc10;
    long long unkc18;
    long long unkc20;
    long long unkc28;
    long long unkc30;
    long long unkc38;
    long long unkc40;
    long long unkc48;
    long long unkc50;
    long long unkc58;
    long long unkc60;
    long long unkc68;
    long long unkc70;
    long long unkc78;
    long long unkc80;
    long long unkc88;
    long long unkc90;
    long long unkc98;
    long long unkca0;
    long long unkca8;
    long long unkcb0;
    long long unkcb8;
    long long unkcc0;
    long long unkcc8;
    long long unkcd0;
    long long unkcd8;
    long long unkce0;
    long long unkce8;
    long long unkcf0;
    long long unkcf8;
    long long unkd00;
    long long unkd08;
    long long unkd10;
    long long unkd18;
    long long unkd20;
    long long unkd28;
    long long unkd30;
    long long unkd38;
    long long unkd40;
    long long unkd48;
    long long unkd50;
    long long unkd58;
    long long unkd60;
    long long unkd68;
    long long unkd70;
    long long unkd78;
    long long unkd80;
    long long unkd88;
    long long unkd90;
    long long unkd98;
    long long unkda0;
    long long unkda8;
    long long unkdb0;
    long long unkdb8;
    long long unkdc0;
    long long unkdc8;
    long long unkdd0;
    long long unkdd8;
    long long unkde0;
    long long unkde8;
    long long unkdf0;
    long long unkdf8;
    long long unke00;
    long long unke08;
    long long unke10;
    long long unke18;
    long long unke20;
    long long unke28;
    long long unke30;
    long long unke38;
    long long unke40;
    long long unke48;
    long long unke50;
    long long unke58;
    long long unke60;
    long long unke68;
    long long unke70;
    long long unke78;
    long long unke80;
    long long unke88;
    long long unke90;
    long long unke98;
    long long unkea0;
    long long unkea8;
    long long unkeb0;
    long long unkeb8;
    long long unkec0;
    long long unkec8;
    long long unked0;
    long long unked8;
    long long unkee0;
    long long unkee8;
    long long unkef0;
    long long unkef8;
    long long unkf00;
    long long unkf08;
    long long unkf10;
    long long unkf18;
    long long unkf20;
    long long unkf28;
    long long unkf30;
    long long unkf38;
    long long unkf40;
    long long unkf48;
    long long unkf50;
    long long unkf58;
    long long unkf60;
    long long unkf68;
    long long unkf70;
    long long unkf78;
    long long unkf80;
    long long unkf88;
    long long unkf90;
    long long unkf98;
    long long unkfa0;
    long long unkfa8;
    long long unkfb0;
    long long unkfb8;
    long long unkfc0;
    long long unkfc8;
    long long unkfd0;
    long long unkfd8;
    long long unkfe0;
    long long unkfe8;
    long long unkff0;
    unsigned char padff8;
    unsigned char padff9;
    unsigned char padffa;
    unsigned char padffb;
    unsigned int unkffc;
};

unsigned int BSBTreeFile_PageBasics_QActiveCount(C* self)
{
    return self->unkffc;
}
}   // namespace f4m_14036d280

// @f4 0x14036d280
// BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::QBuffer   bstsingleton.h:212
namespace f4m_14036d290 {
// src: reasoned name

extern unsigned char DAT_1459747a0[];

void* BSTSingletonSDMOpStaticBuffer_QBuffer()
{
    return DAT_1459747a0;
}
}   // namespace f4m_14036d290

// @f4 0x14036d290
// BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::QBuffer   bstsingleton.h:212
namespace f4m_14036d2a0 {
// src: reasoned name

extern unsigned char DAT_1458e3fa0[];

void* BSTSingletonSDMOpStaticBuffer_QBuffer_2()
{
    return DAT_1458e3fa0;
}
}   // namespace f4m_14036d2a0

// @f4 0x14036d2a0
// BSTSingletonSDMOpStaticBuffer<BGSCombinedCellGeometryDB::CDX>::QBuffer   bstsingleton.h:212
namespace f4m_14036d2b0 {
// src: reasoned name

extern unsigned char DAT_145975e30[];

void* BSTSingletonSDMOpStaticBuffer_QBuffer_3()
{
    return DAT_145975e30;
}
}   // namespace f4m_14036d2b0

// @f4 0x14036d2b0
// BSTSingletonSDMOpStaticBuffer<BGSCombinedCellGeometryDB::Unpacker>::QBuffer   bstsingleton.h:212
namespace f4m_14036d2c0 {
// src: reasoned name

extern unsigned char DAT_145975e70[];

void* BSTSingletonSDMOpStaticBuffer_QBuffer_4()
{
    return DAT_145975e70;
}
}   // namespace f4m_14036d2c0

// @f4 0x14036d2c0
// BGSCombinedCellGeometryDB::CDXInfoKey::QCellMatch   bgscombinedcellgeometrydb.cpp:366
namespace f4m_14036d2d0 {
// Reasoned: whether two 64-bit keys match apart from their low 7 bits.
struct FUN_14036d2d0_Key
{
    uint64_t value;
    bool BGSCombinedCellGeometryDB_CDXInfoKey_QCellMatch(const FUN_14036d2d0_Key* other) const;
};

bool FUN_14036d2d0_Key::BGSCombinedCellGeometryDB_CDXInfoKey_QCellMatch(const FUN_14036d2d0_Key* other) const
{
    return ((other->value ^ value) & ~(uint64_t)0x7F) == 0;
}
}   // namespace f4m_14036d2d0

// @f4 0x14036d2d0
// BGSCombinedCellGeometryDB::CDXInfoKey::QCellXYInterior   bgscombinedcellgeometrydb.cpp:362
namespace f4m_14036d2e0 {
// Reasoned: the first word with its low 7 bits cleared.
struct FUN_14036d2e0_Object
{
    uint64_t BGSCombinedCellGeometryDB_CDXInfoKey_QCellXYInterior() const;

    uint32_t value; // 0x00
};

uint64_t FUN_14036d2e0_Object::BGSCombinedCellGeometryDB_CDXInfoKey_QCellXYInterior() const
{
    return value & 0xFFFFFF80u;
}
}   // namespace f4m_14036d2e0

// @f4 0x14036d2e0
// BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelD   bsresourceentry.h:151
namespace f4m_14036d2f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* BSResource_Entry_QData(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_14036d2f0

// @f4 0x14036d2f0
// BGSCombinedCellGeometryDB::CDXInfoKey::QDir   bgscombinedcellgeometrydb.cpp:399
namespace f4m_14036d300 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t ShiftRightQwordAt8By20(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[1]) >> 0x20;
}
}   // namespace f4m_14036d300

// @f4 0x14036d300
// BSTObjectArena<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs> *,BS   bstobjectarena.h:157
namespace f4m_14036d310 {
class NiAVObject {
public:
    bool BSTObjectArena_QEmpty();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_QEmpty()
{
    return flags == 0;
}
}   // namespace f4m_14036d310

// @f4 0x14036d310
// BSTObjectArena<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeo   bstobjectarena.h:157
namespace f4m_14036d320 {
class NiAVObject {
public:
    bool BSTObjectArena_QEmpty_2();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_QEmpty_2()
{
    return flags == 0;
}
}   // namespace f4m_14036d320

// @f4 0x14036d320
// BSTObjectArena<BSTTuple<BGSCombinedCellGeometryDB::CDXInfoKey,NiPointer<BGSCombinedCellGeometryDB::LoadTask> >,BSTObjectArenaScrapAlloc,32>::QEmpty   bstobjectarena.h:157
namespace f4m_14036d330 {
class NiAVObject {
public:
    bool BSTObjectArena_QEmpty_3();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_QEmpty_3()
{
    return flags == 0;
}
}   // namespace f4m_14036d330

// @f4 0x14036d330
// TESObjectCELL::QExtra   tesobjectcell.h:1503
namespace f4m_14036d340 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

void* TESObjectCELL_QExtra(UnkObject* self) {
    return self->unk48;
}
}   // namespace f4m_14036d340

// @f4 0x14036d340
// BGSCombinedCellGeometryDB::CDXInfoKey::QFile   bgscombinedcellgeometrydb.cpp:397
namespace f4m_14036d350 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14036d350 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int BGSCombinedCellGeometryDB_CDXInfoKey_QFile(Owner_14036d350* p) { return p->value; }
}   // namespace f4m_14036d350

// @f4 0x14036d350
// BSBTreeFile::PageBasics<BGSCombinedCellGeometryDB::CDXInfoKey,4096>::QFlagsAddr   bstbtreefile.h:241
namespace f4m_14036d360 {
struct Obj { char m_pad[1]; };
Obj* BSBTreeFile_PageBasics_QFlagsAddr(Obj* self) { return (Obj*)((char*)self + 0xffc); }
}   // namespace f4m_14036d360

// @f4 0x14036d360
// BSBTreeFile::PageBasics<BGSCombinedCellGeometryDB::CDXInfoKey,4096>::QFlagsAddr   bstbtreefile.h:235
namespace f4m_14036d370 {
struct Obj { char m_pad[1]; };
Obj* BSBTreeFile_PageBasics_QFlagsAddr_2(Obj* self) { return (Obj*)((char*)self + 0xffc); }
}   // namespace f4m_14036d370

// @f4 0x14036d370
// BGSCombinedCellGeometryDB::CDXInfoKey::QFormID   bgscombinedcellgeometrydb.cpp:360
namespace f4m_14036d380 {
// src: REASONED returns the upper 32 bits of the referenced 64-bit value.
uint64_t GetUpperDword(const uint64_t* value) {
    return *value >> 32;
}
}   // namespace f4m_14036d380

// @f4 0x14036d380
// BGSCombinedCellGeometryDB::CDXInfoKey::QHighMatch   bgscombinedcellgeometrydb.cpp:378
namespace f4m_14036d390 {
class NiObject {
public:
    bool BGSCombinedCellGeometryDB_CDXInfoKey_QHighMatch(const NiObject* other);

    void* vtable;
};

bool NiObject::BGSCombinedCellGeometryDB_CDXInfoKey_QHighMatch(const NiObject* other)
{
    return vtable == other->vtable;
}
}   // namespace f4m_14036d390

// @f4 0x14036d390
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> > > >::QInitialized   bstsingleton.h:98
namespace f4m_14036d3a0 {
extern void* DAT_1458e3f80;

bool BSTSingletonSDMBase_QInitialized()
{
    return DAT_1458e3f80 != 0;
}
}   // namespace f4m_14036d3a0

// @f4 0x14036d3a0
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> > > >   bstsingleton.h:98
namespace f4m_14036d3b0 {
extern void* DAT_1458d08a8;

bool BSTSingletonSDMBase_QInitialized_2()
{
    return DAT_1458d08a8 != 0;
}
}   // namespace f4m_14036d3b0

// @f4 0x14036d3b0
// BSTSingletonSDMBase<BSTSDMTraits<BGSCombinedCellGeometryDB::CDX,BSTSingletonSDMOpStaticBuffer<BGSCombinedCellGeometryDB::CDX> > >::QInitialized   bstsingleton.h:98
namespace f4m_14036d3c0 {
extern void *DAT_1458e3f88;

bool BSTSingletonSDMBase_QInitialized_3() { return DAT_1458e3f88 != nullptr; }
}   // namespace f4m_14036d3c0

// @f4 0x14036d3c0
// BSTSingletonSDMBase<BSTSDMTraits<BGSCombinedCellGeometryDB::Unpacker,BSTSingletonSDMOpStaticBuffer<BGSCombinedCellGeometryDB::Unpacker> > >::QInitialized   bstsingleton.h:98
namespace f4m_14036d3d0 {
extern void* DAT_1458e3f90;

bool BSTSingletonSDMBase_QInitialized_4()
{
    return DAT_1458e3f90 != 0;
}
}   // namespace f4m_14036d3d0

// @f4 0x14036d3d0
// BSTSingletonImplicit<BSTextureDB::TextureIDs>::QInstance   bstsingleton.h:412
namespace f4m_14036d3e0 {
namespace BSResource {
class ID {
public:
    ID(const char*) throw();
private:
    uint32_t hashParts[3];
};
}

namespace BSTextureDB {
class TextureIDs {
public:
    BSResource::ID dds, ddx, btx, empty;
};
}

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

extern volatile long DAT_1458e3f40;
extern unsigned DAT_1458e3f78;
extern BSTextureDB::TextureIDs DAT_1458e3f48;
extern const char DAT_142c4bb83[];
extern void QInstance_10_destroy_instance();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern "C" int atexit(void (*)());

template <>
// src: PC_PDB_2019 0x14036d3e0
BSTextureDB::TextureIDs& BSTSingletonImplicit<BSTextureDB::TextureIDs>::QInstance()
{
    long state = DAT_1458e3f40;
    if (state != 2) {
        const long initializing = 1;
        state = _InterlockedCompareExchange(&DAT_1458e3f40, initializing, 0);
        if (state == initializing) {
            unsigned spins = 0;
            do {
                unsigned long delay;
                if (spins < 10000) {
                    ++spins;
                    delay = 0;
                } else {
                    delay = initializing;
                }
                Sleep(delay);
                state = DAT_1458e3f40;
            } while (state == initializing);
        }
    }

    const unsigned flags = DAT_1458e3f78;
    BSTextureDB::TextureIDs& ids = DAT_1458e3f48;
    if ((flags & 1) == 0) {
        DAT_1458e3f78 = flags | 1;
        new (&ids.dds) BSResource::ID(".dds");
        new (&ids.ddx) BSResource::ID(".ddx");
        new (&ids.btx) BSResource::ID(".btx");
        new (&ids.empty) BSResource::ID(DAT_142c4bb83);
        atexit(QInstance_10_destroy_instance);
    }

    if (state == 0) {
        _mm_mfence();
        DAT_1458e3f40 = 2;
    }
    return ids;
}
}   // namespace f4m_14036d3e0

// @f4 0x14036d6d0
// BSBTreeFile::PageBasics<BGSCombinedCellGeometryDB::CDXInfoKey,4096>::QPosForKey   bstbtreefile.h:362
namespace f4m_14036d6e0 {
struct Key
{
    uint64_t high;
    uint64_t low;

    bool operator==(const Key& other) const
    {
        return (high == other.high) & (low == other.low);
    }

    bool operator<(const Key& other) const
    {
        return (high < other.high) | ((high == other.high) & (low < other.low));
    }
};

struct KeyPage
{
    Key keys[255];
    uint32_t parentPage;
    uint32_t previousPage;
    uint32_t nextPage;
    uint32_t count;
};

uint32_t BSBTreeFile_PageBasics_QPosForKey(const KeyPage* page, const Key& key)
{
    uint32_t lower = 0;
    uint32_t upper = page->count;
    if (lower < upper)
    {
        do
        {
            uint32_t middle = (upper + lower) >> 1;
            const Key& entry = page->keys[middle];
            if (key == entry)
                return middle;
            if (key < entry)
                upper = middle;
            else
                lower = middle + 1;
        }
        while (lower < upper);
        return upper;
    }
    return upper;
}
}   // namespace f4m_14036d6e0

// @f4 0x14036dbc0
// BGSCombinedCellGeometryDB::CDX::QueueTextures   bgscombinedcellgeometrydb.cpp:516
namespace f4m_14036dbd0 {
enum IO_TASK_PRIORITY {};
namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
  FileID() : uiFile(0), uiExt(0) {}
  FileID(unsigned, unsigned);
  FileID &operator=(const FileID &rhs) {
    const uint64_t key = rhs.Key();
    uiFile = unsigned(key);
    uiExt = unsigned(key >> 32);
    return *this;
  }
  uint64_t Key() const { return uiFile | (uint64_t(uiExt) << 32); }
};
struct ID : public FileID {
  unsigned uiDir;
  ID() : uiDir(0) {}
  ID(unsigned dir, unsigned file, unsigned ext)
      : FileID(file, ext), uiDir(dir) {}
  ID &operator=(const ID &rhs) {
    uiDir = rhs.uiDir;
    FileID::operator=(rhs);
    return *this;
  }
};

} // namespace BSResource
class QueuedFile {
public:
  virtual ~QueuedFile();
  unsigned char schedulingData[0x28];
  volatile long iRefCount;
  void QueueMe();
};
namespace BSTextureDB {
class QueuedHandles : public QueuedFile {
public:
  unsigned char requestData[0xd0 - 0x38];
  void *operator new(size_t bytes) {
    return MemoryManager::Instance().Allocate(bytes, 0, false);
  }
  QueuedHandles(IO_TASK_PRIORITY, QueuedFile *);
  void AddRequest(const BSResource::ID &, bool, bool, unsigned, bool, bool,
                  bool);
};
} // namespace BSTextureDB
template <class T> class BSTSmartPointer {
public:
  BSTSmartPointer() : m_pObject(0) {}
  ~BSTSmartPointer() {
    if (m_pObject && !_InterlockedDecrement(&m_pObject->iRefCount))
      delete m_pObject;
  }
  BSTSmartPointer &operator=(T *rhs) {
    if (rhs != m_pObject) {
      T *old = m_pObject;
      if (rhs)
        _InterlockedIncrement(&rhs->iRefCount);
      m_pObject = rhs;
      if (old && !_InterlockedDecrement(&old->iRefCount))
        delete old;
    }
    return *this;
  }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};
template <class T> class BSAutoQueuedResourceCollection {
public:
  BSAutoQueuedResourceCollection(QueuedFile *parent, IO_TASK_PRIORITY priority)
      : pParent(parent), ePriority(priority) {}
  virtual ~BSAutoQueuedResourceCollection() {
    if (spCollection.m_pObject)
      spCollection.m_pObject->QueueMe();
  }
  const BSTSmartPointer<T> &operator->() {
    if (!spCollection.m_pObject)
      spCollection = new T(ePriority, pParent);
    return spCollection;
  }
  BSTSmartPointer<T> spCollection;
  QueuedFile *pParent;
  IO_TASK_PRIORITY ePriority;
};
namespace BSTextureDB {
struct TextureIDs {
  BSResource::FileID id;
};
} // namespace BSTextureDB
extern BSTextureDB::TextureIDs &BSTSingletonImplicit_QInstance();
extern unsigned DAT_145efe564, DAT_145efe574, DAT_145e4fcbc, DAT_145c0c3fc,
    DAT_14671ed74;
namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
  uint64_t HighBits, LowBits;
  CDXInfoKey() : HighBits(0), LowBits(0) {}
  CDXInfoKey(const CDXInfoKey &cell, int type)
      : HighBits((cell.HighBits & ~uint64_t(127)) | type), LowBits(0) {}
  static unsigned TypeToExt(unsigned type) {
    unsigned ext = 0;
    switch (type) {
    case 3:
    case 4:
      ext = BSTSingletonImplicit_QInstance().id.uiExt;
      break;
    case 1:
      ext = DAT_145efe564;
      break;
    case 2:
      ext = DAT_145efe574;
      break;
    case 5:
      ext = DAT_145e4fcbc;
      break;
    case 0:
      ext = DAT_145c0c3fc;
      break;
    case 7:
      ext = DAT_14671ed74;
      break;
    }
    return ext;
  }
  void GetResourceID(BSResource::ID &id) {
    unsigned ext = TypeToExt(unsigned(HighBits & 127));
    const uint64_t file = LowBits;
    id = BSResource::ID(unsigned(file >> 32), unsigned(file), ext);
  }
};
} // namespace BGSCombinedCellGeometryDB
namespace BSBTreeFile {
template <class KEY, unsigned PAGE_SIZE> struct PageBasics {
  enum { LEAF = 0x80000000, MAX_KEYS = (PAGE_SIZE - 4) / (sizeof(KEY) + 8) };
  struct InteriorNode {
    KEY Keys[MAX_KEYS];
    unsigned __int64 Children[MAX_KEYS + 1];
    unsigned char pad[PAGE_SIZE - 4 - MAX_KEYS * (sizeof(KEY) + 8) - 8];
    unsigned uiCount;
  };
};

template <class T, class KEY, unsigned PAGE_SIZE>
struct PGFSEDL : PageBasics<KEY, PAGE_SIZE> {
  enum { MAX_ENTRIES = (PAGE_SIZE - 4) / sizeof(T) };

  struct LeafNode {
    T Entries[MAX_ENTRIES];
    unsigned char pad[PAGE_SIZE - 4 - MAX_ENTRIES * sizeof(T)];
    unsigned uiCount;
  };
  static bool Search(const LeafNode *leaf, const KEY &key, unsigned &position) {
    unsigned count = leaf->uiCount & 0x7fffffff;
    unsigned lo = 0, hi = count;
    while (lo < hi) {
      unsigned mid = (lo + hi) >> 1;
      const KEY &entry = leaf->Entries[mid];
      if ((key.HighBits > entry.HighBits) |
          ((key.HighBits == entry.HighBits) & (key.LowBits > entry.LowBits)))
        lo = mid + 1;
      else
        hi = mid;
    }
    position = hi;
    return hi < count && ((leaf->Entries[hi].HighBits == key.HighBits) &
                          (leaf->Entries[hi].LowBits == key.LowBits));
  }
};

template <class PAGER, class IMPL, unsigned MAX_DEPTH>
class BPTree : public IMPL {
public:
  typedef typename IMPL::InteriorNode InteriorNode;
  typedef typename IMPL::LeafNode LeafNode;
  struct PagePtr {
    void *pPage;
    unsigned __int64 uiIndex;
  };
  struct Cursor {
    PagePtr Pages[MAX_DEPTH];
    unsigned Positions[MAX_DEPTH];
    unsigned uiDepth;
  };

  static InteriorNode *AsInterior(void *apPage) {
    InteriorNode *pNode = static_cast<InteriorNode *>(apPage);
    return (pNode->uiCount & IMPL::LEAF) ? 0 : pNode;
  }
  bool CursorGoto(Cursor &cursor,
                  const BGSCombinedCellGeometryDB::CDXInfoKey &key) const {
    bool found = false;
    if (cursor.Pages[0].pPage != pRoot) {
      cursor.Pages[0].pPage = pRoot;
      cursor.Pages[0].uiIndex = uiRootPageIndex;
    }
    unsigned depth = 0;
    do {
      unsigned level = depth++;
      void *page = cursor.Pages[level].pPage;
      InteriorNode *node = AsInterior(page);
      if (node) {
        unsigned begin = 0, end = node->uiCount;
        while (begin < end) {
          unsigned mid = (end + begin) >> 1;
          const BGSCombinedCellGeometryDB::CDXInfoKey &entry = node->Keys[mid];
          bool sameHigh = key.HighBits == entry.HighBits;
          if (sameHigh & (key.LowBits == entry.LowBits)) {
            end = mid;
            break;
          }
          if ((sameHigh & (key.LowBits < entry.LowBits)) |
              (key.HighBits < entry.HighBits))
            end = mid;
          else
            begin = mid + 1;
        }
        cursor.Positions[level] = end;
        if (cursor.Pages[depth].uiIndex != node->Children[end]) {
          cursor.Pages[depth].pPage =
              reinterpret_cast<void *>(node->Children[end]);
          cursor.Pages[depth].uiIndex = node->Children[end];
        }
      } else {
        found = IMPL::Search(static_cast<LeafNode *>(page), key,
                             cursor.Positions[level]);
      }
    } while (depth < uiDepth);
    cursor.uiDepth = depth;
    return found;
  }
  bool CursorNext(Cursor &arCursor,
                  BGSCombinedCellGeometryDB::CDXInfoKey &arEntry) const;

  PAGER *pFPol;
  void *pRoot;
  unsigned __int64 uiRootPageIndex;
  unsigned uiActive;
  unsigned uiDepth;
};

} // namespace BSBTreeFile
namespace BGSCombinedCellGeometryDB {
class CDX {
public:
  class Pager;
  typedef BSBTreeFile::BPTree<
      Pager, BSBTreeFile::PGFSEDL<CDXInfoKey, CDXInfoKey, 4096>, 3>
      Tree;
  unsigned char registryState[0xc];
  unsigned RWLock[2];
  unsigned char Pg;
  Tree Tr;
  void QueueTextures(Tree::Cursor &, const CDXInfoKey &, unsigned,
                     IO_TASK_PRIORITY, QueuedFile *) throw();
};

// src: PC_PDB_2019 0x14036dbd0
void CDX::QueueTextures(Tree::Cursor &aCursor, const CDXInfoKey &aCellKey,
                        unsigned aLoadLevel, IO_TASK_PRIORITY aePriority,
                        QueuedFile *apParent) throw() {
  CDXInfoKey workingKey;
  BSResource::ID workingID;
  BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles> task(apParent,
                                                                  aePriority);
  {
    enum TextureType { FirstTexture = 3, LastTexture = 4 };
    for (TextureType type = FirstTexture; unsigned(type) <= LastTexture;
         type = TextureType(type + 1)) {
      const CDXInfoKey startKey(aCellKey, type);

      bool isSRGB = type == LastTexture;
      Tr.CursorGoto(aCursor, startKey);
      while (Tr.CursorNext(aCursor, workingKey) &&
             workingKey.HighBits == startKey.HighBits) {
        workingKey.GetResourceID(workingID);
        task->AddRequest(workingID, false, false, aLoadLevel, false, isSRGB,
                         true);
      }
    }
  }
}
} // namespace BGSCombinedCellGeometryDB
}   // namespace f4m_14036dbd0

// @f4 0x14036de20
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> > >::QueueToStreamer   bsresourceentrydb.h:549
namespace f4m_14036de30 {
struct RefObj {
    virtual void Destroy(int flag);
    uint8_t pad8[0x28];
    long refs;
};

struct CArgs {
    uint8_t handleInfo[0x10];
    RefObj* obj;
    void* name;
};

struct Entry {
    uint8_t pad0[0xc];
    uint32_t flags;
};

bool BSResource_EntryDBBase_LoadEntryFromQueue(void* db, Entry* apEntry, CArgs* cargs, bool flag);
void DBTraits_ArgsType_ctor_2(void* dst, const void* src);
bool BSResource_EntryDBBase_PopIfSameOrBetter_2(void* db, unsigned int priority, bool flag);
bool BSResource_Streamer_Request(void* streamer, Entry* apEntry, unsigned int priority, const CArgs* cargs);
void* BSFixedString_ctor_4(void* dst, const char* str);
void BSFixedString_ctor_2(void* dst, const void* src);
void BSFixedString_dtor(void* str);

struct EntryDBBase {
    uint8_t pad0[0x100];
    uint8_t EStreamer;

    uint32_t BSResource_EntryDBBase_QueueToStreamer(const char* apNameText, Entry* apEntry, unsigned int aPriority, const void* arUserArgs);
};

uint32_t EntryDBBase::BSResource_EntryDBBase_QueueToStreamer(const char* apNameText, Entry* apEntry, unsigned int aPriority, const void* arUserArgs)
{
    void* tmpName;
    CArgs cargs;
    void* pName = BSFixedString_ctor_4(&tmpName, apNameText);
    DBTraits_ArgsType_ctor_2(&cargs, arUserArgs);
    BSFixedString_ctor_2(&cargs.name, pName);
    BSFixedString_dtor(&tmpName);

    unsigned int popPriority = (aPriority != 0) ? (aPriority - 1) : 0;
    uint32_t result = 6;
    while (!BSResource_Streamer_Request(&EStreamer, apEntry, aPriority, &cargs)) {
        if (!BSResource_EntryDBBase_PopIfSameOrBetter_2(this, popPriority, true)) {
            BSResource_EntryDBBase_LoadEntryFromQueue(this, apEntry, &cargs, false);
            result = ((apEntry->flags & 0x70000000) != 0x30000000);
            break;
        }
    }

    BSFixedString_dtor(&cargs.name);
    RefObj* obj = cargs.obj;
    if (obj) {
        long n = _InterlockedDecrement(&obj->refs);
        if (n == 0) {
            obj->Destroy(1);
        }
    }
    return result;
}
}   // namespace f4m_14036de30

// @f4 0x14036e280
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<NiNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14036e290 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_3(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_3(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14036e290
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14036e390
// BSTScatterTableBase<BSTScatterTableTraits<BSGeometry *,NiPointer<BSFadeNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGeometry *>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14036e3a0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_4(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_2(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_4(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14036e3a0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14036e4c0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> > >::Release   bsresourceentrydb.h:534
namespace f4m_14036e4d0 {
// BSResource::EntryDBBase<BSResource::EntryDBTraits<
//     BGSCombinedCellGeometryDB::DBTraits,
//     BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> > >::Release
// src: PC_PDB_2019 0x14036e4d0
//
// Pushes an entry onto the tail of the release queue: the bucket is chosen by the current
// queue count, so the queue keeps filling in a ring. Each bucket is 24 bytes and the queue
// holds 128 of them, with the live count immediately after the array.

struct Entry;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry *apEntry);
extern "C" void BSResource_EntryQueue_Push(void *apBucket, Entry *apEntry);

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[128];        // +0x0000
    unsigned int m_uiCount;             // +0x0c00
};

struct EntryDBBase
{
    char             m_pad00[0x880];
    EntryBucketQueue ReleaseQueue;      // +0x0880

    void Release(Entry *apEntry);
};

void EntryDBBase::Release(Entry *apEntry)
{
    if (!BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry))
        return;

    EntryBucketQueue &queue = ReleaseQueue;

    unsigned int a[1];
    a[0] = queue.m_uiCount + 127;

    Bucket *bucket = &queue.m_Buckets[a[0] & 127];
    BSResource_EntryQueue_Push(bucket, apEntry);
}
}   // namespace f4m_14036e4d0

// @f4 0x14036e510
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > >::Release   bsresourceentrydb.h:534
namespace f4m_14036e520 {
struct Entry_VisDB; // src: PDB 1.10.155

struct BucketEntry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct ReleaseQueue {
    BucketEntry Buckets[32]; // 32 buckets, 24 bytes each (0x300 total)
    volatile unsigned int uiStep; // src: PDB 1.10.155, offset 0x300 within ReleaseQueue
};

struct EntryDBBase_VisDB { // src: PDB 1.10.155
    char pad_0000[0x2600];
    ReleaseQueue ReleaseQueue;
};

extern "C" {
char BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry_VisDB* apEntry); // src: PDB 1.10.155 (ReleaseEntryAction)
void BSResource_EntryQueue_Push_2(void* pBucket, Entry_VisDB* apEntry); // src: PDB 1.10.155 (EntryQueue::Push)
}

void BSResource_EntryDBBase_Release(EntryDBBase_VisDB* thisPtr, Entry_VisDB* apEntry) // src: PDB 1.10.155 (Release)
{
    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
        ReleaseQueue* pQueue = &thisPtr->ReleaseQueue;
        unsigned int uiIndex = pQueue->uiStep + 31;
        uiIndex &= 31;
        BSResource_EntryQueue_Push_2(&pQueue->Buckets[uiIndex], apEntry);
    }
}
}   // namespace f4m_14036e520

// @f4 0x14036e5a0
// BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CA   bsresourceentrydb.h:315
namespace f4m_14036e5b0 {
// addr: 0x14036e5b0
// src: reasoned

struct Entry_14036e5b0 {
    uint8_t pad[0x30];
};

struct EntryQueue_14036e5b0 {
    uint8_t pad[0x18];
};

struct DB_14036e5b0 {
    uint8_t pad0[0x980];
    EntryQueue_14036e5b0 queues[128];
    uint32_t counter;
};

extern DB_14036e5b0* DAT_1458e3f80;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry_14036e5b0* pEntry);
void BSResource_EntryQueue_Push(EntryQueue_14036e5b0* queue, Entry_14036e5b0* pEntry);

void BSResource_RHandleType_Release(Entry_14036e5b0* pEntry)
{
    if (pEntry) {
        DB_14036e5b0* db = DAT_1458e3f80;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry)) {
            uint32_t idx = db->counter + 0x7f;
            idx = ((idx & 0x7f) ? idx : idx) & 0x7f;
            BSResource_EntryQueue_Push(&db->queues[idx], pEntry);
        }
    }
}
}   // namespace f4m_14036e5b0

// @f4 0x14036e600
// BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTr   bsresourceentrydb.h:315
namespace f4m_14036e610 {
struct EntryNode_14036e610 {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode_14036e610* apEntry);
extern "C" void BSResource_EntryQueue_Push_2(void* apQueue, EntryNode_14036e610* apEntry);

struct QueueSlot_14036e610 {
    EntryNode_14036e610* pHead;
    EntryNode_14036e610** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_14036e610* apEntry) {
        BSResource_EntryQueue_Push_2(this, apEntry);
    }
};

struct BucketQueue_14036e610 {
    QueueSlot_14036e610 Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_14036e610* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_14036e610 {
    uint64_t aHeader[1248];
    BucketQueue_14036e610 ReleaseQueue;
};

extern "C" EntryDBMgr_14036e610* DAT_145975e20;

// src: PC_PDB_2019 0x14036e610
void ReleaseHandle_14036e610(EntryNode_14036e610* apEntry) {
    if (apEntry) {
        EntryDBMgr_14036e610* db = DAT_145975e20;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            db->ReleaseQueue.Push(apEntry);
        }
    }
}
}   // namespace f4m_14036e610

// @f4 0x14036e830
// BGSCombinedCellGeometryDB::Unpacker::ReleaseUpdate   bgscombinedcellgeometrydb.cpp:1979
namespace f4m_14036e840 {
typedef struct _CRITICAL_SECTION_X { void* opaque[5]; } CRITICAL_SECTION_X;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_X*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_X*);
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void*);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void*);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void*, long, long*);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void*, unsigned long, int);

struct CritSecGuard_14036e840
{
    CRITICAL_SECTION_X* cs;
    CritSecGuard_14036e840(CRITICAL_SECTION_X* c) : cs(c) { EnterCriticalSection(cs); }
    ~CritSecGuard_14036e840() { if (cs) LeaveCriticalSection(cs); }
};

struct Pool_14036e840
{
    unsigned char pad0[0x60580];
    void* hSemaphore;
    unsigned char pad1[0x60590 - 0x60588];
    void* hResetEvent;
    void* hEvent;
    CRITICAL_SECTION_X lock;
    void* pad2;
    volatile long count;
    unsigned char flag;

};

void BGSCombinedCellGeometryDB_Unpacker_ReleaseUpdate(Pool_14036e840* self)
{
    if (_InterlockedDecrement(&self->count) == 0)
    {
        CritSecGuard_14036e840 guard(&self->lock);
        ResetEvent(self->hResetEvent);
        self->flag = 0;
        SetEvent(self->hEvent);
        ReleaseSemaphore(self->hSemaphore, 1, 0);
    }
    else
    {
        WaitForSingleObjectEx(self->hEvent, 0xFFFFFFFF, 0);
    }
}
}   // namespace f4m_14036e840

// @f4 0x14036e8c0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::Entr   bstintrusiverbtree.h:204
namespace f4m_14036e8d0 {
struct TaggedRBNode_14036e8d0 {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode_14036e8d0* left;
    TaggedRBNode_14036e8d0* right;
    TaggedRBNode_14036e8d0** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode_14036e8d0* GetParent() const {
        return reinterpret_cast<TaggedRBNode_14036e8d0*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_14036e8d0* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove(TaggedRBNode_14036e8d0** rootPtr, TaggedRBNode_14036e8d0*& x, TaggedRBNode_14036e8d0*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_2(TaggedRBNode_14036e8d0** rootPtr, TaggedRBNode_14036e8d0*& x, TaggedRBNode_14036e8d0*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_14036e8d0(TaggedRBNode_14036e8d0* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_14036e8d0** rootPtr = node->rootPtr;
    TaggedRBNode_14036e8d0* x;
    TaggedRBNode_14036e8d0* xParent;
    TaggedRBNode_14036e8d0* y = node;
    TaggedRBNode_14036e8d0* cx;
    TaggedRBNode_14036e8d0* cp;

    TaggedRBNode_14036e8d0* left = node->left;
    TaggedRBNode_14036e8d0* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode_14036e8d0* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove(rootPtr, x, xParent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_2(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace f4m_14036e8d0

// @f4 0x14036ea60
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryD   bsresourceentrycache.h:725
namespace f4m_14036ea70 {
// addr: 0x14036ea70
// src: PC_PDB_2019 0x14036ea70
// src: public symbol name, PC_PDB_2019 0x14036ea70

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct ID_14036ea70;
struct Entry_14036ea70;

extern Entry_14036ea70 DAT_1436d4354;

// BSSafeSleep
struct SafeSleep_14036ea70
{
    SafeSleep_14036ea70() : uiCount(0) {}

    void Wait()
    {
        if (uiCount < 10000)
        {
            ++uiCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }

    uint32_t uiCount;
};

// BSTAtomicValue
template <class T>
struct AtomicValue_14036ea70
{
    T CompareExchange(T aOld, T aNew) { return _InterlockedCompareExchange((long*)&value, (long)aNew, (long)aOld); }
    T Exchange(T aNew) { return _InterlockedExchange((long*)&value, (long)aNew); }

    T value;
};

// BSResource::REntryCache
class REntryCache_14036ea70
{
public:
    void BSResource_REntryCache_Remove(Entry_14036ea70* apEntry);

private:
    void BSResource_REntryCache_RemoveTombstones_2();
    Entry_14036ea70** BSResource_REntryCache_Search_2(const ID_14036ea70& aId, const Entry_14036ea70* const apTombstone) const;

    AtomicValue_14036ea70<volatile uint32_t> Lock;     // 0x00
    Entry_14036ea70** pTable;       // 0x08
    uint32_t TableSize;             // 0x10
    uint32_t TombstoneCount;        // 0x14
    uint32_t Active;                // 0x18
    uint32_t MaxActive;             // 0x1c
    uint32_t Misses;                // 0x20
};

void REntryCache_14036ea70::BSResource_REntryCache_Remove(Entry_14036ea70* apEntryArg)
{
    Entry_14036ea70* apEntry = apEntryArg;
    SafeSleep_14036ea70 sleeper;
    while (Lock.CompareExchange(0, 0x80000000) != 0)
        sleeper.Wait();
    _mm_mfence();

    Entry_14036ea70** ppSlot = BSResource_REntryCache_Search_2(*(const ID_14036ea70*)apEntry, &DAT_1436d4354);
    if (ppSlot && apEntry == *ppSlot)
    {
        *ppSlot = &DAT_1436d4354;
        ++TombstoneCount;
        --Active;
        if (TableSize > 32 && TombstoneCount > TableSize / 2)
            BSResource_REntryCache_RemoveTombstones_2();
    }

    _mm_mfence();
    Lock.Exchange(0);
}
}   // namespace f4m_14036ea70

// @f4 0x14036eb30
// BSTObjectArena<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs> *,BS   bstobjectarena.h:105
namespace f4m_14036eb40 {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(List* list, Entry* entry);

void BSTObjectArena_RemoveHeadPage_2(List* list, bool removeNow)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (removeNow)
    {
        BSTObjectArenaScrapAlloc_Deallocate(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace f4m_14036eb40

// @f4 0x14036ebb0
// BSTObjectArena<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeo   bstobjectarena.h:105
namespace f4m_14036ebc0 {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(List* list, Entry* entry);

void BSTObjectArena_RemoveHeadPage_3(List* list, bool removeNow)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (removeNow)
    {
        BSTObjectArenaScrapAlloc_Deallocate(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace f4m_14036ebc0

// @f4 0x14036ec30
// BSTObjectArena<BSTTuple<BGSCombinedCellGeometryDB::CDXInfoKey,NiPointer<BGSCombinedCellGeometryDB::LoadTask> >,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_14036ec40 {
struct Node
{
    uint8_t unknown000[0x300];
    Node* unknown300;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage(Object* object, bool removeNow)
{
    Node* node = object->head;
    Node* next = node->unknown300;
    if (node == object->tail)
    {
        object->headLink = &object->head;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (removeNow)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->head = next;
    }
    else
    {
        node->unknown300 = object->unknown020;
        Node* previousHead = object->head;
        object->head = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_14036ec40

// @f4 0x14036ecb0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTr   bsresourceentrycache.h:881
namespace f4m_14036ecc0 {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor(void* q);
extern "C" uint8_t DAT_1436d4358;

struct _14036ecc0_Entry {
    uint32_t hash;
};

struct _14036ecc0_Table {
    uint64_t f00;
    _14036ecc0_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _14036ecc0_Page {
    _14036ecc0_Entry* items[128];
    _14036ecc0_Page* next;
};

struct _14036ecc0_Iter {
    _14036ecc0_Entry** cur;
    _14036ecc0_Page* page;

    _14036ecc0_Iter(_14036ecc0_Entry** c, _14036ecc0_Page* p) : cur(c), page(p) {}
    bool operator!=(const _14036ecc0_Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->items + 128) {
            page = page->next;
            if (page) {
                cur = page->items;
            }
        }
    }
};

struct _14036ecc0_Alloc {
    uint64_t unk00;
    _14036ecc0_Alloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct _14036ecc0_ChunkQueue {
    _14036ecc0_Alloc alloc;
    _14036ecc0_Page* head;
    _14036ecc0_Page** tailNext;
    _14036ecc0_Page* tail;
    _14036ecc0_Page* freeList;
    _14036ecc0_Entry** tailEnd;
    _14036ecc0_Entry** headPtr;
    uint32_t count;

    _14036ecc0_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_14036ecc0_ChunkQueue() {
        BSTObjectArena_dtor(this);
    }

    _14036ecc0_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _14036ecc0_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_14036ecc0_Page*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(_14036ecc0_Page));
            }
            if (page) {
                page->next = NULL;
                *tailNext = page;
                tailNext = &page->next;
                tail = page;
            } else {
                tail = NULL;
            }
            if (!headPtr) {
                headPtr = (_14036ecc0_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _14036ecc0_Entry** EndPtr() const {
        _14036ecc0_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _14036ecc0_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _14036ecc0_Iter(EndPtr(), NULL)
            : _14036ecc0_Iter(head ? headPtr : NULL, head);
    }

    _14036ecc0_Iter End() const {
        return _14036ecc0_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void _14036ecc0_Table::RehashClearTombstones() {
    if (count != 0) {
        _14036ecc0_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _14036ecc0_Entry* const* slot = &buckets[i];
            _14036ecc0_Entry* e = *slot;
            if (e && e != (_14036ecc0_Entry*)&DAT_1436d4358) {
                _14036ecc0_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _14036ecc0_Iter it = queue.Begin();
        _14036ecc0_Iter end = queue.End();
        while (it != end) {
            _14036ecc0_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _14036ecc0_Entry** b = buckets;
            uint32_t idx = e->hash & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;
    }
}
}   // namespace f4m_14036ecc0

// @f4 0x14036ef20
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryD   bsresourceentrycache.h:881
namespace f4m_14036ef30 {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor_2(void* q);
extern "C" uint8_t DAT_1436d4354;

struct _14036ef30_Entry {
    uint32_t hash;
};

struct BSTScatterTable_14036ef30 {
    uint64_t f00;
    _14036ef30_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _14036ef30_Page {
    _14036ef30_Entry* items[128];
    _14036ef30_Page* next;
};

struct _14036ef30_Iter {
    _14036ef30_Entry** cur;
    _14036ef30_Page* page;

    _14036ef30_Iter(_14036ef30_Entry** c, _14036ef30_Page* p) : cur(c), page(p) {}
    bool operator!=(const _14036ef30_Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->items + 128) {
            page = page->next;
            if (page) {
                cur = page->items;
            }
        }
    }
};

struct _14036ef30_Alloc {
    uint64_t unk00;
    _14036ef30_Alloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct _14036ef30_ChunkQueue {
    _14036ef30_Alloc alloc;
    _14036ef30_Page* head;
    _14036ef30_Page** tailNext;
    _14036ef30_Page* tail;
    _14036ef30_Page* freeList;
    _14036ef30_Entry** tailEnd;
    _14036ef30_Entry** headPtr;
    uint32_t count;

    _14036ef30_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_14036ef30_ChunkQueue() {
        BSTObjectArena_dtor_2(this);
    }

    _14036ef30_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _14036ef30_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_14036ef30_Page*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(_14036ef30_Page));
            }
            if (page) {
                page->next = NULL;
                *tailNext = page;
                tailNext = &page->next;
                tail = page;
            } else {
                tail = NULL;
            }
            if (!headPtr) {
                headPtr = (_14036ef30_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _14036ef30_Entry** EndPtr() const {
        _14036ef30_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _14036ef30_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _14036ef30_Iter(EndPtr(), NULL)
            : _14036ef30_Iter(head ? headPtr : NULL, head);
    }

    _14036ef30_Iter End() const {
        return _14036ef30_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable_14036ef30::RehashClearTombstones() {
    if (count != 0) {
        _14036ef30_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _14036ef30_Entry* const* slot = &buckets[i];
            _14036ef30_Entry* e = *slot;
            if (e && e != (_14036ef30_Entry*)&DAT_1436d4354) {
                _14036ef30_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _14036ef30_Iter it = queue.Begin();
        _14036ef30_Iter end = queue.End();
        while (it != end) {
            _14036ef30_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _14036ef30_Entry** b = buckets;
            uint32_t idx = e->hash & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;
    }
}
}   // namespace f4m_14036ef30

// @f4 0x14036f1b0
// BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>::ReplicateIfAvailab   bsresourceentry.h:207
namespace f4m_14036f1c0 {
class NiTexture_14036f1c0;

template <class T>
struct BSTAtomicValue_14036f1c0
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

struct EntryTexture_14036f1c0
{
    enum
    {
        STATE_MASK = 0x70000000
    };

    EntryTexture_14036f1c0* BSResource_Entry_ReplicateIfAvailable();

    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue_14036f1c0<volatile long> uiCtrl;
};

// src: PC_PDB_2019 0x14036f1c0
EntryTexture_14036f1c0* EntryTexture_14036f1c0::BSResource_Entry_ReplicateIfAvailable()
{
    EntryTexture_14036f1c0* pResult = 0;
    unsigned int uiOld = uiCtrl.value;
    unsigned int uiState = uiOld & STATE_MASK;
    while (!pResult && !((uiState + 0xD0000000u) & 0xEFFFFFFFu))
    {
        unsigned int uiPrev = uiCtrl.CompareExchange(uiOld, uiOld + 1);
        if (uiPrev == uiOld)
            pResult = this;
        uiOld = uiPrev;
        uiState = uiOld & STATE_MASK;
    }
    return pResult;
}
}   // namespace f4m_14036f1c0

// @f4 0x14036f200
// BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>::ReplicateIfAvailab   bsresourceentry.h:223
namespace f4m_14036f210 {
namespace BGSCombinedCellGeometryDB {
    class Data;
    struct DBTraits;
}

namespace BSResource {

    inline unsigned int CompareExchange_14036f210(volatile long& arDest, volatile unsigned int auiNew, volatile unsigned int auiOld)
    {
        return _InterlockedCompareExchange(&arDest, auiNew, auiOld);
    }

    template <class T_DBTraits>
    class EntryDB;

    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits {
        struct CArgs;
    };

    template <class T, class T_CArgs>
    class Entry {
     public:
        enum {
            STATE_MASK = 0x70000000
        };

        Entry* ReplicateIfAvailableOrBusy();

        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
        volatile long uiCtrl;
    };

}  // namespace BSResource

// src: PC_PDB_2019 0x14036f210
template <>
BSResource::Entry<BGSCombinedCellGeometryDB::Data*,
                  BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,
                                            BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>*
BSResource::Entry<BGSCombinedCellGeometryDB::Data*,
                  BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,
                                            BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>::
    ReplicateIfAvailableOrBusy()
{
    Entry* pResult = 0;
    unsigned int uiCtrl = this->uiCtrl;
    unsigned int uiState = uiCtrl & STATE_MASK;
    while (uiState == 0x10000000 || uiState == 0x20000000 || uiState == 0x30000000 || uiState == 0x40000000) {
        unsigned int uiPrev = CompareExchange_14036f210(this->uiCtrl, uiCtrl + 1, uiCtrl);
        if (uiPrev == uiCtrl)
            pResult = this;
        uiCtrl = uiPrev;
        uiState = uiCtrl & STATE_MASK;
        if (pResult)
            break;
    }
    return pResult;
}
}   // namespace f4m_14036f210

// @f4 0x14036f250
// BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>::Request   bsresourceentrydb.h:1429
namespace f4m_14036f260 {
struct Inner_14036f260 { char data[8]; };

int BSResource_EntryDBBase_Request(Inner_14036f260* self, void* unused, void* a, void* b, bool flag, int count, void* extra);
extern void (*DAT_1436d8c38)();

struct Owner_14036f260
{
    char pad[0x100];
    Inner_14036f260 inner;

    int BSResource_EntryDB_Request(void* a, void* b, bool flag, int count, void* extra);
};

int Owner_14036f260::BSResource_EntryDB_Request(void* a, void* b, bool flag, int count, void* extra)
{
    int result = BSResource_EntryDBBase_Request(&inner, 0, a, b, flag, count, extra);
    if (result == 6)
        DAT_1436d8c38();
    return result;
}
}   // namespace f4m_14036f260

// @f4 0x14036f2a0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> > >::Request   bsresourceentrydb.h:877
namespace f4m_14036f2b0 {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* BSResource_REntryCache_Acquire_3(void* table, void* key, void* callback);
void* BSResource_REntryCache_Acquire_4(void* table, void* key, void*** ref);
void BSResource_RHandleType_op_assign_2(void* slot, int value);
void* BSResource_REntryCache_AcquireIfExist_2(void* table, void* key);
int BSResource_EntryDBBase_RequestEntry(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void BSResource_SDirectory2_GetReader(void** handle);
void SDirectory2_HandlePolicy_ReleaseReader(void* handle);
bool BSResource_SDirectory2_Exists(void* handle, void* key);
void BSResource_REntryCache_NoOpFunctor_2();

// Finds or creates an entry for a key, then hands it on.
int BSResource_EntryDBBase_Request(Container* container, void* arg, void* key, void** slot, bool flag, int number, void* extra)
{
    void* item;
    if (flag) {
        item = BSResource_REntryCache_Acquire_3(container->sub_80, key, &BSResource_REntryCache_NoOpFunctor_2);
    } else {
        item = BSResource_REntryCache_AcquireIfExist_2(container->sub_80, key);
        if (!item) {
            void* handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle, key)) {
                void** handleRef = &handle;
                item = BSResource_REntryCache_Acquire_4(container->sub_80, key, &handleRef);
            }
            SDirectory2_HandlePolicy_ReleaseReader(handle);
        }
    }
    if (!item)
        return 1;
    if (*slot == item)
        BSResource_RHandleType_op_assign_2(slot, 0);
    return BSResource_EntryDBBase_RequestEntry(container, arg, item, slot, number, extra);
}
}   // namespace f4m_14036f2b0

// @f4 0x14036f3a0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> > >::Request   bsresourceentrydb.h:1001
namespace f4m_14036f3b0 {
void BSResource_EntryDBBase_Request(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned int, unsigned __int64);

void BSResource_EntryDBBase_Request_2(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	BSResource_EntryDBBase_Request(auiArg0, 0, auiArg1, auiArg2, (unsigned char)auiArg3, (unsigned int)auiArg4, auiArg5);
}
}   // namespace f4m_14036f3b0

// @f4 0x14036f3d0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResour   bsresourcestreamer.h:460
namespace f4m_14036f3e0 {
extern "C" void DBTraits_ArgsType_ctor_2(void* dst, const void* src);
extern "C" void BSFixedString_ctor_2(void* dst, const void* src);

namespace sr_14036f3e0 {

struct StreamVtbl {
    uint64_t f00[3];
    uint64_t (*GetHash)(void* self);
};
struct Stream {
    StreamVtbl* vtbl;
};
struct Entry {
    uint64_t f00[2];
    Stream* f10;
};
struct Req {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    Entry* f38;
};
struct NameArg { uint64_t f00[3]; uint64_t f18; };
struct Slot {
    uint64_t f00[3];
    uint64_t f18;
    Slot(const NameArg& n) { DBTraits_ArgsType_ctor_2(this, &n); BSFixedString_ctor_2(&f18, &n.f18); }
};

} // namespace sr_14036f3e0

extern "C" sr_14036f3e0::Req* BSTLocklessQueue_PtrMultiProdCons_Next_3(void* pool);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_2(void* q, sr_14036f3e0::Req* req);

namespace sr_14036f3e0 {

struct Streamer {
    uint64_t fHead[8192];
    Req reqs[4096];
    uint64_t fSched[8256];
    uint64_t fAlloc[8256];
    Slot slots[4096];
    uint64_t fSeqGap[16];
    volatile long seqCounter;

    Req* AllocReq() { return BSTLocklessQueue_PtrMultiProdCons_Next_3(fAlloc); }
    void Schedule(Req* r) { BSTLocklessQueue_PtrMultiProdCons_Add_2(fSched, r); }
};

} // namespace sr_14036f3e0

extern "C" bool BSResource_Streamer_Request(sr_14036f3e0::Streamer* self, sr_14036f3e0::Entry* entry, uint32_t priority, const sr_14036f3e0::NameArg* name) {
    using namespace sr_14036f3e0;
    Req* req = self->AllocReq();
    if (!req) {
        return false;
    }
    uint32_t idx = static_cast<uint32_t>(req - self->reqs);
    Slot* slot = &self->slots[idx];
    if (slot) {
        ::new (slot) Slot(*name);
    }
    uint32_t seq = static_cast<uint32_t>(_InterlockedIncrement(&self->seqCounter));
    uint64_t hash = entry->f10 ? entry->f10->vtbl->GetHash(entry->f10) : 0;
    req->f38 = entry;
    req->f30 = 0;
    req->f00 = (static_cast<uint64_t>(priority) << 32) | (hash >> 32);
    req->f08 = (hash << 32) | seq;
    self->Schedule(req);
    return true;
}
}   // namespace f4m_14036f3e0

// @f4 0x14036f4d0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> > >::RequestEntry   bsresourceentrydb.h:696
namespace f4m_14036f4e0 {
int BSResource_EntryDBBaseUtil_RequestEntryAction(void* object, uint64_t key, int* status, int value);
void BSResource_RHandleType_op_assign_2(void* other, uint64_t key);
int BSResource_EntryDBBase_QueueToStreamer(void* object, void* first, uint64_t key, int value, void* extra);

// Generic: forwards to a helper, then takes the second helper's result when the status is 1.
int BSResource_EntryDBBase_RequestEntry(void* object, void* first, uint64_t key, void* other, int value, void* extra) {
    int status = 0;
    int result = BSResource_EntryDBBaseUtil_RequestEntryAction(object, key, &status, value);
    BSResource_RHandleType_op_assign_2(other, key);
    if (status == 1) {
        return BSResource_EntryDBBase_QueueToStreamer(object, first, key, value, extra);
    }
    return result;
}
}   // namespace f4m_14036f4e0

// @f4 0x14036f560
// BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>::RequestUserCreate   bsresourceentrydb.h:1483
namespace f4m_14036f570 {
// BSResource_EntryDB_RequestUserCreate: finds the object for a key in the owner's table (BSResource_REntryCache_Acquire with the matcher BSResource_REntryCache_NoOpFunctor) and
// hands it to the given holder (BSResource_RHandleType_op_assign); when the holder already holds that object it is cleared first. Returns
// BSResource_EntryDBBaseUtil_RequestUserCreateAction's answer for the object, or 8 when there is none. The owner, its table, the holder and the object are
// private stand-ins in own words.

struct FoundObject;
struct ObjectTable;

typedef void (*Matcher)(void* item);

void BSResource_REntryCache_NoOpFunctor(void* item);   // the matcher
FoundObject* BSResource_REntryCache_Acquire(ObjectTable* table, void* key, Matcher matcher);
uint32_t BSResource_EntryDBBaseUtil_RequestUserCreateAction(FoundObject* object);

struct ObjectHolder
{
    void BSResource_RHandleType_op_assign(FoundObject* object);   // holds the object

    FoundObject* object;
};

struct ObjectTable
{
    uint8_t unknown000[0x8];
};

struct TableOwner
{
    uint32_t BSResource_EntryDB_RequestUserCreate(void* key, ObjectHolder& holder);

    uint8_t unknown000[0x180];
    ObjectTable table;
};

uint32_t TableOwner::BSResource_EntryDB_RequestUserCreate(void* key, ObjectHolder& holder)
{
    uint32_t result = 8;
    FoundObject* found = BSResource_REntryCache_Acquire(&table, key, BSResource_REntryCache_NoOpFunctor);
    if (found)
    {
        if (holder.object == found)
            holder.BSResource_RHandleType_op_assign(0);
        result = BSResource_EntryDBBaseUtil_RequestUserCreateAction(found);
    }
    holder.BSResource_RHandleType_op_assign(found);
    return result;
}
}   // namespace f4m_14036f570

// @f4 0x14036f5d0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeomet   bsresourcestreamer.h:478
namespace f4m_14036f5e0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace CombinedCellGeometryStreaming {

enum { RequestCapacity = 2, TableCapacity = 2 * RequestCapacity };

struct ResourceEntry {
    unsigned file, extension, directory;
    volatile unsigned control;
    bool queued() const {
        unsigned state = control & 0x70000000;
        return state != 0x30000000 && state != 0x40000000 && state != 0x50000000;
    }
};

struct StreamRequest {
    uint64_t keyHigh, keyLow;
    unsigned priority() const { return unsigned(keyHigh >> 32); }
    void setPriority(unsigned value) {
        keyHigh = (keyHigh & 0xffffffffULL) | (uint64_t(value) << 32);
    }

    StreamRequest *left, *right, **root;
    uintptr_t parentAndBlack;
    StreamRequest** slot;
    ResourceEntry* entry;

    StreamRequest* parent() const {
        return reinterpret_cast<StreamRequest*>(parentAndBlack & ~uintptr_t(1));
    }
    StreamRequest* successor() {
        StreamRequest* child = this;
        StreamRequest* result = 0;
        if (right) {
            result = right;
            while (result->left) {
                result = result->left;
            }
        } else {
            for (StreamRequest* up = parent(); up && !result;) {
                if (up->left == child) {
                    result = up;
                } else {
                    child = up;
                    up = up->parent();
                }
            }
        }
        return result;
    }
    bool active() const { return entry && entry->queued(); }
};

struct RequestList {
    StreamRequest* head;
    RequestList() : head(0) {}
    void push(StreamRequest* r) {
        StreamRequest* previous = head;
        head = r;
        r->right = previous;
    }
};

struct SpinWait {
    unsigned count;
    SpinWait() : count(0) {}
    void wait() {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    long value;
    void acquire() {
        SpinWait spin;
        while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
            spin.wait();
        }
        _mm_mfence();
    }
    void release() {
        _mm_mfence();
        _InterlockedExchange(&value, 0);
    }
};

struct QueueGuard {
    BSNonReentrantSpinLock* lock;
    QueueGuard(BSNonReentrantSpinLock& mutex) : lock(&mutex) { lock->acquire(); }
    void release() {
        if (lock) {
            lock->release();
        }
    }
};

struct IncomingQueue {
    StreamRequest* entries[TableCapacity];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;
};

struct StreamRequestKey {
    const StreamRequest* req;
    StreamRequestKey(const StreamRequest* p) : req(p) {}
    bool operator<(const StreamRequestKey& other) const {
        return (req->keyHigh < other.req->keyHigh) |
               ((req->keyHigh == other.req->keyHigh) & (req->keyLow < other.req->keyLow));
    }
};
struct Streamer;
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue;
extern StreamRequest* BSTIntrusiveRBTree_Search(StreamRequest*, const StreamRequestKey&);
extern void BSTIntrusiveRBTree_Remove(StreamRequest*);
extern void BSTIntrusiveRBTree_Insert(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_2(IncomingQueue*);
extern void BSResource_Streamer_ReleaseRequestList(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* slots[TableCapacity];
    __declspec(align(128)) StreamRequest requestPool[RequestCapacity];
    IncomingQueue incoming, freeRequests;
    unsigned char arguments[RequestCapacity][16];
    __declspec(align(128)) BSNonReentrantSpinLock lock;
    __declspec(align(64)) StreamRequest searchRequest;
    unsigned idGen;
    StreamRequest *root, *first, *removed;
    unsigned count;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        BSTIntrusiveRBTree_Insert(&root, item, &result);
    }
    void retire(StreamRequest* item, RequestList& discard) {
        StreamRequest* const& tombstone = removed;
        StreamRequest** slot = item->slot;
        *slot = tombstone;
        StreamRequest* previous = discard.head;
        item->slot = 0;
        --count;
        discard.head = item;
        item->right = previous;
    }
    unsigned findFreeSlot(unsigned probe) const {
        unsigned slot = TableCapacity;
        unsigned remaining = TableCapacity;
        while (slot == TableCapacity) {
            if (!remaining) {
                break;
            }
            if (!slots[probe] || slots[probe] == removed) {
                slot = probe;
            }
            --remaining;
            probe = (5 * probe + 1) & (TableCapacity - 1);
        }
        return slot;
    }
    void indexRequest(StreamRequest* item) {
        unsigned slot =
            findFreeSlot((reinterpret_cast<uintptr_t>(item->entry) >> 4) & (TableCapacity - 1));
        item->slot = &slots[slot];
        *item->slot = item;
        ++count;
    }
};

// src: RTTI and modding community. The BGSCombinedCellGeometryDB entry database forwards its load-priority
// merge to this streamer.
void BSResource_Streamer_Reschedule(Streamer* queue, unsigned fromPriority, unsigned toPriority) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(toPriority + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = BSTIntrusiveRBTree_Search(queue->root, &queue->searchRequest);
        while (item && item->priority() <= fromPriority) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            BSTIntrusiveRBTree_Remove(item);
            if (item->active()) {
                item->setPriority(toPriority);
                item->right = pending;
                pending = item;
            } else {
                queue->retire(item, discard);
            }
            item = next;
        }
        StreamRequest* node = pending;
        while (node) {
            StreamRequest* next = node->right;
            queue->insert(node);
            node = next;
        }
        while (StreamRequest* entry = BSTLocklessQueue_PtrMultiProdCons_Next_2(&queue->incoming)) {
            _mm_mfence();
            if (entry->active()) {
                unsigned priority = entry->priority();
                if (priority > toPriority && priority <= fromPriority) {
                    entry->setPriority(toPriority);
                }
                queue->insert(entry);
                queue->indexRequest(entry);
            } else {
                discard.push(entry);
            }
        }
        guard.release();
    }
    BSResource_Streamer_ReleaseRequestList(queue, &discard.head);
}

} // namespace CombinedCellGeometryStreaming
}   // namespace f4m_14036f5e0

// @f4 0x14036f9b0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResour   bsresourcestreamer.h:478
namespace f4m_14036f9c0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace BGSCombinedCellGeometryDB { namespace ModelDB { struct DBTraits { struct StorageType; }; } }
namespace BSResource {
template<class Traits> class EntryDB;
template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };
template<class Payload, class Args> class Entry;
template<class T, class DB> class RHandleType;
template<class Handle, unsigned Capacity> class Streamer;
typedef EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> ModelDBType;
typedef EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, ModelDBType>::CArgs ModelArgs;
typedef RHandleType<Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, ModelArgs>, ModelDBType> ModelHandle;
typedef Streamer<ModelHandle, 4096> ModelStreamer;


enum { RequestCapacity = 4096, TableCapacity = 2 * RequestCapacity };

struct ResourceEntry {
    unsigned file, extension, directory;
    volatile unsigned control;
    bool queued() const {
        unsigned state = control & 0x70000000;
        return state != 0x30000000 && state != 0x40000000 && state != 0x50000000;
    }
};

struct StreamRequest {
    uint64_t keyHigh, keyLow;
    unsigned priority() const { return unsigned(keyHigh >> 32); }
    void setPriority(unsigned value) {
        keyHigh = (keyHigh & 0xffffffffULL) | (uint64_t(value) << 32);
    }

    StreamRequest *left, *right, **root;
    uintptr_t parentAndBlack;
    StreamRequest** slot;
    ResourceEntry* entry;

    StreamRequest* parent() const {
        return reinterpret_cast<StreamRequest*>(parentAndBlack & ~uintptr_t(1));
    }
    StreamRequest* successor() {
        StreamRequest* child = this;
        StreamRequest* result = 0;
        if (right) {
            result = right;
            while (result->left) {
                result = result->left;
            }
        } else {
            for (StreamRequest* up = parent(); up && !result;) {
                if (up->left == child) {
                    result = up;
                } else {
                    child = up;
                    up = up->parent();
                }
            }
        }
        return result;
    }
    bool active() const { return entry && entry->queued(); }
};

struct RequestList {
    StreamRequest* head;
    RequestList() : head(0) {}
    void push(StreamRequest* r) {
        StreamRequest* previous = head;
        head = r;
        r->right = previous;
    }
};

struct SpinWait {
    unsigned count;
    SpinWait() : count(0) {}
    void wait() {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    long value;
    void acquire() {
        SpinWait spin;
        while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
            spin.wait();
        }
        _mm_mfence();
    }
    void release() {
        _mm_mfence();
        _InterlockedExchange(&value, 0);
    }
};

struct QueueGuard {
    BSNonReentrantSpinLock* lock;
    QueueGuard(BSNonReentrantSpinLock& mutex) : lock(&mutex) { lock->acquire(); }
    void release() {
        if (lock) {
            lock->release();
        }
    }
};

struct IncomingQueue {
    StreamRequest* entries[TableCapacity];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;
};

struct StreamRequestKey {
    const StreamRequest* req;
    StreamRequestKey(const StreamRequest* p) : req(p) {}
    bool operator<(const StreamRequestKey& other) const {
        return (req->keyHigh < other.req->keyHigh) |
               ((req->keyHigh == other.req->keyHigh) & (req->keyLow < other.req->keyLow));
    }
};

extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_2;
extern StreamRequest* BSTIntrusiveRBTree_Search_2(StreamRequest*, const StreamRequestKey&);
extern void BSTIntrusiveRBTree_Remove_2(StreamRequest*);
extern void BSTIntrusiveRBTree_Insert_2(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_3(IncomingQueue*);
extern void BSResource_Streamer_ReleaseRequestList_2(ModelStreamer*, StreamRequest**);

template<> class Streamer<ModelHandle, 4096> {
public:
    void Reschedule(unsigned aOld, unsigned aNew);
    StreamRequest* pTableA[TableCapacity];
    struct {
        StreamRequest requestPool[RequestCapacity];
        IncomingQueue incoming, freeRequests;
    } Queue;
    unsigned char CArgsA[RequestCapacity][32];
    BSNonReentrantSpinLock SchedProtect;
    __declspec(align(64)) StreamRequest RescheduleSearchRequest;
    unsigned IDGen;
    StreamRequest *pRoot, *pLowest, *pTombstone;
    unsigned TableActive;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_2);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(pLowest)) {
            pLowest = item;
        }
        StreamRequest* result;
        BSTIntrusiveRBTree_Insert_2(&pRoot, item, &result);
    }
    void retire(StreamRequest* item, RequestList& pdead) {
        StreamRequest* const& tombstone = pTombstone;
        StreamRequest** slot = item->slot;
        *slot = tombstone;
        StreamRequest* previous = pdead.head;
        item->slot = 0;
        --TableActive;
        pdead.head = item;
        item->right = previous;
    }
    unsigned findFreeSlot(unsigned probe) const {
        unsigned slot = TableCapacity;
        unsigned remaining = TableCapacity;
        while (slot == TableCapacity) {
            if (!remaining) {
                break;
            }
            if (!pTableA[probe] || pTableA[probe] == pTombstone) {
                slot = probe;
            }
            --remaining;
            probe = (5 * probe + 1) & (TableCapacity - 1);
        }
        return slot;
    }
    void indexRequest(StreamRequest* item) {
        unsigned slot =
            findFreeSlot((reinterpret_cast<uintptr_t>(item->entry) >> 4) & (TableCapacity - 1));
        item->slot = &pTableA[slot];
        *item->slot = item;
        ++TableActive;
    }
};

// src: PC_PDB_2019 0x14036f9c0
void ModelStreamer::Reschedule(unsigned aOld, unsigned aNew) {
    RequestList pdead;
    {
        QueueGuard guard(SchedProtect);
        RescheduleSearchRequest.setPriority(aNew + 1);
        StreamRequest* pending = 0;
        StreamRequestKey keyAtNewPriority(&RescheduleSearchRequest);
        StreamRequest* item = BSTIntrusiveRBTree_Search_2(pRoot, keyAtNewPriority);
        while (item && item->priority() <= aOld) {
            StreamRequest* next = item->successor();
            if (item == pLowest) {
                pLowest = next;
            }
            BSTIntrusiveRBTree_Remove_2(item);
            if (item->active()) {
                item->setPriority(aNew);
                item->right = pending;
                pending = item;
            } else {
                retire(item, pdead);
            }
            item = next;
        }
        StreamRequest* node = pending;
        while (node) {
            StreamRequest* next = node->right;
            insert(node);
            node = next;
        }
        while (StreamRequest* entry = BSTLocklessQueue_PtrMultiProdCons_Next_3(&Queue.incoming)) {
            _mm_mfence();
            if (entry->active()) {
                unsigned priority = entry->priority();
                if (priority > aNew && priority <= aOld) {
                    entry->setPriority(aNew);
                }
                insert(entry);
                indexRequest(entry);
            } else {
                pdead.push(entry);
            }
        }
        guard.release();
    }
    BSResource_Streamer_ReleaseRequestList_2(this, &pdead.head);
}

} // namespace BSResource
}   // namespace f4m_14036f9c0

// @f4 0x14036fda0
// BSTObjectArena<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs> *,BS   bstobjectarena.h:72
namespace f4m_14036fdb0 {
// One 0x408-byte pool block: 0x400 bytes of payload followed by the next link.  src: reasoned name
struct Chunk {
    char payload[0x400];
    Chunk* next;  // 0x400
};

// A bump allocator over a chain of pool blocks.  src: reasoned name
struct ChunkPool {
    void* allocator;    // 0x00
    char pad08[8];
    Chunk** tail;       // 0x10
    Chunk* block;       // 0x18
    Chunk* freeBlocks;  // 0x20
    char* bump;         // 0x28
    Chunk* first;       // 0x30
    uint32_t count;     // 0x38
};

extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* owner, uint32_t size);

// Returns the next 8-byte slot, adding a pool block when the current one is exhausted.  src: reasoned name
void* ChunkPool_Allocate(ChunkPool* self)
{
    if (self->block == NULL || self->bump == (char*)self->block + 0x400) {
        Chunk* chunk = self->freeBlocks;
        if (chunk != NULL)
            self->freeBlocks = chunk->next;
        else
            chunk = (Chunk*)BSTObjectArenaScrapAlloc_Allocate(self, 0x408);

        if (chunk != NULL) {
            chunk->next = NULL;
            *self->tail = chunk;
            self->tail = &chunk->next;
        }
        self->block = chunk;
        self->bump = (char*)chunk;
        if (self->first == NULL)
            self->first = chunk;
    }

    void** slot = (void**)self->bump;
    ++self->count;
    self->bump = (char*)(slot + 1);
    return slot;
}
}   // namespace f4m_14036fdb0

// @f4 0x14036fe30
// BSTObjectArena<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeo   bstobjectarena.h:72
namespace f4m_14036fe40 {
struct SlotBlock {
    void* slots[128];
    SlotBlock* next;
};

struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* BSTObjectArenaScrapAlloc_Allocate(SlotQueue* queue, unsigned long long size);

void** BSTObjectArena_Reserve_3(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(BSTObjectArenaScrapAlloc_Allocate(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_14036fe40

// @f4 0x14036fec0
// BSTObjectArena<BSTTuple<BGSCombinedCellGeometryDB::CDXInfoKey,NiPointer<BGSCombinedCellGeometryDB::LoadTask> >,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_14036fed0 {
struct BlockAllocator;
typedef std::aligned_storage<24, 8>::type PoolSlot;

struct PoolBlock
{
    static const size_t slotCapacity = 32;
    PoolSlot slots[slotCapacity];
    PoolBlock* next;
};

struct SlotPool
{
    BlockAllocator* allocator;
    PoolBlock* firstBlock;
    PoolBlock** appendLink;
    PoolBlock* currentBlock;
    PoolBlock* freeBlocks;
    PoolSlot* nextSlot;
    PoolSlot* firstSlot;
    uint32_t slotCount;
};

PoolBlock* BSTObjectArenaScrapAlloc_Allocate(SlotPool* pool, uint32_t size);

PoolSlot* BSTObjectArena_Reserve(SlotPool* pool)
{
    if (!pool->currentBlock || pool->nextSlot == pool->currentBlock->slots + PoolBlock::slotCapacity)
    {
        PoolBlock* block = pool->freeBlocks;
        if (block)
        {
            pool->freeBlocks = block->next;
        }
        else
        {
            block = BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }

        if (block)
        {
            block->next = 0;
            *pool->appendLink = block;
            pool->appendLink = &block->next;
        }

        pool->currentBlock = block;
        pool->nextSlot = block ? block->slots : 0;
        if (!pool->firstSlot)
            pool->firstSlot = pool->nextSlot;
    }

    PoolSlot* slot = pool->nextSlot;
    ++pool->slotCount;
    pool->nextSlot = reinterpret_cast<PoolSlot*>(reinterpret_cast<uintptr_t>(slot) + sizeof(PoolSlot));
    return slot;
}
}   // namespace f4m_14036fed0

// @f4 0x14036ff90
// BGSCombinedCellGeometryDB::PreloadTask::Run   bgscombinedcellgeometrydb.cpp:1657
namespace f4m_14036ffa0 {
// src: PC_PDB_2019 0x14036ffa0

extern "C" void BGSCombinedCellGeometryDB_CDX_BatchRequest(void* cdx, const void* key, uint32_t priority, void* task);
extern "C" void QueuedFile_QueueMe(void* file);
extern "C" void* DAT_1458e3f88;

struct CDXInfoKey {
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

struct QueuedFile {
    void** vtable;
    char pad[0x28];
    std::atomic<long> refCount;
};

bool BGSCombinedCellGeometryDB_PreloadTask_Run(char* self)
{
    CDXInfoKey key = {};
    char* q = self + 0x80;

    while (true)
    {
        void** vt = *(void***)q;
        bool more = ((bool(*)(void*, CDXInfoKey*))vt[4])(q, &key);
        if (!more) break;

        BGSCombinedCellGeometryDB_CDX_BatchRequest(DAT_1458e3f88, &key, *(uint8_t*)((char*)key.c + 0xf), (void*)key.c);
        QueuedFile_QueueMe((void*)key.c);
    }

    QueuedFile* file = (QueuedFile*)key.c;
    if (file == nullptr) return false;

    long prev = file->refCount.fetch_sub(1) - 1;
    if (prev == 0)
    {
        void** vt = file->vtable;
        ((void(*)(QueuedFile*, int))vt[0])(file, 1);
    }
    return false;
}
}   // namespace f4m_14036ffa0

// @f4 0x140370020
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeomet   bsresourcestreamer.h:325
namespace f4m_140370030 {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

struct StreamRequest_1400f31f0
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
};

// request used as the key when a null request is compared
extern StreamRequest_1400f31f0 BSResource_StreamerTraits_MaxKeyValue;

// key wrapper built from a request pointer
struct StreamRequestKey_1400f31f0
{
    StreamRequest_1400f31f0* pReq;

    StreamRequestKey_1400f31f0(StreamRequest_1400f31f0* apReq) : pReq(apReq) {}

    bool operator<(const StreamRequestKey_1400f31f0& arRHS) const
    {
        return ((pReq->uiKeyLow < arRHS.pReq->uiKeyLow) & (pReq->uiKeyHigh == arRHS.pReq->uiKeyHigh)) | (pReq->uiKeyHigh < arRHS.pReq->uiKeyHigh);
    }
};

// BSTIntrusiveRBTree::Insert
void BSTIntrusiveRBTree_Insert(StreamRequest_1400f31f0*& aprRoot, StreamRequest_1400f31f0* apNode, StreamRequest_1400f31f0*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer_1400f31f0
{
    uint8_t pad00000[0x708];
    StreamRequest_1400f31f0* pRoot;
    StreamRequest_1400f31f0* pFirst;

    static const StreamRequestKey_1400f31f0& GetKey(StreamRequest_1400f31f0* apReq)
    {
        const StreamRequestKey_1400f31f0& kKey = apReq ? StreamRequestKey_1400f31f0(apReq) : StreamRequestKey_1400f31f0(&BSResource_StreamerTraits_MaxKeyValue);
        const StreamRequestKey_1400f31f0* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void BSResource_Streamer_ScheduleRequest(StreamRequest_1400f31f0* apReq);
};

void Streamer_1400f31f0::BSResource_Streamer_ScheduleRequest(StreamRequest_1400f31f0* apReq)
{
    StreamRequest_1400f31f0* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    BSTIntrusiveRBTree_Insert(pRoot, apReq, pcurr);
}
}   // namespace f4m_140370030

// @f4 0x1403700b0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeomet   bsresourcestreamer.h:311
namespace f4m_1403700c0 {
struct TreeNode_1403700c0 {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode_1403700c0* next;
};

struct NodePtr_1403700c0 {
    TreeNode_1403700c0* p;
    NodePtr_1403700c0(TreeNode_1403700c0* x) : p(x) {}
    NodePtr_1403700c0(const NodePtr_1403700c0& o) : p(o.p) {}
};

extern TreeNode_1403700c0 BSResource_StreamerTraits_MaxKeyValue;
extern "C" void BSTIntrusiveRBTree_Insert(void* tree, TreeNode_1403700c0* node, TreeNode_1403700c0** outInserted);

struct Owner_1403700c0 {
    uint8_t headerBlock[0x708];
    void* treeRoot;
    TreeNode_1403700c0* minNode;
};

static inline bool KeyLess_1403700c0(const TreeNode_1403700c0* a, const TreeNode_1403700c0* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x708)
void SpliceListToTree_1403700c0(Owner_1403700c0* owner, TreeNode_1403700c0** listHead) {
    TreeNode_1403700c0* node = *listHead;
    while (node != 0) {
        TreeNode_1403700c0* next = node->next;
        NodePtr_1403700c0 curMin = owner->minNode ? NodePtr_1403700c0(owner->minNode) : NodePtr_1403700c0(&BSResource_StreamerTraits_MaxKeyValue);
        if (KeyLess_1403700c0(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode_1403700c0* inserted;
        BSTIntrusiveRBTree_Insert(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace f4m_1403700c0

// @f4 0x140370170
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResour   bsresourcestreamer.h:311
namespace f4m_140370180 {
struct TreeNode_140370180 {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode_140370180* next;
};

struct NodePtr_140370180 {
    TreeNode_140370180* p;
    NodePtr_140370180(TreeNode_140370180* x) : p(x) {}
    NodePtr_140370180(const NodePtr_140370180& o) : p(o.p) {}
};

extern TreeNode_140370180 BSResource_StreamerTraits_MaxKeyValue_2;
extern "C" void BSTIntrusiveRBTree_Insert_2(void* tree, TreeNode_140370180* node, TreeNode_140370180** outInserted);

struct Owner_140370180 {
    uint8_t headerBlock[0x90488];
    void* treeRoot;
    TreeNode_140370180* minNode;
};

static inline bool KeyLess_140370180(const TreeNode_140370180* a, const TreeNode_140370180* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x90488)
void SpliceListToTree_140370180(Owner_140370180* owner, TreeNode_140370180** listHead) {
    TreeNode_140370180* node = *listHead;
    while (node != 0) {
        TreeNode_140370180* next = node->next;
        NodePtr_140370180 curMin = owner->minNode ? NodePtr_140370180(owner->minNode) : NodePtr_140370180(&BSResource_StreamerTraits_MaxKeyValue_2);
        if (KeyLess_140370180(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode_140370180* inserted;
        BSTIntrusiveRBTree_Insert_2(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace f4m_140370180

// @f4 0x140370230
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::Entr   bstintrusiverbtree.h:349
namespace f4m_140370240 {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey BSResource_StreamerTraits_MaxKeyValue;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* BSTIntrusiveRBTree_Search(TreeNode* node, const TreeKey* const& keyRef)
{
    TreeNode* result = 0;
    KeyRef best(&BSResource_StreamerTraits_MaxKeyValue);
    while (node) {
        const TreeKey& key = *keyRef;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = node ? KeyRef(&node->key) : KeyRef(&BSResource_StreamerTraits_MaxKeyValue);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = node;
            best = ref;
        }
        if (key < *ref.key)
            node = node->left;
        else if (key > *ref.key)
            node = node->right;
    }
    return result;
}
}   // namespace f4m_140370240

// @f4 0x140370360
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::M   bstintrusiverbtree.h:349
namespace f4m_140370370 {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey BSResource_StreamerTraits_MaxKeyValue_2;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* BSTIntrusiveRBTree_Search_2(TreeNode* node, const TreeKey* const& keyRef)
{
    TreeNode* result = 0;
    KeyRef best(&BSResource_StreamerTraits_MaxKeyValue_2);
    while (node) {
        const TreeKey& key = *keyRef;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = node ? KeyRef(&node->key) : KeyRef(&BSResource_StreamerTraits_MaxKeyValue_2);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = node;
            best = ref;
        }
        if (key < *ref.key)
            node = node->left;
        else if (key > *ref.key)
            node = node->right;
    }
    return result;
}
}   // namespace f4m_140370370

// @f4 0x140370490
// BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey,BGSCombinedCellGeometryDB::CDXInfoKey,4096>::Search   bstbtreefile.h:1770
namespace f4m_1403704a0 {
struct SortKey
{
    uint64_t primary;
    uint64_t secondary;

    bool GreaterThan(const SortKey& other) const
    {
        const bool greaterSecondary = secondary > other.secondary;
        const bool equalPrimary = primary == other.primary;
        const bool greaterPrimary = primary > other.primary;
        return (greaterSecondary & equalPrimary) | greaterPrimary;
    }

    bool Equals(const SortKey& other) const
    {
        const bool equalSecondary = secondary == other.secondary;
        const bool equalPrimary = primary == other.primary;
        return equalSecondary & equalPrimary;
    }
};

struct SortedKeyTable
{
    SortKey entries[255];
    uint32_t parentPage;
    uint32_t previousPage;
    uint32_t nextPage;
    uint32_t countAndFlags;

    uint32_t LowerBound(const SortKey& key, uint32_t count) const;
    bool BSBTreeFile_PGFSEDL_Search(const SortKey& key, uint32_t& position) const;
};

inline uint32_t SortedKeyTable::LowerBound(const SortKey& key, uint32_t count) const
{
    uint32_t lower = 0;
    uint32_t upper = count;
    if (lower < upper)
    {
        do
        {
            const uint32_t middle = (lower + upper) / 2;
            if (!key.GreaterThan(entries[middle]))
                upper = middle;
            else
                lower = middle + 1;
        } while (lower < upper);
    }

    return upper;
}

bool SortedKeyTable::BSBTreeFile_PGFSEDL_Search(const SortKey& key, uint32_t& position) const
{
    const uint32_t count = countAndFlags & 0x7fffffffu;
    const uint32_t upper = LowerBound(key, count);
    position = upper;
    if (upper < count && entries[upper].Equals(key))
        return true;
    return false;
}
}   // namespace f4m_1403704a0

// @f4 0x140370550
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTr   bsresourceentrycache.h:814
namespace f4m_140370560 {
namespace BGSCombinedCellGeometryDB
{
    struct Data;
    struct DBTraits;
}

namespace BSResource
{
    // A lookup key: two words compared as one 64-bit value plus a third word compared on its own.
    struct ID
    {
        uint32_t id;
        uint32_t group;
        uint32_t variant;

        uint64_t GroupAndId() const
        {
            return (static_cast<uint64_t>(group) << 32) | id;
        }

        bool operator==(const ID& other) const
        {
            return (GroupAndId() == other.GroupAndId()) & (variant == other.variant);
        }
    };

    struct DAP;

    template <class TDB>
    struct EntryDB;

    template <class TTraits, class TDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class TData, class TArgs>
    struct Entry : public ID
    {
    };

    template <class TData, class TArgs, class TPolicy, int N>
    struct EntryCacheTraits
    {
    };

    template <class TTraits>
    struct REntryCache;

    typedef EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::DBTraits> > CellGeometryDBTraits;
    typedef Entry<BGSCombinedCellGeometryDB::Data*, CellGeometryDBTraits::CArgs> CellGeometryEntry;

    // An open-addressed table of entries: the bucket array, its power-of-two capacity and an entry count.
    // An empty bucket holds null; a removed entry is left behind as the tombstone the caller passes in.
    template <>
    struct REntryCache<EntryCacheTraits<BGSCombinedCellGeometryDB::Data*, CellGeometryDBTraits::CArgs, DAP, 64> >
    {
        uint64_t entryCount;
        CellGeometryEntry** buckets;
        uint32_t capacity;

    private:
        CellGeometryEntry** Search(const ID& arID, CellGeometryEntry* const apTombstone) const;
    };
}

typedef BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::Data*, BSResource::CellGeometryDBTraits::CArgs, BSResource::DAP, 64> > CellGeometryCache;

// src: PC_PDB_2019 0x140370560
// Probes the table for the ID and returns the bucket that holds it, or, when there is none, the bucket where the
// key should be inserted: the first empty or tombstone bucket met on the way. The probe sequence advances as
// index * 5 + 1 masked to the capacity, and at most capacity buckets are visited.
BSResource::CellGeometryEntry** CellGeometryCache::Search(const BSResource::ID& arID, BSResource::CellGeometryEntry* const apTombstone) const
{
    uint32_t remaining = capacity;
    const uint32_t hash = arID.id;
    const uint32_t mask = remaining - 1;
    BSResource::CellGeometryEntry** result = 0;
    uint32_t index = hash & mask;
    do
    {
        BSResource::CellGeometryEntry* entry = buckets[index];
        if (!entry)
        {
            if (!result)
                result = &buckets[index];
            remaining = 1;
        }
        else if (entry == apTombstone)
        {
            if (!result)
                result = &buckets[index];
            index = (index * 5 + 1) & mask;
        }
        else if (*entry == arID)
        {
            result = &buckets[index];
            remaining = 1;
        }
        else
        {
            index = (index * 5 + 1) & mask;
        }
    } while (--remaining);
    return result;
}
}   // namespace f4m_140370560

// @f4 0x140370610
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryD   bsresourceentrycache.h:814
namespace f4m_140370620 {
struct HashKey_140370620
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey_140370620** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey_140370620* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey_140370620** BSResource_REntryCache_Search_2(HashTable* table, const HashKey_140370620* key, HashKey_140370620* removed)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey_140370620** result = 0;
    unsigned int index = key->low & mask;
    do {
        HashKey_140370620** slot = &table->entries[index];
        HashKey_140370620* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            probes = 1;
        } else if (entry == removed) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(key);
            bool sameExtra = entry->extra == key->extra;
            if (sameId & sameExtra) {
                result = slot;
                probes = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--probes != 0);
    return result;
}
}   // namespace f4m_140370620

// @f4 0x140370720
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,NiPointer<NiNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:370
namespace f4m_140370730 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140370730

// @f4 0x140370870
// BSTScatterTableKernel<BSTScatterTableTraits<BSGeometry *,NiPointer<BSFadeNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGeometry *>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:370
namespace f4m_140370880 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_4(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_140370880

// @f4 0x140370a00
// BSTBTreePolicy<TESBoundObject *,TESBoundObject *,BSTScrapSet<TESBoundObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtIfNotPresentImpl   bstbtree.h:291
namespace f4m_140370a10 {
struct TreeNode_140370a10 {
    uint64_t keys[6];
    TreeNode_140370a10* children[7];
    uint32_t keyCount;
};

struct TreeSplit_140370a10 {
    uint64_t key;
    TreeNode_140370a10* right;
    TreeSplit_140370a10() : right(0) {}
};

struct TreePosition_140370a10 {
    uint8_t* slot;
    uint32_t added;
    TreePosition_140370a10(uint8_t* where) : slot(where), added(1) {}
};

struct Tree_140370a10;
void* BSTObjectArenaScrapAlloc_Allocate(Tree_140370a10* tree, uint32_t blockSize);
bool BSTBTreePolicy_InsertEntry(Tree_140370a10* tree, TreeNode_140370a10* node, uint32_t& splitNeeded,
                   TreeSplit_140370a10& split, const uint64_t& key, const uint64_t& value,
                   TreePosition_140370a10& position, bool replace);

struct Tree_140370a10 {
    uint64_t unk00;
    uint32_t count;
    uint32_t capacity;
    TreeNode_140370a10* root;
    TreeNode_140370a10* freeList;

    TreeNode_140370a10* AllocNode() {
        TreeNode_140370a10* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode_140370a10*)BSTObjectArenaScrapAlloc_Allocate(this, 0x80);
            capacity += 6;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtIfNotPresentImpl_2(Tree_140370a10* tree, const uint64_t& key, const uint64_t& value) {
    if (tree->root == 0) {
        TreeNode_140370a10* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode_140370a10* oldRoot = tree->root;
    TreeSplit_140370a10 split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition_140370a10 position(&found);
    bool inserted = BSTBTreePolicy_InsertEntry(tree, oldRoot, splitNeeded, split, key, value, position, true);
    if (splitNeeded) {
        TreeNode_140370a10* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace f4m_140370a10

// @f4 0x140370b20
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,NiPointer<NiNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntr   bstscattertable.h:1077
namespace f4m_140370b30 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140370b30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140370b30* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_140370b30* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_3(HashMap_140370b30* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_140370b30

// @f4 0x140370bb0
// BSTScatterTableBase<BSTScatterTableTraits<BSGeometry *,NiPointer<BSFadeNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSGeometry *>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:1077
namespace f4m_140370bc0 {
struct HashMap_140370bc0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_140370bc0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_140370bc0* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_140370bc0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_140370bc0

// @f4 0x140370f20
// BSTBTreePolicy<TESBoundObject *,TESBoundObject *,BSTScrapSet<TESBoundObject *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ShiftRight   bstbtree.h:883
namespace f4m_140370f30 {
struct Entry;
struct EntryMetadata;

struct EntrySlots
{
    Entry* entries[7];
    EntryMetadata* metadata[7];
};

void BSTBTreePolicy_ShiftRight(EntrySlots* slots, uint32_t first, uint32_t end)
{
    const uint32_t count = end - first;
    if (count)
    {
        const size_t bytes = static_cast<size_t>(count) * sizeof(slots->entries[0]);
        Entry** entries = slots->entries + first;
        memmove_s(entries + 1, bytes, entries, bytes);
        const size_t firstSlot = first;
        memmove_s(&slots->metadata[firstSlot + 1], bytes, &slots->metadata[firstSlot], bytes);
    }
}
}   // namespace f4m_140370f30

// @f4 0x140370fc0
// BSBTreeFile::PageBasics<BGSCombinedCellGeometryDB::CDXInfoKey,4096>::ShiftRight   bstbtreefile.h:269
namespace f4m_140370fd0 {
namespace BGSCombinedCellGeometryDB {
struct CDXInfoKey {
    uint8_t data[16];
};
}

namespace BSBTreeFile {

template <class Key, unsigned int Capacity>
struct PageBasics {
    struct InteriorNode {
        BGSCombinedCellGeometryDB::CDXInfoKey KeyA[170];
        uint8_t pad0AA0[8];
        uint64_t uiPageIndexA[171];
    };

    static void ShiftRight(InteriorNode* apNode, unsigned int auiStart, unsigned int auiEnd);
};

template <class Key, unsigned int Capacity>
// src: PC_PDB_2019 0x140370fd0
void PageBasics<Key, Capacity>::ShiftRight(InteriorNode* apNode, unsigned int auiStart, unsigned int auiEnd)
{
    unsigned int count = auiEnd - auiStart;
    if (count) {
        unsigned int keyBytes = count << 4;
        unsigned int indexBytes = count << 3;
        memmove_s(apNode->KeyA + auiStart + 1, keyBytes, apNode->KeyA + auiStart, keyBytes);
        memmove_s(apNode->uiPageIndexA + auiStart + 1, indexBytes, apNode->uiPageIndexA + auiStart, indexBytes);
    }
}

template struct PageBasics<BGSCombinedCellGeometryDB::CDXInfoKey, 4096>;

}
}   // namespace f4m_140370fd0

// @f4 0x140371060
// BGSCombinedCellGeometryDB::Unpacker::Thread::Start   bgscombinedcellgeometrydb.cpp:1822
namespace f4m_140371070 {
struct Object;

struct Object
{
	char pad00[0x50];
	unsigned __int64 u50;
};

extern char DAT_142c82820[];
void BSThread_Initialize(Object*, unsigned int, void*);
void BSThread_SetThreadPriority(Object*, unsigned int);

void Unpacker_Thread_Start(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u50 = auiArg1;
	BSThread_Initialize(apThis, 0x10000, DAT_142c82820);
	BSThread_SetThreadPriority(apThis, 0);
}
}   // namespace f4m_140371070

// @f4 0x140371090
// BGSCombinedCellGeometryDB::LoadTask::StoreClone   bgscombinedcellgeometrydb.cpp:1091
namespace f4m_1403710a0 {
// src: PC_PDB_2019 0x1403710a0 (BGSCombinedCellGeometryDB::LoadTask::StoreClone,
// Shared/TESForms/World/BGSCombinedCellGeometryDB.cpp): under the clone-map lock, maps a geometry to its clone,
// growing the table until the insert succeeds.

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 (BSNonReentrantSpinLock: one lock word; spins with Sleep(0), then Sleep(1) after 10000 tries)
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        unsigned int uiSpinCount = 0;
        while (_InterlockedCompareExchange(&iLock, 1, 0) != 0)
        {
            if (uiSpinCount < 10000)
            {
                ++uiSpinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&iLock, 0);
    }

    volatile long iLock;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed) throw();
}

class BSGeometry;
class BSFadeNode;

// src: PC_PDB_2019 (NiPointer<T>, reduced)
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

struct BSTScatterTableDefaultKVStorage;

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    static unsigned int GetHash(const Key& aKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)aKey, 0);
        return uiHash;
    }
};

template <class Key, class T, class Storage>
struct BSTScatterTableEntry;

template <class Entry>
struct BSTScatterTableHeapAllocator;

// src: PC_PDB_2019 (BSTScatterTableTraits)
template <class Key, class T, class Storage, class HashPolicy, class Allocator, unsigned int Shift>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef T mapped_type;
    typedef HashPolicy hash_policy;
    typedef BSTScatterTableEntry<Key, T, Storage> entry_type;
};

template <class Traits>
class BSTScatterTableKernel;

namespace BGSCombinedCellGeometryDB
{
    class LoadTask;
}

// src: PC_PDB_2019 (BSTScatterTableBase, reduced)
template <class Traits>
class BSTScatterTableBase
{
    friend class BSTScatterTableKernel<Traits>;

    friend class BGSCombinedCellGeometryDB::LoadTask;

public:
    char unk00[0x20];
    typename Traits::entry_type* pTable;   // 20

private:
    void Rehash() throw();
};

// src: PC_PDB_2019 (BSTScatterTableKernel, reduced)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;

    struct NoOpPreviousValueFunctor
    {
    };

    template <class Functor>
    bool SetAt(typename Traits::entry_type* apTable, unsigned int auiHash, const key_type& aKey,
               const mapped_type& aValue, Functor& aFunctor) throw();

};

typedef BSTScatterTableKernel<BSTScatterTableTraits<BSGeometry*, NiPointer<BSFadeNode>, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSGeometry*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSGeometry*, NiPointer<BSFadeNode>, BSTScatterTableDefaultKVStorage> >,
    8> > CloneTable;

// src: PC_PDB_2019 (BSTHashMap<BSGeometry*, NiPointer<BSFadeNode>, BSTDefaultScatterTable>, reduced)
struct CloneHashMap
{
    unsigned __int64 uiHeader;  // 00
    CloneTable kTable;          // 08
};

namespace BGSCombinedCellGeometryDB
{
    // src: PC_PDB_2019 (BGSCombinedCellGeometryDB::LoadTask, reduced)
    class LoadTask
    {
    public:
        void StoreClone(BSGeometry* apGeom, const NiPointer<BSFadeNode>& arspClone);

        char unk00[0xd0];
        CloneHashMap CloneMap;                  // d0
        char unk100[0x128 - 0x100];
        BSNonReentrantSpinLock CloneMapLock;    // 128
    };

    void LoadTask::StoreClone(BSGeometry* apGeom, const NiPointer<BSFadeNode>& arspClone)
    {
        BSNonReentrantSpinLock* pLock = &CloneMapLock;
        pLock->Lock();
        CloneTable& table = CloneMap.kTable;
        unsigned int uiHash = BSTScatterTableDefaultHashPolicy<BSGeometry*>::GetHash(apGeom);
        CloneTable::NoOpPreviousValueFunctor functor;
        while (!table.SetAt(table.pTable, uiHash, apGeom, arspClone, functor))
            table.Rehash();
        if (pLock)
            pLock->Unlock();
    }
}
}   // namespace f4m_1403710a0

// @f4 0x140371330
// BSSemaphore::Test   bssemaphore.h:66
namespace f4m_140371340 {
extern "C" {
    typedef uint32_t (__stdcall *PFN_WaitForSingleObject)(void* hHandle, uint32_t dwMilliseconds);
    extern PFN_WaitForSingleObject imp_WaitForSingleObject;
}

bool BSSemaphore_Test(void* param_rcx)
{
    void* handle = *reinterpret_cast<void**>(param_rcx);
    uint32_t result = imp_WaitForSingleObject(handle, 0);

    return (result == 0x102);
}
}   // namespace f4m_140371340

// @f4 0x140371350
// BSSemaphoreBase::Test   bssemaphore_win32.inl:61
namespace f4m_140371360 {
extern "C" {
    typedef uint32_t (__stdcall *PFN_WaitForSingleObject)(void* hHandle, uint32_t dwMilliseconds);
    extern PFN_WaitForSingleObject imp_WaitForSingleObject;
}

bool BSSemaphoreBase_Test(void* param_rcx)
{
    void* handle = *reinterpret_cast<void**>(param_rcx);
    uint32_t result = imp_WaitForSingleObject(handle, 0);

    return (result == 0x102);
}
}   // namespace f4m_140371360

// @f4 0x1403715f0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTr   bsresourceentrycache.h:156
namespace f4m_140371600 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

// One value the acquisition protocol stages in the home area before the
// compare-exchange.  src: reasoned name
struct SpinWaitValue {
    volatile long value;
};

// The spin lock this acquisition routine belongs to.  src: reasoned name
// (BSSpinLock's fields are not declared in the shared header for a member
// function, so the lock word is modelled here)
struct SpinLockState {
    volatile long owner;

    bool TryLock(uint32_t* spins);
};

// Tries to take the lock by swapping 1 for the busy bit, and backs off with a
// yielding or sleeping wait when the lock is already held.  src: reasoned name
bool SpinLockState::TryLock(uint32_t* spins)
{
    SpinWaitValue desired;
    SpinWaitValue expected;
    desired.value = 0x80000000;
    expected.value = 1;

    bool ok = _InterlockedCompareExchange(&owner, desired.value, expected.value) == 1;
    if (!ok) {
        _InterlockedDecrement(&owner);
        if (*spins < 10000) {
            *spins += 1;
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace f4m_140371600

// @f4 0x140371690
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryD   bsresourceentrycache.h:156
namespace f4m_1403716a0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal_1403716a0 {
    volatile long raw;
};

bool BSResource_REntryCache_TryAcquireWriteOrResetCtrl(LockVal_1403716a0* lockVal, uint32_t* spinCount) {
    LockVal_1403716a0 desired;
    desired.raw = static_cast<long>(0x80000000u);
    LockVal_1403716a0 expected;
    expected.raw = 1;
    bool ok = (_InterlockedCompareExchange(&lockVal->raw, desired.raw, expected.raw) == 1);
    if (!ok) {
        _InterlockedDecrement(&lockVal->raw);
        if (*spinCount < 10000) {
            ++(*spinCount);
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace f4m_1403716a0

// @f4 0x140371730
// BGSCombinedCellGeometryDB::LoadTask::TryFinish   bgscombinedcellgeometrydb.cpp:1242
namespace f4m_140371740 {
class TESObjectCELL
{
public:
    void AttachCombinedObjectArt();
};

class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIgnoreBuffered);
};

// The TES singleton.
extern TES* tes_f;
// Switch for the combined-geometry path; a task has nothing left to do while it is off.
extern bool DAT_1436e9c00;

namespace BSResource
{
    // What a resource handle points at. The top bits of the control word hold the load state.
    struct EntryBase
    {
        enum
        {
            STATE_MASK    = 0x70000000,
            STATE_NONE    = 0x00000000,
            STATE_DROPPED = 0x50000000
        };

        unsigned int QState() const { return uiCtrl & STATE_MASK; }

        unsigned char pad_00[0xc];
        // Q14: the control word is an atomic value in the engine, read through a volatile.
        volatile unsigned int uiCtrl;   // 0x0c
    };

    struct EntryDBBaseUtil
    {
        enum RequestAction
        {
            REQUEST_ACTION_0 = 0,
            REQUEST_ACTION_CREATE = 1
        };

        static RequestAction DemandUserCreateAction(EntryBase* apEntry);
        static void PostDemandEntryAction(EntryBase* apEntry);
    };

    template <class T, class TArgs>
    class Entry : public EntryBase
    {
    public:
        unsigned char pad_10[0x10];
        T             Value;   // 0x20
    };

    template <class TTraits, class TDB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class TEntry, class TDB>
    class RHandleType
    {
    public:
        TEntry* pEntry;   // 0x0
    };

    template <class TTraits>
    class EntryDB
    {
    public:
        typedef Entry<typename TTraits::U_Type, typename EntryDBTraits<TTraits, EntryDB<TTraits> >::CArgs> EntryType;

        void Cancel(RHandleType<EntryType, EntryDB<TTraits> >& arHandle);
    };
}

namespace BGSCombinedCellGeometryDB
{
    class Data;

    struct DBTraits
    {
        typedef Data* U_Type;
    };

    typedef BSResource::EntryDB<DBTraits>                                              DB;
    typedef BSResource::Entry<Data*, BSResource::EntryDBTraits<DBTraits, DB>::CArgs>   DataEntry;
    typedef BSResource::RHandleType<DataEntry, DB>                                     Handle;

    // Loads the combined geometry of one cell: waits for its queued tasks, then builds the data.
    class LoadTask
    {
    public:
        virtual ~LoadTask();

    private:
        bool  TryFinish();
        Data* CreateData();

    public:
        // ModelDB::QueuedHandles (0xd0 bytes)
        unsigned char pad_008[0x2c];
        int           eState;           // 0x34
        unsigned char pad_038[0x88];
        int           iUnknownC0;       // 0xc0
        unsigned char pad_0c4[0xc];
        // LoadTask
        unsigned char pad_0d0[0x48];
        Handle        hData;            // 0x118
        unsigned char pad_120[0xc];
        unsigned int  QueuedTasks;      // 0x12c
        unsigned int  CompletedTasks;   // 0x130
        unsigned int  CellID;           // 0x134
    };
}

// BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>* pinstanceS
extern BGSCombinedCellGeometryDB::DB* DAT_1458e3f80;

// src: PC_PDB_2019 0x140371740
// Answers whether the task is finished. In state 6 it cancels its entry at once. Otherwise it waits until no
// queued task is outstanding; then it either builds the data for the entry and attaches the combined art to
// the cell if that is loaded, or cancels the entry when the count at 0xc0 is zero.
bool BGSCombinedCellGeometryDB::LoadTask::TryFinish()
{
    bool bResult = false;
    if (eState == 6)
    {
        DAT_1458e3f80->Cancel(hData);
        bResult = true;
    }
    else
    {
        bool bActive = true;
        if (hData.pEntry)
        {
            unsigned int uiState = hData.pEntry->QState();
            if (uiState == BSResource::EntryBase::STATE_NONE || uiState == BSResource::EntryBase::STATE_DROPPED)
                bActive = false;
        }
        if (bActive && DAT_1436e9c00)
        {
            if (QueuedTasks == 0)
            {
                if (iUnknownC0 != 0)
                {
                    if (hData.pEntry && BSResource::EntryDBBaseUtil::DemandUserCreateAction(hData.pEntry) == BSResource::EntryDBBaseUtil::REQUEST_ACTION_CREATE)
                    {
                        hData.pEntry->Value = CreateData();
                        BSResource::EntryDBBaseUtil::PostDemandEntryAction(hData.pEntry);
                    }

                    TESObjectCELL* pCell = reinterpret_cast<TESObjectCELL*>(TESForm::GetFormByNumericID(CellID));
                    if (pCell && tes_f->IsCellLoaded(pCell, true))
                        pCell->AttachCombinedObjectArt();
                }
                else
                {
                    DAT_1458e3f80->Cancel(hData);
                }
                bResult = true;
            }
        }
        else
            bResult = true;
    }
    return bResult;
}
}   // namespace f4m_140371740

// @f4 0x140371850
// BSBTreeFile::PGFSEDL<BGSCombinedCellGeometryDB::CDXInfoKey,BGSCombinedCellGeometryDB::CDXInfoKey,4096>::TryInsertAt   bstbtreefile.h:1837
namespace f4m_140371860 {
extern "C" void* imp_memmove_s;

struct Cls_140371860 {
    uint8_t unk00[0xffc];
    uint32_t unk_ffc;
};

extern "C" bool BSBTreeFile_PGFSEDL_TryInsertAt(Cls_140371860* self, const void* item, uint32_t index)
{
    uint32_t ebx = self->unk_ffc;
    ebx &= 0x7FFFFFFFU;
    if (ebx < 0xfeU) {
        uint32_t eax = ebx - index;
        if (eax != 0) {
            uint32_t edx = eax << 4;
            uint64_t r8 = static_cast<uint64_t>(index) << 4;
            uint8_t* base = reinterpret_cast<uint8_t*>(self) + r8;
            reinterpret_cast<int(*)(void*, size_t, const void*, size_t)>(imp_memmove_s)(base + 0x10, static_cast<size_t>(edx), base, static_cast<size_t>(edx));
        }
        uint8_t* dest = reinterpret_cast<uint8_t*>(self) + (static_cast<uint64_t>(index) << 4);
        if (dest != nullptr) {
            *reinterpret_cast<uint64_t*>(dest) = *reinterpret_cast<const uint64_t*>(item);
            *reinterpret_cast<uint64_t*>(dest + 8) = *reinterpret_cast<const uint64_t*>(static_cast<const uint8_t*>(item) + 8);
        }
        self->unk_ffc = (ebx + 1) | 0x80000000U;
        return true;
    }
    return false;
}
}   // namespace f4m_140371860

// @f4 0x1403718f0
// BSBTreeFile::PageBasics<BGSCombinedCellGeometryDB::CDXInfoKey,4096>::TryInsertAt   bstbtreefile.h:403
namespace f4m_140371900 {
struct Key {
    uint64_t a;
    uint64_t b;
    Key(const Key& other) : a(other.a), b(other.b) {}
};

void BSBTreeFile_PageBasics_ShiftRight(void* self, uint32_t index, uint32_t count);

struct Node {
    Key keys[170];
    uint64_t values[171];
    uint32_t extra;
    uint32_t count;

    bool Insert(const Key* key, uint64_t value, uint32_t index);
};

bool Node::Insert(const Key* key, uint64_t value, uint32_t index)
{
    uint32_t n = count;
    bool ok = n < 0xaa;
    if (ok) {
        BSBTreeFile_PageBasics_ShiftRight(this, index, n);
        new ((void*)&keys[index]) Key(*key);
        values[index + 1] = value;
        count = n + 1;
    }
    return ok;
}
}   // namespace f4m_140371900

// @f4 0x140371990
// BSBTreeFile::PageBasics<BGSCombinedCellGeometryDB::CDXInfoKey,4096>::TryOverflowLeft   bstbtreefile.h:470
namespace f4m_1403719a0 {
struct TreeEntry {
  unsigned __int64 first, second;
  TreeEntry(const TreeEntry &entry)
      : first(entry.first), second(entry.second) {}
};
struct InteriorPage {
  enum { capacity = 170 };
  TreeEntry keys[capacity];
  InteriorPage *children[capacity + 1];
  unsigned pageMetadata, count;
};
void BSBTreeFile_PageBasics_MoveToNode(InteriorPage *, unsigned, InteriorPage *, unsigned,
                   unsigned);
void BSBTreeFile_PageBasics_MoveLeft(InteriorPage *, unsigned, unsigned, unsigned);
bool BSBTreeFile_PageBasics_TryOverflowLeft(InteriorPage *left, InteriorPage *full,
                   const TreeEntry &entry, InteriorPage *child, unsigned index,
                   InteriorPage *parent, unsigned parentIndex) {
  unsigned leftSize = left->count;
  unsigned capacity = InteriorPage::capacity;
  bool success = leftSize < capacity;
  if (success) {
    unsigned middle = (leftSize + capacity) / 2;
    unsigned transfer = capacity - middle;
    unsigned pivot = transfer - 1;
    TreeEntry *separator = parent->keys + parentIndex - 1;
    memcpy_s(left->keys + leftSize, sizeof(TreeEntry), separator,
             sizeof(TreeEntry));
    left->children[leftSize + 1] = full->children[0];
    if (pivot < index) {
      BSBTreeFile_PageBasics_MoveToNode(left, leftSize + 1, full, 0, pivot);
      memcpy_s(separator, sizeof(TreeEntry), full->keys + pivot,
               sizeof(TreeEntry));
      full->children[0] = full->children[pivot + 1];
      size_t dest = index - transfer;
      BSBTreeFile_PageBasics_MoveLeft(full, 0, transfer, static_cast<unsigned>(dest));
      new (full->keys + dest) TreeEntry(entry);
      full->children[static_cast<unsigned>(dest) + 1] = child;
      BSBTreeFile_PageBasics_MoveLeft(full, static_cast<unsigned>(dest) + 1, index,
                    capacity - index);
      full->count = middle + 1;
      left->count = leftSize + transfer;
    } else if (pivot == index) {
      new (separator) TreeEntry(entry);
      full->children[0] = child;
      BSBTreeFile_PageBasics_MoveToNode(left, leftSize + 1, full, 0, pivot);
      BSBTreeFile_PageBasics_MoveLeft(full, 0, pivot, capacity - pivot);
      full->count = middle + 1;
      left->count = leftSize + transfer;
    } else {
      memcpy_s(separator, sizeof(TreeEntry), full->keys + pivot,
               sizeof(TreeEntry));
      full->children[0] = full->children[pivot + 1];
      unsigned dest = leftSize + 1;
      BSBTreeFile_PageBasics_MoveToNode(left, dest, full, 0, index);
      dest += index;
      new (left->keys + dest) TreeEntry(entry);
      left->children[dest + 1] = child;
      BSBTreeFile_PageBasics_MoveToNode(left, dest + 1, full, index, pivot - index);
      BSBTreeFile_PageBasics_MoveLeft(full, 0, transfer, middle);
      full->count = middle;
      left->count = leftSize + (transfer + 1);
    }
  }
  return success;
}
}   // namespace f4m_1403719a0

// @f4 0x140371c50
// BSBTreeFile::PageBasics<BGSCombinedCellGeometryDB::CDXInfoKey,4096>::TryOverflowRight   bstbtreefile.h:551
namespace f4m_140371c60 {
extern int (*imp_memcpy_s)(void* dst, size_t dstSize, const void* src, size_t count);

namespace BGSCombinedCellGeometryDB
{
class CDXInfoKey
{
public:
    unsigned __int64 HighBits;
    unsigned __int64 LowBits;

    CDXInfoKey(const CDXInfoKey& arKey) : HighBits(arKey.HighBits), LowBits(arKey.LowBits) {}
    CDXInfoKey& operator=(const CDXInfoKey& arKey)
    {
        imp_memcpy_s(this, sizeof(*this), &arKey, sizeof(arKey));
        return *this;
    }
};
}

namespace BSBTreeFile
{
template <class K, int PageSize>
struct PageBasics
{
    struct InteriorNode
    {
        K KeyA[(PageSize - 8 - 8) / (sizeof(K) + 8)];
        unsigned __int64 uiPageIndexA[(PageSize - 8 - 8) / (sizeof(K) + 8) + 1];
    };

    // Page trailer: the entry count is the last dword of the page.
    static unsigned int& Count(InteriorNode* apNode)
    {
        return *(unsigned int*)((char*)apNode + PageSize - sizeof(unsigned int));
    }

    static void MoveRight(InteriorNode* apNode, unsigned int auiFrom, unsigned int auiTo, unsigned int auiCount);
    static void MoveToNode(InteriorNode* __restrict apDest, unsigned int auiDestPos, InteriorNode* __restrict apSrc, unsigned int auiSourcePos, unsigned int auiCount);
    static void ShiftRight(InteriorNode* apNode, unsigned int auiPos, unsigned int auiEnd);
    static bool TryOverflowRight(InteriorNode* __restrict apRight, InteriorNode* __restrict apNode, const K& arKey, unsigned __int64 auiPageIndex, unsigned int auiPos, InteriorNode* __restrict apParent, unsigned int auiParentPos);
};

// src: PC_PDB_2019 0x140371c60
template <>
bool PageBasics<BGSCombinedCellGeometryDB::CDXInfoKey, 4096>::TryOverflowRight(InteriorNode* __restrict apRight, InteriorNode* __restrict apNode, const BGSCombinedCellGeometryDB::CDXInfoKey& arKey, unsigned __int64 auiPageIndex, unsigned int auiPos, InteriorNode* __restrict apParent, unsigned int auiParentPos)
{
    typedef BGSCombinedCellGeometryDB::CDXInfoKey Key;
    const unsigned int uiMaxKeys = 170;
    unsigned int uiRightCount = Count(apRight);
    bool bRoom = uiRightCount < uiMaxKeys;
    if (bRoom)
    {
        unsigned int uiMiddle = (uiRightCount + uiMaxKeys) / 2;
        unsigned int uiShift = uiMaxKeys - uiMiddle;
        unsigned int uiKeep = uiMiddle + 1;
        MoveRight(apRight, 0, uiShift, uiRightCount);
        apRight->uiPageIndexA[uiShift] = apRight->uiPageIndexA[0];

        (apRight->KeyA + uiShift)[-1] = apParent->KeyA[auiParentPos];
        if (auiPos < uiKeep)
        {
            MoveToNode(apRight, 0, apNode, uiKeep, uiShift - 1);
            apRight->uiPageIndexA[0] = apNode->uiPageIndexA[uiKeep];
            apParent->KeyA[auiParentPos] = apNode->KeyA[uiMiddle];
            ShiftRight(apNode, auiPos, uiMiddle);
            new (apNode->KeyA + auiPos) Key(arKey);
            apNode->uiPageIndexA[auiPos + 1] = auiPageIndex;
        }
        else if (uiKeep == auiPos)
        {
            new (apParent->KeyA + auiParentPos) Key(arKey);
            MoveToNode(apRight, 0, apNode, uiKeep, uiShift - 1);
            apRight->uiPageIndexA[0] = auiPageIndex;
        }
        else
        {
            unsigned int uiSlot = auiPos - uiKeep - 1;
            apParent->KeyA[auiParentPos] = apNode->KeyA[uiKeep];
            apRight->uiPageIndexA[0] = apNode->uiPageIndexA[uiKeep + 1];
            MoveToNode(apRight, 0, apNode, uiKeep + 1, uiSlot);
            new (apRight->KeyA + uiSlot) Key(arKey);
            apRight->uiPageIndexA[uiSlot + 1] = auiPageIndex;
            MoveToNode(apRight, uiSlot + 1, apNode, auiPos, uiMaxKeys - auiPos);
        }
        Count(apNode) = uiMiddle + 1;
        Count(apRight) = uiShift + uiRightCount;
    }
    return bRoom;
}
}
}   // namespace f4m_140371c60

// @f4 0x140371ec0
// BSTCommonStaticMessageQueue<BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest,1024>::TryPop   bstmessagequeue.h:279
namespace f4m_140371ed0 {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_4(void* queue);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_3(void* self, void* item);

struct Cls_140371ed0 {
    uint8_t unk00[0xe480];
    void* unk_e480;
};

struct RefCounted_140371ed0 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct Item_140371ed0 {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct Dst_140371ed0 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" bool BSTCommonStaticMessageQueue_TryPop(Cls_140371ed0* self, Dst_140371ed0* dst)
{
    void* rbx;
    void* queue = self->unk_e480;
    if (queue != nullptr) {
        rbx = BSTLocklessQueue_PtrMultiProdCons_Next_4(reinterpret_cast<uint8_t*>(queue) + 0x6000);
    } else {
        rbx = nullptr;
    }
    bool sil = rbx != nullptr;
    if (sil) {
        Item_140371ed0* item = reinterpret_cast<Item_140371ed0*>(rbx);
        void* v0 = item->unk00;
        long dec = -1;
        dst->unk00 = v0;
        dst->unk08 = item->unk08;
        void* old = (&dst->unk10)[0];
        void* nw = item->unk10;
        if (old != nw) {
            if (nw != nullptr) {
                _InterlockedIncrement(&reinterpret_cast<RefCounted_140371ed0*>(nw)->refCount);
            }
            (&dst->unk10)[0] = nw;
            if (old != nullptr) {
                long val = _InterlockedExchangeAdd(&reinterpret_cast<RefCounted_140371ed0*>(old)->refCount, dec) + dec;
                if (val == 0) {
                    void** vtbl = *reinterpret_cast<void***>(old);
                    reinterpret_cast<void(*)(void*, int)>(vtbl[0])(old, 1);
                }
            }
        }
        void* rc = item->unk10;
        if (rc != nullptr) {
            long val = _InterlockedDecrement(&reinterpret_cast<RefCounted_140371ed0*>(rc)->refCount);
            if (val == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
            }
        }
        BSTLocklessQueue_PtrMultiProdCons_Add_3(reinterpret_cast<uint8_t*>(self->unk_e480) + 0xa200, rbx);
    }
    return sil;
}
}   // namespace f4m_140371ed0

// @f4 0x140371f90
// BSTCommonStaticMessageQueue<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,8192>::TryPop   bstmessagequeue.h:279
namespace f4m_140371fa0 {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next(void* self);
extern "C" void DBTraits_StorageType_op_assign(void* self, void* arg);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_4(void* self, void* arg);

struct Cls_140371fa0 {
    uint8_t unk00[0x60480];
    void* unk_60480;
};

struct RefCounted_140371fa0 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct RefCounted2_140371fa0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool BSTCommonStaticMessageQueue_TryPop_2(Cls_140371fa0* self, void* arg)
{
    void* rbx;
    void* rcx = self->unk_60480;
    if (rcx != nullptr) {
        rbx = BSTLocklessQueue_PtrMultiProdCons_Next(reinterpret_cast<uint8_t*>(rcx) + 0x20000);
    } else {
        rbx = nullptr;
    }
    bool sil = rbx != nullptr;
    if (sil) {
        DBTraits_StorageType_op_assign(arg, rbx);
        RefCounted_140371fa0* rc = *reinterpret_cast<RefCounted_140371fa0**>(reinterpret_cast<uint8_t*>(rbx) + 8);
        if (rc != nullptr) {
            long old = _InterlockedExchangeAdd(&rc->refCount, -1);
            long val = old - 1;
            if (val == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
            }
        }
        RefCounted2_140371fa0* rc2 = *reinterpret_cast<RefCounted2_140371fa0**>(rbx);
        if (rc2 != nullptr) {
            long old2 = _InterlockedDecrement(&rc2->refCount);
            if (old2 == 0) {
                void** vtbl2 = *reinterpret_cast<void***>(rc2);
                reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc2);
            }
        }
        void* rcx2 = self->unk_60480;
        BSTLocklessQueue_PtrMultiProdCons_Add_4(reinterpret_cast<uint8_t*>(rcx2) + 0x40200, rbx);
    }
    return sil;
}
}   // namespace f4m_140371fa0

// @f4 0x140372050
// BSTCommonStaticMessageQueue<BGSCombinedCellGeometryDB::PreloadTask::PreloadRequest,1024>::TryPush   bstmessagequeue.h:253
namespace f4m_140372060 {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_4(void* queue);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_3(void* self, void* item);

struct Cls_140372060 {
    uint8_t unk00[0xe480];
    uint8_t* unk_e480;
};

struct Item_140372060 {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct RefCounted_140372060 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

extern "C" bool BSTCommonStaticMessageQueue_TryPush(Cls_140372060* self, Item_140372060* src)
{
    void* ptr = BSTLocklessQueue_PtrMultiProdCons_Next_4(self->unk_e480 + 0xa200);
    bool result = ptr != nullptr;
    if (result) {
        void* dst = ptr;
        if (ptr != nullptr) {
            Item_140372060* d = static_cast<Item_140372060*>(dst);
            d->unk00 = src->unk00;
            d->unk08 = src->unk08;
            d->unk10 = src->unk10;
            void* ref = src->unk10;
            if (ref != nullptr) {
                _InterlockedIncrement(&reinterpret_cast<RefCounted_140372060*>(ref)->refCount);
            }
            d->unk10 = ref;
        } else {
            dst = nullptr;
        }
        BSTLocklessQueue_PtrMultiProdCons_Add_3(self->unk_e480 + 0x6000, dst);
    }
    return result;
}
}   // namespace f4m_140372060

// @f4 0x1403720e0
// BSTCommonStaticMessageQueue<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,8192>::TryPush   bstmessagequeue.h:253
namespace f4m_1403720f0 {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_4(void* self, void* item);

struct Cls_1403720f0 {
    uint8_t unk00[0x60480];
    void* unk60480;
};

struct RefCounted_1403720f0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct RefCounted2_1403720f0 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct Pair_1403720f0 {
    void* first;
    void* second;
};

extern "C" bool BSTCommonStaticMessageQueue_TryPush_2(Cls_1403720f0* self, Pair_1403720f0* src)
{
    void* rax = BSTLocklessQueue_PtrMultiProdCons_Next(reinterpret_cast<uint8_t*>(self->unk60480) + 0x40200);
    void* rdx = rax;
    bool dil = (rax != nullptr);
    if (dil) {
        if (rax != nullptr) {
            void* a = src->first;
            *reinterpret_cast<void**>(rdx) = a;
            void* b = src->first;
            if (b != nullptr) {
                _InterlockedIncrement(&reinterpret_cast<RefCounted_1403720f0*>(b)->refCount);
            }
            *reinterpret_cast<void**>(rdx) = b;
            void* c = src->second;
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdx) + 8) = c;
            void* d = src->second;
            if (d != nullptr) {
                _InterlockedIncrement(&reinterpret_cast<RefCounted2_1403720f0*>(d)->refCount);
            }
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdx) + 8) = d;
        } else {
            rdx = nullptr;
        }
        BSTLocklessQueue_PtrMultiProdCons_Add_4(reinterpret_cast<uint8_t*>(self->unk60480) + 0x20000, rdx);
    }
    return dil;
}
}   // namespace f4m_1403720f0

// @f4 0x1403721b0
// BGSCombinedCellGeometryDB::CDXInfoKey::TypeToExt   bgscombinedcellgeometrydb.cpp:215
namespace f4m_1403721c0 {
namespace BSTextureDB {
struct TextureIDs { unsigned int ids[8]; };
}

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

extern unsigned int DAT_145c0c3fc;
extern unsigned int DAT_145efe564;
extern unsigned int DAT_145efe574;
extern unsigned int DAT_145e4fcbc;
extern unsigned int DAT_14671ed74;

struct BGSCombinedCellGeometryDB
{
    struct CDXInfoKey
    {
        static unsigned int TypeToExt(unsigned int aType);
        unsigned long long HighBits;
        unsigned long long LowBits;
    };
};

// src: PC_PDB_2019 0x1403721c0
unsigned int BGSCombinedCellGeometryDB::CDXInfoKey::TypeToExt(unsigned int aType)
{
    unsigned int ext = 0;
    switch (aType) {
    case 3:
    case 4: ext = BSTSingletonImplicit<BSTextureDB::TextureIDs>::QInstance().ids[1]; break;
    case 1: ext = DAT_145efe564; break;
    case 2: ext = DAT_145efe574; break;
    case 5: ext = DAT_145e4fcbc; break;
    case 0: ext = DAT_145c0c3fc; break;
    case 7: ext = DAT_14671ed74; break;
    }
    return ext;
}
}   // namespace f4m_1403721c0

// @f4 0x140372260
// BGSCombinedCellGeometryDB::LoadTask::UnpackGeometry   bgscombinedcellgeometrydb.cpp:956
namespace f4m_140372270 {
extern "C" void BSVisit_TraverseScenegraphGeometries(void* self, void** out);

struct FUN_140372270_Struct
{
    uint8_t unk000[0x12C];
    long refCount;
    long counter;
};

extern "C" void BGSCombinedCellGeometryDB_LoadTask_UnpackGeometry(FUN_140372270_Struct* self, void** ptr)
{
    void* value = *ptr;
    FUN_140372270_Struct* local = self;
    BSVisit_TraverseScenegraphGeometries(value, reinterpret_cast<void**>(&local));
    _mm_mfence();
    _InterlockedIncrement(&self->counter);
    _InterlockedDecrement(&self->refCount);
}
}   // namespace f4m_140372270

// @f4 0x1403722a0
// BGSCombinedCellGeometryDB::LoadTask::UnpackVisit   bgscombinedcellgeometrydb.cpp:936
namespace f4m_1403722b0 {
extern "C" void BGSCombinedCellGeometryDB_LoadTask_ProcessTriShape(void* self, void* arg);

struct VTable_1403722b0 {
    uint64_t unk_field_1[10];
    void* (__fastcall* func50)(void* self);
};

struct Obj_1403722b0 {
    uint64_t unk_field_2[6];
    uint32_t unk_field_3;
    uint32_t unk34;
};

extern "C" int BGSCombinedCellGeometryDB_LoadTask_UnpackVisit(Obj_1403722b0* self, void* arg)
{
    int result = 0;
    if (self->unk34 != 6) {
        VTable_1403722b0* vtbl = *reinterpret_cast<VTable_1403722b0**>(arg);
        void* r = vtbl->func50(arg);
        if (r != nullptr) {
            BGSCombinedCellGeometryDB_LoadTask_ProcessTriShape(self, r);
        }
    }
    if (self->unk34 == 6) {
        result = 1;
    }
    return result;
}
}   // namespace f4m_1403722b0

// @f4 0x140372310
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeomet   bsresourcestreamer.h:352
namespace f4m_140372320 {
struct Object;

struct Object
{
	char pad00[0x710];
	unsigned __int64 u710;
};

unsigned __int64 BSTIntrusiveRBTree_Iterate(unsigned __int64);
void BSTIntrusiveRBTree_Remove(unsigned __int64);

void BSResource_Streamer_UnscheduleRequest(Object* apThis, unsigned __int64 auiArg1)
{
	if (auiArg1 == apThis->u710)
	{
	unsigned __int64 r0 = BSTIntrusiveRBTree_Iterate(auiArg1);
	apThis->u710 = r0;
	}
	BSTIntrusiveRBTree_Remove(auiArg1);
}
}   // namespace f4m_140372320

// @f4 0x1403724c0
// BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>::UserFlush   bsresourceentrydb.h:1377
namespace f4m_1403724d0 {
// Reports that this object has no value to give: zero.
int BSResource_EntryDB_UserFlush()
{
    return 0;
}
}   // namespace f4m_1403724d0

// @f4 0x1403724d0
// BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>::UserFlush   bsresourceentrydb.h:1377
namespace f4m_1403724e0 {
// Reports that this object has no value to give: zero.
int BSResource_EntryDB_UserFlush_2()
{
    return 0;
}
}   // namespace f4m_1403724e0

// @f4 0x1403724e0
// BSTArray<unsigned int,BSTArrayHeapAllocator>::begin   bstarray.inl:276
namespace f4m_1403724f0 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* ConditionalCopy(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_1403724f0

// @f4 0x140372500
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>::HandleEntry,BSTSmallArrayHeapAllocator<48> >::begin   bstarray.inl:286
namespace f4m_140372510 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* value;
    uint8_t unknown010[0x28];
    uint32_t unknown038;
};

uint64_t* BSTArray_begin(Object* object, uint64_t* result)
{
    if (object->unknown038 == 0)
    {
        *result = 0;
        return result;
    }
    if ((object->flags & 0x80000000u) != 0)
        *result = (uint64_t)&object->value;
    else
        *result = (uint64_t)object->value;
    return result;
}
}   // namespace f4m_140372510

// @f4 0x140372530
// BSTObjectArena<BSTTuple<BGSCombinedCellGeometryDB::CDXInfoKey,NiPointer<BGSCombinedCellGeometryDB::LoadTask> >,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_140372540 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary300_140372540(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x300) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x300);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_140372540

// @f4 0x1403725a0
// BSTArray<unsigned int,BSTArrayHeapAllocator>::end   bstarray.inl:297
namespace f4m_1403725b0 {
// BSTArray_end: end iterator of an array of 32-bit values; null for an empty array.

struct UIntIterator
{
    explicit UIntIterator(unsigned int* a_position) : position(a_position) {}

    unsigned int* position;
};

struct UIntArray
{
    UIntIterator BSTArray_end() const;

    unsigned int* data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;
};

UIntIterator UIntArray::BSTArray_end() const
{
    if (size == 0) {
        return UIntIterator(0);
    }
    return UIntIterator(data + size);
}
}   // namespace f4m_1403725b0

// @f4 0x1403725d0
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,2>::HandleEntry,BSTSmallArrayHeapAllocator<48> >::end   bstarray.inl:308
namespace f4m_1403725e0 {
struct FUN_1403725e0_Array {
    uint32_t flags;
    uint32_t pad04;
    void* data;
    uint32_t pad10;
    uint32_t pad14;
    uint32_t pad18;
    uint32_t pad1c;
    uint32_t pad20;
    uint32_t pad24;
    uint32_t pad28;
    uint32_t pad2c;
    uint32_t pad30;
    uint32_t pad34;
    uint32_t size;
};

extern "C" void** BSTArray_end_2(FUN_1403725e0_Array* self, void** out)
{
    uint32_t size = self->size;
    if (size == 0) {
        *out = nullptr;
        return out;
    }
    uint8_t* base;
    if ((self->flags & 0x80000000U) != 0) {
        base = reinterpret_cast<uint8_t*>(&self->data);
    } else {
        base = reinterpret_cast<uint8_t*>(self->data);
    }
    *out = base + static_cast<uint64_t>(size) * 24;
    return out;
}
}   // namespace f4m_1403725e0

// @f4 0x140372610
// BSTObjectArena<BSTTuple<BGSCombinedCellGeometryDB::CDXInfoKey,NiPointer<BGSCombinedCellGeometryDB::LoadTask> >,BSTObjectArenaScrapAlloc,32>::end   bstobjectarena.h:551
namespace f4m_140372620 {
// src: REASONED builds the current iterator state, following the next chunk when needed.
uintptr_t* GetCurrentChunkIteratorAtBoundary300(const uintptr_t* fields, uintptr_t* result) {
    const uintptr_t chunk = fields[3];
    uintptr_t current = fields[5];
    if (chunk && current >= chunk + 0x300) {
        const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x300);
        current = next ? next : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}
}   // namespace f4m_140372620

// @f4 0x140372650
// NiPointer<BSFadeNode>::getPtr   nismartpointer.h:191
namespace f4m_140372660 {
// Returns the first field of the object it is given.
void* NiPointer_getPtr(void* const* object)
{
    return *object;
}
}   // namespace f4m_140372660

// @f4 0x140372660
// NiPointer<BSTriShape>::getPtr   nismartpointer.h:191
namespace f4m_140372670 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140372670 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_getPtr_2(Owner_140372670* p) { return p->value; }
}   // namespace f4m_140372670

// @f4 0x140372670
// NiPointer<BGSCombinedCellGeometryDB::LoadTask>::getPtr   nismartpointer.h:191
namespace f4m_140372680 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140372680 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_getPtr_3(Owner_140372680* p) { return p->value; }
}   // namespace f4m_140372680

// @f4 0x140372680
// NiPointer<QueuedFile>::getPtr   nismartpointer.h:191
namespace f4m_140372690 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140372690 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_getPtr_4(Owner_140372690* p) { return p->value; }
}   // namespace f4m_140372690

// @f4 0x1429ca820
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429ca830 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429ca830

// @f4 0x1429ca830
// BGSCombinedCellGeometryDB::`dynamic initializer for 'bWarnFinishedCombinationNoCell''   bgscombinedcellgeometrydb.cpp:88
namespace f4m_1429ca840 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting BGSCombinedCellGeometryDB_bWarnFinishedCombinationNoCell;   // INISetting "bWarnFinishedCombinationNoCell:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void BGSCombinedCellGeometryDB_destroy_bWarnFinishedCombinationNoCell();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bWarnFinishedCombinationNoCell:General": registers it with the INISettingCollection.
// src: STRING "bWarnFinishedCombinationNoCell:General" (the key of the setting at BGSCombinedCellGeometryDB_bWarnFinishedCombinationNoCell)
void InitINISetting_bWarnFinishedCombinationNoCell_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BGSCombinedCellGeometryDB_bWarnFinishedCombinationNoCell);
    etMemContextS = uiSaved;
    atexit_f(BGSCombinedCellGeometryDB_destroy_bWarnFinishedCombinationNoCell);
}
}   // namespace f4m_1429ca840

// @f4 0x1429ca890
// BGSCombinedCellGeometryDB::`dynamic initializer for 'spPreloadTaskInstance''   bgscombinedcellgeometrydb.cpp:1683
namespace f4m_1429ca8a0 {
void BGSCombinedCellGeometryDB_destroy_spPreloadTaskInstance();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void BGSCombinedCellGeometryDB_init_spPreloadTaskInstance()
{
    atexit_f(BGSCombinedCellGeometryDB_destroy_spPreloadTaskInstance);
}
}   // namespace f4m_1429ca8a0

// @f4 0x142b67e60
// BGSCombinedCellGeometryDB::`dynamic atexit destructor for 'bWarnFinishedCombinationNoCell''
namespace f4m_142b67e70 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bWarnFinishedCombinationNoCell:General".
extern SettingT<INISettingCollection> BGSCombinedCellGeometryDB_bWarnFinishedCombinationNoCell;

// Exit-time destructor of the INI setting "bWarnFinishedCombinationNoCell:General".  src: STRING "bWarnFinishedCombinationNoCell:General" (the setting's key)
void DestroyINISetting_bWarnFinishedCombinationNoCell_General()
{
    BGSCombinedCellGeometryDB_bWarnFinishedCombinationNoCell.~SettingT();
}
}   // namespace f4m_142b67e70

// @f4 0x142b67ea0
// `BSTSingletonImplicit<BSTextureDB::TextureIDs>::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142b67eb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458e3f48;
void BSTextureDB_TextureIDs_dtor(void *object);

void QInstance_10_destroy_instance() { BSTextureDB_TextureIDs_dtor(&DAT_1458e3f48); }
}   // namespace f4m_142b67eb0

// @f4 0x142b67eb0
// BGSCombinedCellGeometryDB::`dynamic atexit destructor for 'spPreloadTaskInstance''
namespace f4m_142b67ec0 {
struct Object_142b67ec0
{
    virtual ~Object_142b67ec0();
    volatile long refs;
};
extern Object_142b67ec0* BGSCombinedCellGeometryDB_spPreloadTaskInstance;

void BGSCombinedCellGeometryDB_destroy_spPreloadTaskInstance()
{
    Object_142b67ec0* object = BGSCombinedCellGeometryDB_spPreloadTaskInstance;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        delete object;
}
}   // namespace f4m_142b67ec0
