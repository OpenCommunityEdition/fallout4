#include "f4_common.h"
#include <cstdio>
#include <stdio.h>
#include <intrin.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BSScrapArray.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "NiPoint3.h"

// @f4 0x140263ae0
// NVFlex::DebrisInstanceManager::DebrisInstanceManager   debrisinstancemanager.cpp:35
namespace f4m_140263af0 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41(int, __int64);
};

extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142c67588[];
extern unsigned char DAT_1436de024[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern __int64 DAT_1458e1160;
extern unsigned char NiRefObject_ms_uiObjects[];
extern __int64 BSShaderManager_St;
__int64 MemoryManager_Allocate(__int64, int, int, unsigned char);
void MemoryManager_UpdateInitState(__int64, __int64);
__int64 NiNode_ctor(__int64, int);

__int64 NVFlex_DebrisInstanceManager_ctor(__int64 obj, __int64 unused, __int64 unused2, unsigned char unused3)
{
    __int64 ptr;
    __int64 value = obj + 16;
    if (value != 0) {
        DAT_1458e1160 = value + -16;
    } else {
        DAT_1458e1160 = 0;
    }
    *(int*)((char*)obj + 8) = (unsigned int)(__int64)(unsigned int)0;
    *(__int64*)obj = (__int64)DAT_142c4cc38;
    _InterlockedIncrement((long*)(__int64)NiRefObject_ms_uiObjects);
    *(__int64*)obj = (__int64)DAT_142c67588;
    if (*(int*)DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
    }
    __int64 value2 = MemoryManager_Allocate((__int64)DAT_1438cc980, 320, 16, 1);
    if (value2 != 0) {
        ptr = NiNode_ctor(value2, 64);
    } else {
        ptr = 0;
    }
    *(__int64*)((char*)obj + 0x18) = ptr;
    if (ptr != 0) {
        _InterlockedIncrement((long*)((char*)ptr + 8));
    }
    *(__int64*)((char*)obj + 0x2c) = 0;
    *(int*)((char*)obj + 0x34) = (unsigned int)(__int64)(unsigned int)0;
    *(__int64*)((char*)obj + 0x48) = 0;
    *(__int64*)((char*)obj + 0x38) = (__int64)DAT_1436de024;
    __int64 ptr2 = *(__int64*)((char*)obj + 0x18);
    *(__int64*)((char*)ptr2 + 0x108) |= (__int64)2048;
    *(int*)((char*)ptr2 + 0xbc) = 1065353216;
    ((VObject*)BSShaderManager_St)->Unk_41(10, *(__int64*)((char*)obj + 0x18));
    return obj;
}
}   // namespace f4m_140263af0

// @f4 0x140263be0
// NVFlex::DebrisInstanceManager::~DebrisInstanceManager   debrisinstancemanager.cpp:44
namespace f4m_140263bf0 {
extern long NiRefObject_ms_uiObjects;
extern void* DAT_1458e1160;

struct NiRefObject {
    virtual ~NiRefObject()
    {
        _InterlockedDecrement(&NiRefObject_ms_uiObjects);
        DAT_1458e1160 = 0;
    }
    virtual void DeleteThis() {}
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }
    long refCount;
    int refPad;
};
struct FlexList {
    char data;
};

namespace NVFlex {
struct DebrisInstanceManager : NiRefObject {
    virtual ~DebrisInstanceManager() throw();
    void* reserved10;
    NiRefObject* resource;
    void* reserved20;
    FlexList list;
};
} // namespace NVFlex

void NiNode_DetachAllChildren(NiRefObject* obj);
void BSTScatterTableBase_dtor(FlexList* list);

// src: RTTI DebrisInstanceManager@NVFlex
NVFlex::DebrisInstanceManager::~DebrisInstanceManager() throw()
{
    NiNode_DetachAllChildren(resource);
    BSTScatterTableBase_dtor(&list);
    if (resource)
        resource->DecRef();
}
}   // namespace f4m_140263bf0

