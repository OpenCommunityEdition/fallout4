#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x140a7ac70
// HUDPerkVaultBoyModel::HUDPerkVaultBoyModel   hudperkvaultboymodel.cpp:26
namespace f4m_140a7ac80 {
extern unsigned char DAT_142d17e38[];
extern void* DAT_1458cec18;
extern void* DAT_145a65370;
extern unsigned char DAT_145a653a0[];

extern "C" void BSTValueEventSource_ctor(void*);
extern "C" void BSTValueEventSink_ctor(void*);
extern "C" void BSTValueEventSink_ctor_2(void*);
extern "C" void BSTValueEventSink_ctor_3(void*);
extern "C" void* BSTGlobalEvent_EventSource_ctor(void*, void*);
extern "C" void BSTEventSource_RegisterSink(void*, void*);

struct Arena
{
    void* data;
    void* self;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    uint32_t m30;
};

struct Timer
{
    void* m0;
    void* m8;
    uint8_t m10;
};

struct Lock
{
    union
    {
        volatile uint64_t both;
        struct
        {
            volatile uint32_t m0;
            volatile uint32_t m4;
        };
    };
};

struct HUDPerkVaultBoyModel
{
    void* vftable;
    Arena DisplayDataA;
    uint8_t pad40[0x30];
    uint8_t CurrentPerkVB[0x18];
    uint8_t HUDShowingVaultBoy[0x18];
    uint8_t VATSShowingAnim[0x18];
    Timer CooldownTimer;
    Lock DataLock;
};

HUDPerkVaultBoyModel* HUDPerkVaultBoyModel_ctor(HUDPerkVaultBoyModel* self)
{
    uint8_t* zero = 0;
    void* vftable = DAT_142d17e38;
    Arena* arena;
    void* eventSource;

    self->vftable = vftable;
    arena = &self->DisplayDataA;
    arena->data = zero;
    arena->self = arena;
    arena->m10 = zero;
    arena->m18 = zero;
    arena->m20 = zero;
    arena->m28 = zero;
    arena->m30 = (uint32_t)zero;
    BSTValueEventSource_ctor((uint8_t*)self + 0x40);
    BSTValueEventSink_ctor((uint8_t*)self + 0x70);
    BSTValueEventSink_ctor_2((uint8_t*)self + 0x88);
    BSTValueEventSink_ctor_3((uint8_t*)self + 0xa0);
    self->CooldownTimer.m0 = zero;
    self->CooldownTimer.m8 = zero;
    self->CooldownTimer.m10 = (uint8_t)zero;
    (&self->DataLock.m0)[0] = (uint32_t)zero;
    (&self->DataLock.m4)[0] = (uint32_t)zero;
    eventSource = (void*)self->DataLock.both;
    eventSource = DAT_145a65370;
    if (!eventSource)
    {
        eventSource = BSTGlobalEvent_EventSource_ctor(&DAT_145a653a0[0], (uint8_t*)DAT_1458cec18 + 0x10);
        (&DAT_145a65370)[0] = eventSource;
    }
    BSTEventSource_RegisterSink((uint8_t*)eventSource + 0x10, self);
    return self;
}
}   // namespace f4m_140a7ac80

