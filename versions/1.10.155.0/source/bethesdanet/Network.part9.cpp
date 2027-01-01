#include "f4_common.h"
#include <new>
#include <utility>
#include <memory>
#include <type_traits>
#include <windows.h>

// @f4 0x1425f4000
// ?Enqueue@__QueueInternal_ThreadSafe@?$ProducerConsumerQueue@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@UThreadSafe@ta@2@@bnet@@QEAAX$$QEAV?$UniquePtr@VBaseCallback@bnet@@@3@@Z
namespace f4m_1425f4010 {
extern void impl_Mutex_lock(void* apMutex);
extern void impl_Mutex_unlock(void* apMutex);
extern void std_vector_Reserve(void* apVector, size_t auiCount);

struct SharedPtr1425f40b0
{
    SharedPtr1425f40b0(SharedPtr1425f40b0&& arOther)
        : pObj(arOther.pObj)
        , pRep(arOther.pRep)
    {
        arOther.pObj = 0;
        arOther.pRep = 0;
    }

    void* pObj;
    void* pRep;
};

struct Vector1425f40b0
{
    bool Inside(const SharedPtr1425f40b0* apPtr) const
    {
        return apPtr < pLast && !(pFirst > apPtr);
    }

    void Reserve(size_t auiCount)
    {
        if (pLast == pEnd)
        {
            std_vector_Reserve(this, auiCount);
        }
    }

    static void Construct(SharedPtr1425f40b0* apDst, SharedPtr1425f40b0&& arVal)
    {
        ::new (static_cast<void*>(apDst)) SharedPtr1425f40b0(std::move(arVal));
    }

    void PushBack(SharedPtr1425f40b0&& arVal)
    {
        if (Inside(&arVal))
        {
            size_t uiIdx = static_cast<size_t>(&arVal - pFirst);
            Reserve(1);
            Construct(pLast, std::move(pFirst[uiIdx]));
            ++pLast;
        }
        else
        {
            Reserve(1);
            Construct(pLast, std::move(arVal));
            ++pLast;
        }
    }

    SharedPtr1425f40b0* pFirst;
    SharedPtr1425f40b0* pLast;
    SharedPtr1425f40b0* pEnd;
};

struct Queue1425f40b0
{
    void ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue(SharedPtr1425f40b0&& arVal);

    void* pVtbl;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Vector1425f40b0 kItems;
};

void Queue1425f40b0::ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue(SharedPtr1425f40b0&& arVal)
{
    impl_Mutex_lock(this);
    kItems.PushBack(std::move(arVal));
    impl_Mutex_unlock(this);
}
}   // namespace f4m_1425f4010

// @f4 0x1425f40a0
// ?Enqueue@__QueueInternal_ThreadSafe@?$ProducerConsumerQueue@V?$UniquePtr@VJob@bnet@@@bnet@@UThreadSafe@ta@2@@bnet@@QEAAX$$QEAV?$UniquePtr@VJob@bnet@@@3@@Z
namespace f4m_1425f40b0 {
extern void impl_Mutex_lock(void* apMutex);
extern void impl_Mutex_unlock(void* apMutex);
extern void std_vector_Reserve_2(void* apVector, size_t auiCount);

struct SharedPtr1425f40b0
{
    SharedPtr1425f40b0(SharedPtr1425f40b0&& arOther)
        : pObj(arOther.pObj)
        , pRep(arOther.pRep)
    {
        arOther.pObj = 0;
        arOther.pRep = 0;
    }

    void* pObj;
    void* pRep;
};

struct Vector1425f40b0
{
    bool Inside(const SharedPtr1425f40b0* apPtr) const
    {
        return apPtr < pLast && !(pFirst > apPtr);
    }

    void Reserve(size_t auiCount)
    {
        if (pLast == pEnd)
        {
            std_vector_Reserve_2(this, auiCount);
        }
    }

    static void Construct(SharedPtr1425f40b0* apDst, SharedPtr1425f40b0&& arVal)
    {
        ::new (static_cast<void*>(apDst)) SharedPtr1425f40b0(std::move(arVal));
    }

    void PushBack(SharedPtr1425f40b0&& arVal)
    {
        if (Inside(&arVal))
        {
            size_t uiIdx = static_cast<size_t>(&arVal - pFirst);
            Reserve(1);
            Construct(pLast, std::move(pFirst[uiIdx]));
            ++pLast;
        }
        else
        {
            Reserve(1);
            Construct(pLast, std::move(arVal));
            ++pLast;
        }
    }

