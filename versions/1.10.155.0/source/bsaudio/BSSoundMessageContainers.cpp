#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <intrin.h>

// @f4 0x141aee550
// SoundMessageList::~SoundMessageList   bssoundmessagecontainers.cpp:28
namespace f4m_141aee560 {
void SoundMessageList_Clear();

void SoundMessageList_dtor(void)
{
    SoundMessageList_Clear();
    return;
}
}   // namespace f4m_141aee560

// @f4 0x141aee560
// SoundMessageList::RemoveHead   bssoundmessagecontainers.cpp:36
namespace f4m_141aee570 {
struct QueueNode
{
    uint8_t payload[0x28];
    QueueNode* next;
    QueueNode* previous;
};

struct NodeQueue
{
    QueueNode* first;
    QueueNode* last;
};

QueueNode* SoundMessageList_RemoveHead(NodeQueue* queue)
{
    QueueNode* node = 0;
    if (queue->first || queue->last)
    {
        node = queue->first;
        if (node == queue->last)
        {
            queue->last = 0;
            queue->first = 0;
        }
        else
        {
            QueueNode* next = node->next;
            queue->first = next;
            if (next)
                next->previous = 0;
            node->next = 0;
            node->previous = 0;
        }
    }
    return node;
}
}   // namespace f4m_141aee570

// @f4 0x141aee5b0
// SoundMessageList::AddHead   bssoundmessagecontainers.cpp:60
namespace f4m_141aee5c0 {
struct Node
{
    uint8_t unknown000[0x28];
    Node* previous;
    Node* next;
};

struct List
{
    Node* last;
    Node* first;
};

void SoundMessageList_AddHead(List* list, Node* node)
{
    Node* tail = list->last;
    if (tail == 0 && list->first == tail)
    {
        list->first = node;
        list->last = node;
        return;
    }
    node->previous = tail;
    node->next = 0;
    list->last->next = node;
    list->last = node;
}
}   // namespace f4m_141aee5c0

// @f4 0x141aee5f0
// SoundMessageList::RemoveTail   bssoundmessagecontainers.cpp:76
namespace f4m_141aee600 {
class NiAVObject;

template <class T> class NiPointer {
public:
    ~NiPointer();

private:
    T* ptr;
};

class BSSoundMessage {
public:
    union {
        float vector3[3];
        unsigned short curve[5];
    };
    __int64 iData;
    void* pData;
    NiPointer<NiAVObject> spData;
    BSSoundMessage* pNext;
    BSSoundMessage* pPrev;
    unsigned int uiID;
    unsigned int uiMessage : 31;
    unsigned int bitForwarded : 1;
};

class SoundMessageList {
public:
    BSSoundMessage* RemoveTail();

private:
    BSSoundMessage* pHead;
    BSSoundMessage* pTail;
};

// src: PC_PDB_2019 0x141aee600
BSSoundMessage* SoundMessageList::RemoveTail() {
    BSSoundMessage* message = nullptr;
    if (pHead || pTail) {
        message = pTail;
        if (pHead == message) {
            pTail = nullptr;
            pHead = nullptr;
        } else {
            pTail = message->pPrev;
            if (pTail)
                pTail->pNext = nullptr;
            message->pNext = nullptr;
            message->pPrev = nullptr;
        }
    }
    return message;
}
}   // namespace f4m_141aee600

// @f4 0x141aee640
// SoundMessageList::AddTail   bssoundmessagecontainers.cpp:102
namespace f4m_141aee650 {
// A queued render command; only the intrusive links this function touches are named.
struct RenderCommand;

struct RenderCommandLinks
{
    RenderCommand* next;
    RenderCommand* prev;

    RenderCommandLinks(RenderCommand* next_, RenderCommand* prev_) : next(next_), prev(prev_) {}
};

struct RenderCommand
{
    RenderCommandLinks& Links() { return *reinterpret_cast<RenderCommandLinks*>(reinterpret_cast<char*>(this) + 0x28); }
};

struct RenderCommandList
{
    RenderCommand* head;
    RenderCommand* tail;

    void PushBack(RenderCommand* command);
};

// src: reasoned name: appends a node to a head/tail intrusive doubly linked list (next +0x28, prev +0x30);
// the callers queue freshly built render commands into a per-pass list.
void RenderCommandList::PushBack(RenderCommand* command)
{
    if (!head && !tail) {
        head = command;
        tail = command;
        return;
    }
    command->Links() = RenderCommandLinks(0, tail);
    tail->Links().next = command;
    tail = command;
}
}   // namespace f4m_141aee650

// @f4 0x141aee680
// SoundMessageList::SwapContents   bssoundmessagecontainers.cpp:118
namespace f4m_141aee690 {
// src: REASONED exchanges the two corresponding fields in each record.
void ExchangeQwordPairsAt0And8With0And8(uint64_t* first, uint64_t* second) {
    const uint64_t savedFirst = second[0];
    const uint64_t savedSecond = second[1];
    second[0] = first[0];
    second[1] = first[1];
    first[0] = savedFirst;
    first[1] = savedSecond;
}
}   // namespace f4m_141aee690

// @f4 0x141aee7b0
// SoundMessageStack::~SoundMessageStack   bssoundmessagecontainers.cpp:151
namespace f4m_141aee7c0 {
void SoundMessageStack_Clear();

void SoundMessageStack_dtor(void)
{
    SoundMessageStack_Clear();
    return;
}
}   // namespace f4m_141aee7c0

