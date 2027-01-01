#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x140a486d0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a486e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a486e0

// @f4 0x140a48720
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a48730 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a48730 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a48730 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a48730* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140a48730* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140a48730** item)
{
    EntryManager140a48730* manager = DAT_1458cd0a0;
    Entry140a48730* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a48730

// @f4 0x140a48770
// HUDMessagesModel::HUDMessagesModel   hudmessagesmodel.cpp:36
namespace f4m_140a48780 {
struct HUDInventoryChangeMessageEvent;
struct ShowHUDMessageEvent;
struct ClearHUDMessagesEvent;
struct HUDModeEvent;
class CanDisplayNextHUDMessage;
class HasHUDMessagesEvent;
class ShowingFeaturedItemVaultBoyEvent;
struct ThrottleMessageData;
struct HUDModeInitParams;

template <class E> class BSTEventSource;
template <class E> class BSTEventSink {
public:
    virtual ~BSTEventSink() throw() {}
    virtual int ProcessEvent(const E&, BSTEventSource<E>*) = 0;
};
template <class E> class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<E>* pSink) throw();
};

namespace BSTGlobalEvent {
template <class E> class EventSource {
public:
    char singletonState[16];
    BSTEventSource<E> source;
};
}

extern char* DAT_1458cec18;
extern BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>* DAT_145a620d0;
extern BSTGlobalEvent::EventSource<ShowHUDMessageEvent>* DAT_145a620d8;
extern BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>* DAT_145a61b68;
extern BSTGlobalEvent::EventSource<HUDModeEvent>* DAT_145a60e70;
extern char DAT_145a620e0[], DAT_145a62150[], DAT_145a61bc0[], DAT_145a60e90[];
extern BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>* BSTGlobalEvent_EventSource_ctor(void*, void*) throw();
extern BSTGlobalEvent::EventSource<ShowHUDMessageEvent>* BSTGlobalEvent_EventSource_ctor_2(void*, void*) throw();
extern BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>* BSTGlobalEvent_EventSource_ctor_3(void*, void*) throw();
extern BSTGlobalEvent::EventSource<HUDModeEvent>* BSTGlobalEvent_EventSource_ctor_4(void*, void*) throw();

class EventSource_140a4a5d0 {
public:
    char state[48];
    EventSource_140a4a5d0() throw();
};
template <class E> class BSTValueEventSink {
public:
    char state[24];
    BSTValueEventSink() throw();
};
class BSTValueEventSink_HUDQuestVaultBoySwfName {
public:
    char state[40];
    BSTValueEventSink_HUDQuestVaultBoySwfName() throw();
};

struct BSTObjectArenaHeapAlloc {};
template <class T, class A, unsigned N> class BSTObjectArena : public A {
    struct Block;
public:
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeBlocks;
    T* write;
    T* read;
    unsigned count;
    BSTObjectArena() : head(0), tailLink(&head), tail(0), freeBlocks(0), write(0), read(0), count(0) {}
};

struct ArenaLock : BSSpinLock {
    ArenaLock() {
        owningThread = 0;
        lockCount = 0;
    }
};

namespace nsHUDModes { const HUDModeInitParams& QMessagesModesA() throw(); }
class HUDModes {
public:
    char modes[32];
    HUDModes(const HUDModeInitParams&) throw();
};

class HUDMessagesModel : public BSTEventSink<HUDInventoryChangeMessageEvent>,
                         public BSTEventSink<ShowHUDMessageEvent>,
                         public BSTEventSink<ClearHUDMessagesEvent>,
                         public BSTEventSink<HUDModeEvent> {
public:
    HUDMessagesModel();
    virtual int ProcessEvent(const HUDInventoryChangeMessageEvent&, BSTEventSource<HUDInventoryChangeMessageEvent>*);
    virtual int ProcessEvent(const ShowHUDMessageEvent&, BSTEventSource<ShowHUDMessageEvent>*);
    virtual int ProcessEvent(const ClearHUDMessagesEvent&, BSTEventSource<ClearHUDMessagesEvent>*);
    virtual int ProcessEvent(const HUDModeEvent&, BSTEventSource<HUDModeEvent>*);

    EventSource_140a4a5d0 NextMessageData;
    BSTValueEventSink<CanDisplayNextHUDMessage> CanShowNextMessage;
    BSTValueEventSink_HUDQuestVaultBoySwfName QuestVaultBoySwfName;
    BSTValueEventSink<HasHUDMessagesEvent> HasHUDMessages;
    BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent> ShowingFeaturedItemVaultBoy;
    BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8> ThrottleA;
    ArenaLock ThrottleArenaLock;
    BSTObjectArena<ShowHUDMessageEvent, BSTObjectArenaHeapAlloc, 8> QueuedMessagesA;
    ArenaLock QueuedMessagesLock;
    HUDModes MessagesHUDModes;
};

// src: PC_PDB_2019 0x140a48780
HUDMessagesModel::HUDMessagesModel()
    : ThrottleArenaLock(), QueuedMessagesLock(), MessagesHUDModes(nsHUDModes::QMessagesModesA())
{
    if (!DAT_145a620d0)
        DAT_145a620d0 = BSTGlobalEvent_EventSource_ctor(DAT_145a620e0, DAT_1458cec18 + 16);
    DAT_145a620d0->source.RegisterSink(this);
    if (!DAT_145a620d8)
        DAT_145a620d8 = BSTGlobalEvent_EventSource_ctor_2(DAT_145a62150, DAT_1458cec18 + 16);
    DAT_145a620d8->source.RegisterSink(this);
    if (!DAT_145a61b68)
        DAT_145a61b68 = BSTGlobalEvent_EventSource_ctor_3(DAT_145a61bc0, DAT_1458cec18 + 16);
    DAT_145a61b68->source.RegisterSink(this);
    if (!DAT_145a60e70)
        DAT_145a60e70 = BSTGlobalEvent_EventSource_ctor_4(DAT_145a60e90, DAT_1458cec18 + 16);
    DAT_145a60e70->source.RegisterSink(this);
}
}   // namespace f4m_140a48780

// @f4 0x140a48f70
// HUDMessagesModel::ProcessEvent   hudmessagesmodel.cpp:98
namespace f4m_140a48f80 {
enum BSEventNotifyControl
{
    kEventNotifyContinue = 0
};

struct TESBoundObject;

struct BSFixedStringCS
{
    const char* data;
    const char* QString() const;
};

struct HUDInventoryChangeMessageEvent
{
    enum ItemChangeType
    {
        kItemAdded = 0
    };

    TESBoundObject* pBoundObject;
    BSFixedStringCS FullDisplayName;
    unsigned int Count;
    ItemChangeType eChangeType;
};

template <class T>
class BSTEventSource;

class FixedStringBuffer260
{
public:
    char acBuffer[260];
    const char* pData;
    uint16_t sLen;
    uint16_t sMaxLen;
};

int FormatFixedString260(FixedStringBuffer260* apBuffer, const char* apFormat, ...);

namespace SendHUDMessage
{
    void ShowHUDMessage(const char* apText, const char* apSound, bool abForce, bool abShowInMenu);
}

struct InventoryAudioHandler
{
    void** vtable;
};

typedef void (__fastcall *PlayInventorySoundFn)(InventoryAudioHandler* apSelf, TESBoundObject* apObject, bool abAdded, uint32_t auiFlags);

extern "C" const char* DAT_14372e540;
extern "C" const char* DAT_14372e528;
extern "C" InventoryAudioHandler* pPlayer;

extern "C" bool PlayerCharacter_ScopedInventoryChangeMessageContext_IsMessageSuppressed();
extern "C" bool PlayerCharacter_ScopedInventoryChangeMessageContext_IsAudioSuppressed();

class HUDMessagesModel
{
private:
    virtual BSEventNotifyControl ProcessEvent(
        HUDInventoryChangeMessageEvent const& arEvent,
        BSTEventSource<HUDInventoryChangeMessageEvent>* apSource);
};

// src: PC_PDB_2019 0x140a48f80
BSEventNotifyControl HUDMessagesModel::ProcessEvent(
    HUDInventoryChangeMessageEvent const& arEvent,
    BSTEventSource<HUDInventoryChangeMessageEvent>* apSource)
{
    (void)apSource;

    if (!PlayerCharacter_ScopedInventoryChangeMessageContext_IsMessageSuppressed())
    {
        bool bAdded = (arEvent.eChangeType == HUDInventoryChangeMessageEvent::kItemAdded);
        const char* pSuffix = bAdded ? DAT_14372e528 : DAT_14372e540;
        const char* pName = arEvent.FullDisplayName.QString();

        FixedStringBuffer260 messageString;
        messageString.pData = 0;
        messageString.sLen = 0;
        messageString.sMaxLen = 0;

        if (arEvent.Count > 1)
        {
            FormatFixedString260(&messageString, "%s (%u) %s", pName, arEvent.Count, pSuffix);
        }
        else
        {
            FormatFixedString260(&messageString, "%s %s", pName, pSuffix);
        }

        const char* pText = messageString.pData ? messageString.pData : "";
        SendHUDMessage::ShowHUDMessage(pText, 0, true, true);

        if (!PlayerCharacter_ScopedInventoryChangeMessageContext_IsAudioSuppressed())
        {
            InventoryAudioHandler* pHandler = pPlayer;
            ((PlayInventorySoundFn)pHandler->vtable[0xc6])(pHandler, arEvent.pBoundObject, bAdded, 0);
        }
    }

    return kEventNotifyContinue;
}
}   // namespace f4m_140a48f80

