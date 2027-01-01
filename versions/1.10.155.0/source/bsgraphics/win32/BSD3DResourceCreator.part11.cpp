#include "f4_common.h"
#include <d3d11.h>
#include <intrin.h>
#include <cstdint>
#include <windows.h>

// @f4 0x141d4b930
// `anonymous namespace'::WaitPresentBarrier   bsd3dresourcecreator.cpp:42
namespace f4m_141d4b940 {
extern "C" volatile uint32_t BSGraphics_PresentBarrier;
extern "C" __declspec(dllimport) void Sleep(uint32_t milliseconds);

// src: reasoned name — waits for the global flag to clear.
void WaitPresentBarrier_f()
{
    while (BSGraphics_PresentBarrier)
        Sleep(1);
}
}   // namespace f4m_141d4b940

// @f4 0x141d4b960
// EscalateRequest   bsd3dresourcecreator.cpp:1217
namespace f4m_141d4b970 {
// src: PC_PDB_2019 0x141d4b970

struct ReqDesc_141d4b970 {
    int32_t type;
    uint32_t unk04;
    uint64_t key;
};

struct ReqNode_141d4b970 {
    int32_t type;
    uint32_t unk04;
    uint64_t unk08;
    ReqNode_141d4b970* next;
    uint64_t key;
};

struct ReqQueue_141d4b970 {
    ReqNode_141d4b970* head;
    ReqNode_141d4b970** tailNext;
};

void target_141d4b970(const ReqDesc_141d4b970* desc, ReqQueue_141d4b970* queue) {
    ReqNode_141d4b970* cur = queue->head;
    ReqNode_141d4b970* head = cur;
    ReqNode_141d4b970* prev = nullptr;
    ReqNode_141d4b970* escHead = nullptr;
    ReqNode_141d4b970* escTail = nullptr;
    while (cur) {
        switch (desc->type) {
        case 0:
            if (cur->type != 0 && cur->type != 5 && cur->type != 6) {
                goto next_node;
            }
            break;
        case 1:
            if (cur->type != 2) {
                goto next_node;
            }
            break;
        default:
            goto next_node;
        }
        if (cur->key == desc->key) {
            if (cur == head) {
                head = cur->next;
            }
            if (prev) {
                prev->next = cur->next;
            }
            if (escTail) {
                escTail->next = cur;
            } else {
                escHead = cur;
            }
            escTail = cur;
            cur = cur->next;
            continue;
        }
    next_node:
        prev = cur;
        cur = cur->next;
    }
    if (escHead) {
        escTail->next = head;
        queue->head = escHead;
        if (prev) {
            while (prev->next) {
                prev = prev->next;
            }
            queue->tailNext = &prev->next;
        } else {
            while (escTail->next) {
                escTail = escTail->next;
            }
            queue->tailNext = &escTail->next;
        }
    }
}
}   // namespace f4m_141d4b970

// @f4 0x141d4ba80
// BSD3DResourceCreator::AddRequestToObject<BSGraphics::ImmutableConstantBuffer>   bsd3dresourcecreator.cpp:795
namespace f4m_141d4ba90 {
typedef void* EventHandle;
extern "C" __declspec(dllimport) int __stdcall ResetEvent(EventHandle event);

struct EventPool
{
    unsigned char poolStorage[0x99128];
    EventHandle* events;
    uintptr_t queueState[5];
    __int64 reservation;
};

struct EventRequest
{
    void* requestOwner;
    void* completionContext;
    EventHandle* event;
    long pendingCount;
};

void BSD3DResourceCreator_AddRequestToObject(EventPool* pool, EventRequest* request)
{
    const __int64 reservation = _InterlockedIncrement64(&pool->reservation);
    EventHandle* event = pool->events + (static_cast<uint32_t>(reservation) & 0xfff);
    ResetEvent(*event);
    request->event = event;
    _InterlockedIncrement(&request->pendingCount);
}
}   // namespace f4m_141d4ba90

// @f4 0x141d4bad0
// BSD3DResourceCreator::AddRequestToObject<BSGraphics::Buffer>   bsd3dresourcecreator.cpp:795
namespace f4m_141d4bae0 {
struct EventSource
{
    uint8_t unknown000[0x99128];
    HANDLE* events;
    uint8_t unknown99130[0x28];
    int64_t ticket;
};

struct EventSlot
{
    uint8_t unknown000[0x28];
    HANDLE* eventSlot;
    uint8_t unknown030[0x14];
    long count;
};

void BSD3DResourceCreator_AddRequestToObject_2(EventSource* object, EventSlot* output)
{
    uint64_t index = _InterlockedIncrement64(&object->ticket);
    index &= 0xfff;
    HANDLE* slot = &object->events[index];
    ResetEvent(*slot);
    output->eventSlot = slot;
    _InterlockedIncrement(&output->count);
}
}   // namespace f4m_141d4bae0

// @f4 0x141d4bb20
// BSD3DResourceCreator::AddRequestToObject<BSGraphics::StructuredBuffer>   bsd3dresourcecreator.cpp:795
namespace f4m_141d4bb30 {
extern "C" void* imp_ResetEvent;

struct Cls_141d4bb30 {
    uint8_t unk00[0x99128];
    void** array99128;
    uint8_t unk99130[0x28];
    volatile long long counter99158;
};

struct Obj_141d4bb30 {
    uint8_t unk00[0x28];
    void** ptr28;
    volatile long refCount30;
};

extern "C" void BSD3DResourceCreator_AddRequestToObject_3(Cls_141d4bb30* self, Obj_141d4bb30* obj)
{
    uint64_t idx = _InterlockedExchangeAdd64(&self->counter99158, 1);
    void** array = self->array99128;
    idx = (idx + 1) & 0xFFF;
    void** slot = array + idx;
    void* handle = *slot;
    reinterpret_cast<int(__stdcall*)(void*)>(imp_ResetEvent)(handle);
    obj->ptr28 = slot;
    _InterlockedIncrement(&obj->refCount30);
}
}   // namespace f4m_141d4bb30
