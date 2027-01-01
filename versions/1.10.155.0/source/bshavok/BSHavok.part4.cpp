#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <string.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include "BSSpinLock.h"
#include <windows.h>
#include <xmmintrin.h>
#include "BSTArray.h"

// @f4 0x141dbb060
// BSTScatterTableKernel<BSTScatterTableTraits<BSThread const *,BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:606
namespace f4m_141dbb070 {
class BSThread;
class bhkThreadMemoryRouter
{
public:
    ~bhkThreadMemoryRouter();
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    volatile long lRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* p = pPointer;
        if (p && !_InterlockedDecrement(&p->lRefCount))
            delete p;
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS);
    T* pPointer;
};

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple& operator=(const BSTTuple& arRHS)
    {
        if (&arRHS != this) {
            First = arRHS.First;
            Second = arRHS.Second;
        }
        return *this;
    }
    T1 First;
    T2 Second;
};

struct BSTScatterTableDefaultKVStorage {};

template <class K>
struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class Storage>
struct BSTScatterTableEntry
{
    ~BSTScatterTableEntry() { pNext = 0; }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    K Key;                          // +0x00
    V Value;                        // +0x08
    BSTScatterTableEntry* pNext;    // +0x18
};

template <class K, class V, unsigned int N, template <class> class HashPolicy>
struct BSTStaticHashMapBase
{
    template <class E>
    struct Allocator;
};

template <class K, class V, class Storage, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

template <class Traits>
struct BSTScatterTableKernel
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchExtractValueFunctor
    {
        bool operator()(value_type& arValue)
        {
            rValue = arValue;
            return true;
        }
        value_type& rValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, F& arFunctor);

    unsigned int uiPad00;
    unsigned int uiCapacity;    // +0x04
    unsigned int uiFree;        // +0x08
    unsigned int uiLastFree;    // +0x0c
    entry_type* pSentinel;      // +0x10
};

typedef BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter, BSTSmartPointerIntrusiveRefCount>, unsigned int> RouterTuple;
typedef BSTScatterTableEntry<const BSThread*, RouterTuple, BSTScatterTableDefaultKVStorage> RouterEntry;
typedef BSTScatterTableTraits<const BSThread*, RouterTuple, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<const BSThread*>,
    BSTStaticHashMapBase<const BSThread*, RouterTuple, 96, BSTScatterTableDefaultHashPolicy>::Allocator<RouterEntry>,
    128> RouterTraits;
typedef BSTScatterTableKernel<RouterTraits> RouterKernel;

// src: PC_PDB_2019 0x141dbb070
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, F& arFunctor)
{
    bool bRemoved = false;
    if (apTable) {
        entry_type* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (pEntry->pNext) {
            entry_type* pPrev = 0;
            do {
                if (pEntry->Key == arKey && arFunctor(pEntry->Value)) {
                    bRemoved = true;
                    entry_type* pNext = pEntry->pNext;
                    if (pNext == pSentinel) {
                        if (pPrev)
                            pPrev->pNext = pSentinel;
                        pEntry->~entry_type();
                    } else {
                        pEntry->~entry_type();
                        memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
                        pNext->pNext = 0;
                    }
                    ++uiFree;
                } else {
                    pPrev = pEntry;
                    pEntry = pEntry->pNext;
                }
            } while (!bRemoved && pEntry != pSentinel);
        }
    }
    return bRemoved;
}

template bool RouterKernel::ConditionalRemoveAt<RouterKernel::AlwaysMatchExtractValueFunctor>(RouterEntry*, unsigned int, const BSThread* const&, RouterKernel::AlwaysMatchExtractValueFunctor&);
}   // namespace f4m_141dbb070

