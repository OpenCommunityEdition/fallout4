#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <string.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140738d90
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140738da0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140738da0

// @f4 0x140738df0
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140738e00 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_op_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_140738e00

// @f4 0x140738e30
// BSTempEffectWeaponBlood::BSTempEffectWeaponBlood   bstempeffectweaponblood.cpp:108
namespace f4m_140738e40 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    int m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


extern unsigned char DAT_142cfde18[];
extern void* DAT_1458cee98;
void BSTempEffect_ctor(void*, int, float);
void ProcessLists_AddTempEffect(void*, void*);
void BSShaderUtil_EnableBloodDecalGeometry(void*, unsigned char);
void BSShaderUtil_SetWeaponBloodAmount(void*, float);

void* BSTempEffectWeaponBlood_ctor(Object* apArg1, float apArg2, Object2* apArg3)
{
    BSTempEffect_ctor(apArg1, 0, apArg2);
    apArg1->m0 = DAT_142cfde18;
    (&apArg1->m30)[0] = apArg3;
    if (apArg3 != 0)
    {
        _InterlockedIncrement((long*)&apArg3->m8);
    }
    void* value = apArg1->m30;
    apArg1->m38 = 0;
    BSShaderUtil_EnableBloodDecalGeometry(value, 1);
    BSShaderUtil_SetWeaponBloodAmount(apArg1->m30, 0.0f);
    ProcessLists_AddTempEffect(DAT_1458cee98, apArg1);
    return apArg1;
}
}   // namespace f4m_140738e40

// @f4 0x1407390c0
// BSTempEffectWeaponBlood::ClearEffectForWeapon   bstempeffectweaponblood.cpp:63
namespace f4m_1407390d0 {
// src: PC_PDB_2019, pointer hashing overload
namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned __int64 data, unsigned int seed);
}

class NiAVObject;
class ProcessLists;

// src: PC_PDB_2019, temporary effect hierarchy
class BSTempEffect : public NiRefObject
{
};

class BSTempEffectWeaponBlood : public BSTempEffect
{
public:
    static void ClearEffectForWeapon(NiAVObject* apWeapon3D);
};

// src: reasoned names for the weapon blood table specialization
struct WeaponBloodEntry
{
    NiAVObject* weapon;
    BSTempEffectWeaponBlood* effect;
    WeaponBloodEntry* next;
};

struct AlwaysMatchFunctor
{
};

struct WeaponBloodTable
{
    unsigned int entryCount;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFreeIndex;
    WeaponBloodEntry* endOfChain;
    void* allocator;
    WeaponBloodEntry* entries;

