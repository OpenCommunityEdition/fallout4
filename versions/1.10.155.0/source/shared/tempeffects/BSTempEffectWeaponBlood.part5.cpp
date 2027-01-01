#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <string.h>
#include "BSTArray.h"
#include <new>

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