// @f4 0x140a7aed0
// HUDPerkVaultBoyModel::UpdateHUDModel   hudperkvaultboymodel.cpp:38
namespace f4m_140a7aee0 {
extern void BSSpinLock_Lock(BSSpinLock *, unsigned);
struct QueueLock {
  BSSpinLock *mutex;
  explicit QueueLock(BSSpinLock &lock) : mutex(&lock) {
    BSSpinLock_Lock(mutex, 0);
  }
  void release() const {
    if (mutex) {
      long *count = (long*)&mutex->lockCount;
      long previous = *count;
      if (previous - 1 == 0) {
        mutex->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange(count, 0, previous);
      } else
        _InterlockedDecrement(count);
    }
  }
};
extern void BSFixedString_dtor(BSFixedString *);
struct Message {
  BSFixedString text;
  unsigned long long payload;
  bool first, second, third;
};
struct MessageSlot {
  void *binding;
  Message value;
  bool active;
  unsigned revision;
  BSSpinLock lock;
  bool hasValue() {
    QueueLock guard(lock);
    bool result = active;
    guard.release();
    return result;
  }
};
struct BoolSlot {
  void *binding;
  bool value, active;
  BSSpinLock lock;
  bool isSet() {
    QueueLock guard(lock);
    bool result = false;
    if (active)
      result = value == true;
    guard.release();
    return result;
  }
};
struct MessageQueue {
  struct Page {
    Message messages[32];
    Page *next;
  };
  Page *head, **tailLink, *tail, *spare;
  Message *write, *read;
  unsigned count;
};
struct MessageTimer {
  unsigned long long start, end;
  bool active;
};
struct QueuedMessageModel {
  void *model;
  MessageQueue queue;
  MessageSlot current;
  BoolSlot general, first, third;
  MessageTimer timer;
  BSSpinLock lock;
};
extern void BSTValueEventSource_ClearValue(MessageSlot *);
extern void BSTValueEventSource_SetValue(MessageSlot *, Message *);
extern unsigned long long DAT_145b5b6d8;
extern unsigned DAT_143730058;
void HUDPerkVaultBoyModel_UpdateHUDModel(QueuedMessageModel *model) {
  bool first = model->current.hasValue() &&
               (model->current.value.first || model->current.value.second);
  bool third = model->current.hasValue() && model->current.value.third;
  bool general = model->current.hasValue() && !first && !third;
  bool showFirst = model->first.isSet();
  bool showThird = model->third.isSet();
  bool showGeneral = model->general.isSet();
  if ((first && !showFirst) || (third && !showThird) ||
      (general && !showGeneral)) {
    BSTValueEventSource_ClearValue(&model->current);
    unsigned duration = DAT_143730058;
    model->timer.start = DAT_145b5b6d8;
    model->timer.end = DAT_145b5b6d8 + duration;
    model->timer.active = true;
  }
  if (model->timer.active) {
    if (DAT_145b5b6d8 >= model->timer.end)
      model->timer.active = false;
    if (model->timer.active)
      return;
  }
  if (!model->current.hasValue()) {
    QueueLock guard(model->lock);
    if (model->queue.count) {
      BSTValueEventSource_SetValue(&model->current, model->queue.read);
      MessageQueue &queue = model->queue;
      BSFixedString_dtor(&queue.read->text);
      if (++queue.read >= queue.head->messages + 32) {
        MessageQueue::Page *next = queue.head->next;
        if (queue.head == queue.tail) {
          queue.write = 0;
          queue.read = 0;
          queue.tailLink = &queue.head;
          queue.tail = 0;
        } else
          queue.read = next->messages;
        queue.head->next = queue.spare;
        queue.spare = queue.head;
        queue.head = next;
      }
      --queue.count;
    }
    guard.release();
  }
}
}   // namespace f4m_140a7aee0

// @f4 0x140a7b220
// HUDPerkVaultBoyModel::ProcessEvent   hudperkvaultboymodel.cpp:83
namespace f4m_140a7b230 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Item_140a7b230 {
    void* str;
    void* ptr8;
    uint8_t b10;
    uint8_t b11;
    uint8_t b12;
};

struct Obj_140a7b230 {
    uint8_t unk00[8];
    uint8_t sub8[0xc8];
    BSSpinLock lock;
};

extern "C" {
Item_140a7b230* BSTObjectArena_Reserve(void* sub8);
void BSFixedString_ctor(void* dst, const void* src);
}

void* HUDPerkVaultBoyModel_ProcessEvent(Obj_140a7b230* self, const Item_140a7b230* src) {
    LockGuard guard(&self->lock);
    Item_140a7b230* dst = BSTObjectArena_Reserve(self->sub8);
    if (dst) {
        BSFixedString_ctor(&dst->str, &src->str);
        dst->ptr8 = src->ptr8;
        dst->b10 = src->b10;
        dst->b11 = src->b11;
        dst->b12 = src->b12;
    }
    return 0;
}
}   // namespace f4m_140a7b230

// @f4 0x140a7b2e0
// <lambda_486da62befa93a932415dda894b7374c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a7b2f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_486da62b_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a7b2f0

// @f4 0x140a7b360
// <lambda_81f865fd2e5b4bcf776bf67d10cfc8a9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a7b370 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_81f865fd_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a7b370

// @f4 0x140a7b3f0
// <lambda_61552c9b4e6fbe5c815391550ec1d441>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a7b400 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a7b400 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a7b400 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a7b400* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140a7b400* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_61552c9b_op_call(void* context, Entry140a7b400** item)
{
    EntryManager140a7b400* manager = DAT_1438ccfd0;
    Entry140a7b400* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a7b400

// @f4 0x140a7b440
// <lambda_61552c9b4e6fbe5c815391550ec1d441>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a7b450 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_61552c9b(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a7b450

// @f4 0x140a7b4c0
// <lambda_0bb7c2cfe3f09c98213c2cd7212e5232>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a7b4d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_0bb7c2cf_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a7b4d0

// @f4 0x140a7b4e0
// <lambda_0bb7c2cfe3f09c98213c2cd7212e5232>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a7b4f0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_0bb7c2cf(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a7b4f0

// @f4 0x140a7e140
// HUDPerkVaultBoyModel::`scalar deleting destructor'
namespace f4m_140a7e150 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDPerkVaultBoyModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDPerkVaultBoyModel_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDPerkVaultBoyModel_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a7e150

// @f4 0x142a804b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a804c0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a804c0

// @f4 0x142a804e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a804f0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a804f0

// @f4 0x142a804f0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a80500 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a80500()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a80500

// @f4 0x142a80540
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a80550 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a80550

// @f4 0x142a80550
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a80560 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a80560

// @f4 0x142a80560
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a80570 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a80570

// @f4 0x142bca7f0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bca800 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bca800() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bca800

// @f4 0x142bca850
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bca860 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bca860

// @f4 0x142bca860
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bca870 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bca870