    static unsigned int HashKey(NiAVObject* const& weapon)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(weapon), 0);
        return hash;
    }

    bool RemoveAt(NiAVObject* const& weapon, NiAVObject* hashKey);

    WeaponBloodEntry* FindEntry(NiAVObject* weapon) const
    {
        const unsigned int hash = HashKey(weapon);
        WeaponBloodEntry* found = nullptr;
        if (entries) {
            WeaponBloodEntry* entry = &entries[(capacity - 1) & hash];
            if (entry && entry->next) {
                do {
                    if (entry->weapon == weapon) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        return found;
    }

    bool GetAt(NiAVObject* const& weapon, BSTempEffectWeaponBlood*& effect,
        NiAVObject*& removalKey) const
    {
        WeaponBloodEntry* entry = FindEntry(weapon);
        bool found = entry != nullptr;
        if (found) {
            if (entry->effect) {
                effect = entry->effect;
                entry->effect->IncRefCount();
                removalKey = weapon; // Q14: Keep the weapon lookup and removal keys in step after acquisition.
            }
        }
        return found;
    }
};

extern WeaponBloodTable DAT_143743c90;
extern ProcessLists* DAT_1458cee98;
bool BSTScatterTableKernel_ConditionalRemoveAt(WeaponBloodTable* table, WeaponBloodEntry* entries, unsigned int hash,
    NiAVObject* const& weapon, AlwaysMatchFunctor& match);
void ProcessLists_RemoveTempEffect(ProcessLists* lists, BSTempEffect* effect);

inline bool WeaponBloodTable::RemoveAt(NiAVObject* const& weapon, NiAVObject* hashKey)
{
    AlwaysMatchFunctor match;
    return BSTScatterTableKernel_ConditionalRemoveAt(this, entries, HashKey(hashKey), weapon, match);
}

// src: PC_PDB_2019 0x1407390d0
void BSTempEffectWeaponBlood::ClearEffectForWeapon(NiAVObject* apWeapon3D)
{
    BSTempEffectWeaponBlood* effect = nullptr;
    NiAVObject* removalKey = apWeapon3D;
    if (DAT_143743c90.GetAt(apWeapon3D, effect, removalKey)) {
        DAT_143743c90.RemoveAt(apWeapon3D, removalKey);
        ProcessLists_RemoveTempEffect(DAT_1458cee98, effect);
        if (effect)
            effect->DecRefCount();
    }
}
}   // namespace f4m_1407390d0

// @f4 0x1407391c0
// BSTempEffectWeaponBlood::ClearAllEffects   bstempeffectweaponblood.cpp:95
namespace f4m_1407391d0 {
namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        if (lCount == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;   // 08
};

class NiAVObject;

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    typedef T element_type;
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSTempEffect, reduced)
class BSTempEffect : public NiRefObject
{
};

// src: PC_PDB_2019 (BSTempEffectWeaponBlood, reduced)
class BSTempEffectWeaponBlood : public BSTempEffect
{
public:
    static void ClearAllEffects();
};

struct BSTScatterTableDefaultKVStorage;

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, Value, Storage>, key/value form)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* pNext;    // 10 null: the slot is free
};

// src: PC_PDB_2019 (BSTScatterTableHeapAllocator<Entry>)
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: PC_PDB_2019 (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

// src: PC_PDB_2019 (BSTScatterTableBase<Traits>, reduced)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::entry_type entry_type;

    template <class Functor>
    void ForEach(Functor& aFunctor) const { ForEachImpl(aFunctor); }

protected:
    template <class Functor>
    void ForEachImpl(Functor& aFunctor) const;

public:
    char unk00[0x4];           // 00
    unsigned int uiSize;       // 04 capacity, a power of two
    unsigned int uiFree;       // 08
    unsigned int uiLastFree;   // 0c
    entry_type* pTerminator;   // 10
    char unk18[8];             // 18
    entry_type* pTable;        // 20
};

// src: PC_PDB_2019 (BSTScatterTableKernel<Traits>, reduced)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    static void NoOpFunctor(const key_type& arKey, const mapped_type& arValue);

    // Drops every entry; the table keeps its storage.
    __forceinline void Clear()
    {
        if (this->pTable)
        {
            entry_type* pEntry = this->pTable;
            unsigned int uiCount = this->uiSize;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    NoOpFunctor(pEntry->key, pEntry->value);
                    typename mapped_type::element_type* pValue = pEntry->value.m_pObject;
                    pEntry->pNext = 0;
                    if (pValue)
                        pValue->DecRefCount();
                }
                ++pEntry;
            }
        }
        else
        {
            this->uiSize = 0;
        }
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }
};

typedef BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>, BSTScatterTableDefaultKVStorage,
                                                    BSTScatterTableDefaultHashPolicy<NiAVObject*>,
                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject*,
                                                                                                     NiPointer<BSTempEffectWeaponBlood>,
                                                                                                     BSTScatterTableDefaultKVStorage> >,
                                                    8> >
    WeaponBloodMap;

// the weapon blood effects by weapon geometry
extern WeaponBloodMap DAT_143743c90;

// per-effect callback run on every entry before the map is emptied (unbound)
BSContainer::ForEachResult RemoveEffectAt_f(NiAVObject* apWeapon, BSTempEffectWeaponBlood* apEffect);

