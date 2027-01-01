#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <string.h>
#include "BSScrapArray.h"
#include "NiObject.h"
#include <atomic>

// @f4 0x1413213b0
// BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>::Add<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSScript::MergedBoundScript>   bstsmallsharedarray.h:386
namespace f4m_1413213c0 {
// One pending object bind: the script object plus its bound script info.  // src: PDB 1.10.155
struct MergedBoundScript
{
    char pad[16];
};

// A queued object bind.  // src: PDB 1.10.155
struct QueuedObject
{
    void* kCreatedObject;           // src: PDB 1.10.155
    MergedBoundScript kBoundInfo;   // src: PDB 1.10.155
};

// Small array that keeps one element inline and moves to the heap from two on.  // src: PDB 1.10.155
struct QueuedObjectArray
{
    unsigned int uiSize;   // src: PDB 1.10.155
    union
    {
        QueuedObject* pExternalStorage;   // src: PDB 1.10.155
        QueuedObject local;
    };
};

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void ObjectBindPolicy_QueuedObject_ctor_2(void* pItem, const void* arItemInitializer1, const void* arItemInitializer2);
void* MemoryManager_Allocate(void* aBuffer, size_t uiSize, void* pArg, unsigned char aFlag);
void MemoryManager_Deallocate(void* aBuffer, void* pBlock, unsigned char aFlag);
void MemoryManager_UpdateInitState(void* aBuffer, void* pState);

// Appends one element, growing the storage when a second element arrives.
// QueuedObjectArray::Add  // src: PDB 1.10.155
void BSTSmallSharedArray_Add(QueuedObjectArray* array, const void* arItemInitializer1, const void* arItemInitializer2)
{
    unsigned int uiSize = array->uiSize;
    if (uiSize == 0)
    {
        QueuedObject* pLocal = &array->local;
        if (pLocal != nullptr)
            ObjectBindPolicy_QueuedObject_ctor_2(pLocal, arItemInitializer1, arItemInitializer2);
        array->uiSize = 1;
        return;
    }

    size_t uiNewSize = uiSize + 1;
    array->uiSize = (unsigned int)uiNewSize;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    size_t uiByteSize = uiNewSize * sizeof(QueuedObject);
    QueuedObject* pNew = (QueuedObject*)MemoryManager_Allocate(DAT_1438cc980, uiByteSize, nullptr, false);
    if (uiSize == 1)
    {
        memcpy_s(pNew, uiByteSize, &array->local, sizeof(QueuedObject));
    }
    else
    {
        memcpy_s(pNew, uiByteSize, array->pExternalStorage, (size_t)uiSize * sizeof(QueuedObject));
        QueuedObject* pExternalStorage = array->pExternalStorage;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, pExternalStorage, false);
    }

    QueuedObject* pItem = &pNew[uiSize];
    if (pItem != nullptr)
        ObjectBindPolicy_QueuedObject_ctor_2(pItem, arItemInitializer1, arItemInitializer2);
    array->pExternalStorage = pNew;
}
}   // namespace f4m_1413213c0

// @f4 0x141321500
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned _   bstscattertable.h:606
namespace f4m_141321510 {
// src: PC_PDB_2019 0x141321510

namespace GameScript {
namespace ObjectBindPolicy {
struct QueuedObject {
    unsigned char pad[8];
    ~QueuedObject();
};
}
}

typedef GameScript::ObjectBindPolicy::QueuedObject QueuedObject;

template <class T>
class BSTSmallSharedArray {
public:
    unsigned int m_count;
    unsigned char _pad0[4];
    T m_elem;
    unsigned char _pad1[0x10];

    BSTSmallSharedArray& operator=(const BSTSmallSharedArray& other);
};

static inline void releaseValue(BSTSmallSharedArray<QueuedObject>* p)
{
    if (p->m_count == 1)
        p->m_elem.~QueuedObject();
}

struct BSTScatterTableDefaultKVStorage {
    template <class K, class V>
    struct Storage { K key; V value; };
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class K, class V, class StoragePolicy>
struct BSTScatterTableEntry : public StoragePolicy::template Storage<K, V> {
    BSTScatterTableEntry* pNext;
};

template <class K, class V, class StoragePolicy, class HashPolicy, class Allocator, unsigned int T_SIZE>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, StoragePolicy> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchExtractValueFunctor {
        mapped_type* m_pDest;
        bool operator()(const entry_type& e) {
            *m_pDest = e.value;
            return true;
        }
    };

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;

