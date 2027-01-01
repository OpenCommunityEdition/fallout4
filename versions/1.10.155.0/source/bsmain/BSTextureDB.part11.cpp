#include "f4_common.h"
#include "NiTransform.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "Setting.h"
#include <type_traits>
#include <string.h>
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <atomic>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x141c992c0
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::HandleEntry,BSTSmallArrayHeapAllocator<48> >::BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DB   bstarray.inl:43
namespace f4m_141c992d0 {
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
}   // namespace f4m_141c992d0

// @f4 0x141c99360
// BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::HandleEntry,2>::BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::HandleEn   bstsmallarray.inl:129
namespace f4m_141c99370 {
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
}   // namespace f4m_141c99370

// @f4 0x141c9a8c0
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::HandleEntry,BSTSmallArrayHeapAllocator<48> >::AddUninitialized   bstarray.inl:731
namespace f4m_141c9a8d0 {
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
}   // namespace f4m_141c9a8d0

// @f4 0x141c9b1f0
// BSTSingletonSDM<BSResource::EntryDB<BSTextureDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141c9b200 {
extern unsigned char DAT_145edb760[];
extern void* DAT_1458d0800;
void* BSResource_EntryDB_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_1458d0800 == 0)
    {
        DAT_1458d0800 = BSResource_EntryDB_ctor(DAT_145edb760);
    }
}
}   // namespace f4m_141c9b200

// @f4 0x141c9b220
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSTextureDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSTextureDB::DBTraits> > > >::InitSDM   bstsingleton.h:101
namespace f4m_141c9b230 {
extern unsigned char DAT_145edb760[];
extern void* DAT_1458d0800;
void* BSResource_EntryDB_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_1458d0800 == 0)
    {
        DAT_1458d0800 = BSResource_EntryDB_ctor(DAT_145edb760);
    }
}
}   // namespace f4m_141c9b230

// @f4 0x141c9b260
// BSTSingletonSDM<BSResource::EntryDB<BSTextureDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141c9b270 {
// BSResource::EntryDB<BSTextureDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSTextureDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBSTextureDB_DBTraits();
};

extern BSResource_EntryDBBSTextureDB_DBTraits* g_1458d0800;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BSTextureDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBSTextureDB_DBTraitsSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSTextureDB_DBTraitsSDM::KillSDM()
{
    if (g_1458d0800) {
        g_1458d0800->~BSResource_EntryDBBSTextureDB_DBTraits();
        g_1458d0800 = nullptr;
    }
}
}   // namespace f4m_141c9b270

// @f4 0x141c9b290
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSTextureDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSTextureDB::DBTraits> > > >::KillSDM   bstsingleton.h:128
namespace f4m_141c9b2a0 {
// BSResource::EntryDB<BSTextureDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSTextureDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBSTextureDB_DBTraits();
};

extern BSResource_EntryDBBSTextureDB_DBTraits* g_1458d0800;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSTextureDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSTextureDB::DBTraits>>>>
struct BSResource_EntryDBBSTextureDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSTextureDB_DBTraitsSDMBase::KillSDM()
{
    if (g_1458d0800) {
        g_1458d0800->~BSResource_EntryDBBSTextureDB_DBTraits();
        g_1458d0800 = nullptr;
    }
}
}   // namespace f4m_141c9b2a0

// @f4 0x141c9c890
// NiTexture::SetWantState   nitexture.h:121
namespace f4m_141c9c8a0 {
struct Object;

struct Object
{
	char pad00[0x18];
	unsigned int u18;
};



void NiTexture_SetWantState(Object* apThis, unsigned int auiArg1)
{
	apThis->u18 = apThis->u18 & 0xfffffff8;
	apThis->u18 = apThis->u18 | ((unsigned int)auiArg1 & 7);
}
}   // namespace f4m_141c9c8a0
