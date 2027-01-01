#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "MemoryManager.h"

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