    template <class Functor>
    bool ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, Functor& arFunctor) {
        bool bRemoved = false;
        if (apTable) {
            entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry->pNext) {
                entry_type* pPrev = 0;
                do {
                    if (pEntry->key == arKey && arFunctor(*pEntry)) {
                        bRemoved = true;
                        entry_type* pNext = pEntry->pNext;
                        if (pNext == pTerminator) {
                            if (pPrev)
                                pPrev->pNext = pTerminator;
                            pEntry->pNext = 0;
                            releaseValue(&pEntry->value);
                        } else {
                            pEntry->pNext = 0;
                            releaseValue(&pEntry->value);
                            memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
                            pNext->pNext = 0;
                        }
                        ++uiFree;
                    } else {
                        pPrev = pEntry;
                        pEntry = pEntry->pNext;
                    }
                } while (!bRemoved && pEntry != pTerminator);
            }
        }
        return bRemoved;
    }
};

typedef BSTScatterTableTraits<
    unsigned __int64,
    BSTSmallSharedArray<QueuedObject>,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned __int64>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<QueuedObject>, BSTScatterTableDefaultKVStorage> >,
    8
> ObjectBindTraits;

typedef BSTScatterTableKernel<ObjectBindTraits> ObjectBindKernel;

template bool ObjectBindKernel::ConditionalRemoveAt<ObjectBindKernel::AlwaysMatchExtractValueFunctor>(
    BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<QueuedObject>, BSTScatterTableDefaultKVStorage>*,
    unsigned int,
    unsigned __int64 const&,
    ObjectBindKernel::AlwaysMatchExtractValueFunctor&
);
}   // namespace f4m_141321510

// @f4 0x141321c70
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __i   bstscattertable.h:1520
namespace f4m_141321c80 {
namespace BSContainer {
enum ForEachResult { kContinue = 1, kStop = 0 };
}

template <class T> class BSTSmallSharedArray { public: unsigned char _pad[0x20]; };

namespace GameScript {
namespace ObjectBindPolicy {
struct QueuedObject { unsigned char _pad[8]; };
struct ResolveObjectListFunctor {
    void* rObjBindPolicy;
    BSContainer::ForEachResult operator()(unsigned __int64, BSTSmallSharedArray<QueuedObject> const&);
};
}
}

struct ScatterEntry {
    unsigned __int64 key;                          // +0x00
    BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject> value; // +0x08 .. 0x27
    unsigned __int64 hash;                         // +0x28
};                                                 // 0x30

struct Table {
    unsigned char _pad0[4];   // +0x00
    unsigned int  count;      // +0x04
    unsigned char _pad1[0x18];// +0x08..0x1f
    ScatterEntry* pTable;     // +0x20
};

// src: PC_PDB_2019 0x141321c80
void BSTScatterTableBase_ForEachImpl_4(Table const* _this, GameScript::ObjectBindPolicy::ResolveObjectListFunctor& arFunctor)
{
    ScatterEntry* p = 0;
    ScatterEntry* end1 = 0;
    if (_this->pTable) {
        p = _this->pTable;
        end1 = _this->pTable + _this->count;
        bool done = false;
        do {
            if (p >= end1) { done = true; break; }
            if (p->hash != 0) { done = true; break; }
            p += 1;
        } while (!done);
    }
    ScatterEntry* end2 = _this->pTable ? _this->pTable + _this->count : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (p != end2) {
        do {
            if (result != BSContainer::kContinue) break;
            result = arFunctor(p->key, p->value);
            do { p += 1; } while (p < end1 && p->hash == 0);
        } while (p != end2);
    }
}
}   // namespace f4m_141321c80

// @f4 0x141321e00
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned _   bstscattertable.h:342
namespace f4m_141321e10 {
// Value stored in the table (32 bytes); assigned through its copy routine.
struct TableValue
{
    uint64_t data[4];
};

void BSTSmallSharedArray_op_assign(TableValue* dest, const TableValue* source);

struct TableEntry
{
    uint64_t    key;    // 00
    TableValue  value;  // 08
    TableEntry* next;   // 28
};

// Hash table with chained entries (BSTScatterTable layout).
struct ScatterTable
{
    uint32_t    unk00;      // 00
    uint32_t    capacity;   // 04
    uint64_t    unk08;      // 08
    TableEntry* sentinel;   // 10

