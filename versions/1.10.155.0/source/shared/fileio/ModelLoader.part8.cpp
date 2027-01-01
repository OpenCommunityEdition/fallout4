#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <float.h>
#include <new>
#include <Windows.h>
#include <windows.h>
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
#include "BSFaceGenAnimationData.h"
#include "MemoryManager.h"
#include <atomic>
#include "BSSimpleList.h"
#include <utility>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSTArray.h"

// @f4 0x1400ea5a0
// BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_1400ea5a0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void FG_CoordData_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    FG_CoordData_dtor(object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, object, false);
}
}   // namespace f4m_1400ea5a0

// @f4 0x1400ea640
// BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_1400ea640 {
extern "C" {
void TRI_TriData_dtor(long* object);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* object, bool aligned);

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

// src: reasoned name from the reference count decrement and heap release.
void ReleaseReference(long** reference)
{
    long* object = *reference;
    if (object && _InterlockedDecrement(object) == 0) {
        TRI_TriData_dtor(object);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
}
}   // namespace f4m_1400ea640

// @f4 0x1400ea6b0
// BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelD   bsresourceentry.h:148
namespace f4m_1400ea6b0 {
// BSResource_Entry_dtor: runs DBTraits_StorageType_dtor on its part at +0x20, then BSResource_EntryBase_dtor on itself.
// src: reasoned (name unknown)
struct Inner_1400ea6b0 {
    uint64_t unk00;  // 00

    void DBTraits_StorageType_dtor();
};

struct Object_1400ea6b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner_1400ea6b0 part;  // 20

    void BSResource_EntryBase_dtor();
    void BSResource_Entry_dtor();
};

void Object_1400ea6b0::BSResource_Entry_dtor()
{
    part.DBTraits_StorageType_dtor();
    BSResource_EntryBase_dtor();
}
}   // namespace f4m_1400ea6b0

// @f4 0x1400ea6d0
// BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> >::CAr   bsresourceentry.h:148
namespace f4m_1400ea6d0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Ref-counted block; its count word sits first and the rest is owned by the
// release helper of this unit.
struct RefCountedBlock;

// The count word itself.
struct RefCountRoot
{
    volatile long value;
};

// Object holding the block pointer at +0x20.
struct BlockHolder20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCountedBlock* block20;
};

void FG_CoordData_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);
void BSResource_EntryBase_dtor(void* object);

// Drops the held block, then runs the second half of the release.
void BSResource_Entry_dtor_2(BlockHolder20* holder)
{
    {
        RefCountedBlock* object = holder->block20;
        if (object != nullptr && _InterlockedDecrement(&((RefCountRoot*)object)->value) == 0)
        {
            FG_CoordData_dtor(object);

            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

            MemoryManager_Deallocate(&DAT_1438cc980, object, false);
        }
    }

    void* object = holder;
    BSResource_EntryBase_dtor(object);
}
}   // namespace f4m_1400ea6d0

// @f4 0x1400ea740
// BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> >::CA   bsresourceentry.h:148
namespace f4m_1400ea740 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Ref-counted block; its count word sits first and the rest is owned by the
// release helper of this unit.
struct RefCountedBlock;

// The count word itself.
struct RefCountRoot_1400ea740
{
    volatile long value;
};

// Object holding the block pointer at +0x20.
struct BlockHolder20_1400ea740
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCountedBlock* block20;
};

void TRI_TriData_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);
void BSResource_EntryBase_dtor(void* object);

// Drops the held block, then runs the second half of the release.
void BSResource_Entry_dtor_3(BlockHolder20_1400ea740* holder)
{
    {
        RefCountedBlock* object = holder->block20;
        if (object != nullptr && _InterlockedDecrement(&((RefCountRoot_1400ea740*)object)->value) == 0)
        {
            TRI_TriData_dtor(object);

            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

            MemoryManager_Deallocate(&DAT_1438cc980, object, false);
        }
    }

    void* object = holder;
    BSResource_EntryBase_dtor(object);
}
}   // namespace f4m_1400ea740

// @f4 0x1400ec1e0
// BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>::`scalar deleting d
namespace f4m_1400ec1e0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSResource_EntryBase_dtor(void* object);

void* BSResource_Entry_scalar_deleting_destructor(void* object, unsigned int flags)
{
    BSResource_EntryBase_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ec1e0

// @f4 0x1400ec240
// BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelD
namespace f4m_1400ec240 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member20
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	Member20 k20;
};
void DBTraits_StorageType_dtor(void* apThis);
void BSResource_EntryBase_dtor(Object* apThis);

Object* BSResource_Entry_scalar_deleting_destructor_2(Object* apThis, unsigned int auiFlags)
{
	DBTraits_StorageType_dtor(&apThis->k20);
	BSResource_EntryBase_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1400ec240

// @f4 0x1400ec2b0
// BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> >::CAr
namespace f4m_1400ec2b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FG_CoordData_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSResource_EntryBase_dtor(Object*);

Object* BSResource_Entry_scalar_deleting_destructor_3(Object* apArg1, int apArg2)
{
    void* value5 = apArg1->m20;
    if (apArg1->m20 != 0)
    {
        void* value = apArg1->m20;
        if (_InterlockedDecrement((long*)&apArg1->m20->m0) == 0)
        {
            FG_CoordData_dtor(value, apArg2);
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value, 0);
        }
        value5 = value;
    }
    BSResource_EntryBase_dtor(apArg1);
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
}   // namespace f4m_1400ec2b0

// @f4 0x1400ec360
// BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> >::CA
namespace f4m_1400ec360 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    int m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* TRI_TriData_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSResource_EntryBase_dtor(Object*);