// @f4 0x140a49190
// HUDMessagesModel::ProcessEvent   hudmessagesmodel.cpp:144
namespace f4m_140a491a0 {
extern void BSTObjectArenaHeapAlloc_Deallocate(void *queue, void *block);
template <class Element, unsigned Capacity> struct PageQueue {
  struct Page {
    Element items[Capacity];
    Page *next;
  };
  Page *first;
  Page **appendLink;
  Page *last;
  Page *spare;
  Element *write;
  Element *read;
  unsigned count;

  void reset() {
    appendLink = &first;
    last = 0;
    write = 0;
    read = 0;
  }
  void releaseFirst() {
    Page *page = first;
    Page *next = first->next;
    if (page == last) {
      write = 0;
      read = 0;
      appendLink = &first;
      last = 0;
    } else
      read = next->items;
    BSTObjectArenaHeapAlloc_Deallocate(this, first);
    first = next;
  }
};

inline void unlock(BSSpinLock &lock) {
  long *count = (long*)&lock.lockCount;
  long previous = *count;
  if (previous - 1 == 0) {
    lock.owningThread = 0;
    _mm_mfence();
    _InterlockedCompareExchange(count, 0, previous);
  } else {
    _InterlockedDecrement(count);
  }
}
extern void BSSpinLock_Lock(BSSpinLock *, unsigned);
struct QueueLock {
  BSSpinLock *mutex;
  QueueLock(BSSpinLock &lock) : mutex(&lock) { BSSpinLock_Lock(mutex, 0); }
  void release() {
    if (mutex)
      unlock(*mutex);
  }
};
extern void BSFixedString_dtor(BSFixedString *);
struct Message {
  BSFixedString text;
  unsigned long long display[2];
  void destroy() { BSFixedString_dtor(&text); }
};
struct IconMessage {
  BSFixedString text, icon;
  unsigned long long display;
  void destroy() {
    BSFixedString_dtor(&icon);
    BSFixedString_dtor(&text);
  }
};
struct MessageState;
extern void BSTValueEventSource_ClearValueIfHasValue(MessageState *);

template <class T> struct MessageQueue : PageQueue<T, 8> {
  BSSpinLock lock;
};
struct MessageState {
  char data[0xa0];
};
struct HUDMessagesModel {
  char modelBase[0x10];
  MessageState state;
  MessageQueue<Message> messages;
  MessageQueue<IconMessage> iconMessages;
};

unsigned HUDMessagesModel_ProcessEvent(HUDMessagesModel *model) {
  {
    QueueLock guard(model->messages.lock);
    MessageQueue<Message> &queue = model->messages;

    while (queue.count) {
      queue.read->destroy();
      if (++queue.read >= queue.first->items + 8)
        queue.releaseFirst();
      --queue.count;
    }
    while (queue.first)
      queue.releaseFirst();
    queue.reset();
    while (queue.spare) {
      PageQueue<Message, 8>::Page *next = queue.spare->next;
      BSTObjectArenaHeapAlloc_Deallocate(&queue, queue.spare);
      queue.spare = next;
    }

    guard.release();
  }
  {
    QueueLock guard(model->iconMessages.lock);
    MessageQueue<IconMessage> &queue = model->iconMessages;

    while (queue.count) {
      queue.read->destroy();
      if (++queue.read >= queue.first->items + 8)
        queue.releaseFirst();
      --queue.count;
    }
    while (queue.first)
      queue.releaseFirst();
    queue.reset();
    while (queue.spare) {
      PageQueue<IconMessage, 8>::Page *next = queue.spare->next;
      BSTObjectArenaHeapAlloc_Deallocate(&queue, queue.spare);
      queue.spare = next;
    }

    guard.release();
  }
  BSTValueEventSource_ClearValueIfHasValue(&model->state);
  return 0;
}
}   // namespace f4m_140a491a0

// @f4 0x140a493f0
// HUDMessagesModel::ProcessEvent   hudmessagesmodel.cpp:160
namespace f4m_140a49400 {
class ForwardedItem;

// src: reasoned name. An object with a collection at +0x128.
struct CollectionAt128 {
    char unk00[0x128];
    char collection[1];  // 128
};

void HUDModes_OnHUDModesChanged(void* collection, ForwardedItem* item);  // adds the item to the collection

// src: reasoned name (one instance of a handler template). Adds the held item to the collection at +0x128 and
// returns 0.
uint32_t HUDMessagesModel_ProcessEvent_2(CollectionAt128* object, ForwardedItem** item)
{
    HUDModes_OnHUDModesChanged(object->collection, *item);
    return 0;
}
}   // namespace f4m_140a49400

// @f4 0x140a49670
// <lambda_d1c962d8de9ecd5d4bf5d31436567778>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a49680 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_d1c962d8_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140a49680

// @f4 0x140a496f0
// <lambda_cfff756423ead12926d9167a4c25eb91>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a49700 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_cfff7564_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a49700

// @f4 0x140a49780
// <lambda_c5f70afb54a5510ef4a60c46b00d0c89>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a49790 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c5f70afb_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a49790

// @f4 0x140a497d0
// <lambda_c5f70afb54a5510ef4a60c46b00d0c89>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a497e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c5f70afb(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a497e0

// @f4 0x140a49850
// <lambda_e228c5e98b53feaa389d600f33f74b7d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a49860 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_e228c5e9_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a49860

// @f4 0x140a49870
// <lambda_e228c5e98b53feaa389d600f33f74b7d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a49880 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_e228c5e9(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a49880

// @f4 0x140a49920
// Find<BSTEventSink<HUDInventoryChangeMessageEvent> *,ArrayEqualFunctor<BSTEventSink<HUDInventoryChangeMessageEvent> *,BSTEventSink<HUDInventoryChangeMessageEvent> *>,BSTArrayHeapAllocator,BSTEventSink<   bstarrayalg.h:197
namespace f4m_140a49930 {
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
}   // namespace f4m_140a49930

// @f4 0x140a49970
// Find<BSTEventSink<HUDInventoryChangeMessageEvent> *,BSTArrayHeapAllocator,BSTEventSink<HUDInventoryChangeMessageEvent> *>   bstarrayalg.h:220
namespace f4m_140a49980 {
struct TrackedObject;

// BSTArray<TrackedObject*>: the shared heap block followed by the element count.
struct ObjectArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TrackedObject** items() const { return static_cast<TrackedObject**>(data); }

    uint32_t Find_2(TrackedObject* const& object) const;
};

// Index of the first slot holding object, or 0xffffffff.
uint32_t ObjectArray::Find_2(TrackedObject* const& object) const
{
    uint32_t index = 0xffffffff;
    for (uint32_t i = 0; i < size && index == 0xffffffff; ++i)
    {
        if (items()[i] == object)
            index = i;
    }
    return index;
}
}   // namespace f4m_140a49980

// @f4 0x140a499c0
// Find<BSTEventSink<ShowHUDMessageEvent> *,ArrayEqualFunctor<BSTEventSink<ShowHUDMessageEvent> *,BSTEventSink<ShowHUDMessageEvent> *>,BSTArrayHeapAllocator,BSTEventSink<ShowHUDMessageEvent> *>   bstarrayalg.h:197
namespace f4m_140a499d0 {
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
}   // namespace f4m_140a499d0

// @f4 0x140a49a10
// Find<BSTEventSink<ShowHUDMessageEvent> *,BSTArrayHeapAllocator,BSTEventSink<ShowHUDMessageEvent> *>   bstarrayalg.h:220
namespace f4m_140a49a20 {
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
}   // namespace f4m_140a49a20

// @f4 0x140a49a60
// BSTObjectArena<ThrottleMessageData,BSTObjectArenaHeapAlloc,8>::ForEach<<lambda_8eb1f9c244e48a5bc6b91844cc704030> >   bstobjectarena.h:401
namespace f4m_140a49a70 {
struct Object_140a49a70 {
    void* value;                    
    uint64_t unk08;                 
    uint64_t unk10;                 
};

struct Chunk_140a49a70 {
    Object_140a49a70 entries[8];     
    Chunk_140a49a70* next;          
};

struct Queue_140a49a70 {
    Chunk_140a49a70* chunk;         
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    Object_140a49a70* cursor;        
    uint32_t remaining;             
};

struct SearchContext_140a49a70 {
    uint8_t* found;                 
    void** needle;                  
};

uint32_t BSTObjectArena_ForEach(Queue_140a49a70* queue, SearchContext_140a49a70* context)
{
    uint32_t result = 1;
    Chunk_140a49a70* chunk = queue->chunk;
    uint32_t remaining = queue->remaining;
    Object_140a49a70* cursor = queue->cursor;
    Object_140a49a70* bufferEnd = chunk->entries + 8;

    while (remaining != 0)
    {
        --remaining;
        if (result != 1)
            break;

        void* needle = *context->needle;
        bool equal = cursor->value == needle;
        *context->found = equal;
        result = (*context->found == 0);

        ++cursor;
        if (cursor >= bufferEnd)
        {
            chunk = chunk->next;
            if (chunk != 0)
            {
                cursor = chunk->entries;
                bufferEnd = chunk->entries + 8;
            }
        }
    }

    return result;
}
}   // namespace f4m_140a49a70

// @f4 0x140a49b50
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a49b60 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a620e0;   // the static object
extern LazyResult* DAT_145a620d0;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a620d0) {
        DAT_145a620d0 = BSTGlobalEvent_EventSource_ctor(&DAT_145a620e0, argument);
    }
}
}   // namespace f4m_140a49b60

// @f4 0x140a49b80
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>   bstsingleton.h:186
namespace f4m_140a49b90 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_2(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a62150;   // the static object
extern LazyResult* DAT_145a620d8;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_2(LazyArgument* argument)
{
    if (!DAT_145a620d8) {
        DAT_145a620d8 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a62150, argument);
    }
}
}   // namespace f4m_140a49b90

// @f4 0x140a49bb0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent> > > >::InitSDM<BS   bstsingleton.h:111
namespace f4m_140a49bc0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a620e0;   // the static object
extern LazyResult* DAT_145a620d0;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM(LazyArgument* argument)
{
    if (!DAT_145a620d0) {
        DAT_145a620d0 = BSTGlobalEvent_EventSource_ctor(&DAT_145a620e0, argument);
    }
}
}   // namespace f4m_140a49bc0

// @f4 0x140a49be0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowHUDMessageEvent> > > >::InitSDM<BSTGlobalEvent::KillSDME   bstsingleton.h:111
namespace f4m_140a49bf0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_2(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a62150;   // the static object
extern LazyResult* DAT_145a620d8;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_2(LazyArgument* argument)
{
    if (!DAT_145a620d8) {
        DAT_145a620d8 = BSTGlobalEvent_EventSource_ctor_2(&DAT_145a62150, argument);
    }
}
}   // namespace f4m_140a49bf0