    SharedPtr1425f40b0* pFirst;
    SharedPtr1425f40b0* pLast;
    SharedPtr1425f40b0* pEnd;
};

struct Queue1425f40b0
{
    void ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue_2(SharedPtr1425f40b0&& arVal);

    void* pVtbl;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Vector1425f40b0 kItems;
};

void Queue1425f40b0::ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue_2(SharedPtr1425f40b0&& arVal)
{
    impl_Mutex_lock(this);
    kItems.PushBack(std::move(arVal));
    impl_Mutex_unlock(this);
}
}   // namespace f4m_1425f40b0

// @f4 0x1425f4140
// ?EnqueueInternal@?$ProducerConsumerQueue@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@UThreadSafe@ta@2@@bnet@@AEAAX$$QEAV?$UniquePtr@VBaseCallback@bnet@@@2@U?$integral_constant@_N$00@std@@@Z
namespace f4m_1425f4150 {
struct Tag {};

struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x3f];
    unsigned char m50; // +0x50
};

void impl_Mutex_lock(void*);
void impl_Mutex_unlock(void*);
void ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue(void*, void*);

void bnet_ProducerConsumerQueue_EnqueueInternal(Object* apArg1, void* apArg2, Tag)
{
    impl_Mutex_lock(&apArg1->m10);
    impl_Mutex_lock(&apArg1->m50);
    ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue((uint8_t*)&apArg1->m10 + ((__int64)apArg1->m8 << 6), apArg2);
    impl_Mutex_unlock(&apArg1->m50);
    impl_Mutex_unlock(&apArg1->m10);
}
}   // namespace f4m_1425f4150

// @f4 0x1425f41b0
// ?EnqueueInternal@?$ProducerConsumerQueue@V?$UniquePtr@VJob@bnet@@@bnet@@UThreadSafe@ta@2@@bnet@@AEAAX$$QEAV?$UniquePtr@VJob@bnet@@@2@U?$integral_constant@_N$00@std@@@Z
namespace f4m_1425f41c0 {
struct Tag {};

struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x3f];
    unsigned char m50; // +0x50
};

void impl_Mutex_lock(void*);
void impl_Mutex_unlock(void*);
void ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue_2(void*, void*);

void bnet_ProducerConsumerQueue_EnqueueInternal_2(Object* apArg1, void* apArg2, Tag)
{
    impl_Mutex_lock(&apArg1->m10);
    impl_Mutex_lock(&apArg1->m50);
    ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue_2((uint8_t*)&apArg1->m10 + ((__int64)apArg1->m8 << 6), apArg2);
    impl_Mutex_unlock(&apArg1->m50);
    impl_Mutex_unlock(&apArg1->m10);
}
}   // namespace f4m_1425f41c0

// @f4 0x1425f4220
// ?GetConnection@Network@bnet@@UEBAAEBVHttpConnection@2@KW4BNetServer@2@@Z
namespace f4m_1425f4230 {
extern "C" void* bnet_Network_GetConnectionProvider(void* self);

extern "C" void bnet_Network_GetConnection(void* self, uint32_t a, uint32_t b)
{
    void* obj = bnet_Network_GetConnectionProvider(reinterpret_cast<uint8_t*>(self) - 8);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Fn)(void*, uint32_t, uint32_t);
    Fn fn = reinterpret_cast<Fn>(vtable[1]);
    fn(obj, a, b);
}
}   // namespace f4m_1425f4230

// @f4 0x1425f4780
// ?GetThreadId@NetworkLoop@bnet@@QEBA?AV?$Optional@K$00@2@XZ
namespace f4m_1425f4790 {
// src: PDB 1.10.155 0x1425f4790
struct Src { char pad[0xd588]; uint32_t value; uint8_t has; };

struct Opt { volatile uint32_t value; uint8_t has; };
Opt* bnet_NetworkLoop_GetThreadId(Src* src, Opt* out) {
    Opt tmp[2]; tmp[0].value = 0;
    out->has = src->has;
    if (src->has) out->value = src->value;
    return out;
}
}   // namespace f4m_1425f4790