    bool BSTScatterTableKernel_GetAt_2(TableEntry* entries, uint32_t hash, const uint64_t& key, TableValue& value) const;
};

// Looks up key in its hash chain and copies the value out when found.
bool ScatterTable::BSTScatterTableKernel_GetAt_2(TableEntry* entries, uint32_t hash, const uint64_t& key, TableValue& value) const
{
    TableEntry* found = 0;
    if (entries)
    {
        TableEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool ok = found != 0;
    if (ok)
        BSTSmallSharedArray_op_assign(&value, &found->value);
    return ok;
}
}   // namespace f4m_141321e10

// @f4 0x1413230a0
// BSTScatterTableDefaultKVStorage<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject> >::BSTScatterTableDefaultKVStorage<unsigned __int64,BSTSmallSharedArray<GameScript::Obj   bstscattertable.h:1611
namespace f4m_1413230b0 {
uint64_t ObjectBindPolicy_QueuedObject_ctor(uint64_t, uint64_t);

uint64_t BSTScatterTableDefaultKVStorage_ctor_2(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg3);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value3;
    if (!(value3 != 1)) {
        if (!((arg1 + 16) == 0)) {
            ObjectBindPolicy_QueuedObject_ctor((arg1 + 16), arg3 + 0x8);
            return arg1;
        }
        return arg1;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value5;
    return arg1;
}
}   // namespace f4m_1413230b0

// @f4 0x141323140
// BSTScatterTableEntry<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<unsigned __int64,BSTSmallSharedArray<GameSc   bstscattertable.h:70
namespace f4m_141323150 {
// BSTScatterTableEntry constructor for unsigned __int64 key and BSTSmallSharedArray value // src: PDB 1.10.155

struct BSTSmallSharedArray_QueuedObject {
    uint32_t uiSize;
    uint32_t pad04;
    uint64_t data;
};

struct BSTScatterTableEntry {
    uint64_t Key;        // +0x00
    uint32_t uiSize;     // +0x08
    uint32_t pad0c;      // +0x0c
    uint64_t Value;      // +0x10
    uint64_t pad18;      // +0x18
    uint64_t pNext;      // +0x20
    uint64_t pad28;      // +0x28
};

void ObjectBindPolicy_QueuedObject_ctor(void* dest, const void* src);

BSTScatterTableEntry* BSTScatterTableEntry_ctor(
    BSTScatterTableEntry* self,
    BSTScatterTableEntry* apNext,
    const uint64_t* aKey,
    const BSTSmallSharedArray_QueuedObject* aValue)
{
    self->Key = *aKey;
    uint32_t uiSize = aValue->uiSize;
    self->uiSize = uiSize;
    if (uiSize == 1) {
        void* pValue = (char*)self + 0x10;
        if (pValue != nullptr) {
            ObjectBindPolicy_QueuedObject_ctor(pValue, (const void*)((char*)aValue + 8));
            self->pad28 = (uint64_t)apNext;
            return self;
        }
        self->pad28 = (uint64_t)apNext;
        return self;
    }
    uint64_t value = aValue->data;
    self->Value = value;
    uint64_t* pNextSlot = &self->pad28;
    *pNextSlot = (uint64_t)apNext;
    return self;
}
}   // namespace f4m_141323150

// @f4 0x1413233a0
// BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>::BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>   bstsmallsharedarray.h:111
namespace f4m_1413233b0 {
uint64_t ObjectBindPolicy_QueuedObject_ctor(uint64_t, uint64_t);

uint64_t BSTSmallSharedArray_ctor(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    if (!(value1 != 1)) {
        if (!((arg1 + 8) == 0)) {
            ObjectBindPolicy_QueuedObject_ctor((arg1 + 8), (arg2 + 8));
            return arg1;
        }
        return arg1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value3;
    return arg1;
}
}   // namespace f4m_1413233b0

// @f4 0x141323730
// GameScript::ObjectBindPolicy::QueuedObject::QueuedObject
namespace f4m_141323740 {
void BSScript_Object_IncRef(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* ObjectBindPolicy_QueuedObject_ctor(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>(arg0) = value1;
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value2 != 0) {
        BSScript_Object_IncRef(value2);
    }
    char* value5 = *reinterpret_cast<char**>((arg1 + 0x8));
    *reinterpret_cast<char**>((arg0 + 0x8)) = value5;
    char* value6 = *reinterpret_cast<char**>((arg1 + 0x8));
    if (value6 != 0) {
        long value7 = _InterlockedIncrement(reinterpret_cast<long*>(value6));
    }
    char* value8 = *reinterpret_cast<char**>((arg1 + 0x10));
    *reinterpret_cast<char**>((arg0 + 0x10)) = value8;
    char* value9 = *reinterpret_cast<char**>((arg1 + 0x10));
    if (value9 != 0) {
        long value10 = _InterlockedIncrement(reinterpret_cast<long*>(value9));
    }
    return arg0;
}
}   // namespace f4m_141323740

// @f4 0x141324090
// GameScript::ObjectBindPolicy::QueuedObject::operator=
namespace f4m_1413240a0 {
// Smart-pointer assignment helpers. // src: PDB 1.10.155
extern "C" void BSTSmartPointer_op_assign_3(void* aDest, const void* aSrc);
extern "C" void BSTSmartPointer_op_assign_2(void* aDest, const void* aSrc);

// src: PDB 1.10.155 - BSScript::MergedBoundScript.
struct QueuedObjectBoundInfo
{
    void* pkChildScript;   // src: PDB 1.10.155
    void* pkParentScript;  // src: PDB 1.10.155