Object* BSResource_Entry_scalar_deleting_destructor_4(Object* apArg1, int apArg2)
{
    void* value5 = apArg1->m20;
    if (apArg1->m20 != 0)
    {
        void* value = apArg1->m20;
        if (_InterlockedDecrement((long*)&apArg1->m20->m0) == 0)
        {
            TRI_TriData_dtor(value, apArg2);
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value, 0);
        }
        value5 = value;
    }
    BSResource_EntryBase_dtor(apArg1);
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
}   // namespace f4m_1400ec360

// @f4 0x1400ec790
// BSFaceGenDB::FG::CoordData::`scalar deleting destructor'
namespace f4m_1400ec790 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void FG_CoordData_dtor(void* object);

void* FG_CoordData_scalar_deleting_destructor(void* object, unsigned int flags)
{
    FG_CoordData_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1400ec790

// @f4 0x1400ecd30
// BSFaceGenDB::TRI::TriData::`scalar deleting destructor'
namespace f4m_1400ecd30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void TRI_TriData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* TRI_TriData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    TRI_TriData_dtor(apArg1, apArg2);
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
}   // namespace f4m_1400ecd30

// @f4 0x1400ee1a0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTr   bsresourceentrycache.h:796
namespace f4m_1400ee1a0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void BSResource_REntryCache_Destroy(void* unused, void* object)
{
    if (object == nullptr)
        return;

    BSResource_EntryBase_dtor(object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, object, false);
}
}   // namespace f4m_1400ee1a0

// @f4 0x1400ee1f0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryD   bsresourceentrycache.h:796
namespace f4m_1400ee1f0 {
// BSResource_REntryCache_Destroy_2: deleter for pooled entries. Destroys the entry's data member, then the entry
// itself, and returns the block to the pool.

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

struct EntryData
{
    unsigned char pad00[0x8];
};

struct PooledEntry
{
    unsigned char pad00[0x20];
    EntryData data;
};

void DBTraits_StorageType_dtor(EntryData* a_data);
void BSResource_EntryBase_dtor(PooledEntry* a_entry);

struct PooledEntryDeleter
{
    void BSResource_REntryCache_Destroy_2(PooledEntry* a_entry);
};

void PooledEntryDeleter::BSResource_REntryCache_Destroy_2(PooledEntry* a_entry)
{
    if (a_entry) {
        DBTraits_StorageType_dtor(&a_entry->data);
        BSResource_EntryBase_dtor(a_entry);
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, a_entry, 0);
    }
}
}   // namespace f4m_1400ee1f0

// @f4 0x1400f0440
// BSResource::EntryQueue<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CAr   bsresourceentryqueue.h:47
namespace f4m_1400f0440 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode_1400f0440 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode_1400f0440* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue_1400f0440 {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode_1400f0440* head;         // +0x08
    LinkNode_1400f0440** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push_5(LinkQueue_1400f0440* queue, LinkNode_1400f0440* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace f4m_1400f0440

// @f4 0x1400f04e0
// BSResource::EntryQueue<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits,BSResource::EntryDB<BGSCombine   bsresourceentryqueue.h:47
namespace f4m_1400f04e0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueItem
{
    void* payload[3];
    QueueItem* next;
};

struct WorkQueue
{
    volatile long lockWord;
    QueueItem* head;
    QueueItem** tailLink;

    void Lock()
    {
        uint32_t attempts = 0;
        while (_InterlockedCompareExchange(&lockWord, 1, 0) != 0)
        {
            if (attempts < 10000)
            {
                ++attempts;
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
        _InterlockedExchange(&lockWord, 0);
    }
};

void BSResource_EntryQueue_Push(WorkQueue* queue, QueueItem* item)
{
    if (item)
    {
        queue->Lock();
        *queue->tailLink = item;
        queue->tailLink = &item->next;
        queue->Unlock();
    }
}
}   // namespace f4m_1400f04e0

// @f4 0x1400f0580
// BSResource::EntryQueue<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::FG::DBTraits,BSResource::EntryDB<BSFaceGenD   bsresourceentryqueue.h:47
namespace f4m_1400f0580 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode_1400f0580 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode_1400f0580* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue_1400f0580 {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode_1400f0580* head;         // +0x08
    LinkNode_1400f0580** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push_6(LinkQueue_1400f0580* queue, LinkNode_1400f0580* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace f4m_1400f0580

// @f4 0x1400f0620
// BSResource::EntryQueue<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSFaceGenDB::TRI::DBTraits,BSResource::EntryDB<BSFaceGenD   bsresourceentryqueue.h:47
namespace f4m_1400f0620 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode_1400f0620 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode_1400f0620* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue_1400f0620 {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode_1400f0620* head;         // +0x08
    LinkNode_1400f0620** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push_2(LinkQueue_1400f0620* queue, LinkNode_1400f0620* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace f4m_1400f0620

// @f4 0x1400f1250
// BSTSmartPointerIntrusiveRefCount<BSFaceGenDB::FG::CoordData>::Release   bstsmartpointer.h:428
namespace f4m_1400f1250 {
class MemoryManager;

struct ReferencedResourceStorage1400f1250 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FG_CoordData_dtor(ReferencedResourceStorage1400f1250* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_1400f1250(ReferencedResourceStorage1400f1250* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        FG_CoordData_dtor(resource);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_1400f1250

// @f4 0x1400f12a0
// BSTSmartPointerIntrusiveRefCount<BSFaceGenDB::TRI::TriData>::Release   bstsmartpointer.h:428
namespace f4m_1400f12a0 {
class MemoryManager;

struct ReferencedResourceStorage1400f12a0 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void TRI_TriData_dtor(ReferencedResourceStorage1400f12a0* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_1400f12a0(ReferencedResourceStorage1400f12a0* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        TRI_TriData_dtor(resource);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_1400f12a0
