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