// src: PC_PDB_2019 0x1407391d0
void BSTempEffectWeaponBlood::ClearAllEffects()
{
    DAT_143743c90.ForEach(RemoveEffectAt_f);
    DAT_143743c90.Clear();
}
}   // namespace f4m_1407391d0

// @f4 0x140739390
// BSTempEffectWeaponBlood::~BSTempEffectWeaponBlood   bstempeffectweaponblood.cpp:122
namespace f4m_1407393a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern unsigned char DAT_142cfde18[];
void BSTempEffect_dtor(void*);
void BSShaderUtil_EnableBloodDecalGeometry(void*, int);

void BSTempEffectWeaponBlood_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142cfde18;
    BSShaderUtil_EnableBloodDecalGeometry(apArg1->m30, 0);
    if (apArg1->m30 != 0)
    {
        Object2* value2 = apArg1->m30;
        apArg1->m30 = 0;
        if (_InterlockedDecrement((long*)&value2->m8) == 0)
        {
            value2->vf1();
        }
    }
    if (apArg1->m30 != 0)
    {
        Object2* value4 = apArg1->m30;
        long count1 = _InterlockedDecrement((long*)&apArg1->m30->m8);
        if (count1 == 0)
        {
            value4->vf1();
        }
    }
    BSTempEffect_dtor(apArg1);
}
}   // namespace f4m_1407393a0

// @f4 0x140739500
// BSTempEffectWeaponBlood::GetType   bstempeffectweaponblood.cpp:193
namespace f4m_140739510 {
// src: RTTI .?AVBSTempEffectWeaponBlood@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BSTempEffectWeaponBlood {
public:
    virtual uint32_t BSTempEffectWeaponBlood_GetType();  // vtable slot 47
};

// Returns the constant 1 for this class.
uint32_t BSTempEffectWeaponBlood::BSTempEffectWeaponBlood_GetType()
{
    return 1;
}
}   // namespace f4m_140739510

// @f4 0x140739510
// RemoveEffectAt   bstempeffectweaponblood.cpp:82
namespace f4m_140739520 {
extern void* DAT_1458cee98;
void ProcessLists_RemoveTempEffect(void*);

int RemoveEffectAt_f()
{
    ProcessLists_RemoveTempEffect(DAT_1458cee98);
    return 1;
}
}   // namespace f4m_140739520

// @f4 0x140739530
// BSCRC32::CRC<NiAVObject *>   bscrc32.h:107
namespace f4m_140739540 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140739540

// @f4 0x140739550
// BSCRC32::CRC<NiAVObject *>   bscrc32.h:96
namespace f4m_140739560 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_2(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_140739560

// @f4 0x140739570
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiPointer<BSTempEffectWeaponBlood>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<   bstscattertable.h:606
namespace f4m_140739580 {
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

    bool ConditionalRemoveAt(ScatterEntry_140739580* entries, uint32_t hash, const uint64_t* key, AlwaysMatch_140739580* pred);
};

// src: PC_PDB_2019 0x140739580
bool ScatterTable_140739580::ConditionalRemoveAt(ScatterEntry_140739580* entries, uint32_t hash, const uint64_t* key, AlwaysMatch_140739580* pred) {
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
}   // namespace f4m_140739580

// @f4 0x1407396a0
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,NiPointer<BSTempEffectWeaponBlood>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:1505
namespace f4m_1407396b0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    operator T*() const { return ptr; }

    T* ptr;
};

// An object in the scene graph.  src: RTTI
class NiAVObject;

// A blood effect of a weapon.  src: RTTI
class BSTempEffectWeaponBlood;