// @f4 0x1425f4850
// ?IsEmpty@?$ProducerConsumerQueue@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@UThreadSafe@ta@2@@bnet@@UEBA_NXZ
namespace f4m_1425f4860 {
extern "C" void impl_Mutex_lock(void* self);
extern "C" void impl_Mutex_unlock(void* self);

struct FUN_1425f4860_Struct
{
    uint64_t unk00;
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
};

extern "C" bool bnet_ProducerConsumerQueue_IsEmpty(FUN_1425f4860_Struct* self)
{
    impl_Mutex_lock(reinterpret_cast<uint8_t*>(self) + 0x10);
    bool first = (self->unk38 == self->unk40);
    impl_Mutex_unlock(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (first) {
        impl_Mutex_lock(reinterpret_cast<uint8_t*>(self) + 0x50);
        bool second = (self->unk78 == self->unk80);
        impl_Mutex_unlock(reinterpret_cast<uint8_t*>(self) + 0x50);
        if (second) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1425f4860

// @f4 0x1425f48d0
// ?IsEmpty@?$ProducerConsumerQueue@V?$UniquePtr@VJob@bnet@@@bnet@@UThreadSafe@ta@2@@bnet@@UEBA_NXZ
namespace f4m_1425f48e0 {
extern "C" void impl_Mutex_lock(void* self);
extern "C" void impl_Mutex_unlock(void* self);

struct FUN_1425f4860_Struct
{
    uint64_t unk00;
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
};

extern "C" bool bnet_ProducerConsumerQueue_IsEmpty_2(FUN_1425f4860_Struct* self)
{
    impl_Mutex_lock(reinterpret_cast<uint8_t*>(self) + 0x10);
    bool first = (self->unk38 == self->unk40);
    impl_Mutex_unlock(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (first) {
        impl_Mutex_lock(reinterpret_cast<uint8_t*>(self) + 0x50);
        bool second = (self->unk78 == self->unk80);
        impl_Mutex_unlock(reinterpret_cast<uint8_t*>(self) + 0x50);
        if (second) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1425f48e0

// @f4 0x1425f4950
// ?IsEmpty@__QueueInternal_ThreadSafe@?$ProducerConsumerQueue@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@UThreadSafe@ta@2@@bnet@@QEBA_NXZ
namespace f4m_1425f4960 {
extern "C" void impl_Mutex_lock(void* self);
extern "C" void impl_Mutex_unlock(void* self);

extern "C" bool ProducerConsumerQueue_QueueInternal_ThreadSafe_IsEmpty(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    impl_Mutex_lock(self);
    bool result = (*reinterpret_cast<uint64_t*>(p + 0x28) == *reinterpret_cast<uint64_t*>(p + 0x30));
    impl_Mutex_unlock(self);
    return result;
}
}   // namespace f4m_1425f4960

// @f4 0x1425f4990
// ?IsEmpty@__QueueInternal_ThreadSafe@?$ProducerConsumerQueue@V?$UniquePtr@VJob@bnet@@@bnet@@UThreadSafe@ta@2@@bnet@@QEBA_NXZ
namespace f4m_1425f49a0 {
extern "C" void impl_Mutex_lock(void* self);
extern "C" void impl_Mutex_unlock(void* self);

extern "C" bool ProducerConsumerQueue_QueueInternal_ThreadSafe_IsEmpty_2(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    impl_Mutex_lock(self);
    bool result = (*reinterpret_cast<uint64_t*>(p + 0x28) == *reinterpret_cast<uint64_t*>(p + 0x30));
    impl_Mutex_unlock(self);
    return result;
}
}   // namespace f4m_1425f49a0

// @f4 0x1425f4c00
// ?Join@ThreadContainer@Network@bnet@@QEAAXXZ
namespace f4m_1425f4c10 {
extern "C" void bnet_Thread_join(void* self);
extern "C" void bnet_Thread_dtor(void* self);
extern "C" void* DAT_1465a34c0;

struct Cls_1425f4c10 {
    uint8_t unk00[0x88];
    uint64_t count;
    uint8_t* data;
};

extern "C" void Network_ThreadContainer_Join(Cls_1425f4c10* self)
{
    uint64_t i = 0;
    if (self->count > 0) {
        uint64_t off = 0;
        do {
            bnet_Thread_join(self->data + off);
            ++i;
            off += 0x20;
        } while (i < self->count);
    }
    uint8_t* data = self->data;
    if (data != nullptr) {
        uint64_t n = self->count;
        if (n != 0) {
            uint8_t* p = data;
            do {
                if (p != nullptr) {
                    bnet_Thread_dtor(p);
                }
                p += 0x20;
                --n;
            } while (n != 0);
        }
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(data);
    }
    self->data = nullptr;
    self->count = 0;
}
}   // namespace f4m_1425f4c10
