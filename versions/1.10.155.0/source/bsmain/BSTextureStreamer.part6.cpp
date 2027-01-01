#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <stdint.h>
#include <cstdint>
#include <new>

// @f4 0x141cb98a0
// BSTextureStreamer::Manager::RequestLoadForArraySlice   bstexturestreamer.cpp:1846
namespace f4m_141cb98b0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* event);

struct RefObject_141cb98b0
{
    virtual ~RefObject_141cb98b0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Request_141cb98b0
{
    char pad00[0x78];
    char name[8];
};

struct ObjectPtr_141cb98b0
{
    RefObject_141cb98b0* ptr;
    ObjectPtr_141cb98b0& operator=(RefObject_141cb98b0* p) throw()
    {
        RefObject_141cb98b0* old = ptr;
        if (old != p)
        {
            if (p)
                _InterlockedIncrement(&p->refCount);
            ptr = p;
            if (old && AtomicDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

struct Item_141cb98b0
{
    char pad00[0xb0];
    uint64_t result;
    char pad0b8[0x10];
    ObjectPtr_141cb98b0 object;
    char name[8];
    uint64_t userData;
    char pad0e0[8];
    uint32_t type;
    uint32_t priority;
    char pad0f0[4];
    uint32_t state;
    char pad0f8[0xc];
    uint32_t count;
    char pad108[2];
    bool cancelled;
    char pad10b;
    bool active;
    bool finished;
};

struct Manager_141cb98b0
{
    char pad00[0x88080];
    char queue[0x8200];
    char pool[0x8b20];
    void* event;
};

Item_141cb98b0* BSTLocklessQueue_PtrMultiProdCons_Next(void* pool);
struct Spin_141cb98b0
{
    uint32_t n;
    Spin_141cb98b0() throw() : n(0) {}
    void Yield() throw() { if (n < 10000) { ++n; Sleep(0); } else Sleep(1); }
};

inline Item_141cb98b0* AcquireItem(void* pool)
{
    Spin_141cb98b0 spin;
    Item_141cb98b0* item = BSTLocklessQueue_PtrMultiProdCons_Next(pool);
    while (!item)
    {
        spin.Yield();
        item = BSTLocklessQueue_PtrMultiProdCons_Next(pool);
    }
    return item;
}
inline Item_141cb98b0* AcquireItem2(void* pool)
{
    Item_141cb98b0* item;
    uint32_t spins = 0;
    while ((item = BSTLocklessQueue_PtrMultiProdCons_Next(pool)) == 0)
    {
        if (spins < 10000) { ++spins; Sleep(0); }
        else Sleep(1);
    }
    return item;
}

void BSFixedString_op_assign(void* dst, const void* src);
void BSTextureStreamer_NativeDesc_op_assign(Item_141cb98b0* item, Request_141cb98b0* request);
void BSTLocklessQueue_PtrMultiProdCons_Add(void* queue, Item_141cb98b0* item);

bool BSTextureStreamer_Manager_RequestLoadForArraySlice(Manager_141cb98b0* self, RefObject_141cb98b0* object, Request_141cb98b0* request,
                   uint32_t type, uint32_t priority, uint64_t userData)
{
    Spin_141cb98b0 spin;
    Item_141cb98b0* item = BSTLocklessQueue_PtrMultiProdCons_Next(self->pool);
    while (!item)
    {
        spin.Yield();
        item = BSTLocklessQueue_PtrMultiProdCons_Next(self->pool);
    }
    BSFixedString_op_assign(item->name, request->name);
    BSTextureStreamer_NativeDesc_op_assign(item, request);
    item->result = 0;
    item->object = object;
    item->type = type;
    item->priority = priority;
    item->state = 0;
    item->count = 1;
    item->cancelled = false;
    item->userData = userData;
    item->active = true;
    item->finished = false;
    BSTLocklessQueue_PtrMultiProdCons_Add(self->queue, item);
    SetEvent(self->event);
    return true;
}
}   // namespace f4m_141cb98b0