// @f4 0x140a49c10
// IsInArray<BSTEventSink<HUDInventoryChangeMessageEvent> *,ArrayEqualFunctor<BSTEventSink<HUDInventoryChangeMessageEvent> *,BSTEventSink<HUDInventoryChangeMessageEvent> *>,BSTArrayHeapAllocator,BSTEvent   bstarrayalg.h:305
namespace f4m_140a49c20 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_f(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a49c20

// @f4 0x140a49c70
// IsInArray<BSTEventSink<HUDInventoryChangeMessageEvent> *,BSTArrayHeapAllocator,BSTEventSink<HUDInventoryChangeMessageEvent> *>   bstarrayalg.h:310
namespace f4m_140a49c80 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_2(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a49c80

// @f4 0x140a49cd0
// IsInArray<BSTEventSink<ShowHUDMessageEvent> *,ArrayEqualFunctor<BSTEventSink<ShowHUDMessageEvent> *,BSTEventSink<ShowHUDMessageEvent> *>,BSTArrayHeapAllocator,BSTEventSink<ShowHUDMessageEvent> *>   bstarrayalg.h:305
namespace f4m_140a49ce0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_3(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a49ce0

// @f4 0x140a49d30
// IsInArray<BSTEventSink<ShowHUDMessageEvent> *,BSTArrayHeapAllocator,BSTEventSink<ShowHUDMessageEvent> *>   bstarrayalg.h:310
namespace f4m_140a49d40 {
struct Object;

struct ObjectArray
{
    Object** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    uint32_t Find(Object* const& object) const
    {
        const uint32_t length = count;
        uint32_t found = UINT32_MAX;
        uint32_t index = 0;
        if (length)
        {
            size_t offset = 0;
            do
            {
                if (found != UINT32_MAX)
                    break;
                Object* const* slot = reinterpret_cast<Object* const*>(
                    reinterpret_cast<const char*>(entries) + offset);
                if (*slot == object)
                    found = index;
                ++index;
                offset += sizeof(*entries);
            } while (index < length);
        }
        return found;
    }

    bool IsInArray_4(Object* const& object) const;
};

bool ObjectArray::IsInArray_4(Object* const& object) const
{
    return Find(object) != UINT32_MAX;
}
}   // namespace f4m_140a49d40

// @f4 0x140a49d90
// BSTGlobalEvent::Notify<BSTValueRequestEvent<CanDisplayNextHUDMessage> >   bstglobalevent.h:86
namespace f4m_140a49da0 {
struct Manager140a49da0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a49da0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a49da0* DAT_145a61b78;
extern Source140a49da0* DAT_1458cec18;
extern char DAT_145a61ca0[];
Manager140a49da0* BSTGlobalEvent_EventSource_ctor_5(void* storage, void* source);
void BSTEventSource_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify(void* item)
{
    Manager140a49da0* manager = DAT_145a61b78;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_5(DAT_145a61ca0, DAT_1458cec18->data);
        DAT_145a61b78 = manager;
    }
    BSTEventSource_Notify(manager->items, item);
}
}   // namespace f4m_140a49da0

// @f4 0x140a49de0
// BSTGlobalEvent::Notify<BSTValueRequestEvent<HasHUDMessagesEvent> >   bstglobalevent.h:86
namespace f4m_140a49df0 {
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

extern Owner* DAT_145a61b70;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a61c30;
Owner* BSTGlobalEvent_EventSource_ctor_6(Pool* pool, Part* part);
void BSTEventSource_Notify_2(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_2(Item* item)
{
    if (!DAT_145a61b70)
        DAT_145a61b70 = BSTGlobalEvent_EventSource_ctor_6(&DAT_145a61c30, &DAT_1458cec18->part);
    BSTEventSource_Notify_2(&DAT_145a61b70->part, item);
}
}   // namespace f4m_140a49df0

// @f4 0x140a49e30
// BSTGlobalEvent::Notify<HUDMessageDisplayDataEvent>   bstglobalevent.h:86
namespace f4m_140a49e40 {
struct EventSink;

struct EventSource
{
    uint32_t lockOwner;
    uint32_t lockDepth;
};

struct EventRegistry
{
    const void* dispatch;
    void* shutdownListener;
    EventSource source;
};

extern EventRegistry* DAT_145a61b90;
extern EventRegistry* DAT_1458cec18;
extern EventRegistry DAT_145a61df0;

EventRegistry* BSTGlobalEvent_EventSource_ctor_7(EventRegistry* storage, EventSource* shutdownEvents);
void BSTEventSource_Notify_3(EventSource* source, EventSink* sink);

void BSTGlobalEvent_Notify_3(EventSink* sink)
{
    EventRegistry* registry = DAT_145a61b90;
    if (!registry)
        DAT_145a61b90 = registry = BSTGlobalEvent_EventSource_ctor_7(&DAT_145a61df0, &DAT_1458cec18->source);

    BSTEventSource_Notify_3(&registry->source, sink);
}
}   // namespace f4m_140a49e40

// @f4 0x140a49e80
// BSTGlobalEvent::RegisterSink<HUDInventoryChangeMessageEvent>   bstglobalevent.h:58
namespace f4m_140a49e90 {
// src: RTTI (??_7?$BSTEventSink@UKillSDMEvent@BSTGlobalEvent@@@@6B@) - lazy-initialised KillSDMEvent sink.
struct KillSDMEvent;

// Stand-in for the object constructed by BSTGlobalEvent_EventSource_ctor. Only the fields needed here are declared.
struct KillSDMSink {
    void* vtable;       // +0x00
    int unk08;          // +0x08
    int unk0c;          // +0x0c
    BSSpinLock lock;    // +0x10
};

// src: RTTI (BSTGlobalEvent) - the owning global-event object, allocated elsewhere.
struct GlobalEventOwner;
extern void* DAT_1458cec18;

// The cached singleton and its in-place storage.
extern KillSDMSink* DAT_145a620d0;
extern KillSDMSink DAT_145a620e0;

extern "C" KillSDMSink* BSTGlobalEvent_EventSource_ctor(KillSDMSink* obj, void* owner);
extern "C" void BSTEventSource_RegisterSink(BSSpinLock* lock, KillSDMEvent* event);

void BSTGlobalEvent_RegisterSink(KillSDMEvent* event)
{
    KillSDMSink* sink = DAT_145a620d0;
    if (!sink) {
        sink = BSTGlobalEvent_EventSource_ctor(&DAT_145a620e0, (char*)DAT_1458cec18 + 0x10);
        DAT_145a620d0 = sink;
    }
    BSTEventSource_RegisterSink(&sink->lock, event);
}
}   // namespace f4m_140a49e90

// @f4 0x140a49f20
// BSTGlobalEvent::RegisterSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent> >   bstglobalevent.h:58
namespace f4m_140a49f30 {
struct Manager140a49f30 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a49f30 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a49f30* DAT_145a61b98;
extern Source140a49f30* DAT_1458cec18;
extern char DAT_145a61e60[];
Manager140a49f30* BSTGlobalEvent_EventSource_ctor_8(void* storage, void* source);
void BSTEventSource_RegisterSink_2(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_RegisterSink_2(void* item)
{
    Manager140a49f30* manager = DAT_145a61b98;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_8(DAT_145a61e60, DAT_1458cec18->data);
        DAT_145a61b98 = manager;
    }
    BSTEventSource_RegisterSink_2(manager->items, item);
}
}   // namespace f4m_140a49f30

// @f4 0x140a4a0c0
// BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a4a0d0 {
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
}   // namespace f4m_140a4a0d0

// @f4 0x140a4a0e0
// BSTArray<BSTEventSink<ShowHUDMessageEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<ShowHUDMessageEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140a4a0f0 {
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
}   // namespace f4m_140a4a0f0

// @f4 0x140a4a1b0
// BSTEventSource<HUDInventoryChangeMessageEvent>::BSTEventSource<HUDInventoryChangeMessageEvent>   bstevent.h:126
namespace f4m_140a4a1c0 {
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
struct LockedLists140A4A1C0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A4A1C0();
};

// Starts unlocked with empty lists.
LockedLists140A4A1C0::LockedLists140A4A1C0() : flag(false)
{
}
}   // namespace f4m_140a4a1c0

// @f4 0x140a4a220
// BSTEventSource<ShowHUDMessageEvent>::BSTEventSource<ShowHUDMessageEvent>   bstevent.h:126
namespace f4m_140a4a230 {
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
struct LockedLists140A4A230 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A4A230();
};

// Starts unlocked with empty lists.
LockedLists140A4A230::LockedLists140A4A230() : flag(false)
{
}
}   // namespace f4m_140a4a230

// @f4 0x140a4a2d0
// BSTOptional<ShowHUDMessageEvent>::BSTOptional<ShowHUDMessageEvent>   bstoptional.h:155
namespace f4m_140a4a2e0 {
extern "C" void BSFixedString_ctor(void* self, const void* other);

struct BSFixedString_140a4a2e0 {
    void* data;
};

struct FUN_140a4a2e0_Struct {
    BSFixedString_140a4a2e0 str0;
    BSFixedString_140a4a2e0 str8;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t unk18;
};

extern "C" FUN_140a4a2e0_Struct* BSTOptional_ctor(FUN_140a4a2e0_Struct* self, const FUN_140a4a2e0_Struct* other)
{
    self->unk18 = 0;
    BSFixedString_ctor(&self->str0, &other->str0);
    BSFixedString_ctor(&self->str8, &other->str8);
    self->unk10 = other->unk10;
    self->unk11 = other->unk11;
    self->unk12 = other->unk12;
    self->unk18 = 1;
    return self;
}
}   // namespace f4m_140a4a2e0

// @f4 0x140a4a400
// BSTValueEvent<ShowHUDMessageEvent>::BSTValueEvent<ShowHUDMessageEvent>   bstvalueevent.h:133
namespace f4m_140a4a410 {
extern "C" void BSFixedString_ctor(void* self, const void* other);

struct BSFixedString_140a4a2e0 {
    void* data;
};

struct FUN_140a4a2e0_Struct {
    BSFixedString_140a4a2e0 str0;
    BSFixedString_140a4a2e0 str8;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t unk18;
};

extern "C" FUN_140a4a2e0_Struct* BSTValueEvent_ctor(FUN_140a4a2e0_Struct* self, const FUN_140a4a2e0_Struct* other)
{
    self->unk18 = 0;
    BSFixedString_ctor(&self->str0, &other->str0);
    BSFixedString_ctor(&self->str8, &other->str8);
    self->unk10 = other->unk10;
    self->unk11 = other->unk11;
    self->unk12 = other->unk12;
    self->unk18 = 1;
    return self;
}
}   // namespace f4m_140a4a410

