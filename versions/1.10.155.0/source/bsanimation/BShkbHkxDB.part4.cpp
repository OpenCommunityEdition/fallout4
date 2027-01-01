#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <cstring>
#include <string.h>
#include <intrin.h>

// @f4 0x1414a9610
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTrait   bstlocklessqueue.h:386
namespace f4m_1414a9620 {
struct _1414a9620_Entry {
    int64_t f00;
    int64_t f08;
    uint64_t f10[6];
    _1414a9620_Entry() : f00(-1), f08(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

struct _1414a9620_Ring {
    void* buf[2048];
    volatile long f10000;
    uint8_t pad0[0x7c];
    volatile long f10080;
    uint8_t pad1[0x7c];
    volatile long f10100;
    uint8_t pad2[0x7c];
    volatile long f10180;
    uint8_t pad3[0x7c];

    _1414a9620_Ring() {
        memset(buf, 0, sizeof(buf));
        f10000 = 0;
        f10100 = 0;
        f10080 = 0;
        f10180 = 0;
    }
};

extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add(_1414a9620_Ring* r, _1414a9620_Entry* e);

struct LockFreeEntryMap_1414a9620 {
    _1414a9620_Entry entries[1024];
    _1414a9620_Ring ring1;
    _1414a9620_Ring ring2;

    LockFreeEntryMap_1414a9620();
};

// Initializes the lock-free entry map and enqueues all 1024 free entries.
// src: reasoned name
LockFreeEntryMap_1414a9620::LockFreeEntryMap_1414a9620() {
    for (int i = 0; i < 1024; ++i) {
        BSTLocklessQueue_PtrMultiProdCons_Add(&ring2, &entries[i]);
    }
}
}   // namespace f4m_1414a9620

// @f4 0x1414a98d0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::EntryD   bsresourcestreamer.h:441
namespace f4m_1414a98e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x4000];
    unsigned char m4000;
    uint8_t pad4001[0x1840f];
    unsigned char m1c410;
    uint8_t pad1c411[0x5fef];
    int m22400;
    uint8_t pad22404[0x3c];
    __int64 m22440;
    __int64 m22448;
    void* m22450;
    void* m22458;
    void* m22460;
    void* m22468;
    void* m22470;
    void* m22478;
    int m22480;
    uint8_t pad22484[0x4];
    void* m22488;
    void* m22490;
    void* m22498;
    int m224a0;
};

struct Object2
{
    void* m0;
};

extern "C" {
    extern unsigned char hkxDBDataName[];
    extern unsigned char DAT_143827bcc[];
    void* memset(void*, int, uint64_t);
}

void BSTLocklessQueue_ObjQueueBase_ctor(void*);
void BSFixedString_ctor_2(void*);
void BSFixedString_ctor(void*, void*);

void* BSResource_Streamer_ctor(Object* apArg1)
{
    BSTLocklessQueue_ObjQueueBase_ctor((uint8_t*)apArg1 + 0x4000);
    int count = 0x3ff;
    Object2* cur = (Object2*)((uint8_t*)apArg1 + 0x1c410);
    uint64_t zero = 0;
    do
    {
        ((Object2*)((uint8_t*)cur - 0x10))->m0 = (void*)zero;
        BSFixedString_ctor((uint8_t*)cur - 8, hkxDBDataName);
        BSFixedString_ctor_2(cur);
        cur = (Object2*)((uint8_t*)cur + 0x18);
        --count;
    } while (count >= 0);

    apArg1->m22400 = (int)zero;
    (&apArg1->m22440)[0] = -1;
    (&apArg1->m22448)[0] = -1;
    apArg1->m22450 = (void*)zero;
    apArg1->m22458 = (void*)zero;
    apArg1->m22460 = (void*)zero;
    apArg1->m22468 = (void*)zero;
    apArg1->m22470 = (void*)zero;
    (&apArg1->m22478)[0] = (void*)zero;
    (&apArg1->m22480)[0] = (int)zero;
    apArg1->m22488 = (void*)zero;
    apArg1->m22498 = DAT_143827bcc;
    apArg1->m22490 = (void*)zero;
    apArg1->m224a0 = (int)zero;
    (*(void**)&apArg1->m22440) = (void*)zero;
    (*(void**)&apArg1->m22448) = (void*)zero;
    memset(apArg1, 0, 0x4000);
    return apArg1;
}
}   // namespace f4m_1414a98e0

// @f4 0x1414a9be0
// BShkbHkxDB::StreamAdaptor::StreamAdaptor   bshkbhkxdb.cpp:143
namespace f4m_1414a9bf0 {
extern void* DAT_142db9c28;

struct RefCountedStream_1414a9bf0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    uint32_t unk08Data;                          
    uint32_t refCount;                           
    uint64_t unk10;                              
    uint64_t unk18;                              
    uint64_t unk20;                              
    uint64_t unk28;                              
};

struct StreamAdaptor_1414a9bf0
{
    void* vtable;                                
    uint32_t state;                              
    uint32_t unk0c;                              
    RefCountedStream_1414a9bf0* stream;          
    uint64_t unk18;                              
};

StreamAdaptor_1414a9bf0* BShkbHkxDB_StreamAdaptor_ctor(StreamAdaptor_1414a9bf0* object, RefCountedStream_1414a9bf0** source)
{
    object->state = 0xffff0001;
    (&object->vtable)[0] = &DAT_142db9c28;

    object->stream = *source;
    RefCountedStream_1414a9bf0* stream = *source;

    if (stream != 0)
    {
        uint32_t observed = stream->refCount;
        uint32_t previous;
        uint32_t desired;
        do
        {
            previous = observed;
            desired = previous + 0x1000;
            observed = _InterlockedCompareExchange((long*)&stream->refCount, desired, previous);
        } while (observed != previous);
    }

    object->unk18 = 0;

    RefCountedStream_1414a9bf0* target = object->stream;
    for (;;)
    {
        uint32_t observed = target->refCount;
        uint32_t desired = observed | 0xe;
        if (_InterlockedCompareExchange((long*)&target->refCount, desired, observed) == observed)
            break;
    }

    target->unk08();

    return object;
}
}   // namespace f4m_1414a9bf0