// @f4 0x140263c50
// NVFlex::DebrisInstanceManager::Reset   debrisinstancemanager.cpp:52
namespace f4m_140263c60 {
struct DebrisInstanceManager;
struct Object2;
struct Object3;

struct DebrisInstanceManager
{
    uint8_t pad0[0x18];
    void* m18;
    uint8_t pad20[0xc];
    int m2c;
    uint32_t m30;
    int m34;
    bool pad38[0x10];
    void* m48;
    void NVFlex_DebrisInstanceManager_Reset();
};

struct Object2
{
    uint8_t pad0[8];
    Object3* m8;
    void* m10;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

void BSTScatterTableKernel_NoOpFunctor(void*, void*);
void NiNode_DetachAllChildren(void*);

void DebrisInstanceManager::NVFlex_DebrisInstanceManager_Reset()
{
    int cur2;
    Object2* cur;
    Object3* value7;
    if (this->m18)
    {
        NiNode_DetachAllChildren((this->m18));
    }
    Object2* value10;
    if (0 != this->m48) {
        if (!this->m2c)
        {
            goto L_83;
        }
        cur = (Object2*)this->m48;
        cur2 = this->m2c;
        do
        {
            --cur2;
            if (cur->m10 != nullptr)
            {
                BSTScatterTableKernel_NoOpFunctor(cur, ((uint8_t*)cur) + 0x8);
                value7 = cur->m8;
                cur->m10 = 0;
                if (value7)
                {
                    long count0;
                    count0 = _InterlockedDecrement((long*)&value7->m8);
                    if (0 == count0)
                    {
                        value7->vf1();
                    }
                }
            }
            cur = (Object2*)(0x18 + ((char*)cur));
        } while ((cur2) != 0);
        value10 = cur;
    } else {
        cur2 = 0;
        this->m2c = cur2;
        L_83: ;
    }
    this->m30 = this->m2c;
    value10 = (Object2*)this->m48;
    this->m34 = this->m2c;
}
}   // namespace f4m_140263c60

// @f4 0x140264040
// NVFlex::DebrisInstanceManager::RemoveDebrisInstance   debrisinstancemanager.cpp:101
namespace f4m_140264050 {
struct Local18;

struct Local18
{
	unsigned __int64 u0;
};

extern unsigned char DAT_1436de2a8;
void BSVisit_TraverseScenegraphNodes(unsigned __int64, void*);

void NVFlex_DebrisInstanceManager_RemoveDebrisInstance(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	Local18 kLocal18;
	if (DAT_1436de2a8)
	{
	kLocal18.u0 = auiArg0;
	BSVisit_TraverseScenegraphNodes(auiArg1, &kLocal18);
	}
}
}   // namespace f4m_140264050

// @f4 0x140264080
// <lambda_8bc22d2011fdcebcbf66c05e8f5edf66>::operator()   debrisinstancemanager.cpp:68
namespace f4m_140264090 {
// An object whose reference count sits after its vtable.
struct RefCountedObject
{
    void* vtable;
    long referenceCount;
};

// Scrap-heap allocator of the array: heap pointer, entry pointer, capacity.
class BSScrapArrayAllocator
{
public:
    void* scrapHeap;
    RefCountedObject** entries;
    uint32_t capacity;
};

// The array: the scrap allocator followed by the element count.
struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase
{
};

struct ArrayCollector
{
    ScrapArray* results;
};

// Appends the object to the collector's array and takes a reference on it.
uint32_t lambda_8bc22d20_op_call(ArrayCollector* collector, RefCountedObject* object)
{
    ScrapArray* array = collector->results;
    uint32_t index = array->AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(array), array->capacity,
                                             sizeof(RefCountedObject*));
    if (index != UINT32_MAX)
    {
        RefCountedObject** slot = array->entries + index;
        if (slot)
        {
            *slot = object;
            if (object)
            {
                _InterlockedIncrement(&object->referenceCount);
            }
        }
    }
    return 0;
}
}   // namespace f4m_140264090

// @f4 0x140264100
// <lambda_1ae946bbfd6cd9a0091b8d83c51cf854>::operator()   debrisinstancemanager.cpp:105
namespace f4m_140264110 {
class NiRTTI
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
};

