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

// @f4 0x140a7b650
// Find<BSTEventSink<HUDPerkVaultBoyData> *,ArrayEqualFunctor<BSTEventSink<HUDPerkVaultBoyData> *,BSTEventSink<HUDPerkVaultBoyData> *>,BSTArrayHeapAllocator,BSTEventSink<HUDPerkVaultBoyData> *>   bstarrayalg.h:197
namespace f4m_140a7b660 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a7b660

// @f4 0x140a7b6a0
// Find<BSTEventSink<HUDPerkVaultBoyData> *,BSTArrayHeapAllocator,BSTEventSink<HUDPerkVaultBoyData> *>   bstarrayalg.h:220
namespace f4m_140a7b6b0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a7b6b0

// @f4 0x140a7b6f0
// Find<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> > *,BSTEventSink<BSTValueRequestE   bstarrayalg.h:197
namespace f4m_140a7b700 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a7b700

// @f4 0x140a7b740
// Find<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> > *>   bstarrayalg.h:220
namespace f4m_140a7b750 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a7b750

// @f4 0x140a7b790
// Find<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim> > *,BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim> > *>   bstarrayalg.h:197
namespace f4m_140a7b7a0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_5(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a7b7a0

// @f4 0x140a7b7e0
// Find<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim> > *>   bstarrayalg.h:220
namespace f4m_140a7b7f0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_6(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a7b7f0

// @f4 0x140a7b830
// Find<BSTEventSink<ShowingDialogueSpeechChallengeAnim> *,ArrayEqualFunctor<BSTEventSink<ShowingDialogueSpeechChallengeAnim> *,BSTEventSink<ShowingDialogueSpeechChallengeAnim> *>,BSTArrayHeapAllocator,B   bstarrayalg.h:197
namespace f4m_140a7b840 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_7(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a7b840

// @f4 0x140a7b880
// Find<BSTEventSink<ShowingDialogueSpeechChallengeAnim> *,BSTArrayHeapAllocator,BSTEventSink<ShowingDialogueSpeechChallengeAnim> *>   bstarrayalg.h:220
namespace f4m_140a7b890 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_8(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a7b890

// @f4 0x140a7b8d0
// Find<BSTEventSink<ShowingVATSCritAnim> *,ArrayEqualFunctor<BSTEventSink<ShowingVATSCritAnim> *,BSTEventSink<ShowingVATSCritAnim> *>,BSTArrayHeapAllocator,BSTEventSink<ShowingVATSCritAnim> *>   bstarrayalg.h:197
namespace f4m_140a7b8e0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_9(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a7b8e0

// @f4 0x140a7b920
// Find<BSTEventSink<ShowingVATSCritAnim> *,BSTArrayHeapAllocator,BSTEventSink<ShowingVATSCritAnim> *>   bstarrayalg.h:220
namespace f4m_140a7b930 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_10(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a7b930

// @f4 0x140a7b970
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a7b980 {
extern unsigned char DAT_145a653a0[];
extern void* DAT_145a65370;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDM_InitSDM(void* apArg1)
{
    if (DAT_145a65370 == 0)
    {
        DAT_145a65370 = BSTGlobalEvent_EventSource_ctor(DAT_145a653a0, apArg1);
    }
}
}   // namespace f4m_140a7b980

// @f4 0x140a7b9a0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a7b9b0 {
extern unsigned char DAT_145a65560[];
extern void* DAT_145a65390;
void* BSTGlobalEvent_EventSource_ctor_2(void*, void*);

void BSTSingletonSDM_InitSDM_2(void* apArg1)
{
    if (DAT_145a65390 == 0)
    {
        DAT_145a65390 = BSTGlobalEvent_EventSource_ctor_2(DAT_145a65560, apArg1);
    }
}
}   // namespace f4m_140a7b9b0

// @f4 0x140a7b9d0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim> >,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a7b9e0 {
extern unsigned char DAT_145a65480[];
extern void* DAT_145a65380;
void* BSTGlobalEvent_EventSource_ctor_3(void*, void*);

void BSTSingletonSDM_InitSDM_3(void* apArg1)
{
    if (DAT_145a65380 == 0)
    {
        DAT_145a65380 = BSTGlobalEvent_EventSource_ctor_3(DAT_145a65480, apArg1);
    }
}
}   // namespace f4m_140a7b9e0

// @f4 0x140a7ba00
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a7ba10 {
extern unsigned char DAT_145a654f0[];
extern void* DAT_145a65388;
void* BSTGlobalEvent_EventSource_ctor_4(void*, void*);

void BSTSingletonSDM_InitSDM_4(void* apArg1)
{
    if (DAT_145a65388 == 0)
    {
        DAT_145a65388 = BSTGlobalEvent_EventSource_ctor_4(DAT_145a654f0, apArg1);
    }
}
}   // namespace f4m_140a7ba10

// @f4 0x140a7ba30
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingVATSCritAnim>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a7ba40 {
extern unsigned char DAT_145a65410[];
extern void* DAT_145a65378;
void* BSTGlobalEvent_EventSource_ctor_5(void*, void*);

void BSTSingletonSDM_InitSDM_5(void* apArg1)
{
    if (DAT_145a65378 == 0)
    {
        DAT_145a65378 = BSTGlobalEvent_EventSource_ctor_5(DAT_145a65410, apArg1);
    }
}
}   // namespace f4m_140a7ba40

// @f4 0x140a7ba60
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDPerkVaultBoyData> > > >::InitSDM<BSTGlobalEvent::KillSDME   bstsingleton.h:111
namespace f4m_140a7ba70 {
extern unsigned char DAT_145a653a0[];
extern void* DAT_145a65370;
void* BSTGlobalEvent_EventSource_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM(void* apArg1)
{
    if (DAT_145a65370 == 0)
    {
        DAT_145a65370 = BSTGlobalEvent_EventSource_ctor(DAT_145a653a0, apArg1);
    }
}
}   // namespace f4m_140a7ba70

// @f4 0x140a7ba90
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<S   bstsingleton.h:111
namespace f4m_140a7baa0 {
extern unsigned char DAT_145a65560[];
extern void* DAT_145a65390;
void* BSTGlobalEvent_EventSource_ctor_2(void*, void*);

void BSTSingletonSDMBase_InitSDM_2(void* apArg1)
{
    if (DAT_145a65390 == 0)
    {
        DAT_145a65390 = BSTGlobalEvent_EventSource_ctor_2(DAT_145a65560, apArg1);
    }
}
}   // namespace f4m_140a7baa0

// @f4 0x140a7bac0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritA   bstsingleton.h:111
namespace f4m_140a7bad0 {
extern unsigned char DAT_145a65480[];
extern void* DAT_145a65380;
void* BSTGlobalEvent_EventSource_ctor_3(void*, void*);

void BSTSingletonSDMBase_InitSDM_3(void* apArg1)
{
    if (DAT_145a65380 == 0)
    {
        DAT_145a65380 = BSTGlobalEvent_EventSource_ctor_3(DAT_145a65480, apArg1);
    }
}
}   // namespace f4m_140a7bad0

// @f4 0x140a7baf0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim> > > >::In   bstsingleton.h:111
namespace f4m_140a7bb00 {
extern unsigned char DAT_145a654f0[];
extern void* DAT_145a65388;
void* BSTGlobalEvent_EventSource_ctor_4(void*, void*);

void BSTSingletonSDMBase_InitSDM_4(void* apArg1)
{
    if (DAT_145a65388 == 0)
    {
        DAT_145a65388 = BSTGlobalEvent_EventSource_ctor_4(DAT_145a654f0, apArg1);
    }
}
}   // namespace f4m_140a7bb00

// @f4 0x140a7bb20
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingVATSCritAnim>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingVATSCritAnim> > > >::InitSDM<BSTGlobalEvent::KillSDME   bstsingleton.h:111
namespace f4m_140a7bb30 {
extern unsigned char DAT_145a65410[];
extern void* DAT_145a65378;
void* BSTGlobalEvent_EventSource_ctor_5(void*, void*);

void BSTSingletonSDMBase_InitSDM_5(void* apArg1)
{
    if (DAT_145a65378 == 0)
    {
        DAT_145a65378 = BSTGlobalEvent_EventSource_ctor_5(DAT_145a65410, apArg1);
    }
}
}   // namespace f4m_140a7bb30

// @f4 0x140a7bb50
// IsInArray<BSTEventSink<HUDPerkVaultBoyData> *,ArrayEqualFunctor<BSTEventSink<HUDPerkVaultBoyData> *,BSTEventSink<HUDPerkVaultBoyData> *>,BSTArrayHeapAllocator,BSTEventSink<HUDPerkVaultBoyData> *>   bstarrayalg.h:305
namespace f4m_140a7bb60 {
struct BSTEventSinkHUDPerkVaultBoyData;  // BSTEventSink<HUDPerkVaultBoyData>

// BSTArray<BSTEventSink<HUDPerkVaultBoyData>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoyDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HUDPerkVaultBoyData>*, BSTEventSink<HUDPerkVaultBoyData>*>: tells whether two items are the same.
struct BSTEventSinkHUDPerkVaultBoyDataEqualFunctor {
    bool operator()(const BSTEventSinkHUDPerkVaultBoyData* a, const BSTEventSinkHUDPerkVaultBoyData* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkHUDPerkVaultBoyDataPtrArray& array, BSTEventSinkHUDPerkVaultBoyData*& key, BSTEventSinkHUDPerkVaultBoyDataEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkHUDPerkVaultBoyData**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a7bb60

// @f4 0x140a7bbb0
// IsInArray<BSTEventSink<HUDPerkVaultBoyData> *,BSTArrayHeapAllocator,BSTEventSink<HUDPerkVaultBoyData> *>   bstarrayalg.h:310
namespace f4m_140a7bbc0 {
struct BSTEventSinkHUDPerkVaultBoyData;  // BSTEventSink<HUDPerkVaultBoyData>

// BSTArray<BSTEventSink<HUDPerkVaultBoyData>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoyDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkHUDPerkVaultBoyDataPtrArray& array, BSTEventSinkHUDPerkVaultBoyData*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkHUDPerkVaultBoyData**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a7bbc0

// @f4 0x140a7bc10
// IsInArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> > *,BSTEventSink<BSTValueReq   bstarrayalg.h:305
namespace f4m_140a7bc20 {
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*, BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim* a, const BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray& array, BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim*& key, BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a7bc20

// @f4 0x140a7bc70
// IsInArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> > *>   bstarrayalg.h:310
namespace f4m_140a7bc80 {
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray& array, BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a7bc80

// @f4 0x140a7bcd0
// IsInArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim> > *,ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim> > *,BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>   bstarrayalg.h:305
namespace f4m_140a7bce0 {
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*, BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnimEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventShowingVATSCritAnim* a, const BSTEventSinkBSTValueRequestEventShowingVATSCritAnim* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray& array, BSTEventSinkBSTValueRequestEventShowingVATSCritAnim*& key, BSTEventSinkBSTValueRequestEventShowingVATSCritAnimEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventShowingVATSCritAnim**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a7bce0

// @f4 0x140a7bd30
// IsInArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim> > *,BSTArrayHeapAllocator,BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim> > *>   bstarrayalg.h:310
namespace f4m_140a7bd40 {
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray& array, BSTEventSinkBSTValueRequestEventShowingVATSCritAnim*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventShowingVATSCritAnim**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a7bd40

// @f4 0x140a7bd90
// IsInArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim> *,ArrayEqualFunctor<BSTEventSink<ShowingDialogueSpeechChallengeAnim> *,BSTEventSink<ShowingDialogueSpeechChallengeAnim> *>,BSTArrayHeapAlloca   bstarrayalg.h:305
namespace f4m_140a7bda0 {
struct BSTEventSinkShowingDialogueSpeechChallengeAnim;  // BSTEventSink<ShowingDialogueSpeechChallengeAnim>

// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ShowingDialogueSpeechChallengeAnim>*, BSTEventSink<ShowingDialogueSpeechChallengeAnim>*>: tells whether two items are the same.
struct BSTEventSinkShowingDialogueSpeechChallengeAnimEqualFunctor {
    bool operator()(const BSTEventSinkShowingDialogueSpeechChallengeAnim* a, const BSTEventSinkShowingDialogueSpeechChallengeAnim* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray& array, BSTEventSinkShowingDialogueSpeechChallengeAnim*& key, BSTEventSinkShowingDialogueSpeechChallengeAnimEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkShowingDialogueSpeechChallengeAnim**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a7bda0

// @f4 0x140a7bdf0
// IsInArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim> *,BSTArrayHeapAllocator,BSTEventSink<ShowingDialogueSpeechChallengeAnim> *>   bstarrayalg.h:310
namespace f4m_140a7be00 {
struct BSTEventSinkShowingDialogueSpeechChallengeAnim;  // BSTEventSink<ShowingDialogueSpeechChallengeAnim>

// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray& array, BSTEventSinkShowingDialogueSpeechChallengeAnim*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkShowingDialogueSpeechChallengeAnim**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a7be00

// @f4 0x140a7be50
// IsInArray<BSTEventSink<ShowingVATSCritAnim> *,ArrayEqualFunctor<BSTEventSink<ShowingVATSCritAnim> *,BSTEventSink<ShowingVATSCritAnim> *>,BSTArrayHeapAllocator,BSTEventSink<ShowingVATSCritAnim> *>   bstarrayalg.h:305
namespace f4m_140a7be60 {
struct BSTEventSinkShowingVATSCritAnim;  // BSTEventSink<ShowingVATSCritAnim>

// BSTArray<BSTEventSink<ShowingVATSCritAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ShowingVATSCritAnim>*, BSTEventSink<ShowingVATSCritAnim>*>: tells whether two items are the same.
struct BSTEventSinkShowingVATSCritAnimEqualFunctor {
    bool operator()(const BSTEventSinkShowingVATSCritAnim* a, const BSTEventSinkShowingVATSCritAnim* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkShowingVATSCritAnimPtrArray& array, BSTEventSinkShowingVATSCritAnim*& key, BSTEventSinkShowingVATSCritAnimEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkShowingVATSCritAnim**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a7be60

// @f4 0x140a7beb0
// IsInArray<BSTEventSink<ShowingVATSCritAnim> *,BSTArrayHeapAllocator,BSTEventSink<ShowingVATSCritAnim> *>   bstarrayalg.h:310
namespace f4m_140a7bec0 {
struct BSTEventSinkShowingVATSCritAnim;  // BSTEventSink<ShowingVATSCritAnim>

// BSTArray<BSTEventSink<ShowingVATSCritAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkShowingVATSCritAnimPtrArray& array, BSTEventSinkShowingVATSCritAnim*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkShowingVATSCritAnim**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a7bec0

// @f4 0x140a7bf10
// BSTGlobalEvent::Notify<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> >   bstglobalevent.h:86
namespace f4m_140a7bf20 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a65390;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a65560;
Owner* BSTGlobalEvent_EventSource_ctor_2(Pool* pool, Part* part);
void BSTEventSource_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify(Item* item)
{
    if (!DAT_145a65390)
        DAT_145a65390 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a65560, &DAT_1458cec18->part);
    BSTEventSource_Notify(&DAT_145a65390->part, item);
}
}   // namespace f4m_140a7bf20

// @f4 0x140a7bf60
// BSTGlobalEvent::Notify<BSTValueRequestEvent<ShowingPerkVaultBoyState> >   bstglobalevent.h:86
namespace f4m_140a7bf70 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a65190;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a651b0;
Owner* BSTGlobalEvent_EventSource_ctor_6(Pool* pool, Part* part);
void BSTEventSource_Notify_2(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_2(Item* item)
{
    if (!DAT_145a65190)
        DAT_145a65190 = BSTGlobalEvent_EventSource_ctor_6(&DAT_145a651b0, &DAT_1458cec18->part);
    BSTEventSource_Notify_2(&DAT_145a65190->part, item);
}
}   // namespace f4m_140a7bf70

// @f4 0x140a7bfb0
// BSTGlobalEvent::Notify<BSTValueRequestEvent<ShowingVATSCritAnim> >   bstglobalevent.h:86
namespace f4m_140a7bfc0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a65380;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a65480;
Owner* BSTGlobalEvent_EventSource_ctor_3(Pool* pool, Part* part);
void BSTEventSource_Notify_3(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_3(Item* item)
{
    if (!DAT_145a65380)
        DAT_145a65380 = BSTGlobalEvent_EventSource_ctor_3(&DAT_145a65480, &DAT_1458cec18->part);
    BSTEventSource_Notify_3(&DAT_145a65380->part, item);
}
}   // namespace f4m_140a7bfc0

// @f4 0x140a7c000
// BSTGlobalEvent::Notify<HUDPerkVaultBoySwfDisplayEvent>   bstglobalevent.h:86
namespace f4m_140a7c010 {
struct Manager140a7c010 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a7c010 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a7c010* DAT_145a65198;
extern Source140a7c010* DAT_1458cec18;
extern char DAT_145a65220[];
Manager140a7c010* BSTGlobalEvent_EventSource_ctor_7(void* storage, void* source);
void BSTEventSource_Notify_4(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_4(void* item)
{
    Manager140a7c010* manager = DAT_145a65198;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_7(DAT_145a65220, DAT_1458cec18->data);
        DAT_145a65198 = manager;
    }
    BSTEventSource_Notify_4(manager->items, item);
}
}   // namespace f4m_140a7c010

// @f4 0x140a7c190
// BSTGlobalEvent::RegisterSink<ShowingVATSCritAnim>   bstglobalevent.h:58
namespace f4m_140a7c1a0 {
struct Manager140a7c1a0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a7c1a0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a7c1a0* DAT_145a65378;
extern Source140a7c1a0* DAT_1458cec18;
extern char DAT_145a65410[];
Manager140a7c1a0* BSTGlobalEvent_EventSource_ctor_5(void* storage, void* source);
void BSTEventSource_RegisterSink_2(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_RegisterSink(void* item)
{
    Manager140a7c1a0* manager = DAT_145a65378;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_5(DAT_145a65410, DAT_1458cec18->data);
        DAT_145a65378 = manager;
    }
    BSTEventSource_RegisterSink_2(manager->items, item);
}
}   // namespace f4m_140a7c1a0

// @f4 0x140a7c280
// BSTArray<BSTEventSink<HUDPerkVaultBoyData> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<HUDPerkVaultBoyData> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a7c290 {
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
}   // namespace f4m_140a7c290

// @f4 0x140a7c2a0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> > *,BSTArrayHe   bstarray.inl:43
namespace f4m_140a7c2b0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a7c2b0

// @f4 0x140a7c2c0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim> > *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim> > *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a7c2d0 {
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
}   // namespace f4m_140a7c2d0

// @f4 0x140a7c2e0
// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a7c2f0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a7c2f0

// @f4 0x140a7c300
// BSTArray<BSTEventSink<ShowingVATSCritAnim> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<ShowingVATSCritAnim> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a7c310 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_5(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140a7c310

// @f4 0x140a7c3f0
// BSTEventSource<HUDPerkVaultBoyData>::BSTEventSource<HUDPerkVaultBoyData>   bstevent.h:126
namespace f4m_140a7c400 {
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
struct LockedLists140A7C400 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A7C400();
};

// Starts unlocked with empty lists.
LockedLists140A7C400::LockedLists140A7C400() : flag(false)
{
}
}   // namespace f4m_140a7c400

// @f4 0x140a7c460
// BSTEventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> >::BSTEventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> >   bstevent.h:126
namespace f4m_140a7c470 {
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
struct LockedLists140A7C470 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A7C470();
};

// Starts unlocked with empty lists.
LockedLists140A7C470::LockedLists140A7C470() : flag(false)
{
}
}   // namespace f4m_140a7c470

// @f4 0x140a7c4d0
// BSTEventSource<BSTValueRequestEvent<ShowingVATSCritAnim> >::BSTEventSource<BSTValueRequestEvent<ShowingVATSCritAnim> >   bstevent.h:126
namespace f4m_140a7c4e0 {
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
struct LockedLists140A7C4E0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A7C4E0();
};

// Starts unlocked with empty lists.
LockedLists140A7C4E0::LockedLists140A7C4E0() : flag(false)
{
}
}   // namespace f4m_140a7c4e0

// @f4 0x140a7c540
// BSTEventSource<ShowingDialogueSpeechChallengeAnim>::BSTEventSource<ShowingDialogueSpeechChallengeAnim>   bstevent.h:126
namespace f4m_140a7c550 {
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
struct LockedLists140A7C550 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A7C550();
};

// Starts unlocked with empty lists.
LockedLists140A7C550::LockedLists140A7C550() : flag(false)
{
}
}   // namespace f4m_140a7c550

// @f4 0x140a7c5b0
// BSTEventSource<ShowingVATSCritAnim>::BSTEventSource<ShowingVATSCritAnim>   bstevent.h:126
namespace f4m_140a7c5c0 {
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
struct LockedLists140A7C5C0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A7C5C0();
};

// Starts unlocked with empty lists.
LockedLists140A7C5C0::LockedLists140A7C5C0() : flag(false)
{
}
}   // namespace f4m_140a7c5c0

// @f4 0x140a7c640
// BSTOptional<HUDPerkVaultBoyData>::BSTOptional<HUDPerkVaultBoyData>   bstoptional.h:155
namespace f4m_140a7c650 {
extern "C" void BSFixedString_ctor(void* self, const void* other);

struct BSFixedString_140a7c650 {
    void* unk00;
    uint64_t unk08;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t pad13;
    uint32_t unk14;
    uint8_t unk18;
};

extern "C" BSFixedString_140a7c650* BSTOptional_ctor(BSFixedString_140a7c650* self, const BSFixedString_140a7c650* other)
{
    self->unk18 = 0;
    BSFixedString_ctor(self, other);
    self->unk08 = other->unk08;
    self->unk10 = other->unk10;
    self->unk11 = other->unk11;
    self->unk12 = other->unk12;
    self->unk18 = 1;
    return self;
}
}   // namespace f4m_140a7c650

// @f4 0x140a7c8c0
// BSTValueEvent<HUDPerkVaultBoyData>::BSTValueEvent<HUDPerkVaultBoyData>   bstvalueevent.h:133
namespace f4m_140a7c8d0 {
extern "C" void BSFixedString_ctor(void* self, const void* other);

struct BSFixedString_140a7c650 {
    void* unk00;
    uint64_t unk08;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t pad13;
    uint32_t unk14;
    uint8_t unk18;
};

extern "C" BSFixedString_140a7c650* BSTValueEvent_ctor(BSFixedString_140a7c650* self, const BSFixedString_140a7c650* other)
{
    self->unk18 = 0;
    BSFixedString_ctor(self, other);
    self->unk08 = other->unk08;
    self->unk10 = other->unk10;
    self->unk11 = other->unk11;
    self->unk12 = other->unk12;
    self->unk18 = 1;
    return self;
}
}   // namespace f4m_140a7c8d0

// @f4 0x140a7c920
// BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>::BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>   bstvalueevent.h:192
namespace f4m_140a7c930 {
// Value event ShowingDialogueSpeechChallengeAnim.  src: RTTI
class ShowingDialogueSpeechChallengeAnim {
public:
    bool value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and its flags.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false), requested(false) {}

    T value;
    bool hasValue;
    bool requested;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a65388;
extern GlobalEventSourceHolder* DAT_145a65390;
extern char DAT_145a654f0[];
extern char DAT_145a65560[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_4(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_2(void* buffer, void* manager);
void BSTEventSource_RegisterSink_3(void* source, BSTEventSink<ShowingDialogueSpeechChallengeAnim>* sink);
void BSTEventSource_Notify(void* source, BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>* event);

template <>
BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a65388;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ctor_4(DAT_145a654f0, DAT_1458cec18 + 0x10);
        DAT_145a65388 = holder;
    }
    BSTEventSource_RegisterSink_3(holder->source, this);

    BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a65390;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_2(DAT_145a65560, DAT_1458cec18 + 0x10);
        DAT_145a65390 = requestHolder;
    }
    BSTEventSource_Notify(requestHolder->source, &request);
}
}   // namespace f4m_140a7c930

// @f4 0x140a7c9d0
// BSTValueEventSink<ShowingPerkVaultBoyState>::BSTValueEventSink<ShowingPerkVaultBoyState>   bstvalueevent.h:192
namespace f4m_140a7c9e0 {
// Value event ShowingPerkVaultBoyState.  src: RTTI
class ShowingPerkVaultBoyState {
public:
    bool value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and its flags.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false), requested(false) {}

    T value;
    bool hasValue;
    bool requested;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a651a8;
extern GlobalEventSourceHolder* DAT_145a65190;
extern char DAT_145a65300[];
extern char DAT_145a651b0[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_8(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_6(void* buffer, void* manager);
void BSTEventSource_RegisterSink_4(void* source, BSTEventSink<ShowingPerkVaultBoyState>* sink);
void BSTEventSource_Notify_2(void* source, BSTValueRequestEvent<ShowingPerkVaultBoyState>* event);

template <>
BSTValueEventSink<ShowingPerkVaultBoyState>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a651a8;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ctor_8(DAT_145a65300, DAT_1458cec18 + 0x10);
        DAT_145a651a8 = holder;
    }
    BSTEventSource_RegisterSink_4(holder->source, this);

    BSTValueRequestEvent<ShowingPerkVaultBoyState> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a65190;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_6(DAT_145a651b0, DAT_1458cec18 + 0x10);
        DAT_145a65190 = requestHolder;
    }
    BSTEventSource_Notify_2(requestHolder->source, &request);
}
}   // namespace f4m_140a7c9e0

// @f4 0x140a7ca80
// BSTValueEventSink<ShowingVATSCritAnim>::BSTValueEventSink<ShowingVATSCritAnim>   bstvalueevent.h:192
namespace f4m_140a7ca90 {
// Value event ShowingVATSCritAnim.  src: RTTI
class ShowingVATSCritAnim {
public:
    bool value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and its flags.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false), requested(false) {}

    T value;
    bool hasValue;
    bool requested;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a65378;
extern GlobalEventSourceHolder* DAT_145a65380;
extern char DAT_145a65410[];
extern char DAT_145a65480[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_5(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_3(void* buffer, void* manager);
void BSTEventSource_RegisterSink_2(void* source, BSTEventSink<ShowingVATSCritAnim>* sink);
void BSTEventSource_Notify_3(void* source, BSTValueRequestEvent<ShowingVATSCritAnim>* event);

template <>
BSTValueEventSink<ShowingVATSCritAnim>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a65378;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ctor_5(DAT_145a65410, DAT_1458cec18 + 0x10);
        DAT_145a65378 = holder;
    }
    BSTEventSource_RegisterSink_2(holder->source, this);

    BSTValueRequestEvent<ShowingVATSCritAnim> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a65380;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_3(DAT_145a65480, DAT_1458cec18 + 0x10);
        DAT_145a65380 = requestHolder;
    }
    BSTEventSource_Notify_3(requestHolder->source, &request);
}
}   // namespace f4m_140a7ca90

// @f4 0x140a7cb30
// BSTValueEventSource<HUDPerkVaultBoySwfDisplayEvent>::BSTValueEventSource<HUDPerkVaultBoySwfDisplayEvent>   bstvalueevent.h:323
namespace f4m_140a7cb40 {
extern "C" void* DAT_142d17d90[];
extern "C" uint8_t* DAT_145a651a0;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a65290[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_9(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_RegisterSink_5(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_BroadcastEvent(void* self);

struct LockFields_140a7cb40 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140a7cb40() : owningThread(0), lockCount(0) {}
};

struct PadBase_140a7cb40 {
    uint8_t pad00[0x18];
    uint8_t flag;
    PadBase_140a7cb40() { flag = 0; }
};

struct EventSink_140a7cb40 {
    void* vtbl;
    EventSink_140a7cb40() { vtbl = DAT_142d17d90; }
};

struct EventSource_140a7cb40 : EventSink_140a7cb40, PadBase_140a7cb40 {
    uint8_t pad_mid[0x7];
    LockFields_140a7cb40 lock;
    EventSource_140a7cb40();
};

// Constructs the 7_BSTValueEventSource_VHUDPerkVaultBoySwfDisplay value event source and registers it with its manager.
// src: reasoned name
EventSource_140a7cb40::EventSource_140a7cb40()
{
    if (!DAT_145a651a0) {
        DAT_145a651a0 = BSTGlobalEvent_EventSource_ctor_9(DAT_145a65290, DAT_1458cec18 + 0x10);
    }
    BSTEventSource_RegisterSink_5(DAT_145a651a0 + 0x10, this);
    BSTValueEventSource_BroadcastEvent(this);
}
}   // namespace f4m_140a7cb40

// @f4 0x140a7cf70
// HUDPerkVaultBoySwfDisplayEvent::HUDPerkVaultBoySwfDisplayEvent   hudevents.h:213
namespace f4m_140a7cf80 {
extern "C" void BSFixedString_ctor(void* self, const void* other);

struct BSFixedString_140a7c650 {
    void* unk00;
    uint64_t unk08;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t pad13;
    uint32_t unk14;
    uint8_t unk18;
};

extern "C" BSFixedString_140a7c650* HUDPerkVaultBoySwfDisplayEvent_ctor(BSFixedString_140a7c650* self, const BSFixedString_140a7c650* other)
{
    self->unk18 = 0;
    BSFixedString_ctor(self, other);
    self->unk08 = other->unk08;
    self->unk10 = other->unk10;
    self->unk11 = other->unk11;
    self->unk12 = other->unk12;
    self->unk18 = 1;
    return self;
}
}   // namespace f4m_140a7cf80

// @f4 0x140a7cff0
// BSTArray<BSTEventSink<HUDPerkVaultBoyData> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<HUDPerkVaultBoyData> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a7d000 {
struct BSTEventSinkHUDPerkVaultBoyData;  // BSTEventSink<HUDPerkVaultBoyData>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDPerkVaultBoyData>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoyDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDPerkVaultBoyDataPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a7d000

// @f4 0x140a7d030
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> > *,BSTArrayH   bstarray.inl:155
namespace f4m_140a7d040 {
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a7d040

// @f4 0x140a7d070
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim> > *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim> > *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a7d080 {
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a7d080

// @f4 0x140a7d0b0
// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a7d0c0 {
struct BSTEventSinkShowingDialogueSpeechChallengeAnim;  // BSTEventSink<ShowingDialogueSpeechChallengeAnim>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a7d0c0

// @f4 0x140a7d0f0
// BSTArray<BSTEventSink<ShowingVATSCritAnim> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<ShowingVATSCritAnim> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a7d100 {
struct BSTEventSinkShowingVATSCritAnim;  // BSTEventSink<ShowingVATSCritAnim>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ShowingVATSCritAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkShowingVATSCritAnimPtrArray::BSTArray_dtor_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a7d100

// @f4 0x140a7d200
// BSTEventSource<HUDPerkVaultBoyData>::~BSTEventSource<HUDPerkVaultBoyData>
namespace f4m_140a7d210 {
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
void BSTEventSource_dtor(Object* object) {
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
}   // namespace f4m_140a7d210

// @f4 0x140a7d2a0
// BSTEventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> >::~BSTEventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> >
namespace f4m_140a7d2b0 {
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
}   // namespace f4m_140a7d2b0

// @f4 0x140a7d340
// BSTEventSource<BSTValueRequestEvent<ShowingVATSCritAnim> >::~BSTEventSource<BSTValueRequestEvent<ShowingVATSCritAnim> >
namespace f4m_140a7d350 {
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
void BSTEventSource_dtor_3(Object* object) {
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
}   // namespace f4m_140a7d350

// @f4 0x140a7d3e0
// BSTEventSource<ShowingDialogueSpeechChallengeAnim>::~BSTEventSource<ShowingDialogueSpeechChallengeAnim>
namespace f4m_140a7d3f0 {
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
}   // namespace f4m_140a7d3f0

// @f4 0x140a7d480
// BSTEventSource<ShowingVATSCritAnim>::~BSTEventSource<ShowingVATSCritAnim>
namespace f4m_140a7d490 {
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
void BSTEventSource_dtor_5(Object* object) {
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
}   // namespace f4m_140a7d490

// @f4 0x140a7d520
// BSTObjectArena<HUDPerkVaultBoyData,BSTObjectArenaHeapAlloc,32>::~BSTObjectArena<HUDPerkVaultBoyData,BSTObjectArenaHeapAlloc,32>   bstobjectarena.h:149
namespace f4m_140a7d530 {
struct BSFixedString {
    const char* data;
    ~BSFixedString();
};
struct QueueElem_140a7d530 {
    BSFixedString name;
    uint64_t payload[2];
};

struct QueuePage_140a7d530 {
    QueueElem_140a7d530 items[32];
    QueuePage_140a7d530* next;
};

struct PagedQueue_140a7d530 {
    QueuePage_140a7d530* headPage;
    QueuePage_140a7d530** tailNextPtr;
    QueuePage_140a7d530* tailPage;
    QueuePage_140a7d530* freePages;
    QueueElem_140a7d530* writePtr;
    QueueElem_140a7d530* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_140a7d530* queue, QueuePage_140a7d530* page);

inline void PagedQueue_140a7d530::ReleaseHeadPage(bool freeMem) {
    QueuePage_140a7d530* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy BSFixedString-keyed paged queue entries and release all pages)
void DestroyPagedQueue_140a7d530(PagedQueue_140a7d530* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140a7d530();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 32) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage_140a7d530* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_140a7d530

// @f4 0x140a7d710
// BSTValueEvent<HUDPerkVaultBoyData>::~BSTValueEvent<HUDPerkVaultBoyData>
namespace f4m_140a7d720 {
class NiAVObject {
public:
    uint8_t pad0[0x18];
    uint8_t unk18;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTValueEvent_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk18 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk18 = 0;
    }
}
}   // namespace f4m_140a7d720

// @f4 0x140a7d730
// BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>::~BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>   bstvalueevent.h:201
namespace f4m_140a7d740 {
// BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_ShowingDialogueSpeechChallengeAnim {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<ShowingDialogueSpeechChallengeAnim> and of its base BSTEventSink<ShowingDialogueSpeechChallengeAnim> (src: RTTI)
extern const void* const DAT_142d17e20[];
extern const void* const DAT_142d17e08[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a65388;
// BSTEventSource<ShowingDialogueSpeechChallengeAnim>::UnregisterSink
void BSTEventSource_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<ShowingDialogueSpeechChallengeAnim> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_ShowingDialogueSpeechChallengeAnim(BSTValueEventSink_ShowingDialogueSpeechChallengeAnim* sink)
{
    sink->vtable = DAT_142d17e20;
    if (DAT_145a65388) {
        BSTEventSource_UnregisterSink(DAT_145a65388 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d17e08;
}
}   // namespace f4m_140a7d740

// @f4 0x140a7d780
// BSTValueEventSink<ShowingPerkVaultBoyState>::~BSTValueEventSink<ShowingPerkVaultBoyState>   bstvalueevent.h:201
namespace f4m_140a7d790 {
// BSTValueEventSink<ShowingPerkVaultBoyState>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_ShowingPerkVaultBoyState {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<ShowingPerkVaultBoyState> and of its base BSTEventSink<ShowingPerkVaultBoyState> (src: RTTI)
extern const void* const DAT_142d17dc0[];
extern const void* const DAT_142d17da8[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a651a8;
// BSTEventSource<ShowingPerkVaultBoyState>::UnregisterSink
void BSTEventSource_UnregisterSink_2(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<ShowingPerkVaultBoyState> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_ShowingPerkVaultBoyState(BSTValueEventSink_ShowingPerkVaultBoyState* sink)
{
    sink->vtable = DAT_142d17dc0;
    if (DAT_145a651a8) {
        BSTEventSource_UnregisterSink_2(DAT_145a651a8 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d17da8;
}
}   // namespace f4m_140a7d790

// @f4 0x140a7d7d0
// BSTValueEventSink<ShowingVATSCritAnim>::~BSTValueEventSink<ShowingVATSCritAnim>   bstvalueevent.h:201
namespace f4m_140a7d7e0 {
// BSTValueEventSink<ShowingVATSCritAnim>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_ShowingVATSCritAnim {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<ShowingVATSCritAnim> and of its base BSTEventSink<ShowingVATSCritAnim> (src: RTTI)
extern const void* const DAT_142d17df0[];
extern const void* const DAT_142d17dd8[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a65378;
// BSTEventSource<ShowingVATSCritAnim>::UnregisterSink
void BSTEventSource_UnregisterSink_3(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<ShowingVATSCritAnim> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_ShowingVATSCritAnim(BSTValueEventSink_ShowingVATSCritAnim* sink)
{
    sink->vtable = DAT_142d17df0;
    if (DAT_145a65378) {
        BSTEventSource_UnregisterSink_3(DAT_145a65378 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d17dd8;
}
}   // namespace f4m_140a7d7e0

// @f4 0x140a7d880
// BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>::~EventSource<HUDPerkVaultBoyData>
namespace f4m_140a7d890 {
extern const void* DAT_142c4b900[];
extern void* DAT_145a65370;
extern void BSTEventSource_dtor(void* state);

// src: RTTI BSTEventSink<BSTGlobalEvent::KillSDMEvent>; reasoned singleton cleanup name.
void DestroySingletonShutdownSinkState(void* object)
{
    BSTEventSource_dtor(static_cast<char*>(object) + 0x10);
    *static_cast<const void**>(object) = DAT_142c4b900;
    DAT_145a65370 = 0;
}
}   // namespace f4m_140a7d890

// @f4 0x140a7d8b0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> >::~EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> >
namespace f4m_140a7d8c0 {
struct RegisteredObject140a7d8c0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_2(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a65390;

void BSTGlobalEvent_EventSource_dtor(RegisteredObject140a7d8c0* self)
{
    BSTEventSource_dtor_2(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a65390 = nullptr;
}
}   // namespace f4m_140a7d8c0

// @f4 0x140a7d8e0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim> >::~EventSource<BSTValueRequestEvent<ShowingVATSCritAnim> >
namespace f4m_140a7d8f0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a65380;

struct EventSource140a7d8f0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_2();
};
// BSTEventSource destructor.
void BSTEventSource_dtor_3(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a7d8f0::BSTGlobalEvent_EventSource_dtor_2()
{
    BSTEventSource_dtor_3(source);
    vftable = DAT_142c4b900;
    DAT_145a65380 = NULL;
}
}   // namespace f4m_140a7d8f0

// @f4 0x140a7d910
// BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>::~EventSource<ShowingDialogueSpeechChallengeAnim>
namespace f4m_140a7d920 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a65388;

struct EventSource140a7d920 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_3();
};
// BSTEventSource destructor.
void BSTEventSource_dtor_4(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a7d920::BSTGlobalEvent_EventSource_dtor_3()
{
    BSTEventSource_dtor_4(source);
    vftable = DAT_142c4b900;
    DAT_145a65388 = NULL;
}
}   // namespace f4m_140a7d920

// @f4 0x140a7d940
// BSTGlobalEvent::EventSource<ShowingVATSCritAnim>::~EventSource<ShowingVATSCritAnim>
namespace f4m_140a7d950 {
struct RegisteredObject140a7d950 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_5(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a65378;

void BSTGlobalEvent_EventSource_dtor_4(RegisteredObject140a7d950* self)
{
    BSTEventSource_dtor_5(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a65378 = nullptr;
}
}   // namespace f4m_140a7d950

// @f4 0x140a7d9a0
// HUDPerkVaultBoySwfDisplayEvent::~HUDPerkVaultBoySwfDisplayEvent
namespace f4m_140a7d9b0 {
class NiAVObject {
public:
    uint8_t pad0[0x18];
    uint8_t unk18;
};

void BSFixedString_dtor(NiAVObject* object);

void HUDPerkVaultBoySwfDisplayEvent_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk18 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk18 = 0;
    }
}
}   // namespace f4m_140a7d9b0

// @f4 0x140a7db20
// BSTEventSink<HUDPerkVaultBoyData>::`scalar deleting destructor'
namespace f4m_140a7db30 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct HUDPerkVaultBoyData;

// src: RTTI (BSTEventSink<HUDPerkVaultBoyData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<HUDPerkVaultBoyData>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a7db30

// @f4 0x140a7db70
// BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >::`scalar deleting destructor'
namespace f4m_140a7db80 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d17d78[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTEventSink_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_142d17d78;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a7db80

// @f4 0x140a7dbc0
// BSTEventSink<ShowingDialogueSpeechChallengeAnim>::`scalar deleting destructor'
namespace f4m_140a7dbd0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class ShowingDialogueSpeechChallengeAnim;

// src: RTTI (BSTEventSink<ShowingDialogueSpeechChallengeAnim>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_3(unsigned int flags);
};

template <>
void* BSTEventSink<ShowingDialogueSpeechChallengeAnim>::BSTEventSink_scalar_deleting_destructor_3(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a7dbd0

// @f4 0x140a7dc10
// BSTEventSink<ShowingPerkVaultBoyState>::`scalar deleting destructor'
namespace f4m_140a7dc20 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class ShowingPerkVaultBoyState;

// src: RTTI (BSTEventSink<ShowingPerkVaultBoyState>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_4(unsigned int flags);
};

template <>
void* BSTEventSink<ShowingPerkVaultBoyState>::BSTEventSink_scalar_deleting_destructor_4(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a7dc20

// @f4 0x140a7dc60
// BSTEventSink<ShowingVATSCritAnim>::`scalar deleting destructor'
namespace f4m_140a7dc70 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class ShowingVATSCritAnim;

// src: RTTI (BSTEventSink<ShowingVATSCritAnim>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_5(unsigned int flags);
};

template <>
void* BSTEventSink<ShowingVATSCritAnim>::BSTEventSink_scalar_deleting_destructor_5(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a7dc70

// @f4 0x140a7dcb0
// BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>::`scalar deleting destructor'
namespace f4m_140a7dcc0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (ShowingDialogueSpeechChallengeAnim): the event; its value is one byte.
class ShowingDialogueSpeechChallengeAnim {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<ShowingDialogueSpeechChallengeAnim>* DAT_145a65388;  // the event's value source

void BSTEventSource_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>::~BSTValueEventSink()
{
    if (DAT_145a65388) {
        BSTEventSource_UnregisterSink(DAT_145a65388->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>* BSTValueEventSink_scalar_deleting_destructor(BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a7dcc0

// @f4 0x140a7dd40
// BSTValueEventSink<ShowingPerkVaultBoyState>::`scalar deleting destructor'
namespace f4m_140a7dd50 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (ShowingPerkVaultBoyState): the event; its value is one byte.
class ShowingPerkVaultBoyState {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<ShowingPerkVaultBoyState>* DAT_145a651a8;  // the event's value source

void BSTEventSource_UnregisterSink_2(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<ShowingPerkVaultBoyState>::~BSTValueEventSink()
{
    if (DAT_145a651a8) {
        BSTEventSource_UnregisterSink_2(DAT_145a651a8->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<ShowingPerkVaultBoyState>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<ShowingPerkVaultBoyState>* BSTValueEventSink_scalar_deleting_destructor_2(BSTValueEventSink<ShowingPerkVaultBoyState>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<ShowingPerkVaultBoyState>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a7dd50

// @f4 0x140a7ddd0
// BSTValueEventSink<ShowingVATSCritAnim>::`scalar deleting destructor'
namespace f4m_140a7dde0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (ShowingVATSCritAnim): the event; its value is one byte.
class ShowingVATSCritAnim {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<ShowingVATSCritAnim>* DAT_145a65378;  // the event's value source

void BSTEventSource_UnregisterSink_3(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<ShowingVATSCritAnim>::~BSTValueEventSink()
{
    if (DAT_145a65378) {
        BSTEventSource_UnregisterSink_3(DAT_145a65378->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<ShowingVATSCritAnim>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<ShowingVATSCritAnim>* BSTValueEventSink_scalar_deleting_destructor_3(BSTValueEventSink<ShowingVATSCritAnim>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<ShowingVATSCritAnim>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a7dde0

// @f4 0x140a7df10
// BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>::`scalar deleting destructor'
namespace f4m_140a7df20 {
extern void* DAT_145a65370;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfHUDPerkVaultBoyData; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfHUDPerkVaultBoyData(void* object, uint32_t flags) {
    BSTEventSource_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65370 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a7df20

// @f4 0x140a7df80
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> >::`scalar deleting destructor'
namespace f4m_140a7df90 {
extern void* DAT_145a65390;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_2(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim(void* object, uint32_t flags) {
    BSTEventSource_dtor_2(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65390 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a7df90

// @f4 0x140a7dff0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim> >::`scalar deleting destructor'
namespace f4m_140a7e000 {
extern void* DAT_145a65380;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_3(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventShowingVATSCritAnim; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventShowingVATSCritAnim(void* object, uint32_t flags) {
    BSTEventSource_dtor_3(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65380 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a7e000

// @f4 0x140a7e060
// BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>::`scalar deleting destructor'
namespace f4m_140a7e070 {
extern void* DAT_145a65388;
extern const void* const DAT_142c4b900[];
void BSTEventSource_dtor_4(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfShowingDialogueSpeechChallengeAnim; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfShowingDialogueSpeechChallengeAnim(void* object, uint32_t flags) {
    BSTEventSource_dtor_4(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65388 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a7e070

// @f4 0x140a7e0d0
// BSTGlobalEvent::EventSource<ShowingVATSCritAnim>::`scalar deleting destructor'
namespace f4m_140a7e0e0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a65378;

struct EventSource140a7e0e0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a7e0e0* BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_dtor_5(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a7e0e0* EventSource140a7e0e0::BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags)
{
    BSTEventSource_dtor_5(source);
    vftable = DAT_142c4b900;
    DAT_145a65378 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140a7e0e0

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

// @f4 0x140a7e1a0
// BSTArray<BSTEventSink<HUDPerkVaultBoyData> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a7e1b0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a7e1b0

// @f4 0x140a7e200
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a7e210 {
struct ArrayItem;

// A BSTArray of 8-byte items on the heap allocator.
struct ItemPointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t BSTArray_Add_2(ArrayItem* const& item);
};

// Appends a copy of item to the end of the array and returns its index (0xFFFFFFFF when it could not grow).
uint32_t ItemPointerArray::BSTArray_Add_2(ArrayItem* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(ArrayItem*));
    if (index != 0xFFFFFFFF)
    {
        new (static_cast<ArrayItem**>(data) + index) ArrayItem*(item);
    }
    return index;
}
}   // namespace f4m_140a7e210

// @f4 0x140a7e260
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim> > *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a7e270 {
// The array object: the heap block first, then the element count.
struct BSTArrayObject {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one 8-byte element, returning its index or the failure value of AddUninitialized.
uint32_t BSTArray_Add_3(BSTArrayObject* self, const uint64_t* item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&self->allocator);
    uint32_t index = self->base.AddUninitialized(functor, self->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        uint64_t* slot = static_cast<uint64_t*>(self->allocator.data) + index;
        if (slot) {
            *slot = *item;
        }
    }
    return index;
}
}   // namespace f4m_140a7e270

// @f4 0x140a7e2c0
// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a7e2d0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_4(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a7e2d0

// @f4 0x140a7e320
// BSTArray<BSTEventSink<ShowingVATSCritAnim> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a7e330 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_5(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a7e330

// @f4 0x140a7e380
// BSTObjectArena<HUDPerkVaultBoyData,BSTObjectArenaHeapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_140a7e390 {
extern "C" void* BSTObjectArena_Reserve(void* self);
extern "C" void BSFixedString_ctor(void* self, const void* other);

struct Cls_140a7e390 {
    uint8_t unk00[0x30];
    uint32_t unk30;
};

struct Node_140a7e390 {
    uint8_t unk00[8];
    uint64_t unk08;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
};

extern "C" uint32_t BSTObjectArena_Add(Cls_140a7e390* self, const Node_140a7e390* src)
{
    Node_140a7e390* node = static_cast<Node_140a7e390*>(BSTObjectArena_Reserve(self));
    if (node != nullptr) {
        BSFixedString_ctor(node, src);
        node->unk08 = src->unk08;
        node->unk10 = src->unk10;
        node->unk11 = src->unk11;
        node->unk12 = src->unk12;
    }
    return self->unk30 - 1;
}
}   // namespace f4m_140a7e390

// @f4 0x140a7e3f0
// BSTArray<BSTEventSink<HUDPerkVaultBoyData> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a7e400 {
struct BSTEventSinkHUDPerkVaultBoyData;  // BSTEventSink<HUDPerkVaultBoyData>

// BSTArray<BSTEventSink<HUDPerkVaultBoyData>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoyDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDPerkVaultBoyDataPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDPerkVaultBoyData*));
}
}   // namespace f4m_140a7e400

// @f4 0x140a7e430
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a7e440 {
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim*));
}
}   // namespace f4m_140a7e440

// @f4 0x140a7e470
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim> > *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a7e480 {
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventShowingVATSCritAnim*));
}
}   // namespace f4m_140a7e480

// @f4 0x140a7e4b0
// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a7e4c0 {
struct BSTEventSinkShowingDialogueSpeechChallengeAnim;  // BSTEventSink<ShowingDialogueSpeechChallengeAnim>

// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkShowingDialogueSpeechChallengeAnim*));
}
}   // namespace f4m_140a7e4c0

// @f4 0x140a7e4f0
// BSTArray<BSTEventSink<ShowingVATSCritAnim> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a7e500 {
struct BSTEventSinkShowingVATSCritAnim;  // BSTEventSink<ShowingVATSCritAnim>

// BSTArray<BSTEventSink<ShowingVATSCritAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkShowingVATSCritAnimPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkShowingVATSCritAnim*));
}
}   // namespace f4m_140a7e500

// @f4 0x140a7e530
// BSTValueEventSource<HUDPerkVaultBoySwfDisplayEvent>::BroadcastEvent   bstvalueevent.h:412
namespace f4m_140a7e540 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Opt_a7e540 {
    uint64_t str;
    uint64_t unk08;
    uint8_t b0;
    uint8_t b1;
    uint8_t b2;
    uint8_t unk13[5];
    uint8_t has;
    uint8_t unk19[7];
};

struct Mgr_a7e540 {
    uint8_t unk00[0x10];
    uint8_t sub10[8];
};

struct Obj_a7e540 {
    uint8_t unk00[8];
    uint64_t str;
    uint64_t unk10;
    uint8_t b0;
    uint8_t b1;
    uint8_t b2;
    uint8_t unk1b[5];
    uint8_t has;
    uint8_t unk21[7];
    BSSpinLock lock;
};

extern Mgr_a7e540* DAT_145a65198;
extern uint8_t DAT_145a65220;
extern uint8_t* DAT_1458cec18;

extern "C" void __fastcall BSFixedString_ctor(uint64_t* dst, uint64_t* src);
extern "C" void __fastcall BSFixedString_dtor(uint64_t* s);
extern "C" Mgr_a7e540* __fastcall BSTGlobalEvent_EventSource_ctor_7(void* p1, void* p2);
extern "C" void __fastcall BSTEventSource_Notify_4(void* sub, Opt_a7e540* opt);

void __fastcall target_140a7e540(Obj_a7e540* self) {
    LockGuard guard(&self->lock);
    if (self->has) {
        Opt_a7e540 opt;
        opt.has = 0;
        BSFixedString_ctor(&opt.str, &self->str);
        opt.unk08 = self->unk10;
        opt.has = 1;
        opt.b0 = self->b0;
        opt.b1 = self->b1;
        opt.b2 = self->b2;
        Mgr_a7e540* mgr = DAT_145a65198;
        if (!mgr) {
            mgr = BSTGlobalEvent_EventSource_ctor_7(&DAT_145a65220, DAT_1458cec18 + 0x10);
            DAT_145a65198 = mgr;
        }
        BSTEventSource_Notify_4(mgr->sub10, &opt);
        if (opt.has) {
            BSFixedString_dtor(&opt.str);
        }
    } else {
        Opt_a7e540 opt2;
        opt2.has = 0;
        Mgr_a7e540* mgr = DAT_145a65198;
        if (!mgr) {
            mgr = BSTGlobalEvent_EventSource_ctor_7(&DAT_145a65220, DAT_1458cec18 + 0x10);
            DAT_145a65198 = mgr;
        }
        BSTEventSource_Notify_4(mgr->sub10, &opt2);
        if (opt2.has) {
            BSFixedString_dtor(&opt2.str);
        }
    }
}
}   // namespace f4m_140a7e540

// @f4 0x140a7e660
// BSTArray<BSTEventSink<HUDPerkVaultBoyData> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a7e670 {
struct BSTEventSinkHUDPerkVaultBoyData;  // BSTEventSink<HUDPerkVaultBoyData>

// BSTArray<BSTEventSink<HUDPerkVaultBoyData>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoyDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDPerkVaultBoyDataPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a7e670

// @f4 0x140a7e690
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a7e6a0 {
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a7e6a0

// @f4 0x140a7e6c0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim> > *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a7e6d0 {
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a7e6d0

// @f4 0x140a7e6f0
// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a7e700 {
struct BSTEventSinkShowingDialogueSpeechChallengeAnim;  // BSTEventSink<ShowingDialogueSpeechChallengeAnim>

// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a7e700

// @f4 0x140a7e720
// BSTArray<BSTEventSink<ShowingVATSCritAnim> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a7e730 {
struct BSTEventSinkShowingVATSCritAnim;  // BSTEventSink<ShowingVATSCritAnim>

// BSTArray<BSTEventSink<ShowingVATSCritAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkShowingVATSCritAnimPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a7e730

// @f4 0x140a7e750
// BSTObjectArena<HUDPerkVaultBoyData,BSTObjectArenaHeapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_140a7e760 {
struct BSFixedString {
    const char* data;
    ~BSFixedString();
};
struct QueueElem_140a7e760 {
    BSFixedString name;
    uint64_t payload[2];
};

struct QueuePage_140a7e760 {
    QueueElem_140a7e760 items[32];
    QueuePage_140a7e760* next;
};

struct PagedQueue_140a7e760 {
    QueuePage_140a7e760* headPage;
    QueuePage_140a7e760** tailNextPtr;
    QueuePage_140a7e760* tailPage;
    QueuePage_140a7e760* freePages;
    QueueElem_140a7e760* writePtr;
    QueueElem_140a7e760* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_140a7e760* queue, QueuePage_140a7e760* page);

inline void PagedQueue_140a7e760::ReleaseHeadPage(bool freeMem) {
    QueuePage_140a7e760* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear BSFixedString-keyed paged queue entries and optionally release page pool)
void ClearPagedQueue_140a7e760(PagedQueue_140a7e760* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140a7e760();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 32) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_140a7e760* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_140a7e760

// @f4 0x140a7e890
// BSTObjectArena<HUDPerkVaultBoyData,BSTObjectArenaHeapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_140a7e8a0 {
// A queued entry (0x18 bytes) whose first member is a BSFixedString.
struct QueueEntry_140a7e8a0
{
    const char* name;           // 0x00
    char pad08[0x18 - 0x8];
};

// BSFixedString destructor.
void BSFixedString_dtor(QueueEntry_140a7e8a0* entry) throw();

// A queue that reads entries out of fixed blocks of 32.
class EntryQueue_140a7e8a0
{
public:
    void BSTObjectArena_ClearFront(bool flag);

    QueueEntry_140a7e8a0* block;    // 0x00
    char pad08[0x28 - 0x8];
    QueueEntry_140a7e8a0* front;    // 0x28
    uint32_t count;                 // 0x30
};

void BSTObjectArena_RemoveHeadPage(EntryQueue_140a7e8a0* queue, bool flag);

// Pops the front entry, moving to the next block when this one is used up.
void EntryQueue_140a7e8a0::BSTObjectArena_ClearFront(bool flag)
{
    BSFixedString_dtor(front);
    ++front;
    if (front >= block + 32)
        BSTObjectArena_RemoveHeadPage(this, flag);
    --count;
}
}   // namespace f4m_140a7e8a0

// @f4 0x140a7e8e0
// BSTValueEventSource<HUDPerkVaultBoySwfDisplayEvent>::ClearValue   bstvalueevent.h:392
namespace f4m_140a7e8f0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

void BSFixedString_dtor(void* value) throw();  // destroys the value

// src: reasoned name. The kept value (0x18 bytes): destroying it releases what it holds.
struct KeptSourceValue_18_141b41e60 {
    ~KeptSourceValue_18_141b41e60() { BSFixedString_dtor(this); }

    char unk[0x18];
};

// src: reasoned name. A value that may be absent; resetting it destroys the value when present.
template <class T>
struct OptionalKeptValue {
    void Reset()
    {
        if (present) {
            reinterpret_cast<T*>(storage)->~T();
            present = false;
        }
    }

    char storage[sizeof(T)];
    bool present;
};

// src: reasoned name. An object keeping an optional value at +8 (flag at +0x20) under its spin lock at +0x28.
struct LockedValueSource_28_20 {
    char unk000[0x8];
    OptionalKeptValue<KeptSourceValue_18_141b41e60> value;  // 8
    char unk021[0x7];
    BSSpinLock lock;  // 28
};

void BSTValueEventSource_BroadcastEvent(LockedValueSource_28_20* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, destroys the value when present, then tells the sinks.
void BSTValueEventSource_ClearValue(LockedValueSource_28_20* source)
{
    BSAutoSpinLock locker(&source->lock);
    source->value.Reset();
    BSTValueEventSource_BroadcastEvent(source);
}
}   // namespace f4m_140a7e8f0

// @f4 0x140a7ea00
// BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>::HasValueAndValueIs   bstvalueevent.h:224
namespace f4m_140a7ea10 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Whether the sink holds a value equal to the given
// one, checked under the sink's lock.
bool BSTValueEventSink_HasValueAndValueIs(ValueEventSinkFields<uint8_t>* sink, const uint8_t* value)
{
    BSAutoSpinLock locker(&sink->lock);
    bool same = false;
    if (sink->value.present) {
        same = sink->value.value == *value;
    }
    return same;
}
}   // namespace f4m_140a7ea10

// @f4 0x140a7ea80
// BSTValueEventSink<ShowingPerkVaultBoyState>::HasValueAndValueIs   bstvalueevent.h:224
namespace f4m_140a7ea90 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Whether the sink holds a value equal to the given
// one, checked under the sink's lock.
bool BSTValueEventSink_HasValueAndValueIs_2(ValueEventSinkFields<uint8_t>* sink, const uint8_t* value)
{
    BSAutoSpinLock locker(&sink->lock);
    bool same = false;
    if (sink->value.present) {
        same = sink->value.value == *value;
    }
    return same;
}
}   // namespace f4m_140a7ea90

// @f4 0x140a7eb00
// BSTValueEventSink<ShowingVATSCritAnim>::HasValueAndValueIs   bstvalueevent.h:224
namespace f4m_140a7eb10 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Whether the sink holds a value equal to the given
// one, checked under the sink's lock.
bool BSTValueEventSink_HasValueAndValueIs_3(ValueEventSinkFields<uint8_t>* sink, const uint8_t* value)
{
    BSAutoSpinLock locker(&sink->lock);
    bool same = false;
    if (sink->value.present) {
        same = sink->value.value == *value;
    }
    return same;
}
}   // namespace f4m_140a7eb10

// @f4 0x140a7eb80
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a7eb90 {
// BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDPerkVaultBoyData {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDPerkVaultBoyData();
};

extern BSTGlobalEvent_EventSourceHUDPerkVaultBoyData* g_145a65370;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDPerkVaultBoyDataSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDPerkVaultBoyDataSingleton::KillSDM()
{
    if (g_145a65370) {
        g_145a65370->~BSTGlobalEvent_EventSourceHUDPerkVaultBoyData();
        g_145a65370 = nullptr;
    }
}
}   // namespace f4m_140a7eb90

// @f4 0x140a7ebb0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a7ebc0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim* g_145a65390;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnimSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnimSingleton::KillSDM()
{
    if (g_145a65390) {
        g_145a65390->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim();
        g_145a65390 = nullptr;
    }
}
}   // namespace f4m_140a7ebc0

// @f4 0x140a7ebe0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim> >,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a7ebf0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim* g_145a65380;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnimSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnimSingleton::KillSDM()
{
    if (g_145a65380) {
        g_145a65380->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim();
        g_145a65380 = nullptr;
    }
}
}   // namespace f4m_140a7ebf0

// @f4 0x140a7ec10
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a7ec20 {
// BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim();
};

extern BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim* g_145a65388;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnimSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnimSingleton::KillSDM()
{
    if (g_145a65388) {
        g_145a65388->~BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim();
        g_145a65388 = nullptr;
    }
}
}   // namespace f4m_140a7ec20

// @f4 0x140a7ec40
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingVATSCritAnim>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a7ec50 {
// BSTGlobalEvent::EventSource<ShowingVATSCritAnim>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingVATSCritAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingVATSCritAnim();
};

extern BSTGlobalEvent_EventSourceShowingVATSCritAnim* g_145a65378;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingVATSCritAnim>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceShowingVATSCritAnimSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingVATSCritAnimSingleton::KillSDM()
{
    if (g_145a65378) {
        g_145a65378->~BSTGlobalEvent_EventSourceShowingVATSCritAnim();
        g_145a65378 = nullptr;
    }
}
}   // namespace f4m_140a7ec50

// @f4 0x140a7ec70
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDPerkVaultBoyData> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a7ec80 {
// BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDPerkVaultBoyData {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDPerkVaultBoyData();
};

extern BSTGlobalEvent_EventSourceHUDPerkVaultBoyData* g_145a65370;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>>>>
struct BSTGlobalEvent_EventSourceHUDPerkVaultBoyDataSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDPerkVaultBoyDataSDMBase::KillSDM()
{
    if (g_145a65370) {
        g_145a65370->~BSTGlobalEvent_EventSourceHUDPerkVaultBoyData();
        g_145a65370 = nullptr;
    }
}
}   // namespace f4m_140a7ec80

// @f4 0x140a7eca0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<S   bstsingleton.h:128
namespace f4m_140a7ecb0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim* g_145a65390;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnimSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnimSDMBase::KillSDM()
{
    if (g_145a65390) {
        g_145a65390->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim();
        g_145a65390 = nullptr;
    }
}
}   // namespace f4m_140a7ecb0

// @f4 0x140a7ecd0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim> >,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritA   bstsingleton.h:128
namespace f4m_140a7ece0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim* g_145a65380;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnimSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnimSDMBase::KillSDM()
{
    if (g_145a65380) {
        g_145a65380->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim();
        g_145a65380 = nullptr;
    }
}
}   // namespace f4m_140a7ece0

// @f4 0x140a7ed00
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim> > > >::Ki   bstsingleton.h:128
namespace f4m_140a7ed10 {
// BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim();
};

extern BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim* g_145a65388;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>>>>
struct BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnimSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnimSDMBase::KillSDM()
{
    if (g_145a65388) {
        g_145a65388->~BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim();
        g_145a65388 = nullptr;
    }
}
}   // namespace f4m_140a7ed10

// @f4 0x140a7ed30
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingVATSCritAnim>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingVATSCritAnim> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a7ed40 {
// BSTGlobalEvent::EventSource<ShowingVATSCritAnim>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingVATSCritAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingVATSCritAnim();
};

extern BSTGlobalEvent_EventSourceShowingVATSCritAnim* g_145a65378;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingVATSCritAnim>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingVATSCritAnim>>>>
struct BSTGlobalEvent_EventSourceShowingVATSCritAnimSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingVATSCritAnimSDMBase::KillSDM()
{
    if (g_145a65378) {
        g_145a65378->~BSTGlobalEvent_EventSourceShowingVATSCritAnim();
        g_145a65378 = nullptr;
    }
}
}   // namespace f4m_140a7ed40

// @f4 0x140a7ed60
// BSTArray<BSTEventSink<HUDPerkVaultBoyData> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a7ed70 {
struct BSTEventSinkHUDPerkVaultBoyData;  // BSTEventSink<HUDPerkVaultBoyData>

// BSTArray<BSTEventSink<HUDPerkVaultBoyData>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoyDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDPerkVaultBoyDataPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkHUDPerkVaultBoyData*));
}
}   // namespace f4m_140a7ed70

// @f4 0x140a7ed90
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a7eda0 {
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim*));
}
}   // namespace f4m_140a7eda0

// @f4 0x140a7edc0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim> > *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a7edd0 {
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventShowingVATSCritAnim*));
}
}   // namespace f4m_140a7edd0

// @f4 0x140a7edf0
// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a7ee00 {
struct BSTEventSinkShowingDialogueSpeechChallengeAnim;  // BSTEventSink<ShowingDialogueSpeechChallengeAnim>

// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkShowingDialogueSpeechChallengeAnim*));
}
}   // namespace f4m_140a7ee00

// @f4 0x140a7ee20
// BSTArray<BSTEventSink<ShowingVATSCritAnim> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a7ee30 {
struct BSTEventSinkShowingVATSCritAnim;  // BSTEventSink<ShowingVATSCritAnim>

// BSTArray<BSTEventSink<ShowingVATSCritAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkShowingVATSCritAnimPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkShowingVATSCritAnim*));
}
}   // namespace f4m_140a7ee30

// @f4 0x140a7ee50
// BSTEventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> >::Notify   bstevent.h:207
namespace f4m_140a7ee60 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a7ee60Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a7ee60Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a7ee60;
class Unknown140a7ee60;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a7ee60 {
public:
    virtual ~UnknownSink140a7ee60();
    virtual int ProcessEvent(const UnknownEvent140a7ee60* event, Unknown140a7ee60* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a7ee60 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a7ee60*> sinks;
    BSTArray<UnknownSink140a7ee60*> pendingRegisters;
    BSTArray<UnknownSink140a7ee60*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140a7ee60* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a7ee60::BSTEventSource_Notify(const UnknownEvent140a7ee60* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a7ee60

// @f4 0x140a7f150
// BSTEventSource<BSTValueRequestEvent<ShowingPerkVaultBoyState> >::Notify   bstevent.h:207
namespace f4m_140a7f160 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a7f160Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a7f160Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a7f160;
class Unknown140a7f160;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a7f160 {
public:
    virtual ~UnknownSink140a7f160();
    virtual int ProcessEvent(const UnknownEvent140a7f160* event, Unknown140a7f160* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a7f160 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a7f160*> sinks;
    BSTArray<UnknownSink140a7f160*> pendingRegisters;
    BSTArray<UnknownSink140a7f160*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent140a7f160* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a7f160::BSTEventSource_Notify_2(const UnknownEvent140a7f160* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a7f160

// @f4 0x140a7f450
// BSTEventSource<BSTValueRequestEvent<ShowingVATSCritAnim> >::Notify   bstevent.h:207
namespace f4m_140a7f460 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a7f460Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a7f460Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a7f460;
class Unknown140a7f460;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a7f460 {
public:
    virtual ~UnknownSink140a7f460();
    virtual int ProcessEvent(const UnknownEvent140a7f460* event, Unknown140a7f460* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a7f460 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a7f460*> sinks;
    BSTArray<UnknownSink140a7f460*> pendingRegisters;
    BSTArray<UnknownSink140a7f460*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_3(const UnknownEvent140a7f460* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a7f460::BSTEventSource_Notify_3(const UnknownEvent140a7f460* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a7f460

// @f4 0x140a7f750
// BSTEventSource<HUDPerkVaultBoySwfDisplayEvent>::Notify   bstevent.h:207
namespace f4m_140a7f760 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a7f760Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a7f760Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a7f760;
class Unknown140a7f760;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a7f760 {
public:
    virtual ~UnknownSink140a7f760();
    virtual int ProcessEvent(const UnknownEvent140a7f760* event, Unknown140a7f760* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a7f760 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a7f760*> sinks;
    BSTArray<UnknownSink140a7f760*> pendingRegisters;
    BSTArray<UnknownSink140a7f760*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_4(const UnknownEvent140a7f760* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a7f760::BSTEventSource_Notify_4(const UnknownEvent140a7f760* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a7f760

// @f4 0x140a7fa50
// BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140a7fa60 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: RTTI (ShowingDialogueSpeechChallengeAnim): the event; its value is one byte.
class ShowingDialogueSpeechChallengeAnim {
public:
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>, called from its ProcessEvent at 0x140a7fc50). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_OnEventReceived(ValueEventSinkFields<ShowingDialogueSpeechChallengeAnim>* sink, const OptionalEventValue<ShowingDialogueSpeechChallengeAnim>* value)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *value;
    sink->changed = true;
}
}   // namespace f4m_140a7fa60

// @f4 0x140a7faf0
// BSTValueEventSink<ShowingPerkVaultBoyState>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140a7fb00 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: RTTI (ShowingPerkVaultBoyState): the event; its value is one byte.
class ShowingPerkVaultBoyState {
public:
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<ShowingPerkVaultBoyState>, called from its ProcessEvent at 0x140a7fc60). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_OnEventReceived_2(ValueEventSinkFields<ShowingPerkVaultBoyState>* sink, const OptionalEventValue<ShowingPerkVaultBoyState>* value)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *value;
    sink->changed = true;
}
}   // namespace f4m_140a7fb00

// @f4 0x140a7fb90
// BSTValueEventSink<ShowingVATSCritAnim>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140a7fba0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: RTTI (ShowingVATSCritAnim): the event; its value is one byte.
class ShowingVATSCritAnim {
public:
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<ShowingVATSCritAnim>, called from its ProcessEvent at 0x140a7fc70). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_OnEventReceived_3(ValueEventSinkFields<ShowingVATSCritAnim>* sink, const OptionalEventValue<ShowingVATSCritAnim>* value)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *value;
    sink->changed = true;
}
}   // namespace f4m_140a7fba0

// @f4 0x140a7fc40
// BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140a7fc50 {
void BSTValueEventSink_OnEventReceived();

int BSTValueEventSink_ProcessEvent()
{
    BSTValueEventSink_OnEventReceived();
    return 0;
}
}   // namespace f4m_140a7fc50

// @f4 0x140a7fc50
// BSTValueEventSink<ShowingPerkVaultBoyState>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140a7fc60 {
void BSTValueEventSink_OnEventReceived_2();

int BSTValueEventSink_ProcessEvent_2()
{
    BSTValueEventSink_OnEventReceived_2();
    return 0;
}
}   // namespace f4m_140a7fc60

// @f4 0x140a7fc60
// BSTValueEventSink<ShowingVATSCritAnim>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140a7fc70 {
void BSTValueEventSink_OnEventReceived_3();

int BSTValueEventSink_ProcessEvent_3()
{
    BSTValueEventSink_OnEventReceived_3();
    return 0;
}
}   // namespace f4m_140a7fc70

// @f4 0x140a7fd60
// BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a7fd70 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct HUDPerkVaultBoyData;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_4(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<HUDPerkVaultBoyData >* g_145a65370;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<HUDPerkVaultBoyData >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_4(this);
    if (g_145a65370) {
        g_145a65370->~EventSource();
        g_145a65370 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a7fd70

// @f4 0x140a7fda0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a7fdb0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class ShowingDialogueSpeechChallengeAnim;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_4(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim > >* g_145a65390;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_4(this);
    if (g_145a65390) {
        g_145a65390->~EventSource();
        g_145a65390 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a7fdb0

// @f4 0x140a7fde0
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim> >::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a7fdf0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class ShowingVATSCritAnim;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_4(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim > >* g_145a65380;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_4(this);
    if (g_145a65380) {
        g_145a65380->~EventSource();
        g_145a65380 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a7fdf0

// @f4 0x140a7fe20
// BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a7fe30 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class ShowingDialogueSpeechChallengeAnim;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_4(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim >* g_145a65388;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_4(this);
    if (g_145a65388) {
        g_145a65388->~EventSource();
        g_145a65388 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a7fe30

// @f4 0x140a7fe60
// BSTGlobalEvent::EventSource<ShowingVATSCritAnim>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a7fe70 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class ShowingVATSCritAnim;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_4(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<ShowingVATSCritAnim >* g_145a65378;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ShowingVATSCritAnim >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_4(this);
    if (g_145a65378) {
        g_145a65378->~EventSource();
        g_145a65378 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a7fe70

// @f4 0x140a7ff10
// BSTValueEventSource<HUDPerkVaultBoySwfDisplayEvent>::QHasValue   bstvalueevent.h:385
namespace f4m_140a7ff20 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a flag at +0x20 guarded by the lock at +0x28.
struct LockedFlagF20L28 {
    char unk00[0x20];
    bool flag;            // 20
    char pad[0x7];
    BSSpinLock lock;      // 28
};

// src: reasoned name (one instance of a template). Reads the flag under the lock.
bool BSTValueEventSource_QHasValue(LockedFlagF20L28* object)
{
    BSAutoSpinLock locker(&object->lock);
    return object->flag;
}
}   // namespace f4m_140a7ff20

// @f4 0x140a800e0
// BSTEventSource<HUDPerkVaultBoyData>::RegisterSink   bstevent.h:131
namespace f4m_140a800f0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a800f0

// @f4 0x140a80290
// BSTEventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >::RegisterSink   bstevent.h:131
namespace f4m_140a802a0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_5(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a802a0

// @f4 0x140a80440
// BSTEventSource<ShowingDialogueSpeechChallengeAnim>::RegisterSink   bstevent.h:131
namespace f4m_140a80450 {
// A list of pointers held in the engine's growable array.
struct EntryList
{
    BSTArrayHeapAllocator storage;   // 00
    BSTArrayBase base;               // 10
};

// Keeps pointers in three lists behind a spin lock: the active list, the
// alternate list used while the flag is set, and the list of pending entries.
struct EntryQueue
{
    BSSpinLock lock;         // 00
    EntryList current;       // 08
    EntryList alternate;     // 20
    EntryList pending;       // 38
    uint8_t useAlternate;    // 50
};

// Waits for the lock and takes it.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);

void BSTEventSource_RegisterSink_3(EntryQueue* queue, void* item)
{
    if (!item)
        return;

    BSSpinLock_Lock(&queue->lock, 0);
    if (queue->useAlternate > 0)
    {
        EntryList* list = &queue->alternate;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == item)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = item;
            }
        }
    }
    else
    {
        EntryList* list = &queue->current;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == item)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = item;
            }
        }
    }

    EntryList& pending = queue->pending;
    uint32_t pendingCount = pending.base.size;
    uint32_t pendingIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < pendingCount && pendingIndex == (uint32_t)-1; ++i)
    {
        if (static_cast<void* const*>(pending.storage.data)[i] == item)
            pendingIndex = i;
    }
    if (pendingIndex != (uint32_t)-1)
    {
        uint32_t tail = pending.base.size - pendingIndex - 1;
        uint32_t count = tail < 1 ? tail : 1;
        pending.base.MoveItems(pending.storage.data, pendingIndex,
            pending.base.size - count, count, sizeof(void*));
        --pending.base.size;
    }

    uint32_t lockCount = queue->lock.lockCount;
    if (lockCount - 1 == 0)
    {
        queue->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&queue->lock.lockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&queue->lock.lockCount);
    }
}
}   // namespace f4m_140a80450

// @f4 0x140a805f0
// BSTEventSource<ShowingPerkVaultBoyState>::RegisterSink   bstevent.h:131
namespace f4m_140a80600 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_4(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a80600

// @f4 0x140a807a0
// BSTEventSource<ShowingVATSCritAnim>::RegisterSink   bstevent.h:131
namespace f4m_140a807b0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_2(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace f4m_140a807b0

// @f4 0x140a80950
// BSTArray<BSTEventSink<HUDPerkVaultBoyData> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a80960 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a80960

// @f4 0x140a809b0
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a809c0 {
void BSTArray_RemoveFast_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a809c0

// @f4 0x140a80a10
// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim> > *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a80a20 {
void BSTArray_RemoveFast_3(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a80a20

// @f4 0x140a80a70
// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a80a80 {
void BSTArray_RemoveFast_4(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a80a80

// @f4 0x140a80ad0
// BSTArray<BSTEventSink<ShowingVATSCritAnim> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a80ae0 {
void BSTArray_RemoveFast_5(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a80ae0

// @f4 0x140a80b30
// BSTObjectArena<HUDPerkVaultBoyData,BSTObjectArenaHeapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140a80b40 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct Block {
    char data[0x300];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void BSTObjectArena_RemoveHeadPage(Queue* q, bool freeBlk) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (freeBlk) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace f4m_140a80b40

// @f4 0x140a80bb0
// BSTObjectArena<HUDPerkVaultBoyData,BSTObjectArenaHeapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_140a80bc0 {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x300];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x300) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x308);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x18;
    return slot;
}
}   // namespace f4m_140a80bc0

// @f4 0x140a80c40
// BSTValueEventSource<HUDPerkVaultBoySwfDisplayEvent>::SetValue   bstvalueevent.h:367
namespace f4m_140a80c50 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A value-event sink or source with a 0x18-byte optional value at +8, a flag at +0x20 and its
// lock at +0x28, seen as its fields.
struct LockedValueFields18 {
    void* vtable;      // 00
    char value[0x18];  // 08  the optional value (its flag is part of it)
    bool changed;      // 20
    char pad21[7];     // 21
    BSSpinLock lock;   // 28
};

void BSTOptional_SetValue(void* value, const void* event) throw();      // assigns the optional value from the event
void BSTValueEventSource_BroadcastEvent(LockedValueFields18* source) throw();          // sends the new value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, stores the value and sends it to the sinks.
void BSTValueEventSource_SetValue(LockedValueFields18* source, const void* event)
{
    BSAutoSpinLock locker(&source->lock);
    BSTOptional_SetValue(source->value, event);
    BSTValueEventSource_BroadcastEvent(source);
}
}   // namespace f4m_140a80c50

// @f4 0x140a80cc0
// BSTEventSource<HUDPerkVaultBoyData>::UnregisterSink   bstevent.h:166
namespace f4m_140a80cd0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink_5(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_5(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a80cd0

// @f4 0x140a80e60
// BSTEventSource<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent> >::UnregisterSink   bstevent.h:166
namespace f4m_140a80e70 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_6(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink_6(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_6(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_6(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a80e70

// @f4 0x140a81000
// BSTEventSource<ShowingDialogueSpeechChallengeAnim>::UnregisterSink   bstevent.h:166
namespace f4m_140a81010 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_4(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_4(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a81010

// @f4 0x140a811a0
// BSTEventSource<ShowingPerkVaultBoyState>::UnregisterSink   bstevent.h:166
namespace f4m_140a811b0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_7(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink_2(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_2(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_7(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a811b0

// @f4 0x140a81340
// BSTEventSource<ShowingVATSCritAnim>::UnregisterSink   bstevent.h:166
namespace f4m_140a81350 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_5(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink_3(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_3(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_5(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a81350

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