    QueuedObjectBoundInfo& operator=(const QueuedObjectBoundInfo& other)
    {
        BSTSmartPointer_op_assign_2(&pkChildScript, &other.pkChildScript);
        BSTSmartPointer_op_assign_2(&pkParentScript, &other.pkParentScript);
        return *this;
    }
};

// src: PDB 1.10.155 - GameScript::ObjectBindPolicy::QueuedObject.
struct QueuedObject
{
    void* kCreatedObject;                 // src: PDB 1.10.155
    QueuedObjectBoundInfo kBoundInfo;     // src: PDB 1.10.155
};

// GameScript::ObjectBindPolicy::QueuedObject::operator=  // src: PDB 1.10.155
QueuedObject& ObjectBindPolicy_QueuedObject_op_assign(QueuedObject* self, const QueuedObject& other)
{
    BSTSmartPointer_op_assign_3(&self->kCreatedObject, &other.kCreatedObject);
    self->kBoundInfo = other.kBoundInfo;
    return *self;
}
}   // namespace f4m_1413240a0

// @f4 0x1413242b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned _   bstscattertable.h:137
namespace f4m_1413242c0 {
void BSTSmallSharedArray_op_assign(void*, void*);

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_op_call(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallSharedArray_op_assign(*(void**)apArg1, apArg3);
    return true;
}
}   // namespace f4m_1413242c0

// @f4 0x1413243f0
// BSTScatterTableEntry<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141324400 {
// src: PC_PDB_2019 0x141324400
// Game/Script/BGSGameScriptObjectBindPolicy.cpp
// BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,
//                      BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace GameScript
{
namespace ObjectBindPolicy
{
struct QueuedObject
{
    ~QueuedObject();

    unsigned __int64 uiHandle;
    void* pObject;
    unsigned int uiFlags;
};
}
}

// A shared array that stores a single element in place.
template <class T>
struct BSTSmallSharedArray
{
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1)
            reinterpret_cast<T*>(&kData)->~T();
    }

    unsigned int uiSize;
    // One element is stored in place; more live in a shared heap block.
    union
    {
        T* pHeap;
        unsigned __int64 auiLocal[(sizeof(T) + 7) / 8];
    } kData;
};

template <class KEY, class VALUE, class STORAGE>
struct BSTScatterTableEntry
{
    ~BSTScatterTableEntry() { pNext = 0; }

    KEY kKey;
    VALUE kValue;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableDefaultKVStorage;

typedef BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,
                             BSTScatterTableDefaultKVStorage> QueuedObjectEntry;

void* BSTScatterTableEntry_scalar_deleting_destructor_3(QueuedObjectEntry* pEntry, unsigned int uiFlags)
{
    pEntry->~QueuedObjectEntry();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pEntry, false);
    return pEntry;
}
}   // namespace f4m_141324400

// @f4 0x141324890
// GameScript::ObjectBindPolicy::QueuedObject::`scalar deleting destructor'
namespace f4m_1413248a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void ObjectBindPolicy_QueuedObject_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ObjectBindPolicy_QueuedObject_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ObjectBindPolicy_QueuedObject_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413248a0