// @f4 0x140a4a460
// BSTValueEventSink<CanDisplayNextHUDMessage>::BSTValueEventSink<CanDisplayNextHUDMessage>   bstvalueevent.h:192
namespace f4m_140a4a470 {
// Value event CanDisplayNextHUDMessage.  src: RTTI
class CanDisplayNextHUDMessage {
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

extern GlobalEventSourceHolder* DAT_145a61bb0;
extern GlobalEventSourceHolder* DAT_145a61b78;
extern char DAT_145a61fb0[];
extern char DAT_145a61ca0[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_9(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_5(void* buffer, void* manager);
void BSTEventSource_RegisterSink_3(void* source, BSTEventSink<CanDisplayNextHUDMessage>* sink);
void BSTEventSource_Notify(void* source, BSTValueRequestEvent<CanDisplayNextHUDMessage>* event);

template <>
BSTValueEventSink<CanDisplayNextHUDMessage>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a61bb0;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ctor_9(DAT_145a61fb0, DAT_1458cec18 + 0x10);
        DAT_145a61bb0 = holder;
    }
    BSTEventSource_RegisterSink_3(holder->source, this);

    BSTValueRequestEvent<CanDisplayNextHUDMessage> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a61b78;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_5(DAT_145a61ca0, DAT_1458cec18 + 0x10);
        DAT_145a61b78 = requestHolder;
    }
    BSTEventSource_Notify(requestHolder->source, &request);
}
}   // namespace f4m_140a4a470

// @f4 0x140a4a510
// BSTValueEventSink<HasHUDMessagesEvent>::BSTValueEventSink<HasHUDMessagesEvent>   bstvalueevent.h:192
namespace f4m_140a4a520 {
// Value event HasHUDMessagesEvent.  src: RTTI
class HasHUDMessagesEvent {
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

extern GlobalEventSourceHolder* DAT_145a61bb8;
extern GlobalEventSourceHolder* DAT_145a61b70;
extern char DAT_145a62020[];
extern char DAT_145a61c30[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_10(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_6(void* buffer, void* manager);
void BSTEventSource_RegisterSink_4(void* source, BSTEventSink<HasHUDMessagesEvent>* sink);
void BSTEventSource_Notify_2(void* source, BSTValueRequestEvent<HasHUDMessagesEvent>* event);

template <>
BSTValueEventSink<HasHUDMessagesEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a61bb8;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ctor_10(DAT_145a62020, DAT_1458cec18 + 0x10);
        DAT_145a61bb8 = holder;
    }
    BSTEventSource_RegisterSink_4(holder->source, this);

    BSTValueRequestEvent<HasHUDMessagesEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a61b70;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_6(DAT_145a61c30, DAT_1458cec18 + 0x10);
        DAT_145a61b70 = requestHolder;
    }
    BSTEventSource_Notify_2(requestHolder->source, &request);
}
}   // namespace f4m_140a4a520