// A hash table: objects to blood effects.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class BloodTable {
public:
    struct Entry {
        NiAVObject* key;
        NiPointer<BSTempEffectWeaponBlood> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSContainer::ForEachResult_  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// Calls the functor on each used entry until it says to stop.
template <>
void BloodTable::BSTScatterTableBase_ForEachImpl<BSContainer::ForEachResult(NiAVObject*, BSTempEffectWeaponBlood*)>(BSContainer::ForEachResult (&functor)(NiAVObject*, BSTempEffectWeaponBlood*))
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1407396b0

// @f4 0x140739740
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiPointer<BSTempEffectWeaponBlood>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<   bstscattertable.h:342
namespace f4m_140739750 {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

struct RefPtr_140739750
{
    NiRefObject* object;

    RefPtr_140739750& operator=(NiRefObject* rhs)
    {
        NiRefObject* old = object;
        if (old != rhs)
        {
            if (rhs)
                _InterlockedIncrement(&rhs->refCount);
            object = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

struct HashEntry
{
    unsigned __int64 key;
    NiRefObject* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad0;
    unsigned int capacity;
    unsigned __int64 free;
    HashEntry* eol;

    bool Get(HashEntry* entries, unsigned int hash, const unsigned __int64* key, RefPtr_140739750& out);
};

bool HashTable::Get(HashEntry* entries, unsigned int hash, const unsigned __int64* key, RefPtr_140739750& out)
{
    HashEntry* found = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != eol);
        }
    }
    bool result = found != 0;
    if (result)
        out = found->value;
    return result;
}
}   // namespace f4m_140739750

// @f4 0x1407397e0
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,NiPointer<BSTempEffectWeaponBlood>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:962
namespace f4m_1407397f0 {
extern MemoryManager DAT_1438cc980;  // the memory manager
extern int DAT_1438cce00;            // its initialisation state (2 once set up)
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The memory manager, set up on first use.
inline MemoryManager& GetMemoryManager_1407397f0()
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return DAT_1438cc980;
}

// A reference-counted object (count at +8) that deletes itself through its second virtual.
class RefObject_1407397f0
{
public:
	virtual ~RefObject_1407397f0();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;  // 08
};

// A counted pointer that releases its object when destroyed.
struct RefPointer_1407397f0
{
	RefObject_1407397f0* m_object;

	~RefPointer_1407397f0()
	{
		if (m_object)
			m_object->DecRefCount();
	}
};

// One entry of the hash map: key, counted value, next entry in its chain (null when the slot is free).
struct HashMapEntry_1407397f0
{
	void* m_key;                        // 00
	RefPointer_1407397f0 m_value;       // 08
	HashMapEntry_1407397f0* m_next;     // 10
};

// A hash map of counted values whose entries come from the memory manager.
struct HashMap_1407397f0
{
	uint32_t m_unk00;                   // 00
	uint32_t m_capacity;                // 04
	uint32_t m_free;                    // 08
	uint32_t m_good;                    // 0C
	const void* m_sentinel;             // 10
	void* m_allocator;                  // 18
	HashMapEntry_1407397f0* m_entries;  // 20

	void BSTScatterTableBase_KillTable(void (*a_visit)(HashMapEntry_1407397f0*, RefPointer_1407397f0*), bool a_freeEntries);
};

// Empties the map: every used entry is handed to a_visit, unlinked and its value released; with a_freeEntries the
// entry array goes back to the memory manager and the capacity becomes zero. The free and good counts are reset.
void HashMap_1407397f0::BSTScatterTableBase_KillTable(void (*a_visit)(HashMapEntry_1407397f0*, RefPointer_1407397f0*), bool a_freeEntries)
{
	if (m_entries)
	{
		HashMapEntry_1407397f0* entry = m_entries;
		for (uint32_t count = m_capacity; count; ++entry)
		{
			--count;
			if (entry->m_next)
			{
				a_visit(entry, &entry->m_value);
				RefObject_1407397f0* object = entry->m_value.m_object;
				entry->m_next = 0;
				if (object)
					object->DecRefCount();
			}
		}
		if (a_freeEntries)
		{
			HashMapEntry_1407397f0* entries = m_entries;
			GetMemoryManager_1407397f0().Deallocate(entries, false);
			m_capacity = 0;
			m_entries = 0;
		}
	}
	else
		m_capacity = 0;
	m_free = m_capacity;
	m_good = m_capacity;
}
}   // namespace f4m_1407397f0