// @f4 0x141324b20
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141324b30 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 48;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141324b30

// @f4 0x141324d90
// BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>::Clear   bstsmallsharedarray.h:297
namespace f4m_141324da0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct Payload_141324da0;

struct Entry_141324da0
{
    Payload_141324da0* payload;   // 0x00
    char sub[0x10];               // 0x08
};

void ObjectBindPolicy_QueuedObject_dtor(void* single) throw();
void BSScript_MergedBoundScript_dtor(void* sub) throw();
int BSScript_Object_DecRef(Payload_141324da0* p) throw();
void BSScript_Object_dtor(Payload_141324da0* p) throw();

inline void Free_141324da0(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
}

struct Container_141324da0
{
    uint32_t count;       // 0x00
    uint32_t pad04;
    union
    {
        char single[16];
        Entry_141324da0* entries;   // 0x08
    };

    void BSTSmallSharedArray_Clear();
};

void Container_141324da0::BSTSmallSharedArray_Clear()
{
    if (count == 1)
    {
        ObjectBindPolicy_QueuedObject_dtor(single);
        count = 0;
        return;
    }
    if (count > 1)
    {
        for (uint32_t i = 0; i < count; ++i)
        {
            Entry_141324da0* e = &entries[i];
            BSScript_MergedBoundScript_dtor(e->sub);
            Payload_141324da0* p = e->payload;
            if (p && !BSScript_Object_DecRef(p))
            {
                BSScript_Object_dtor(p);
                Free_141324da0(p);
            }
        }
        Free_141324da0(entries);
        count = 0;
        return;
    }
    count = 0;
}
}   // namespace f4m_141324da0

// @f4 0x141325010
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141325020 {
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
}   // namespace f4m_141325020

// @f4 0x1413252b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned _   bstscattertable.h:301
namespace f4m_1413252c0 {
struct HashMapEntry
{
    void* key;
    uint8_t unknown008[0x20];
    HashMapEntry* next;
};

struct HashMap
{
    uint8_t unknown000[0x4];
    uint32_t count;
    uint8_t unknown008[0x8];
    HashMapEntry* endMarker;
};

struct KeyReference
{
    void* pointer;
};

HashMapEntry* BSTScatterTableKernel_GetAt_4(HashMap* map, HashMapEntry* buckets, uint32_t hash, KeyReference* key)
{
    HashMapEntry* result = NULL;
    if (buckets != NULL)
    {
        uint32_t mask = map->count - 1;
        HashMapEntry* entry = &buckets[mask & hash];
        if (entry != NULL && entry->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (entry->key == target)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            }
            while (entry != NULL && entry != map->endMarker);
        }
    }
    return result;
}
}   // namespace f4m_1413252c0

// @f4 0x1413253b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __i   bstscattertable.h:1133
namespace f4m_1413253c0 {
struct EntryKey
{
    const char* name;
};

struct ScriptEntryValue
{
    uint32_t kind;
    void* payload;
    void* inputType;
    void* outputType;
};

struct ScriptEntry
{
    EntryKey key;
    ScriptEntryValue value;
    ScriptEntry* next;
};

void BSCRC32_GenerateCRC(uint32_t* hash, const char* text, uint32_t seed);
void BSTSmallSharedArray_op_assign(ScriptEntryValue* destination, const ScriptEntryValue* source);

struct ScriptEntryTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeIndex;
    uint32_t reserved;
    ScriptEntry* chainEnd;
    void* allocator;
    ScriptEntry* entries;

    const ScriptEntry* Find(const EntryKey& key, uint32_t hash) const
    {
        const ScriptEntry* found = 0;
        ScriptEntry* buckets = entries;
        if (buckets)
        {
            const ScriptEntry* entry = buckets + (hash & (capacity - 1));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key.name == key.name)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
        return found;
    }
};

bool BSTScatterTableBase_GetAtImpl_2(const ScriptEntryTable* table, const EntryKey& key, ScriptEntryValue& value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key.name, 0);
    const ScriptEntry* entry = table->Find(key, hash);
    bool found = entry ? true : false;
    if (found)
        BSTSmallSharedArray_op_assign(&value, &entry->value);
    return found;
}
}   // namespace f4m_1413253c0