// @f4 0x140a4a5c0
// BSTValueEventSource<HUDMessageDisplayDataEvent>::BSTValueEventSource<HUDMessageDisplayDataEvent>   bstvalueevent.h:323
namespace f4m_140a4a5d0 {
extern "C" void* DAT_142d16b20[];
extern "C" uint8_t* DAT_145a61b98;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a61e60[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_8(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_RegisterSink_2(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_BroadcastEvent(void* self);

struct LockFields_140a4a5d0 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140a4a5d0() : owningThread(0), lockCount(0) {}
};

struct PadBase_140a4a5d0 {
    uint8_t pad00[0x18];
    uint8_t flag;
    PadBase_140a4a5d0() { flag = 0; }
};

struct EventSink_140a4a5d0 {
    void* vtbl;
    EventSink_140a4a5d0() { vtbl = DAT_142d16b20; }
};

struct EventSource_140a4a5d0 : EventSink_140a4a5d0, PadBase_140a4a5d0 {
    uint8_t pad_mid[0x7];
    LockFields_140a4a5d0 lock;
    EventSource_140a4a5d0();
};

// Constructs the 7_BSTValueEventSource_VHUDMessageDisplayDataEven value event source and registers it with its manager.
// src: reasoned name
EventSource_140a4a5d0::EventSource_140a4a5d0()
{
    if (!DAT_145a61b98) {
        DAT_145a61b98 = BSTGlobalEvent_EventSource_ctor_8(DAT_145a61e60, DAT_1458cec18 + 0x10);
    }
    BSTEventSource_RegisterSink_2(DAT_145a61b98 + 0x10, this);
    BSTValueEventSource_BroadcastEvent(this);
}
}   // namespace f4m_140a4a5d0

// @f4 0x140a4a7d0
// HUDMessageDisplayDataEvent::HUDMessageDisplayDataEvent   hudevents.h:258
namespace f4m_140a4a7e0 {
extern "C" void BSFixedString_ctor(void* self, const void* other);

struct BSFixedString_140a4a2e0 {
    void* data;
};

struct FUN_140a4a2e0_Struct {
    BSFixedString_140a4a2e0 str0;
    BSFixedString_140a4a2e0 str8;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t unk18;
};

extern "C" FUN_140a4a2e0_Struct* HUDMessageDisplayDataEvent_ctor(FUN_140a4a2e0_Struct* self, const FUN_140a4a2e0_Struct* other)
{
    self->unk18 = 0;
    BSFixedString_ctor(&self->str0, &other->str0);
    BSFixedString_ctor(&self->str8, &other->str8);
    self->unk10 = other->unk10;
    self->unk11 = other->unk11;
    self->unk12 = other->unk12;
    self->unk18 = 1;
    return self;
}
}   // namespace f4m_140a4a7e0

// @f4 0x140a4a870
// ThrottleMessageData::ThrottleMessageData
namespace f4m_140a4a880 {
// ThrottleMessageData_ctor assigns one small record to another: it first transfers the
// reference-counted pointer with the shared helper, then copies the payload.
// The callee's real name is unknown, so it is kept as BSFixedString_ctor.

extern "C" void BSFixedString_ctor(void* destination, const void* source);

struct Payload {
    void* object;   // +0x00: reference-counted pointer
    int valueA;     // +0x08
    int valueB;     // +0x0c
    int valueC;     // +0x10
};

extern "C" Payload* ThrottleMessageData_ctor(Payload* self, const Payload* other)
{
    BSFixedString_ctor(self, other);
    self->valueA = other->valueA;
    self->valueB = other->valueB;
    self->valueC = other->valueC;
    return self;
}
}   // namespace f4m_140a4a880

// @f4 0x140a4a8b0
// BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a4a8c0 {
struct BSTEventSinkHUDInventoryChangeMessageEvent;  // BSTEventSink<HUDInventoryChangeMessageEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDInventoryChangeMessageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDInventoryChangeMessageEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a4a8c0

// @f4 0x140a4a8f0
// BSTArray<BSTEventSink<ShowHUDMessageEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<ShowHUDMessageEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140a4a900 {
struct BSTEventSinkShowHUDMessageEvent;  // BSTEventSink<ShowHUDMessageEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ShowHUDMessageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowHUDMessageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkShowHUDMessageEventPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140a4a900

// @f4 0x140a4a9e0
// BSTEventSource<HUDInventoryChangeMessageEvent>::~BSTEventSource<HUDInventoryChangeMessageEvent>
namespace f4m_140a4a9f0 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a4a9f0

// @f4 0x140a4aa80
// BSTEventSource<ShowHUDMessageEvent>::~BSTEventSource<ShowHUDMessageEvent>
namespace f4m_140a4aa90 {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_dtor_2();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_dtor_2()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a4aa90

// @f4 0x140a4ac30
// BSTObjectArena<ThrottleMessageData,BSTObjectArenaHeapAlloc,8>::~BSTObjectArena<ThrottleMessageData,BSTObjectArenaHeapAlloc,8>   bstobjectarena.h:149
namespace f4m_140a4ac40 {
struct BSFixedString {
    const char* data;
    ~BSFixedString();
};
struct QueueElem_140a4ac40 {
    BSFixedString name;
    uint64_t payload[2];
};

struct QueuePage_140a4ac40 {
    QueueElem_140a4ac40 items[8];
    QueuePage_140a4ac40* next;
};

struct PagedQueue_140a4ac40 {
    QueuePage_140a4ac40* headPage;
    QueuePage_140a4ac40** tailNextPtr;
    QueuePage_140a4ac40* tailPage;
    QueuePage_140a4ac40* freePages;
    QueueElem_140a4ac40* writePtr;
    QueueElem_140a4ac40* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_140a4ac40* queue, QueuePage_140a4ac40* page);

inline void PagedQueue_140a4ac40::ReleaseHeadPage(bool freeMem) {
    QueuePage_140a4ac40* next = headPage->next;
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
void DestroyPagedQueue_140a4ac40(PagedQueue_140a4ac40* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140a4ac40();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 8) {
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
        QueuePage_140a4ac40* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_140a4ac40

// @f4 0x140a4ad90
// BSTValueEvent<ShowHUDMessageEvent>::~BSTValueEvent<ShowHUDMessageEvent>
namespace f4m_140a4ada0 {
void BSFixedString_dtor(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. An optional pair of BSFixedStrings: the strings, then the flag at +0x18.
struct OptionalStringPairF18 {
    void* first;           // 00 (a BSFixedString)
    void* second;          // 08 (a BSFixedString)
    char unk10[0x8];
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Releases both strings (second first) and
// clears the flag.
void BSTValueEvent_dtor(OptionalStringPairF18* optional)
{
    if (optional->present) {
        BSFixedString_dtor(&optional->second);
        BSFixedString_dtor(&optional->first);
        optional->present = false;
    }
}
}   // namespace f4m_140a4ada0

// @f4 0x140a4adc0
// BSTValueEventSink<CanDisplayNextHUDMessage>::~BSTValueEventSink<CanDisplayNextHUDMessage>   bstvalueevent.h:201
namespace f4m_140a4add0 {
// BSTValueEventSink<CanDisplayNextHUDMessage>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_CanDisplayNextHUDMessage {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<CanDisplayNextHUDMessage> and of its base BSTEventSink<CanDisplayNextHUDMessage> (src: RTTI)
extern const void* const DAT_142d16b50[];
extern const void* const DAT_142d16b38[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a61bb0;
// BSTEventSource<CanDisplayNextHUDMessage>::UnregisterSink
void BSTEventSource_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<CanDisplayNextHUDMessage> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_CanDisplayNextHUDMessage(BSTValueEventSink_CanDisplayNextHUDMessage* sink)
{
    sink->vtable = DAT_142d16b50;
    if (DAT_145a61bb0) {
        BSTEventSource_UnregisterSink(DAT_145a61bb0 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d16b38;
}
}   // namespace f4m_140a4add0

// @f4 0x140a4ae10
// BSTValueEventSink<HasHUDMessagesEvent>::~BSTValueEventSink<HasHUDMessagesEvent>   bstvalueevent.h:201
namespace f4m_140a4ae20 {
// BSTValueEventSink<HasHUDMessagesEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_HasHUDMessagesEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<HasHUDMessagesEvent> and of its base BSTEventSink<HasHUDMessagesEvent> (src: RTTI)
extern const void* const DAT_142d16b80[];
extern const void* const DAT_142d16b68[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a61bb8;
// BSTEventSource<HasHUDMessagesEvent>::UnregisterSink
void BSTEventSource_UnregisterSink_2(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<HasHUDMessagesEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_HasHUDMessagesEvent(BSTValueEventSink_HasHUDMessagesEvent* sink)
{
    sink->vtable = DAT_142d16b80;
    if (DAT_145a61bb8) {
        BSTEventSource_UnregisterSink_2(DAT_145a61bb8 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d16b68;
}
}   // namespace f4m_140a4ae20

// @f4 0x140a4aed0
// BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>::~EventSource<HUDInventoryChangeMessageEvent>
namespace f4m_140a4aee0 {
struct RegisteredObject140a4aee0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a620d0;

void BSTGlobalEvent_EventSource_dtor(RegisteredObject140a4aee0* self)
{
    BSTEventSource_dtor(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a620d0 = nullptr;
}
}   // namespace f4m_140a4aee0

// @f4 0x140a4af00
// BSTGlobalEvent::EventSource<ShowHUDMessageEvent>::~EventSource<ShowHUDMessageEvent>
namespace f4m_140a4af10 {
struct RegisteredObject140a4af10 { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_dtor_2(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a620d8;

void BSTGlobalEvent_EventSource_dtor_2(RegisteredObject140a4af10* self)
{
    BSTEventSource_dtor_2(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a620d8 = nullptr;
}
}   // namespace f4m_140a4af10

// @f4 0x140a4af50
// HUDMessageDisplayDataEvent::~HUDMessageDisplayDataEvent
namespace f4m_140a4af60 {
void BSFixedString_dtor(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. An optional pair of BSFixedStrings: the strings, then the flag at +0x18.
struct OptionalStringPairF18 {
    void* first;           // 00 (a BSFixedString)
    void* second;          // 08 (a BSFixedString)
    char unk10[0x8];
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Releases both strings (second first) and
// clears the flag.
void HUDMessageDisplayDataEvent_dtor(OptionalStringPairF18* optional)
{
    if (optional->present) {
        BSFixedString_dtor(&optional->second);
        BSFixedString_dtor(&optional->first);
        optional->present = false;
    }
}
}   // namespace f4m_140a4af60

// @f4 0x140a4b080
// BSTEventSink<HUDInventoryChangeMessageEvent>::`scalar deleting destructor'
namespace f4m_140a4b090 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct HUDInventoryChangeMessageEvent;

// src: RTTI (BSTEventSink<HUDInventoryChangeMessageEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* BSTEventSink<HUDInventoryChangeMessageEvent>::BSTEventSink_scalar_deleting_destructor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a4b090

// @f4 0x140a4b0d0
// BSTEventSink<ShowHUDMessageEvent>::`scalar deleting destructor'
namespace f4m_140a4b0e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct ShowHUDMessageEvent;

// src: RTTI (BSTEventSink<ShowHUDMessageEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* BSTEventSink<ShowHUDMessageEvent>::BSTEventSink_scalar_deleting_destructor_2(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a4b0e0

// @f4 0x140a4b120
// BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent> >::`scalar deleting destructor'
namespace f4m_140a4b130 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
void MemoryManager_UpdateInitState(void* a, uint32_t* b);
void MemoryManager_Deallocate(void* a, void* sink, uint32_t c);
}

class HUDMessageDisplayDataEvent {};
template <class T> class BSTValueRequestEvent {};

template <class T>
class BSTEventSink {
public:
    virtual void Unk0() {}
    BSTEventSink(uint8_t flags);
};

// src: RTTI
template <>
BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>::BSTEventSink(uint8_t flags)
{
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
}

template class BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>;
}   // namespace f4m_140a4b130

// @f4 0x140a4b170
// BSTEventSink<CanDisplayNextHUDMessage>::`scalar deleting destructor'
namespace f4m_140a4b180 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class CanDisplayNextHUDMessage;

// src: RTTI (BSTEventSink<CanDisplayNextHUDMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_3(unsigned int flags);
};

template <>
void* BSTEventSink<CanDisplayNextHUDMessage>::BSTEventSink_scalar_deleting_destructor_3(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a4b180

// @f4 0x140a4b1c0
// BSTEventSink<HasHUDMessagesEvent>::`scalar deleting destructor'
namespace f4m_140a4b1d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class HasHUDMessagesEvent;

// src: RTTI (BSTEventSink<HasHUDMessagesEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_4(unsigned int flags);
};

template <>
void* BSTEventSink<HasHUDMessagesEvent>::BSTEventSink_scalar_deleting_destructor_4(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a4b1d0

// @f4 0x140a4b210
// BSTValueEventSink<CanDisplayNextHUDMessage>::`scalar deleting destructor'
namespace f4m_140a4b220 {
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

// src: RTTI (CanDisplayNextHUDMessage): the event; its value is one byte.
class CanDisplayNextHUDMessage {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<CanDisplayNextHUDMessage>* DAT_145a61bb0;  // the event's value source

void BSTEventSource_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<CanDisplayNextHUDMessage>::~BSTValueEventSink()
{
    if (DAT_145a61bb0) {
        BSTEventSource_UnregisterSink(DAT_145a61bb0->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<CanDisplayNextHUDMessage>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<CanDisplayNextHUDMessage>* BSTValueEventSink_scalar_deleting_destructor(BSTValueEventSink<CanDisplayNextHUDMessage>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<CanDisplayNextHUDMessage>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a4b220

// @f4 0x140a4b2a0
// BSTValueEventSink<HasHUDMessagesEvent>::`scalar deleting destructor'
namespace f4m_140a4b2b0 {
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

// src: RTTI (HasHUDMessagesEvent): the event; its value is one byte.
class HasHUDMessagesEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<HasHUDMessagesEvent>* DAT_145a61bb8;  // the event's value source

void BSTEventSource_UnregisterSink_2(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<HasHUDMessagesEvent>::~BSTValueEventSink()
{
    if (DAT_145a61bb8) {
        BSTEventSource_UnregisterSink_2(DAT_145a61bb8->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<HasHUDMessagesEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<HasHUDMessagesEvent>* BSTValueEventSink_scalar_deleting_destructor_2(BSTValueEventSink<HasHUDMessagesEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<HasHUDMessagesEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a4b2b0

// @f4 0x140a4b330
// BSTValueEventSource<HUDMessageDisplayDataEvent>::`scalar deleting destructor'
namespace f4m_140a4b340 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTValueEventSource_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTValueEventSource_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a4b340

// @f4 0x140a4b390
// BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>::`scalar deleting destructor'
namespace f4m_140a4b3a0 {
extern const void* DAT_142c4b900[];
extern void* DAT_145a620d0;
extern unsigned int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

struct ShutdownEventSinkStorage
{
    const void* vtable;
    void* eventState;
    void* ownedState;
};

extern void BSTEventSource_dtor(void* state);
extern void MemoryManager_UpdateInitState(void* allocator, unsigned int* state);
extern void MemoryManager_Deallocate(void* allocator, void* memory, bool aligned);

// src: RTTI BSTEventSink<BSTGlobalEvent::KillSDMEvent>; reasoned deleting-destructor name.
ShutdownEventSinkStorage* DestroyShutdownEventSink(
    ShutdownEventSinkStorage* object, unsigned int flags)
{
    BSTEventSource_dtor(&object->ownedState);
    object->vtable = DAT_142c4b900;
    DAT_145a620d0 = 0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a4b3a0

// @f4 0x140a4b400
// BSTGlobalEvent::EventSource<ShowHUDMessageEvent>::`scalar deleting destructor'
namespace f4m_140a4b410 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a620d8;

struct EventSource140a4b410 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a4b410* BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_dtor_2(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a4b410* EventSource140a4b410::BSTGlobalEvent_EventSource_scalar_deleting_destructor(uint32_t flags)
{
    BSTEventSource_dtor_2(source);
    vftable = DAT_142c4b900;
    DAT_145a620d8 = NULL;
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
}   // namespace f4m_140a4b410

// @f4 0x140a4b470
// HUDMessagesModel::`scalar deleting destructor'
namespace f4m_140a4b480 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDMessagesModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDMessagesModel_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDMessagesModel_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a4b480

// @f4 0x140a4b4d0
// ThrottleMessageData::`scalar deleting destructor'
namespace f4m_140a4b4e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* ThrottleMessageData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a4b4e0

// @f4 0x140a4b530
// BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a4b540 {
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
}   // namespace f4m_140a4b540

// @f4 0x140a4b590
// BSTArray<BSTEventSink<ShowHUDMessageEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140a4b5a0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_2(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a4b5a0

// @f4 0x140a4b5f0
// BSTObjectArena<ShowHUDMessageEvent,BSTObjectArenaHeapAlloc,8>::Add   bstobjectarena.h:176
namespace f4m_140a4b600 {
extern "C" void* BSTObjectArena_Reserve(void* self);
extern "C" void BSFixedString_ctor(void* self, const void* other);

struct Cls_140a4b600 {
    uint8_t unk00[0x30];
    uint32_t unk30;
};

struct Elem_140a4b600 {
    uint8_t unk00[8];
    uint8_t unk08[8];
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
};

extern "C" uint32_t BSTObjectArena_Add(Cls_140a4b600* self, const Elem_140a4b600* src)
{
    Elem_140a4b600* dst = static_cast<Elem_140a4b600*>(BSTObjectArena_Reserve(self));
    if (dst != nullptr) {
        BSFixedString_ctor(dst, src);
        BSFixedString_ctor(dst->unk08, src->unk08);
        dst->unk10 = src->unk10;
        dst->unk11 = src->unk11;
        dst->unk12 = src->unk12;
    }
    return self->unk30 - 1;
}
}   // namespace f4m_140a4b600

// @f4 0x140a4b6c0
// BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a4b6d0 {
struct BSTEventSinkHUDInventoryChangeMessageEvent;  // BSTEventSink<HUDInventoryChangeMessageEvent>

// BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDInventoryChangeMessageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDInventoryChangeMessageEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDInventoryChangeMessageEvent*));
}
}   // namespace f4m_140a4b6d0

// @f4 0x140a4b700
// BSTArray<BSTEventSink<ShowHUDMessageEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a4b710 {
struct BSTEventSinkShowHUDMessageEvent;  // BSTEventSink<ShowHUDMessageEvent>

// BSTArray<BSTEventSink<ShowHUDMessageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowHUDMessageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkShowHUDMessageEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkShowHUDMessageEvent*));
}
}   // namespace f4m_140a4b710

// @f4 0x140a4b880
// BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a4b890 {
struct BSTEventSinkHUDInventoryChangeMessageEvent;  // BSTEventSink<HUDInventoryChangeMessageEvent>

// BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDInventoryChangeMessageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDInventoryChangeMessageEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a4b890

// @f4 0x140a4b8b0
// BSTArray<BSTEventSink<ShowHUDMessageEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140a4b8c0 {
struct BSTEventSinkShowHUDMessageEvent;  // BSTEventSink<ShowHUDMessageEvent>

// BSTArray<BSTEventSink<ShowHUDMessageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowHUDMessageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkShowHUDMessageEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a4b8c0

// @f4 0x140a4ba30
// BSTObjectArena<ThrottleMessageData,BSTObjectArenaHeapAlloc,8>::Clear   bstobjectarena.h:367
namespace f4m_140a4ba40 {
struct BSFixedString {
    const char* data;
    ~BSFixedString();
};
struct QueueElem_140a4ba40 {
    BSFixedString name;
    uint64_t payload[2];
};

struct QueuePage_140a4ba40 {
    QueueElem_140a4ba40 items[8];
    QueuePage_140a4ba40* next;
};

struct PagedQueue_140a4ba40 {
    QueuePage_140a4ba40* headPage;
    QueuePage_140a4ba40** tailNextPtr;
    QueuePage_140a4ba40* tailPage;
    QueuePage_140a4ba40* freePages;
    QueueElem_140a4ba40* writePtr;
    QueueElem_140a4ba40* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_140a4ba40* queue, QueuePage_140a4ba40* page);

inline void PagedQueue_140a4ba40::ReleaseHeadPage(bool freeMem) {
    QueuePage_140a4ba40* next = headPage->next;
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
void ClearPagedQueue_140a4ba40(PagedQueue_140a4ba40* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140a4ba40();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 8) {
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
            QueuePage_140a4ba40* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_140a4ba40

// @f4 0x140a4bb70
// BSTObjectArena<ShowHUDMessageEvent,BSTObjectArenaHeapAlloc,8>::ClearFront   bstobjectarena.h:346
namespace f4m_140a4bb80 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

void BSFixedString_dtor(PooledStringHandle* string);  // BSFixedString's destructor

// src: reasoned name. One 0x18-byte entry of the stack: two names at +0x8 and +0x0.
struct NamedStackEntry18 {
    PooledStringHandle name00;  // 00
    PooledStringHandle name08;  // 08
    char unk10[0x8];
};

// src: reasoned name. A stack of entries kept in 0xc0-byte blocks: the block at +0x0, the top at +0x28 and
// the count at +0x30.
struct NamedEntryStack18 {
    char* block;  // 00
    char unk08[0x20];
    NamedStackEntry18* top;  // 28
    uint32_t count;  // 30
};

void BSTObjectArena_RemoveHeadPage(NamedEntryStack18* stack, bool flag);  // moves to the next block

// src: reasoned name (one instance of a pop template). Destroys the top entry's names, steps past it (moving to the
// next block at the end of this one) and counts one entry less.
void BSTObjectArena_ClearFront(NamedEntryStack18* stack, bool flag)
{
    NamedStackEntry18* entry = stack->top;
    BSFixedString_dtor(&entry->name08);
    BSFixedString_dtor(&entry->name00);
    stack->top = reinterpret_cast<NamedStackEntry18*>(reinterpret_cast<char*>(stack->top) + 0x18);
    if (reinterpret_cast<char*>(stack->top) >= stack->block + 0xc0) {
        BSTObjectArena_RemoveHeadPage(stack, flag);
    }
    --stack->count;
}
}   // namespace f4m_140a4bb80

// @f4 0x140a4bbd0
// BSTObjectArena<ThrottleMessageData,BSTObjectArenaHeapAlloc,8>::ClearFront   bstobjectarena.h:346
namespace f4m_140a4bbe0 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

void BSFixedString_dtor(PooledStringHandle* string);  // BSFixedString's destructor

// src: reasoned name. One 0x18-byte entry of the stack: a name first.
struct NameStackEntry18 {
    PooledStringHandle name;  // 00
    char unk08[0x10];
};

// src: reasoned name. A stack of entries kept in 0xc0-byte blocks: the block, the top at +0x28 and the count at +0x30.
struct NameEntryStack18 {
    char* block;              // 00
    char unk08[0x20];
    NameStackEntry18* top;    // 28
    uint32_t count;           // 30
};

void BSTObjectArena_RemoveHeadPage_2(NameEntryStack18* stack, bool flag);  // moves to the next block

// src: reasoned name (one instance of a pop template). Destroys the top entry's name, steps past it (moving to the
// next block at the end of this one) and counts one entry less.
void BSTObjectArena_ClearFront_2(NameEntryStack18* stack, bool flag)
{
    BSFixedString_dtor(&stack->top->name);
    ++stack->top;
    if (reinterpret_cast<char*>(stack->top) >= stack->block + 0xc0) {
        BSTObjectArena_RemoveHeadPage_2(stack, flag);
    }
    --stack->count;
}
}   // namespace f4m_140a4bbe0

// @f4 0x140a4bcb0
// BSTValueEventSource<HUDMessageDisplayDataEvent>::ClearValueIfHasValue   bstvalueevent.h:400
namespace f4m_140a4bcc0 {
struct LockedSpinLock : BSSpinLock
{
	void BSSpinLock_Lock(const char* a_name) throw();  // lock

	void Unlock()
	{
		uint32_t expected = lockCount;
		uint32_t desired = expected - 1;
		if (desired == 0) {
			owningThread = 0;
			_mm_mfence();
			_InterlockedCompareExchange((long*)&lockCount, desired, expected);
		} else {
			_InterlockedDecrement((long*)&lockCount);
		}
	}
};

// Holds a spin lock for the lifetime of the guard.
struct SpinLockGuard
{
	explicit SpinLockGuard(LockedSpinLock* a_lock) :
		lock(a_lock)
	{
		lock->BSSpinLock_Lock(0);
	}

	~SpinLockGuard()
	{
		if (lock)
			lock->Unlock();
	}

	LockedSpinLock* lock;
};

struct BSFixedString
{
	~BSFixedString() throw();

	const char* data;  // 00
};

struct NamePair
{
	BSFixedString first;   // 00
	BSFixedString second;  // 08
	uint64_t      unk10;   // 10
};

struct OptionalNames
{
	NamePair value;  // 00
	bool     has;    // 18

	void Reset()
	{
		if (has) {
			value.~NamePair();
			has = false;
		}
	}
};

// src: reasoned
struct NamedEntry
{
	void BSTValueEventSource_BroadcastEvent() throw();
	void BSTValueEventSource_ClearValueIfHasValue();

	uint64_t       unk00;    // 00
	OptionalNames  names;    // 08
	LockedSpinLock lock;     // 28
};

void NamedEntry::BSTValueEventSource_ClearValueIfHasValue()
{
	SpinLockGuard guard(&lock);
	if (names.has) {
		names.Reset();
		BSTValueEventSource_BroadcastEvent();
	}
}
}   // namespace f4m_140a4bcc0

// @f4 0x140a4bd70
// BSTValueEventSink<CanDisplayNextHUDMessage>::HasValueAndValueIs   bstvalueevent.h:224
namespace f4m_140a4bd80 {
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
}   // namespace f4m_140a4bd80

// @f4 0x140a4bdf0
// BSTValueEventSink<HasHUDMessagesEvent>::HasValueAndValueIs   bstvalueevent.h:224
namespace f4m_140a4be00 {
struct FUN_140a4be00_Object {
    uint8_t base[8];
    uint8_t value;
    uint8_t hasValue;
    uint8_t pad[2];
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, int spins);

// Compares the optional byte with another value while holding the object's lock.
bool BSTValueEventSink_HasValueAndValueIs_2(FUN_140a4be00_Object* object, const uint8_t* other)
{
    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);
    bool equal = false;
    if (object->hasValue) {
        equal = object->value == *other;
    }
    if (lock) {
        uint32_t count = lock->lockCount;
        if (count - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return equal;
}
}   // namespace f4m_140a4be00

// @f4 0x140a4be70
// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a4be80 {
// BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEvent();
};

extern BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEvent* g_145a620d0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEventSingleton::KillSDM()
{
    if (g_145a620d0) {
        g_145a620d0->~BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEvent();
        g_145a620d0 = nullptr;
    }
}
}   // namespace f4m_140a4be80

// @f4 0x140a4bea0
// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140a4beb0 {
// BSTGlobalEvent::EventSource<ShowHUDMessageEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowHUDMessageEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceShowHUDMessageEvent();
};

extern BSTGlobalEvent_EventSourceShowHUDMessageEvent* g_145a620d8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceShowHUDMessageEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowHUDMessageEventSingleton::KillSDM()
{
    if (g_145a620d8) {
        g_145a620d8->~BSTGlobalEvent_EventSourceShowHUDMessageEvent();
        g_145a620d8 = nullptr;
    }
}
}   // namespace f4m_140a4beb0

// @f4 0x140a4bed0
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a4bee0 {
// BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEvent();
};

extern BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEvent* g_145a620d0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>>>
struct BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEventSDMBase::KillSDM()
{
    if (g_145a620d0) {
        g_145a620d0->~BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEvent();
        g_145a620d0 = nullptr;
    }
}
}   // namespace f4m_140a4bee0

// @f4 0x140a4bf00
// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowHUDMessageEvent> > > >::KillSDM   bstsingleton.h:128
namespace f4m_140a4bf10 {
// BSTGlobalEvent::EventSource<ShowHUDMessageEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowHUDMessageEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceShowHUDMessageEvent();
};

extern BSTGlobalEvent_EventSourceShowHUDMessageEvent* g_145a620d8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>>>>
struct BSTGlobalEvent_EventSourceShowHUDMessageEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowHUDMessageEventSDMBase::KillSDM()
{
    if (g_145a620d8) {
        g_145a620d8->~BSTGlobalEvent_EventSourceShowHUDMessageEvent();
        g_145a620d8 = nullptr;
    }
}
}   // namespace f4m_140a4bf10

// @f4 0x140a4bf30
// BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a4bf40 {
struct BSTEventSinkHUDInventoryChangeMessageEvent;  // BSTEventSink<HUDInventoryChangeMessageEvent>

// BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDInventoryChangeMessageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDInventoryChangeMessageEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkHUDInventoryChangeMessageEvent*));
}
}   // namespace f4m_140a4bf40

// @f4 0x140a4bf60
// BSTArray<BSTEventSink<ShowHUDMessageEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140a4bf70 {
struct BSTEventSinkShowHUDMessageEvent;  // BSTEventSink<ShowHUDMessageEvent>

// BSTArray<BSTEventSink<ShowHUDMessageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowHUDMessageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkShowHUDMessageEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkShowHUDMessageEvent*));
}
}   // namespace f4m_140a4bf70

// @f4 0x140a4bf90
// BSTEventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage> >::Notify   bstevent.h:207
namespace f4m_140a4bfa0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a4bfa0Functor {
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
        Unknown140a4bfa0Functor functor;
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

class UnknownEvent140a4bfa0;
class Unknown140a4bfa0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a4bfa0 {
public:
    virtual ~UnknownSink140a4bfa0();
    virtual int ProcessEvent(const UnknownEvent140a4bfa0* event, Unknown140a4bfa0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a4bfa0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a4bfa0*> sinks;
    BSTArray<UnknownSink140a4bfa0*> pendingRegisters;
    BSTArray<UnknownSink140a4bfa0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140a4bfa0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a4bfa0::BSTEventSource_Notify(const UnknownEvent140a4bfa0* event)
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
}   // namespace f4m_140a4bfa0

// @f4 0x140a4c290
// BSTEventSource<BSTValueRequestEvent<HasHUDMessagesEvent> >::Notify   bstevent.h:207
namespace f4m_140a4c2a0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a4c2a0Functor {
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
        Unknown140a4c2a0Functor functor;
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

class UnknownEvent140a4c2a0;
class Unknown140a4c2a0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a4c2a0 {
public:
    virtual ~UnknownSink140a4c2a0();
    virtual int ProcessEvent(const UnknownEvent140a4c2a0* event, Unknown140a4c2a0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a4c2a0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a4c2a0*> sinks;
    BSTArray<UnknownSink140a4c2a0*> pendingRegisters;
    BSTArray<UnknownSink140a4c2a0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_2(const UnknownEvent140a4c2a0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a4c2a0::BSTEventSource_Notify_2(const UnknownEvent140a4c2a0* event)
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
}   // namespace f4m_140a4c2a0

// @f4 0x140a4c590
// BSTEventSource<HUDMessageDisplayDataEvent>::Notify   bstevent.h:207
namespace f4m_140a4c5a0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a4c5a0Functor {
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
        Unknown140a4c5a0Functor functor;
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

class UnknownEvent140a4c5a0;
class Unknown140a4c5a0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a4c5a0 {
public:
    virtual ~UnknownSink140a4c5a0();
    virtual int ProcessEvent(const UnknownEvent140a4c5a0* event, Unknown140a4c5a0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a4c5a0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a4c5a0*> sinks;
    BSTArray<UnknownSink140a4c5a0*> pendingRegisters;
    BSTArray<UnknownSink140a4c5a0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_3(const UnknownEvent140a4c5a0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a4c5a0::BSTEventSource_Notify_3(const UnknownEvent140a4c5a0* event)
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
}   // namespace f4m_140a4c5a0

// @f4 0x140a4c890
// BSTValueEventSink<CanDisplayNextHUDMessage>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140a4c8a0 {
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

// src: RTTI (CanDisplayNextHUDMessage): the event; its value is one byte.
class CanDisplayNextHUDMessage {
public:
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<CanDisplayNextHUDMessage>, called from its ProcessEvent at 0x140a4ca10). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_OnEventReceived(ValueEventSinkFields<CanDisplayNextHUDMessage>* sink, const OptionalEventValue<CanDisplayNextHUDMessage>* value)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *value;
    sink->changed = true;
}
}   // namespace f4m_140a4c8a0

// @f4 0x140a4c930
// BSTValueEventSink<HasHUDMessagesEvent>::OnEventReceived   bstvalueevent.h:294
namespace f4m_140a4c940 {
struct FUN_140a4c940_Optional {
    uint8_t value;
    uint8_t hasValue;
};

struct FUN_140a4c940_Object {
    uint8_t base[8];
    FUN_140a4c940_Optional optional;
    uint8_t changed;
    uint8_t pad;
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, int spins);

// Assigns another optional byte to the object's one while holding its lock, and marks the object changed.
void BSTValueEventSink_OnEventReceived_2(FUN_140a4c940_Object* object, const FUN_140a4c940_Optional* other)
{
    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);
    FUN_140a4c940_Optional* target = &object->optional;
    if (other != target) {
        if (other->hasValue) {
            target->value = other->value;
            if (!target->hasValue) {
                target->hasValue = 1;
            }
        } else if (target->hasValue) {
            target->hasValue = 0;
        }
    }
    object->changed = 1;
    if (lock) {
        uint32_t count = lock->lockCount;
        if (count - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace f4m_140a4c940

// @f4 0x140a4ca00
// BSTValueEventSink<CanDisplayNextHUDMessage>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140a4ca10 {
void BSTValueEventSink_OnEventReceived();

int BSTValueEventSink_ProcessEvent()
{
    BSTValueEventSink_OnEventReceived();
    return 0;
}
}   // namespace f4m_140a4ca10

// @f4 0x140a4ca10
// BSTValueEventSink<HasHUDMessagesEvent>::ProcessEvent   bstvalueevent.h:210
namespace f4m_140a4ca20 {
// src: RTTI (?$BSTValueEventSink@VHasHUDMessagesEvent, virtual function slot 1)
// The value-event sink forwards the received event to the shared update helper.
struct HasHUDMessagesEvent;
struct BSTValueEventSinkHasHUDMessages;

void BSTValueEventSink_OnEventReceived_2(BSTValueEventSinkHasHUDMessages* sink, const HasHUDMessagesEvent* event);

int HasHUDMessagesEventSink_ReceiveEvent(BSTValueEventSinkHasHUDMessages* sink,
                                         const HasHUDMessagesEvent* event) {
    BSTValueEventSink_OnEventReceived_2(sink, event);
    return 0;
}
}   // namespace f4m_140a4ca20

// @f4 0x140a4cb30
// BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a4cb40 {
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

struct HUDInventoryChangeMessageEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_3(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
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

extern BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent >* g_145a620d0;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_3(this);
    if (g_145a620d0) {
        g_145a620d0->~EventSource();
        g_145a620d0 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a4cb40

// @f4 0x140a4cb70
// BSTGlobalEvent::EventSource<ShowHUDMessageEvent>::ProcessEvent   bstglobalevent.h:123
namespace f4m_140a4cb80 {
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

struct ShowHUDMessageEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_3(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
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

extern BSTGlobalEvent::EventSource<ShowHUDMessageEvent >* g_145a620d8;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ShowHUDMessageEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->BSTEventSource_UnregisterSink_3(this);
    if (g_145a620d8) {
        g_145a620d8->~EventSource();
        g_145a620d8 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a4cb80

// @f4 0x140a4cc20
// BSTValueEventSource<HUDMessageDisplayDataEvent>::QHasValue   bstvalueevent.h:385
namespace f4m_140a4cc30 {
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
}   // namespace f4m_140a4cc30

// @f4 0x140a4cd50
// BSTEventSource<HUDInventoryChangeMessageEvent>::RegisterSink   bstevent.h:131
namespace f4m_140a4cd60 {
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
}   // namespace f4m_140a4cd60

// @f4 0x140a4cf00
// BSTEventSource<ShowHUDMessageEvent>::RegisterSink   bstevent.h:131
namespace f4m_140a4cf10 {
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
}   // namespace f4m_140a4cf10

// @f4 0x140a4d0b0
// BSTEventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent> >::RegisterSink   bstevent.h:131
namespace f4m_140a4d0c0 {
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
}   // namespace f4m_140a4d0c0

// @f4 0x140a4d260
// BSTEventSource<CanDisplayNextHUDMessage>::RegisterSink   bstevent.h:131
namespace f4m_140a4d270 {
extern const unsigned char DAT_142c4a948[];

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);  // BSSpinLock::Lock  // src: PDB 1.10.155

struct BSTEventSink  // src: PDB 1.10.155
{
    virtual ~BSTEventSink() throw();
    virtual uint32_t ProcessEvent(const void* arEvent, void* arSource);
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase  // src: PDB 1.10.155
{
    uint32_t Find(const T& item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < this->size && index == 0xFFFFFFFF; ++i) {
            if (((const T*)this->data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void QRemove(uint32_t index)
    {
        uint32_t count = 1;
        uint32_t tail = this->size - index - 1;
        if (tail < count) {
            count = tail;
        }
        this->MoveItems(this->data, index, this->size - count, count, sizeof(T));
        --this->size;
    }
};

struct BSTEventSource  // src: PDB 1.10.155
{
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;
};

struct AllocatorFunctorStorage
{
    const void* vftable;
    void* allocator;
};

// BSTEventSource<CanDisplayNextHUDMessage>::RegisterSink  // src: PDB 1.10.155
void BSTEventSource_RegisterSink_3(BSTEventSource* this_, BSTEventSink* pSink)
{
    if (pSink == nullptr)
        return;

    BSSpinLock_Lock(&this_->mLock, nullptr);

    BSTArray<BSTEventSink*>* target;
    if (this_->cNotifying > 0) {
        target = &this_->pPendingRegistersA;
        if (target->Find(pSink) == 0xFFFFFFFF) {
            AllocatorFunctorStorage functor;
            functor.vftable = DAT_142c4a948;
            functor.allocator = target;
            uint32_t index = target->AddUninitialized(
                reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                target->capacity, 8);
            if (index != 0xFFFFFFFF) {
                BSTEventSink** dest = (BSTEventSink**)target->data + index;
                if (dest)
                    *dest = pSink;
            }
        }
    } else {
        target = &this_->pSinksA;
        if (target->Find(pSink) == 0xFFFFFFFF) {
            AllocatorFunctorStorage functor;
            functor.vftable = DAT_142c4a948;
            functor.allocator = target;
            uint32_t index = target->AddUninitialized(
                reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                target->capacity, 8);
            if (index != 0xFFFFFFFF) {
                BSTEventSink** dest = (BSTEventSink**)target->data + index;
                if (dest)
                    *dest = pSink;
            }
        }
    }

    uint32_t unregIndex = this_->pPendingUnregistersA.Find(pSink);
    if (unregIndex != 0xFFFFFFFF) {
        this_->pPendingUnregistersA.QRemove(unregIndex);
    }

    long lockCount = this_->mLock.lockCount;
    if (lockCount - 1 == 0) {
        this_->mLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&this_->mLock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&this_->mLock.lockCount);
    }
}
}   // namespace f4m_140a4d270

// @f4 0x140a4d410
// BSTEventSource<HasHUDMessagesEvent>::RegisterSink   bstevent.h:131
namespace f4m_140a4d420 {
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
}   // namespace f4m_140a4d420

// @f4 0x140a4d5c0
// BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a4d5d0 {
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
}   // namespace f4m_140a4d5d0

// @f4 0x140a4d620
// BSTArray<BSTEventSink<ShowHUDMessageEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140a4d630 {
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
}   // namespace f4m_140a4d630

// @f4 0x140a4d680
// BSTObjectArena<ShowHUDMessageEvent,BSTObjectArenaHeapAlloc,8>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140a4d690 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct Block {
    char data[0xc0];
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
}   // namespace f4m_140a4d690

// @f4 0x140a4d700
// BSTObjectArena<ThrottleMessageData,BSTObjectArenaHeapAlloc,8>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140a4d710 {
struct Node_140a4d710
{
    char pad000[0xc0];
    Node_140a4d710* next;           // 0xC0
};

struct Pool_140a4d710
{
    Node_140a4d710* head;           // 0x00
    Pool_140a4d710* self;           // 0x08
    Node_140a4d710* tail;           // 0x10
    Node_140a4d710* freeList;       // 0x18
    void* cursor20;                 // 0x20
    Node_140a4d710* cursor28;       // 0x28
};

void BSTObjectArenaHeapAlloc_Deallocate(Pool_140a4d710* pool, Node_140a4d710* node);

// Removes the head node; frees it with BSTObjectArenaHeapAlloc_Deallocate when release is set, otherwise keeps it on the free list.
void BSTObjectArena_RemoveHeadPage_2(Pool_140a4d710* pool, bool release)
{
    Node_140a4d710* node = pool->head;
    Node_140a4d710* next = node->next;
    if (node == pool->tail)
    {
        pool->self = pool;
        pool->cursor20 = 0;
        pool->cursor28 = 0;
        pool->tail = 0;
    }
    else
    {
        pool->cursor28 = next;
    }
    if (release)
    {
        BSTObjectArenaHeapAlloc_Deallocate(pool, node);
        pool->head = next;
    }
    else
    {
        node->next = pool->freeList;
        Node_140a4d710* old = pool->head;
        pool->head = next;
        pool->freeList = old;
    }
}
}   // namespace f4m_140a4d710

// @f4 0x140a4d780
// BSTObjectArena<ShowHUDMessageEvent,BSTObjectArenaHeapAlloc,8>::Reserve   bstobjectarena.h:72
namespace f4m_140a4d790 {
// src: reasoned name. The allocator embedded at the start of the pool; 0x141b138a0 is its Allocate(size).
class EmbeddedPoolHeap18 {
public:
    void* BSTObjectArenaHeapAlloc_Allocate(size_t size);

    void* unk00;  // 00
};

// src: reasoned name. One pool block: 8 items of 0x18 bytes, then the link to the next block.
struct PoolBlock18 {
    char items[0xc0];   // 00
    PoolBlock18* next;  // c0
};

// src: reasoned name. A pool of 0x18-byte items carved out of linked blocks.
struct ItemPool18 {
    EmbeddedPoolHeap18 heap;   // 00
    PoolBlock18** tail;        // 08  link field of the last block
    PoolBlock18* current;      // 10  block items are taken from
    PoolBlock18* freeBlocks;   // 18  blocks to reuse
    char* cursor;              // 20  next free item in the current block
    PoolBlock18* first;        // 28
    uint32_t count;            // 30
};

// src: reasoned name (one instance of a block-pool template). Returns room for one more item, starting a new
// block (reused or from the embedded allocator) when the current one is full.
void* BSTObjectArena_Reserve(ItemPool18* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 0xc0) {
        PoolBlock18* block = pool->freeBlocks;
        if (block) {
            pool->freeBlocks = block->next;
        } else {
            block = static_cast<PoolBlock18*>(pool->heap.BSTObjectArenaHeapAlloc_Allocate(sizeof(PoolBlock18)));
        }
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    char* item = pool->cursor;
    ++pool->count;
    pool->cursor = item + 0x18;
    return item;
}
}   // namespace f4m_140a4d790

// @f4 0x140a4d810
// BSTObjectArena<ThrottleMessageData,BSTObjectArenaHeapAlloc,8>::Reserve   bstobjectarena.h:72
namespace f4m_140a4d820 {
// src: reasoned name. The allocator embedded at the start of the pool; 0x141b138a0 is its Allocate(size).
class EmbeddedPoolHeap18 {
public:
    void* BSTObjectArenaHeapAlloc_Allocate(size_t size);

    void* unk00;  // 00
};

// src: reasoned name. One pool block: 8 items of 0x18 bytes, then the link to the next block.
struct PoolBlock18 {
    char items[0xc0];   // 00
    PoolBlock18* next;  // c0
};

// src: reasoned name. A pool of 0x18-byte items carved out of linked blocks.
struct ItemPool18 {
    EmbeddedPoolHeap18 heap;   // 00
    PoolBlock18** tail;        // 08  link field of the last block
    PoolBlock18* current;      // 10  block items are taken from
    PoolBlock18* freeBlocks;   // 18  blocks to reuse
    char* cursor;              // 20  next free item in the current block
    PoolBlock18* first;        // 28
    uint32_t count;            // 30
};

// src: reasoned name (one instance of a block-pool template). Returns room for one more item, starting a new
// block (reused or from the embedded allocator) when the current one is full.
void* BSTObjectArena_Reserve_2(ItemPool18* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 0xc0) {
        PoolBlock18* block = pool->freeBlocks;
        if (block) {
            pool->freeBlocks = block->next;
        } else {
            block = static_cast<PoolBlock18*>(pool->heap.BSTObjectArenaHeapAlloc_Allocate(sizeof(PoolBlock18)));
        }
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    char* item = pool->cursor;
    ++pool->count;
    pool->cursor = item + 0x18;
    return item;
}
}   // namespace f4m_140a4d820

// @f4 0x140a4d8a0
// BSTValueEventSource<HUDMessageDisplayDataEvent>::SetValue   bstvalueevent.h:367
namespace f4m_140a4d8b0 {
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
}   // namespace f4m_140a4d8b0

// @f4 0x140a4d940
// BSTEventSource<HUDInventoryChangeMessageEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140a4d950 {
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

    void BSTEventSource_UnregisterSink_4(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink_4(BSTEventSink* sink) {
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
}   // namespace f4m_140a4d950

// @f4 0x140a4dae0
// BSTEventSource<ShowHUDMessageEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140a4daf0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_2(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_2(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a4daf0

// @f4 0x140a4dc80
// BSTEventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent> >::UnregisterSink   bstevent.h:166
namespace f4m_140a4dc90 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_3(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_3(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a4dc90

// @f4 0x140a4de20
// BSTEventSource<CanDisplayNextHUDMessage>::UnregisterSink   bstevent.h:166
namespace f4m_140a4de30 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_4(void* array, uint32_t index, uint32_t count);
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
}   // namespace f4m_140a4de30

// @f4 0x140a4dfc0
// BSTEventSource<HasHUDMessagesEvent>::UnregisterSink   bstevent.h:166
namespace f4m_140a4dfd0 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_5(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_5(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a4dfd0

// @f4 0x142a7ab90
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a7aba0 {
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
}   // namespace f4m_142a7aba0

// @f4 0x142a7abc0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a7abd0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a7abd0

// @f4 0x142a7abd0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a7abe0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a7abe0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a7abe0

// @f4 0x142a7ac20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a7ac30 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a7ac30

// @f4 0x142a7ac30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a7ac40 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a7ac40

// @f4 0x142a7ac40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a7ac50 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a7ac50

// @f4 0x142a7ac50
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a7ac60 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a7ac60

// @f4 0x142a7ac70
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a7ac80 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a7ac80

// @f4 0x142a7ac90
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a7aca0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a7aca0

// @f4 0x142a7ad00
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a7ad10 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a7ad10

// @f4 0x142a7ad20
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a7ad30 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a7ad30

// @f4 0x142a7ad40
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a7ad50 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a7ad50

// @f4 0x142a7ad60
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a7ad70 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a7ad70

// @f4 0x142a7ad80
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a7ad90 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a620c4;
extern float DAT_145a620c8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a620c4 = fBS2HkScaleSC_f;
	DAT_145a620c8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a7ad90

// @f4 0x142a7adb0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a7adc0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a620b4;
extern float DAT_145a620b8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a620b4 = fHk2BSScaleSC;
	DAT_145a620b8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a7adc0

// @f4 0x142bc9600
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc9610 {
struct HandleObject {
    virtual void Destroy();
    virtual void DeleteThis();

    long referenceState;

    void Release() {
        const uint32_t remaining = _InterlockedExchangeAdd(&referenceState, -1) - 1;
        if (!(remaining & 0x3ff)) {
            DeleteThis();
        }
    }
};

struct ObjectHandleSlot {
    HandleObject* object;
    uint32_t generation;
    uint32_t nextFreeSlot;
};

const int32_t HandleSlotCount = 1 << 21;
extern ObjectHandleSlot DAT_1438cd038[HandleSlotCount];

void destroy_HandleEntries() {
    int32_t index = HandleSlotCount - 1;
    ObjectHandleSlot* slot = DAT_1438cd038 + HandleSlotCount;
    do {
        HandleObject* object = (--slot)->object;
        if (object) {
            object->Release();
        }
    } while (--index >= 0);
}
}   // namespace f4m_142bc9610

// @f4 0x142bc9660
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc9670 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc9670

// @f4 0x142bc9670
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc9680 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc9680

// @f4 0x142bc9680
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc9690 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc9690