// @f4 0x1407398b0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiPointer<BSTempEffectWeaponBlood>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<   bstscattertable.h:438
namespace f4m_1407398c0 {
struct NiRefObj_1407398c0 {
    virtual ~NiRefObj_1407398c0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_1407398c0 {
    NiRefObj_1407398c0* ptr;

    __forceinline NiPtr_1407398c0& operator=(const NiPtr_1407398c0& other) {
        NiRefObj_1407398c0* old = ptr;
        NiRefObj_1407398c0* p = other.ptr;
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

    NiPtr_1407398c0(const NiPtr_1407398c0& other) : ptr(other.ptr) {
        NiRefObj_1407398c0* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_1407398c0 {
    uint64_t key;
    NiPtr_1407398c0 value;
    ScatterEntry_1407398c0* next;

    ScatterEntry_1407398c0(const uint64_t& newKey, const NiPtr_1407398c0& newValue, ScatterEntry_1407398c0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1407398c0;
extern ScatterEntry_1407398c0* BSTScatterTableKernel_GetNewEntry(ScatterTable_1407398c0* table, ScatterEntry_1407398c0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1407398c0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1407398c0* sentinel;

    bool SetAt(ScatterEntry_1407398c0* entries, uint32_t hash, const uint64_t* key, const NiPtr_1407398c0* value);
};

// src: PC_PDB_2019 0x1407398c0
bool ScatterTable_1407398c0::SetAt(ScatterEntry_1407398c0* entries, uint32_t hash, const uint64_t* key, const NiPtr_1407398c0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1407398c0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1407398c0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1407398c0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1407398c0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1407398c0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1407398c0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1407398c0), entry, sizeof(ScatterEntry_1407398c0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1407398c0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1407398c0

// @f4 0x140739a80
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,NiPointer<BSTempEffectWeaponBlood>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:1058
namespace f4m_140739a90 {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey_141b10830(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey_141b10830(*key);
    while (!BSTScatterTableKernel_SetAt(table, table->entries, hash, key, arg1, arg2)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_140739a90

// @f4 0x140739cf0
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,NiPointer<BSTempEffectWeaponBlood>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:1024
namespace f4m_140739d00 {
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
}   // namespace f4m_140739d00

// @f4 0x140739e60
// NiPointer<BSTempEffectWeaponBlood>::operator=   nismartpointer.h:143
namespace f4m_140739e70 {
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
}   // namespace f4m_140739e70

// @f4 0x140739ea0
// NiPointer<BSTempEffectWeaponBlood>::operator=   nismartpointer.h:155
namespace f4m_140739eb0 {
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
}   // namespace f4m_140739eb0

// @f4 0x140739f40
// BSTScatterTableEntry<NiAVObject *,NiPointer<BSTempEffectWeaponBlood>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140739f50 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[2] = nullptr;
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140739f50

// @f4 0x140739fb0
// BSTempEffectWeaponBlood::`scalar deleting destructor'
namespace f4m_140739fc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTempEffectWeaponBlood_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTempEffectWeaponBlood_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTempEffectWeaponBlood_dtor(apArg1, apArg2);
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
}   // namespace f4m_140739fc0

// @f4 0x14073a020
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,NiPointer<BSTempEffectWeaponBlood>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14073a030 {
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

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14073a030

// @f4 0x14073a110
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *,NiPointer<BSTempEffectWeaponBlood>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14073a120 {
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
}   // namespace f4m_14073a120

// @f4 0x14073a1a0
// BSTHashMapBase<BSTHashMapTraits<NiAVObject *,NiPointer<BSTempEffectWeaponBlood>,BSTDefaultScatterTable<NiAVObject *,NiPointer<BSTempEffectWeaponBlood> > > >::GetAt   bsthashmap.h:211
namespace f4m_14073a1b0 {
struct HashTable;

void BSCRC32_GenerateCRC(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        return BSTScatterTableKernel_GetAt(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_14073a1b0

// @f4 0x14073a200
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiPointer<BSTempEffectWeaponBlood>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<   bstscattertable.h:301
namespace f4m_14073a210 {
struct ScatterEntry
{
    const void* key;
    void* value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t freeCount;
    uint32_t capacity;
    ScatterEntry* entries;
    ScatterEntry* chainEnd;

    ScatterEntry* BSTScatterTableKernel_GetAt_2(ScatterEntry* buckets, uint32_t hash, const void* const& key);
};

ScatterEntry* ScatterTable::BSTScatterTableKernel_GetAt_2(ScatterEntry* buckets, uint32_t hash, const void* const& key)
{
    ScatterEntry* result = 0;
    if (buckets)
    {
        const size_t index = static_cast<size_t>(capacity - 1) & hash;
        ScatterEntry* entry = buckets + index;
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
            } while (entry && entry != chainEnd);
        }
    }
    return result;
}
}   // namespace f4m_14073a210

// @f4 0x14073a260
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,NiPointer<BSTempEffectWeaponBlood>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:1133
namespace f4m_14073a270 {
struct S {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t field_0x20;
};

extern "C" {
void BSCRC32_GenerateCRC(int* out, uint64_t a2, int a3);
void BSTScatterTableKernel_GetAt(S* a1, uint64_t a2, int a3, uint64_t* a4, uint64_t a5);
}

void BSTScatterTableBase_GetAtImpl(S* self, uint64_t* a2, uint64_t a3)
{
    int local;
    BSCRC32_GenerateCRC(&local, *a2, 0);
    BSTScatterTableKernel_GetAt(self, self->field_0x20, local, a2, a3);
}
}   // namespace f4m_14073a270

// @f4 0x14073a2c0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiPointer<BSTempEffectWeaponBlood>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<   bstscattertable.h:236
namespace f4m_14073a2d0 {
// A slot in the probe array: the key marks the slot as occupied.
// src: reasoned name (hash-table probe array)
struct ProbeSlot {
    void* link;
    void* value;
    void* key;
};

// State kept next to the probe array: table length, how many free slots are
// left, and the index where the next probe starts.
// src: reasoned name (hash-table cursor)
struct ProbeCursor {
    uint32_t reserved;
    uint32_t length;
    uint32_t remaining;
    uint32_t index;
};

// Walks the probe array backwards until it finds a vacant slot, then returns
// that slot and consumes one from the remaining-free count.
ProbeSlot* BSTScatterTableKernel_GetNewEntry(ProbeCursor* cursor, ProbeSlot* slots) {
    ProbeSlot* found = nullptr;
    if (cursor->remaining != 0) {
        uint32_t mask = cursor->length - 1;
        while (found == nullptr) {
            cursor->index = (cursor->index - 1) & mask;
            ProbeSlot* slot = &slots[cursor->index];
            if (slot->key == nullptr)
                found = slot;
        }
        --cursor->remaining;
    }
    return found;
}
}   // namespace f4m_14073a2d0

// @f4 0x14073a340
// BSTScatterTableDefaultHashPolicy<NiAVObject *>::Hash   bstscattertable.h:1634
namespace f4m_14073a350 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_14073a350

// @f4 0x14073a3d0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiPointer<BSTempEffectWeaponBlood>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<   bstscattertable.h:148
namespace f4m_14073a3e0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14073a3e0

// @f4 0x14073a3e0
// BSTScatterTableDefaultKVStorage<NiAVObject *,NiPointer<BSTempEffectWeaponBlood> >::QKey   bstscattertable.h:1615
namespace f4m_14073a3f0 {
// Returns the object pointer it is given.
void* BSTScatterTableDefaultKVStorage_QKey(void* object) {
    return object;
}
}   // namespace f4m_14073a3f0

// @f4 0x14073a3f0
// BSTScatterTableEntry<NiAVObject *,NiPointer<BSTempEffectWeaponBlood>,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14073a400 {
// Returns its argument unchanged.
void* BSTScatterTableEntry_QKey(void* object)
{
    return object;
}
}   // namespace f4m_14073a400

// @f4 0x14073a400
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiPointer<BSTempEffectWeaponBlood>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<   bstscattertable.h:163
namespace f4m_14073a410 {
// src: reasoned name

extern unsigned char DAT_143743d18[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_143743d18;
}
}   // namespace f4m_14073a410

// @f4 0x14073a410
// BSTScatterTableDefaultKVStorage<NiAVObject *,NiPointer<BSTempEffectWeaponBlood> >::QValue   bstscattertable.h:1616
namespace f4m_14073a420 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14073a420

// @f4 0x14073a420
// BSTScatterTableEntry<NiAVObject *,NiPointer<BSTempEffectWeaponBlood>,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14073a430 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14073a430

// @f4 0x14073a430
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,NiPointer<BSTempEffectWeaponBlood>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:916
namespace f4m_14073a440 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_2(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash();
};

void BSTScatterTable::BSTScatterTableBase_Rehash() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14073a440

// @f4 0x14073a560
// BSTHashMapBase<BSTHashMapTraits<NiAVObject *,NiPointer<BSTempEffectWeaponBlood>,BSTDefaultScatterTable<NiAVObject *,NiPointer<BSTempEffectWeaponBlood> > > >::Remove   bsthashmap.h:238
namespace f4m_14073a570 {
struct Entry;
struct Table
{
    uint32_t allocationCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t scanHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};
struct Registry
{
    void* dispatch;
    Table table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(Table* table, Entry* entries, uint32_t hash, const uint64_t* key, bool* removedValue);

bool BSTHashMapBase_Remove(Registry* registry, const uint64_t* key)
{
    uint32_t hash;
    Table* table = &registry->table;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    bool removedValue;
    return BSTScatterTableKernel_ConditionalRemoveAt(table, table->entries, hash, key, &removedValue);
}
}   // namespace f4m_14073a570

// @f4 0x14073a5b0
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiPointer<BSTempEffectWeaponBlood>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<   bstscattertable.h:691
namespace f4m_14073a5c0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_14073a5c0

// @f4 0x14073a5d0
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,NiPointer<BSTempEffectWeaponBlood>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:1159
namespace f4m_14073a5e0 {
struct HashMap_14073a5e0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashMap_14073a5e0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl(HashMap_14073a5e0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14073a5e0

// @f4 0x14073a630
// BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *,NiPointer<BSTempEffectWeaponBlood>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<   bstscattertable.h:370
namespace f4m_14073a640 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_2(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_2(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_14073a640

// @f4 0x14073a780
// BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *,NiPointer<BSTempEffectWeaponBlood>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiAVObject *>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:1077
namespace f4m_14073a790 {
struct HashMap_14073a790
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14073a790* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_14073a790* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_14073a790* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_14073a790

// @f4 0x142a642b0
// `dynamic initializer for 'BSTempEffectWeaponBlood::EffectMap''   bstempeffectweaponblood.cpp:30
namespace f4m_142a642c0 {
void destroy_EffectMap();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_EffectMap()
{
    atexit_f(destroy_EffectMap);
}
}   // namespace f4m_142a642c0

// @f4 0x142bbd5d0
// `dynamic atexit destructor for 'BSTempEffectWeaponBlood::EffectMap''
namespace f4m_142bbd5e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143743c90;
void BSTScatterTableBase_dtor(void *object);

void destroy_EffectMap() { BSTScatterTableBase_dtor(&DAT_143743c90); }
}   // namespace f4m_142bbd5e0