// @f4 0x141325920
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned _   bstscattertable.h:171
namespace f4m_141325930 {
// BSTScatterTableKernel_GetOccupied_2: the first entry in [a_begin, a_end) whose pointer at +0x28 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_141325930 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    void*    value;  // 28
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_141325930(const Entry_141325930* a_it, const Entry_141325930* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_141325930* BSTScatterTableKernel_GetOccupied_2(Entry_141325930* a_begin, Entry_141325930* a_end)
{
    while (IsEmpty_141325930(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_141325930

// @f4 0x141325bc0
// BSTScatterTableDefaultKVStorage<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject> >::QKey   bstscattertable.h:1615
namespace f4m_141325bd0 {
void* BSTScatterTableDefaultKVStorage_QKey_4(void* value)
{
    return value;
}
}   // namespace f4m_141325bd0

// @f4 0x141325c00
// BSTScatterTableEntry<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_141325c10 {
void* BSTScatterTableEntry_QKey_4(void* value)
{
    return value;
}
}   // namespace f4m_141325c10

// @f4 0x141325c50
// BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>::QPtr   bstsmallsharedarray.h:228
namespace f4m_141325c60 {
void* BSTSmallSharedArray_QPtr(void* rcx)
{
    if (*(uint32_t*)rcx > 1) {
        return *(void**)((uintptr_t)rcx + 8);
    } else {
        return (void*)((uintptr_t)rcx + 8);
    }
}
}   // namespace f4m_141325c60

// @f4 0x141325c60
// BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>::QPtr   bstsmallsharedarray.h:235
namespace f4m_141325c70 {
void* BSTSmallSharedArray_QPtr_2(void* rcx)
{
    if (*(uint32_t*)rcx > 1) {
        return *(void**)((uintptr_t)rcx + 8);
    } else {
        return (void*)((uintptr_t)rcx + 8);
    }
}
}   // namespace f4m_141325c70

// @f4 0x141325d30
// BSTScatterTableDefaultKVStorage<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject> >::QValue   bstscattertable.h:1616
namespace f4m_141325d40 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141325d40

// @f4 0x141325d70
// BSTScatterTableEntry<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_141325d80 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141325d80

// @f4 0x141326040
// BSTHashMapBase<BSTHashMapTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTDefaultScatterTable<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolic   bsthashmap.h:228
namespace f4m_141326050 {
// Callees bound to their own addresses, declared with the signatures used here.
void BSCRC32_GenerateCRC(int* out, const void* key, int mode);
void BSTScatterTableKernel_ConditionalRemoveAt(void* object, const void* value, int code, void* owner, void** result);

// A command entry carries a target pointer at offset 0x20.
struct CommandRecord {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    const void* target;
};

struct Container {
    void* unk00;
    CommandRecord command;
};

struct Source {
    const void* key;
};

// Resolve a source's code, then dispatch the command with the caller's value.
void BSTHashMapBase_RemoveAt(Container* container, Source* source, void* value) {
    CommandRecord* cmd = &container->command;
    int code;
    BSCRC32_GenerateCRC(&code, source->key, 0);

    __declspec(align(16)) void* result = value;
    BSTScatterTableKernel_ConditionalRemoveAt(cmd, cmd->target, code, source, &result);
}
}   // namespace f4m_141326050

// @f4 0x1413260a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned _   bstscattertable.h:681
namespace f4m_1413260b0 {
void BSTScatterTableKernel_ConditionalRemoveAt(void* object, void* source, void* count, void* context, void*& value);

void BSTScatterTableKernel_RemoveAt(void* object, void* source, void* count, void* context, void* value)
{
    void* copy = value;
    BSTScatterTableKernel_ConditionalRemoveAt(object, source, count, context, copy);
}
}   // namespace f4m_1413260b0

// @f4 0x1413260d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __i   bstscattertable.h:1150
namespace f4m_1413260e0 {
// BSTScatterTableBase_RemoveAtImpl: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1413260e0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl(void* const& a_key, void* a_value);
};

void Table_1413260e0::BSTScatterTableBase_RemoveAtImpl(void* const& a_key, void* a_value)
{
	Table_1413260e0* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_1413260e0

// @f4 0x141326550
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __i   bstscattertable.h:1077
namespace f4m_141326560 {
struct HashMap_141326560
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_141326560* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_141326560* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_141326560* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_141326560