// @f4 0x141aee7c0
// SoundMessageStack::Push   bssoundmessagecontainers.cpp:159
namespace f4m_141aee7d0 {
// src: engine scrap-heap deferred-free queue (DAT_1438cc980 is the scrap heap,
// DAT_1438cce00 its initialisation state, seen in sibling functions).
extern "C" __declspec(dllimport) unsigned __int64 GetTickCount64(void);

extern "C" uint32_t DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980;

void BSSoundMessage_dtor(void* object);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* object, uint32_t flags);

struct DeferredNode {
    DeferredNode* unk00;
    DeferredNode* unk08;
    DeferredNode* unk10;
    DeferredNode* unk18;
    DeferredNode* unk20;
    DeferredNode* next;
};

struct DeferredQueue {
    DeferredNode* head;
    unsigned __int64 lastFlushTime;
    uint32_t pendingCount;
    bool enabled;
};

void SoundMessageStack_Push(DeferredQueue* queue, DeferredNode** slot)
{
    if (!*slot)
        return;
    if (queue->enabled && queue->pendingCount > 0x200 &&
        GetTickCount64() - queue->lastFlushTime > 1000) {
        DeferredNode* node = *slot;
        if (node) {
            BSSoundMessage_dtor(node);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
        }
        *slot = 0;
        return;
    }
    (*slot)->next = queue->head;
    queue->head = *slot;
    ++queue->pendingCount;
    *slot = 0;
}
}   // namespace f4m_141aee7d0

// @f4 0x141aee880
// SoundMessageStack::Pop   bssoundmessagecontainers.cpp:180
namespace f4m_141aee890 {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool aligned);

    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class NiAVObject;
template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

private:
    T* object;
};

class BSSoundMessage {
public:
    BSSoundMessage()
        : iData(0), pData(nullptr), pNext(nullptr), pPrev(nullptr), uiID(-1), uiMessage(0), bitForwarded(0) {
        memset(&vector3, 0, sizeof(vector3));
    }

private:
    friend class SoundMessageStack;

    struct SoundVector {
        float x;
        float y;
        float z;
    };
    union {
        SoundVector vector3;
        unsigned short curve[5];
    };
    __int64 iData;
    void* pData;
    NiPointer<NiAVObject> spData;
    BSSoundMessage* pNext;
    BSSoundMessage* pPrev;
    unsigned int uiID;
    unsigned int uiMessage : 31;
    unsigned int bitForwarded : 1;
};

class SoundMessageStack {
public:
    BSSoundMessage* Pop();

private:
    BSSoundMessage* pHead;
    unsigned __int64 lastAllocationTime;
    unsigned int count;
    bool canAllocate;
};

// src: PC_PDB_2019 0x141aee890
BSSoundMessage* SoundMessageStack::Pop() {
    BSSoundMessage* message = nullptr;
    if (pHead) {
        message = pHead;
        pHead = message->pNext;
        message->pNext = nullptr;
        --count;
    } else if (canAllocate) {
        void* storage = MemoryManager::GetSingleton()->Allocate(sizeof(BSSoundMessage), 0, false);
        message = storage ? ::new (storage) BSSoundMessage : nullptr;
        message->pNext = nullptr;
        lastAllocationTime = GetTickCount64();
    }
    return message;
}
}   // namespace f4m_141aee890

// @f4 0x141aee960
// SoundMessageStack::Clear   bssoundmessagecontainers.cpp:203
namespace f4m_141aee970 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class RefCounted_141aee970
{
public:
    virtual void Unk00();
    virtual void DeleteThis();      // 0x08

    volatile long refCount;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct Ptr_141aee970
{
    Ptr_141aee970() throw() : object(0) {}
    Ptr_141aee970(RefCounted_141aee970* p) throw() : object(p)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    ~Ptr_141aee970() throw()
    {
        RefCounted_141aee970* p = object;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->DeleteThis();
    }
    Ptr_141aee970& operator=(RefCounted_141aee970* p) throw()
    {
        RefCounted_141aee970* old = object;
        if (old != p)
        {
            if (p)
                _InterlockedIncrement(&p->refCount);
            object = p;
            if (old && AtomicDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }

    RefCounted_141aee970* object;
};

void NiObjectGarbage_Add(Ptr_141aee970* ptr) throw();

struct Node_141aee970
{
    char pad00[0x20];
    Ptr_141aee970 object;   // 0x20

    ~Node_141aee970() throw() {}
    static void operator delete(void* p) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(p, false);
    }
};

struct Owner_141aee970
{
    char pad00[0x14];
    uint8_t flag;   // 0x14

    Node_141aee970* SoundMessageStack_Pop() throw();
    void SoundMessageStack_Clear() throw();
};

void SoundMessageStack_Clear(Owner_141aee970* self)
{
    uint8_t saved = self->flag;
    self->flag = 0;
    Node_141aee970* node = self->SoundMessageStack_Pop();
    while (node)
    {
        if (node)
        {
            if (node->object.object)
            {
                {
                    Ptr_141aee970 tmp(node->object.object);
                    NiObjectGarbage_Add(&tmp);
                }
                node->object = 0;
            }
            delete node;
        }
        node = self->SoundMessageStack_Pop();
    }
    self->flag = saved;
}
}   // namespace f4m_141aee970

// @f4 0x141aeea50
// BSSoundMessage::`scalar deleting destructor'
namespace f4m_141aeea60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSSoundMessage_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSSoundMessage_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSSoundMessage_dtor(apArg1, apArg2);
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
}   // namespace f4m_141aeea60
