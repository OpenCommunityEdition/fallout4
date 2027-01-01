#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <string.h>
#include <atomic>
#include "BSSpinLock.h"
#include <new>
#include <stddef.h>
#include <windows.h>
#include <cstring>
#include "BSTEventSource.h"

// @f4 0x141c9e590
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::HandleEntry,BSTSmallArrayHeapAllocator<48> >::BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::   bstarray.inl:43
namespace f4m_141c9e5a0 {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTArray_ctor(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace f4m_141c9e5a0

// @f4 0x141c9e670
// BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::HandleEntry,2>::BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::Handle   bstsmallarray.inl:129
namespace f4m_141c9e680 {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTSmallArray_ctor(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace f4m_141c9e680

// @f4 0x141c9fc70
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::HandleEntry,BSTSmallArrayHeapAllocator<48> >::AddUninitialized   bstarray.inl:731
namespace f4m_141c9fc80 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x30> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace f4m_141c9fc80

// @f4 0x141ca0990
// BSTSingletonSDM<BSResource::EntryDB<BSMaterialDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141ca09a0 {
extern unsigned char DAT_145efe580[];
extern void* DAT_1458cf070;
void* BSResource_EntryDB_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_1458cf070 == 0)
    {
        DAT_1458cf070 = BSResource_EntryDB_ctor(DAT_145efe580);
    }
}
}   // namespace f4m_141ca09a0

// @f4 0x141ca09c0
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSMaterialDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSMaterialDB::DBTraits> > > >::InitSDM   bstsingleton.h:101
namespace f4m_141ca09d0 {
extern unsigned char DAT_145efe580[];
extern void* DAT_1458cf070;
void* BSResource_EntryDB_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_1458cf070 == 0)
    {
        DAT_1458cf070 = BSResource_EntryDB_ctor(DAT_145efe580);
    }
}
}   // namespace f4m_141ca09d0

// @f4 0x141ca09f0
// BSTSingletonSDM<BSResource::EntryDB<BSMaterialDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141ca0a00 {
// BSResource::EntryDB<BSMaterialDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSMaterialDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBSMaterialDB_DBTraits();
};

extern BSResource_EntryDBBSMaterialDB_DBTraits* g_1458cf070;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BSMaterialDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBSMaterialDB_DBTraitsSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSMaterialDB_DBTraitsSDM::KillSDM()
{
    if (g_1458cf070) {
        g_1458cf070->~BSResource_EntryDBBSMaterialDB_DBTraits();
        g_1458cf070 = nullptr;
    }
}
}   // namespace f4m_141ca0a00

// @f4 0x141ca0a20
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSMaterialDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSMaterialDB::DBTraits> > > >::KillSDM   bstsingleton.h:128
namespace f4m_141ca0a30 {
// BSResource::EntryDB<BSMaterialDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSMaterialDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBSMaterialDB_DBTraits();
};

extern BSResource_EntryDBBSMaterialDB_DBTraits* g_1458cf070;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSMaterialDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSMaterialDB::DBTraits>>>>
struct BSResource_EntryDBBSMaterialDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSMaterialDB_DBTraitsSDMBase::KillSDM()
{
    if (g_1458cf070) {
        g_1458cf070->~BSResource_EntryDBBSMaterialDB_DBTraits();
        g_1458cf070 = nullptr;
    }
}
}   // namespace f4m_141ca0a30