class NiAVObject : public NiObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& rkPointer)
    {
        if (m_pObject != rkPointer.m_pObject)
        {
            if (m_pObject)
                m_pObject->DecRefCount();
            m_pObject = rkPointer.m_pObject;
            if (m_pObject)
                m_pObject->IncRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace NVFlex
{
    class DebrisInstanceNode : public NiAVObject
    {
    public:
        char pad010[0x130];
        unsigned __int64 uiKey;   // 0x140
    };

    class DebrisInstanceGroup : public NiAVObject
    {
    public:
        void Remove(DebrisInstanceNode* apInstance) throw();

        unsigned int GetNumInstances() const { return uiNumInstances; }

        char pad010[0x190];
        unsigned int uiNumInstances;   // 0x1a0
    };
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed) throw();
}

// NVFlex::DebrisInstanceNode::ms_RTTI
extern const NiRTTI NVFlex_DebrisInstanceNode_ms_RTTI;

class TaskQueueInterface
{
public:
    void QueueNodeDetach(NiAVObject* __restrict apNode) throw();
};

// TaskQueueInterface singleton instance
extern TaskQueueInterface* TaskQueueInterface_pInstance;

struct DebrisGroupEntry
{
    unsigned __int64 uiKey;
    NiPointer<NVFlex::DebrisInstanceGroup> spGroup;
    DebrisGroupEntry* pNext;
};

struct AlwaysMatchFunctor
{
};

class DebrisGroupMap;
struct DebrisGroupEntry;

// BSTScatterTableKernel<...>::ConditionalRemoveAt<AlwaysMatchFunctor>
bool BSTScatterTableKernel_ConditionalRemoveAt(DebrisGroupMap* apMap, DebrisGroupEntry* apEntries, unsigned int auiCRC, const unsigned __int64& arKey, AlwaysMatchFunctor& arFunctor) throw();

class DebrisGroupMap
{
public:

    __forceinline DebrisGroupEntry* Find(unsigned __int64 auiKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, auiKey, 0);
        DebrisGroupEntry* pFound = 0;
        if (pEntries)
        {
            DebrisGroupEntry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->uiKey == auiKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetAt(const unsigned __int64& arKey, NiPointer<NVFlex::DebrisInstanceGroup>& arGroup) const
    {
        DebrisGroupEntry* pEntry = Find(arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arGroup = pEntry->spGroup;
        return bFound;
    }

    __forceinline bool Remove(const unsigned __int64& arKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, arKey, 0);
        AlwaysMatchFunctor kFunctor;
        return BSTScatterTableKernel_ConditionalRemoveAt(this, pEntries, uiCRC, arKey, kFunctor);
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiLastFree;    // 0x0c
    DebrisGroupEntry* pSentinel;   // 0x10
    void* pAllocatorPad;        // 0x18
    DebrisGroupEntry* pEntries;    // 0x20
};

class DebrisInstanceManager
{
public:
    char pad000[0x28];
    DebrisGroupMap kGroups;   // 0x28
};

struct lambda_1ae946bbfd6cd9a0091b8d83c51cf854
{
    DebrisInstanceManager* pThis;

    int operator()(NiAVObject* node) const throw();
};

// src: PC_PDB_2019 0x140264110
int lambda_1ae946bbfd6cd9a0091b8d83c51cf854::operator()(NiAVObject* node) const throw()
{
    if (!node || node->GetRTTI() != &NVFlex_DebrisInstanceNode_ms_RTTI)
        return 0;

    NVFlex::DebrisInstanceNode* pInstance = static_cast<NVFlex::DebrisInstanceNode*>(node);
    pInstance->IncRefCount();
    {
        NiPointer<NVFlex::DebrisInstanceGroup> spGroup;
        if (pThis->kGroups.GetAt(pInstance->uiKey, spGroup))
        {
            spGroup->Remove(pInstance);
            if (spGroup->GetNumInstances() == 0)
            {
                unsigned __int64 uiKey = pInstance->uiKey;
                pThis->kGroups.Remove(uiKey);
                TaskQueueInterface_pInstance->QueueNodeDetach(spGroup);
            }
        }
    }
    pInstance->DecRefCount();
    return 2;
}
}   // namespace f4m_140264110

// @f4 0x140264280
// BSTArray<NiPointer<BSGeometry>,BSScrapArrayAllocator>::Add<BSGeometry *>   bstarray.inl:629
namespace f4m_140264290 {
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    template <class Arg>
    uint32_t push_back(Arg value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

// A reference-counted object: the count follows the vtable.
struct RefCountedObject {
    void* vtable;
    volatile long refCount;
};

// Holds a reference on a reference-counted object.
struct RefPointer {
    RefPointer(RefCountedObject* object) : object(object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    RefCountedObject* object;
};

uint32_t BSTArray_Add(ScrapArray<RefPointer>* array, RefCountedObject* object)
{
    return array->push_back(object);
}
}   // namespace f4m_140264290

// @f4 0x1402642f0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHe   bstscattertable.h:606
namespace f4m_140264300 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct RefObj_140739580 {
    virtual ~RefObj_140739580();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_140739580 {
    RefObj_140739580* ptr;

    __forceinline ~NiPtr_140739580() {
        RefObj_140739580* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }

};

struct ScatterEntry_140739580 {
    uint64_t key;
    NiPtr_140739580 value;
    ScatterEntry_140739580* next;

    __forceinline ~ScatterEntry_140739580() {
        next = 0;
    }
};

struct AlwaysMatch_140739580 {};

struct ScatterTable_140739580 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140739580* sentinel;

    bool ConditionalRemoveAt_140264300(ScatterEntry_140739580* entries, uint32_t hash, const uint64_t* key, AlwaysMatch_140739580* pred);
};

// src: PC_PDB_2019 0x140264300
bool ScatterTable_140739580::ConditionalRemoveAt_140264300(ScatterEntry_140739580* entries, uint32_t hash, const uint64_t* key, AlwaysMatch_140739580* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_140739580* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_140739580* prev = 0;
            do {
                if (cur->key == *key) {
                    ScatterEntry_140739580* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_140739580();
                    } else {
                        cur->~ScatterEntry_140739580();
                        memcpy_s(cur, sizeof(ScatterEntry_140739580), next, sizeof(ScatterEntry_140739580));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140264300

// @f4 0x140264440
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHe   bstscattertable.h:342
namespace f4m_140264450 {
// BSTScatterTableKernel_GetAt: looks a 64-bit key up in the chain of the bucket of the given hash in a scatter table; when it is
// there, assigns its value (a reference-counted pointer) to the caller's. Returns whether it was found.
// The table is a private stand-in of BSTScatterTable (field names after CommonLibF4 BSTHashMap.h); NiRefObject and
// NiPointer after CommonLibF4 (NiSmartPointer.h, NiRefObject.h).

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* ptr)
    {
        T* old = _ptr;
        if (old != ptr)
        {
            if (ptr)
                _InterlockedIncrement(&ptr->refCount);
            _ptr = ptr;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& other) { return *this = other._ptr; }

    T* _ptr;
};

class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        NiPointer<NiRefObject> value;
        Entry* next;
    };

    bool BSTScatterTableKernel_GetAt(Entry* table, uint32_t hash, const uint64_t& key, NiPointer<NiRefObject>& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
};

bool ScatterTable::BSTScatterTableKernel_GetAt(Entry* table, uint32_t hash, const uint64_t& key,
                                 NiPointer<NiRefObject>& value) const
{
    Entry* result = 0;
    if (table)
    {
        Entry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_140264450

// @f4 0x1402644e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeap   bstscattertable.h:962
namespace f4m_1402644f0 {
// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: PC_PDB_2019
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: PC_PDB_2019
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        T* held = object;
        if (held) {
            held->DecRefCount();
        }
    }

    T* object;
};

namespace NVFlex {
// src: PC_PDB_2019
class DebrisInstanceGroup : public NiRefObject {
};
}

// src: PC_PDB_2019
struct BSTScatterTableDefaultKVStorage {
};

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t ChunkSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

// src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

private:
    template <class Functor>
    void KillTable(Functor& functor, bool freeEntries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    entry_type* sentinel;
    typename Traits::allocator_type allocator;
    entry_type* entries;
};

// Hands every used entry to the functor, destroys it and optionally frees the entry block.
// src: PC_PDB_2019 0x1402644f0
template <class Traits>
template <class Functor>
void BSTScatterTableBase<Traits>::KillTable(Functor& functor, bool freeEntries)
{
    if (entries) {
        entry_type* entry = entries;
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entry->next) {
                functor(entry->key, entry->value);
                entry->next = 0;
                entry->~entry_type();
            }
            ++entry;
        }
        if (freeEntries) {
            allocator.Deallocate(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
}

typedef BSTScatterTableEntry<uint64_t, NiPointer<NVFlex::DebrisInstanceGroup>, BSTScatterTableDefaultKVStorage> TableEntry;
typedef BSTScatterTableTraits<uint64_t, NiPointer<NVFlex::DebrisInstanceGroup>, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<uint64_t>, BSTScatterTableHeapAllocator<TableEntry>, 8> TableTraits;

template void BSTScatterTableBase<TableTraits>::KillTable(
    void (&functor)(uint64_t const&, NiPointer<NVFlex::DebrisInstanceGroup> const&), bool freeEntries);
}   // namespace f4m_1402644f0

// @f4 0x1402645b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHe   bstscattertable.h:438
namespace f4m_1402645c0 {
struct NiRefObj_1402645c0 {
    virtual ~NiRefObj_1402645c0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_1402645c0 {
    NiRefObj_1402645c0* ptr;

    __forceinline NiPtr_1402645c0& operator=(const NiPtr_1402645c0& other) {
        NiRefObj_1402645c0* old = ptr;
        NiRefObj_1402645c0* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr_1402645c0(const NiPtr_1402645c0& other) : ptr(other.ptr) {
        NiRefObj_1402645c0* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_1402645c0 {
    uint64_t key;
    NiPtr_1402645c0 value;
    ScatterEntry_1402645c0* next;

    ScatterEntry_1402645c0(const uint64_t& newKey, const NiPtr_1402645c0& newValue, ScatterEntry_1402645c0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1402645c0;
extern ScatterEntry_1402645c0* BSTScatterTableKernel_GetNewEntry(ScatterTable_1402645c0* table, ScatterEntry_1402645c0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1402645c0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1402645c0* sentinel;

    bool SetAt(ScatterEntry_1402645c0* entries, uint32_t hash, const uint64_t* key, const NiPtr_1402645c0* value);
};

// src: PC_PDB_2019 0x1402645c0
bool ScatterTable_1402645c0::SetAt(ScatterEntry_1402645c0* entries, uint32_t hash, const uint64_t* key, const NiPtr_1402645c0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1402645c0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1402645c0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1402645c0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1402645c0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1402645c0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1402645c0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1402645c0), entry, sizeof(ScatterEntry_1402645c0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1402645c0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402645c0

// @f4 0x140264780
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeap   bstscattertable.h:1058
namespace f4m_140264790 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_140264790

// @f4 0x140264810
// BSVisit::TraverseScenegraphGeometries<<lambda_8bc22d2011fdcebcbf66c05e8f5edf66> >   bsnodevisitation.h:165
namespace f4m_140264820 {
struct Node_140264820;
struct Leaf_140264820;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_140264820 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_140264820* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_140264820* AsLeaf();
};

struct Node_140264820 {
    uint8_t unk00[0x128];
    Object_140264820** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_8bc22d20_op_call(void* visitor, Leaf_140264820* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries(Object_140264820* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_140264820* leaf = object->AsLeaf()) {
            result = lambda_8bc22d20_op_call(visitor, leaf);
        } else if (Node_140264820* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140264820* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140264820

// @f4 0x1402648d0
// BSVisit::TraverseScenegraphNodes<<lambda_1ae946bbfd6cd9a0091b8d83c51cf854> >   bsnodevisitation.h:92
namespace f4m_1402648e0 {
// BSVisit_TraverseScenegraphNodes: walks a scene graph depth first. Each node is handed to lambda_1ae946bb_op_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t lambda_1ae946bb_op_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = lambda_1ae946bb_op_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402648e0

// @f4 0x140264990
// BSScrapArray<NiPointer<BSGeometry> >::BSScrapArray<NiPointer<BSGeometry> >   bsscraparray.inl:23
namespace f4m_1402649a0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1402649a0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1402649a0* BSScrapArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls1402649a0* Cls1402649a0::BSScrapArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1402649a0

// @f4 0x1402649c0
// BSTArray<NiPointer<BSGeometry>,BSScrapArrayAllocator>::BSTArray<NiPointer<BSGeometry>,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1402649d0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1402649d0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1402649d0* BSTArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls1402649d0* Cls1402649d0::BSTArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1402649d0

// @f4 0x140264c50
// BSTArray<NiPointer<BSGeometry>,BSScrapArrayAllocator>::~BSTArray<NiPointer<BSGeometry>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140264c60 {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class BSGeometry : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};


// BSTArray<NiPointer<BSGeometry>, BSScrapArrayAllocator>
struct NiPointerBSGeometryArray : BSScrapArrayAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: releases every item, frees the block, then runs the base destructor.
void NiPointerBSGeometryArray::BSTArray_dtor()
{
    if (data) {
        NiPointer<BSGeometry>* items = (NiPointer<BSGeometry>*)data;
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<BSGeometry>();
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_140264c60

// @f4 0x140264d20
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeap   bstscattertable.h:1024
namespace f4m_140264d30 {
// addr: 0x140364e60
// src: reasoned from PC_PDB_2019 0x140364e60 (BSTScatterTableBase destructor, BSGeometry to NiPointer of BSFadeNode)

// src: reasoned from PC_PDB_2019 0x140364e60
class RefObj_140364e60
{
public:
    virtual ~RefObj_140364e60();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Entry_140364e60
{
    void* key;
    RefObj_140364e60* value;
    Entry_140364e60* pNext;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Table_140364e60
{
    unsigned int m_unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    unsigned long long m_unk10;
    unsigned long long m_unk18;
    Entry_140364e60* pTable;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
void BSTScatterTableKernel_NoOpFunctor(Entry_140364e60* apEntry, RefObj_140364e60** apValue);
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);
void MemoryManager_Deallocate(char* apMgr, void* apMemory, bool abAligned);

// src: reasoned from PC_PDB_2019 0x140364e60
void BSTScatterTableBase_dtor(Table_140364e60* apThis)
{
    if (apThis->pTable)
    {
        Entry_140364e60* pEntry = apThis->pTable;
        for (unsigned int i = apThis->uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor(pEntry, &pEntry->value);
                RefObj_140364e60* pObj = pEntry->value;
                pEntry->pNext = 0;
                if (pObj)
                {
                    long count = _InterlockedDecrement(&pObj->m_uiRefCount);
                    if (count == 0)
                        pObj->DeleteThis();
                }
            }
            ++pEntry;
        }
        pEntry = apThis->pTable;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, pEntry, false);
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->pTable = 0;
        apThis->uiLastFree = 0;
    }
    else
    {
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->uiLastFree = 0;
    }
}
}   // namespace f4m_140264d30

// @f4 0x140264ee0
// NiPointer<NVFlex::DebrisInstanceGroup>::operator=   nismartpointer.h:143
namespace f4m_140264ef0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_op_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_140264ef0

// @f4 0x140264f20
// NiPointer<NVFlex::DebrisInstanceGroup>::operator=   nismartpointer.h:155
namespace f4m_140264f30 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign_2(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140264f30

// @f4 0x140264ff0
// BSTScatterTableEntry<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140265000 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x8];
	NiRefObject* p8;
	unsigned __int64 u10;
};


Object* BSTScatterTableEntry_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->u10 = 0;
	if (NiRefObject* p8 = apThis->p8)
	{
		if (_InterlockedDecrement(&p8->m_uiRefCount) == 0)
			p8->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140265000

// @f4 0x140265060
// NiPointer<BSGeometry>::`scalar deleting destructor'
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_140265070 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** NiPointer_scalar_deleting_destructor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140265070
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1402650d0
// NVFlex::DebrisInstanceManager::`scalar deleting destructor'
namespace f4m_1402650e0 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern void* DAT_142c67588[]; // ??_7DebrisInstanceManager@NVFlex@@6B@
extern void* DAT_142c4cc38[];           // ??_7NiRefObject@@6B@
extern volatile long NiRefObject_ms_uiObjects;              // NiRefObject::ms_uiObjects
extern void*         DAT_1458e1160;              // the manager instance

// src: modding community (NiRefObject: reference count at 0x08)
struct NiRefObject_1402650e0
{
    virtual ~NiRefObject_1402650e0();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

void NiNode_DetachAllChildren(NiRefObject_1402650e0* solver); // detaches from the solver
void BSTScatterTableBase_dtor(void* member);                  // destroys the instance list

namespace NVFlex
{
// src: RTTI
class DebrisInstanceManager
{
public:
    DebrisInstanceManager* NVFlex_DebrisInstanceManager_scalar_deleting_destructor(uint32_t flags);

    void**                 vtable;     // 0x00
    volatile long          refCount;   // 0x08
    uint64_t               unk10;
    NiRefObject_1402650e0* solver;     // 0x18
    uint64_t               unk20;
    uint8_t                instances[0x20]; // 0x28
};
}

// Virtual slot 0, the scalar deleting destructor: detaches, destroys the members and the NiRefObject part, clears
// the instance pointer and frees the block when asked.
NVFlex::DebrisInstanceManager* NVFlex::DebrisInstanceManager::NVFlex_DebrisInstanceManager_scalar_deleting_destructor(uint32_t flags)
{
    vtable = DAT_142c67588;
    NiNode_DetachAllChildren(solver);
    BSTScatterTableBase_dtor(instances);
    NiRefObject_1402650e0* s = solver;
    if (s && _InterlockedDecrement(&s->refCount) == 0)
    {
        s->DeleteThis();
    }
    vtable = DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    DAT_1458e1160 = NULL;
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_1402650e0

// @f4 0x1402651a0
// BSTArray<NiPointer<BSGeometry>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1402651b0 {
uint64_t BSTArrayBase_AddUninitialized(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142c49db8[];

uint64_t BSTArray_AddUninitialized(uint64_t arg1)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c49db8);
    const uint64_t callResult1 = BSTArrayBase_AddUninitialized((arg1 + 0x18), reinterpret_cast<uintptr_t>(&localState1), value1, 8);
    return callResult1;
}
}   // namespace f4m_1402651b0

// @f4 0x1402651e0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1402651f0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<unsigned___int64, NiPointer<NVFlex::DebrisInstanceGroup>>: one slot of the hash table.
struct Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntry {
    uint64_t key;
    void* value;
    Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned___int64, NiPointer<NVFlex::DebrisInstanceGroup>>>
struct Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntry), 0, false);
}
}   // namespace f4m_1402651f0

// @f4 0x140265230
// BSTArray<NiPointer<BSGeometry>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140265240 {
struct RefCountedObject {
    virtual void DeleteThis();
    virtual void DeleteThisWithFlag();
    uint32_t refCount;

    uint32_t DecRefCount()
    {
        uint32_t count = static_cast<uint32_t>(_InterlockedDecrement(reinterpret_cast<long*>(&refCount)));
        if (count == 0) {
            DeleteThisWithFlag();
        }
        return count;
    }
};

struct RefCountedArray {
    uint64_t field_00;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSScrapArrayAllocator_Deallocate(void*);

void BSTArray_Clear(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object) {
                    object->DecRefCount();
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            BSScrapArrayAllocator_Deallocate(array);
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_140265240

// @f4 0x140265310
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140265320 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140265320

// @f4 0x140265370
// BSTArray<NiPointer<BSGeometry>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140265380 {
class RefCounted_140265380 { public: virtual ~RefCounted_140265380(); virtual void DeleteThis(); volatile long refCount; };
struct RefPtrArray_140265380 { void* owner; RefCounted_140265380** data; void ReleaseRange(uint32_t index, uint32_t count); };
void RefPtrArray_140265380::ReleaseRange(uint32_t index, uint32_t count) { RefCounted_140265380** p = data + index; for (uint32_t i = 0; i < count; i++) { RefCounted_140265380* o = p[i]; if (o && _InterlockedDecrement(&o->refCount) == 0) o->DeleteThis(); } }
}   // namespace f4m_140265380

// @f4 0x1402653c0
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup>,BSTDefaultScatterTable<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup> > > >::GetAt   bsthashmap.h:211
namespace f4m_1402653d0 {
struct MappedValue;

struct MapEntry
{
    uint64_t key;
    MappedValue* value;
    MapEntry* next;
};

struct PointerMap
{
    uint32_t count;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t firstFreeIndex;
    MapEntry* chainEnd;
    void* allocator;
    MapEntry* entries;
};

struct MapOwner
{
    void* vtable;
    PointerMap map;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_GetAt(PointerMap* map, MapEntry* entries, uint32_t hash,
                   const uint64_t* key, MappedValue** value);

bool BSTHashMapBase_GetAt(MapOwner* owner, const uint64_t* key, MappedValue** value)
{
    PointerMap* map = &owner->map;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    return BSTScatterTableKernel_GetAt(map, map->entries, hash, key, value);
}
}   // namespace f4m_1402653d0

// @f4 0x140265420
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHe   bstscattertable.h:301
namespace f4m_140265430 {
// Chain entry of a 64-bit keyed scatter table: key, mapped value and the next entry in the bucket chain.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Table header: bucket count is a power of two, and the chain walk stops at the sentinel entry.
struct ScatterTable64 {
    uint32_t reserved0;
    uint32_t hashSize;
    uint64_t reserved8;
    ScatterTableEntry64* sentinel;
};

// Returns the entry holding the key in the bucket selected by the hash, or null when it is absent.
ScatterTableEntry64* BSTScatterTableKernel_GetAt_2(ScatterTable64* table, ScatterTableEntry64* buckets, uint32_t hash,
                                   const uint64_t* keyPtr)
{
    ScatterTableEntry64* found = nullptr;
    if (buckets != nullptr) {
        ScatterTableEntry64* entry = &buckets[hash & (table->hashSize - 1)];
        if (entry != nullptr && entry->next != nullptr) {
            const uint64_t key = *keyPtr;
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != nullptr && entry != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_140265430

// @f4 0x140265480
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeap   bstscattertable.h:1133
namespace f4m_140265490 {
struct HashTable;

void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_GetAt(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    uint8_t unknown000[0x20];
    void* entries;
};

bool BSTScatterTableBase_GetAtImpl(HashTable* table, void* const& key, void*& value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    return BSTScatterTableKernel_GetAt(table, table->entries, hash, key, value);
}
}   // namespace f4m_140265490

// @f4 0x1402654e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHe   bstscattertable.h:236
namespace f4m_1402654f0 {
// BSTScatterTableEntry<unsigned___int64, NiPointer<NVFlex::DebrisInstanceGroup>>: one slot of the hash table.
struct Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntry {
    uint64_t key;
    void* value;
    Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values NiPointer<NVFlex::DebrisInstanceGroup>: the counts of a hash table.
struct Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntry* BSTScatterTableKernel_GetNewEntry(Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntry* Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntryKernel::BSTScatterTableKernel_GetNewEntry(Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntry* entries)
{
    Unsigned___int64NiPointerNVFlex_DebrisInstanceGroupEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1402654f0

// @f4 0x1402655b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHe   bstscattertable.h:148
namespace f4m_1402655c0 {
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1402655c0

// @f4 0x1402655c0
// NVFlex::DebrisInstanceGroup::QEmpty   debrisinstancegroup.h:55
namespace f4m_1402655d0 {
// NVFlex_DebrisInstanceGroup_QEmpty: whether the 32-bit value at +0x1A0 is zero.
// src: reasoned (name unknown)
struct Object_1402655d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint32_t value;  // 1A0

    bool NVFlex_DebrisInstanceGroup_QEmpty();
};

bool Object_1402655d0::NVFlex_DebrisInstanceGroup_QEmpty()
{
    return value == 0;
}
}   // namespace f4m_1402655d0

// @f4 0x1402655d0
// BSTSingletonSDMBase<BSTSDMTraits<NVFlex::DebrisInstanceManager,NVFlex::SingletonSDMOpShared<NVFlex::DebrisInstanceManager> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_1402655e0 {
// src: reasoned name

extern unsigned char DAT_1458e1160[];

void* BSTSingletonSDMBase_QInstancePtr()
{
    return DAT_1458e1160;
}
}   // namespace f4m_1402655e0

// @f4 0x1402655e0
// BSTScatterTableDefaultKVStorage<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup> >::QKey   bstscattertable.h:1615
namespace f4m_1402655f0 {
void* BSTScatterTableDefaultKVStorage_QKey(void* value)
{
    return value;
}
}   // namespace f4m_1402655f0

// @f4 0x1402655f0
// BSTScatterTableEntry<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup>,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140265600 {
void* BSTScatterTableEntry_QKey(void* value)
{
    return value;
}
}   // namespace f4m_140265600

// @f4 0x140265600
// NVFlex::DebrisInstanceNode::QKey   debrisinstancenode.h:40
namespace f4m_140265610 {
struct Obj {
    char m_pad_0x0[0x140];
    void* m_value;
};

void* NVFlex_DebrisInstanceNode_QKey(Obj* self) { return self->m_value; }
}   // namespace f4m_140265610

// @f4 0x140265610
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHe   bstscattertable.h:163
namespace f4m_140265620 {
// src: reasoned name

extern unsigned char DAT_1436de024[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436de024;
}
}   // namespace f4m_140265620

// @f4 0x140265620
// BSTScatterTableDefaultKVStorage<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup> >::QValue   bstscattertable.h:1616
namespace f4m_140265630 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140265630

// @f4 0x140265630
// BSTScatterTableEntry<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup>,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140265640 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140265640

// @f4 0x140265640
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeap   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140265650 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_2(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140265650
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402657b0
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup>,BSTDefaultScatterTable<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup> > > >::Remove   bsthashmap.h:238
namespace f4m_1402657c0 {
struct UnkTable_1402657c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1402657c0
{
    uint64_t unk00;
    UnkTable_1402657c0 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_1402657c0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_1402657c0* owner, uint64_t* key)
{
    UnkTable_1402657c0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1402657c0

// @f4 0x140265800
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHe   bstscattertable.h:691
namespace f4m_140265810 {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool BSTScatterTableKernel_ConditionalRemoveAt(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool BSTScatterTableKernel_Remove(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::BSTScatterTableKernel_Remove(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, hash, key, removed);
}
}   // namespace f4m_140265810

// @f4 0x140265820
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeap   bstscattertable.h:1159
namespace f4m_140265830 {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void BSCRC32_GenerateCRC(unsigned* hashOut, const char* name, int flags);
extern void BSTScatterTableKernel_ConditionalRemoveAt(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName_140265830(HashedNameTable* table, const char** name)
{
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, *name, 0);
    bool inserted;
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->buckets, hash, name, &inserted);
}
}   // namespace f4m_140265830

// @f4 0x140265880
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHe   bstscattertable.h:370
namespace f4m_140265890 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_140265890

// @f4 0x1402659d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,NiPointer<NVFlex::DebrisInstanceGroup>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeap   bstscattertable.h:1077
namespace f4m_1402659e0 {
struct HashMap_1402659e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1402659e0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1402659e0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1402659e0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1402659e0