// @f4 0x141dbbf90
// BSTHashMapBase<BSTHashMapTraits<BSThread const *,BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int>,BSTStaticHashMapBase<BSThread const *,BSTTuple<BSTSmartP   bsthashmap.h:211
namespace f4m_141dbbfa0 {
struct Arg1;
struct Object;
struct Local8;

struct Arg1
{
	unsigned __int64 u0;
};

struct Member8_Object
{
	char data[0x1018];
	unsigned __int64 u1018;
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

void BSCRC32_GenerateCRC(void*, unsigned __int64, unsigned int);
void BSTScatterTableKernel_GetAt(void*, unsigned __int64, unsigned int, Arg1*, unsigned __int64);

void BSTHashMapBase_GetAt(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	Member8_Object* t = &apThis->k8;
	Local8 kLocal8;
	BSCRC32_GenerateCRC(&kLocal8, apArg1->u0, 0);
	BSTScatterTableKernel_GetAt(t, t->u1018, kLocal8.u0, apArg1, auiArg2);
}
}   // namespace f4m_141dbbfa0

// @f4 0x141dbc040
// BSTScatterTableBase<BSTScatterTableTraits<BSThread const *,BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int>,BSTScatterTableDefaultKVStorage,BSTScatterTabl   bstscattertable.h:1133
namespace f4m_141dbc050 {
uint64_t BSCRC32_GenerateCRC(uint64_t, uint64_t, uint32_t);
uint64_t BSTScatterTableKernel_GetAt(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t BSTScatterTableBase_GetAtImpl(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint32_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    BSCRC32_GenerateCRC(reinterpret_cast<uintptr_t>(&outputValue1), value1, 0);
    const uint32_t value3 = outputValue1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1018);
    const uint64_t callResult2 = BSTScatterTableKernel_GetAt(arg1, value4, value3, arg2, arg3);
    return callResult2;
}
}   // namespace f4m_141dbc050

// @f4 0x141dbc740
// BSTHashMapBase<BSTHashMapTraits<BSThread const *,BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int>,BSTStaticHashMapBase<BSThread const *,BSTTuple<BSTSmartP   bsthashmap.h:228
namespace f4m_141dbc750 {
struct Sub_141dbc750
{
    char pad00[0x1018];
    void* table;   // 0x1018
};

class Owner_141dbc750
{
public:
    void* BSTHashMapBase_RemoveAt(void** key, void* value);

    char pad00[8];
    Sub_141dbc750 sub;   // 0x08
};

void BSCRC32_GenerateCRC(uint32_t* result, void* key, int flag);
void* BSTScatterTableKernel_ConditionalRemoveAt(Sub_141dbc750* self, void* table, uint32_t hash, void** key, void** value);

void* Owner_141dbc750::BSTHashMapBase_RemoveAt(void** key, void* value)
{
    Sub_141dbc750* s = &sub;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    void* v = value;
    return BSTScatterTableKernel_ConditionalRemoveAt(s, s->table, hash, key, &v);
}
}   // namespace f4m_141dbc750

// @f4 0x141dbc7a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSThread const *,BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int>,BSTScatterTableDefaultKVStorage,BSTScatterTa   bstscattertable.h:681
namespace f4m_141dbc7b0 {
// src: PDB 1.10.155
struct AlwaysMatchExtractValueFunctor {
    void* value;
    AlwaysMatchExtractValueFunctor(void* v) : value(v) {}
};

__int64 BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* apTable, unsigned int auiHashValue, void* aKey, AlwaysMatchExtractValueFunctor& functor);

// BSTScatterTableKernel<...>::RemoveAt // src: PDB 1.10.155
__int64 BSTScatterTableKernel_RemoveAt(void* self, void* apTable, unsigned int auiHashValue, void* aKey, void* aValue)
{
    return BSTScatterTableKernel_ConditionalRemoveAt(self, apTable, auiHashValue, aKey, AlwaysMatchExtractValueFunctor(aValue));
}
}   // namespace f4m_141dbc7b0

// @f4 0x141dbc7d0
// BSTScatterTableBase<BSTScatterTableTraits<BSThread const *,BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter,BSTSmartPointerIntrusiveRefCount>,unsigned int>,BSTScatterTableDefaultKVStorage,BSTScatterTabl   bstscattertable.h:1150
namespace f4m_141dbc7e0 {
void BSCRC32_GenerateCRC(uint64_t, uint64_t, uint64_t);
void BSTScatterTableKernel_ConditionalRemoveAt(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void BSTScatterTableBase_RemoveAtImpl(int64_t argument1,uint64_t *argument2,uint64_t argument3)



{

  uint32_t auStackX_8 [2];

  uint64_t uStackX_18;

  

  BSCRC32_GenerateCRC((uint64_t)(auStackX_8),(uint64_t)(*argument2),(uint64_t)(0));

  uStackX_18 = argument3;

  BSTScatterTableKernel_ConditionalRemoveAt((uint64_t)(argument1),(uint64_t)(*(uint64_t *)(argument1 + 0x1018)),(uint64_t)(auStackX_8[0]),(uint64_t)(argument2),(uint64_t)(&uStackX_18));

  return;

}
}   // namespace f4m_141dbc7e0
