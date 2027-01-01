#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <string.h>
#include <type_traits>
#include <new>

// @f4 0x141001350
// CombatBlackboardMemberBase::CombatBlackboardMemberBase   combatblackboard.cpp:20
namespace f4m_141001360 {
uint64_t BSFixedString_ctor(uint64_t);

extern unsigned char DAT_142d5a0a8[];

uint64_t CombatBlackboardMemberBase_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = reinterpret_cast<uintptr_t>(DAT_142d5a0a8);
    BSFixedString_ctor((arg1 + 8));
    return arg1;
}
}   // namespace f4m_141001360

// @f4 0x141001380
// CombatBlackboardMemberBase::~CombatBlackboardMemberBase   combatblackboard.cpp:25
namespace f4m_141001390 {
uint64_t BSFixedString_dtor(uint64_t, uint64_t, uint64_t, uint64_t);

extern unsigned char DAT_142d5a0a8[];

uint64_t CombatBlackboardMemberBase_dtor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = reinterpret_cast<uintptr_t>(DAT_142d5a0a8);
    return BSFixedString_dtor((arg1 + 8), arg2, arg3, arg4);
}
}   // namespace f4m_141001390

// @f4 0x141001420
// CombatBlackboard::CombatBlackboard   combatblackboard.cpp:45
namespace f4m_141001430 {
// The vtable.  src: reasoned name
extern "C" char DAT_1437b5038[];

// Initializes the spin lock and returns it.  src: reasoned name
extern "C" volatile BSSpinLock* BSReadWriteLock_ctor(BSSpinLock* a1);

// The object.  src: reasoned name
#pragma pack(push, 4)
struct Self
{
    char pad000[0x0c];
    void* m_qC;           // 0x0c
    int m_i14;            // 0x14
    void* m_pVtable18;    // 0x18
    char pad020[8];
    void* m_q28;          // 0x28
    void* m_q30;          // 0x30
    void* m_q38;          // 0x38
    BSSpinLock m_lock40;  // 0x40
    int m_i48;            // 0x48
};
#pragma pack(pop)

// Constructs the object.
// src: reasoned name
Self* CombatBlackboard_ctor(Self* self)
{
    self->m_pVtable18 = DAT_1437b5038;
    self->m_qC = NULL;
    self->m_i14 = 0;
    self->m_q28 = NULL;
    self->m_q30 = NULL;
    self->m_q38 = NULL;
    *BSReadWriteLock_ctor(&self->m_lock40);
    self->m_i48 = 0;
    return self;
}
}   // namespace f4m_141001430

// @f4 0x1410015b0
// CombatBlackboard::Merge   combatblackboard.cpp:71
namespace f4m_1410015c0 {
struct Entry_1410015c0 {
    uint64_t key;
    uint32_t val;
    uint32_t padVal;
    Entry_1410015c0* next;
};

struct Iter_1410015c0 {
    Entry_1410015c0* cur;
    Entry_1410015c0* end;

    Iter_1410015c0(Entry_1410015c0* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table_1410015c0 {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry_1410015c0* entries;

    Iter_1410015c0 Begin() const {
        return Iter_1410015c0(entries, cap);
    }

    Entry_1410015c0* End() const {
        return entries ? entries + cap : 0;
    }
};

struct Wrap_1410015c0 {
    uint64_t pad00;
    Table_1410015c0 table;
};
struct Ctx_1410015c0 {
    void* a;
    Wrap_1410015c0* wrap;
};
extern "C" uint32_t __fastcall lambda_de2af572_op_call(Ctx_1410015c0* ctx, uint64_t key, uint32_t val);

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x1410015c0
void Traverse_1410015c0(void* arg0, Wrap_1410015c0* wrap) {
    Ctx_1410015c0 ctx;
    ctx.a = arg0;
    ctx.wrap = wrap;
    Iter_1410015c0 it = wrap->table.Begin();
    Entry_1410015c0* end = wrap->table.End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_de2af572_op_call(&ctx, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_1410015c0

// @f4 0x141001660
// CombatBlackboard::SaveGame   combatblackboard.cpp:123
namespace f4m_141001670 {
struct BGSSaveGameBuffer
{
    void* vtable;                 // +0
    char* pBuffer;                // +8
    unsigned int iBufferSize;     // +0x10
    unsigned int iBufferPosition; // +0x14
};

void BGSSaveGameBuffer_SaveString(BGSSaveGameBuffer* buffer, const char* str, unsigned int arg);
unsigned int BGSSaveGameBuffer_StartVariableSizedValue(BGSSaveGameBuffer* buffer);
void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer* buffer, unsigned int value);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(BGSSaveGameBuffer* buffer, unsigned int value, unsigned int started);
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, unsigned int newSize);

const char* BSFixedString_QString(const BSFixedString* name);

struct CombatBlackboardMemberBase
{
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void SaveObject(BGSSaveGameBuffer* buffer, void* data) const {}
    BSFixedString name; // +8
};

struct MapEntry
{
    const CombatBlackboardMemberBase* key; // +0
    unsigned int value;                    // +8
    unsigned char reserved[4];             // +0xc
    MapEntry* pNext;                       // +0x10
};

static inline bool IsEmpty(const MapEntry* cur, const MapEntry* end)
{
    return cur < end && cur->pNext == nullptr;
}

struct CombatBlackboard
{
    unsigned char reserved0[0xc]; // +0
    unsigned int uiSize;          // +0xc
    unsigned int uiFree;          // +0x10
    unsigned char reserved1[0x14]; // +0x14
    MapEntry* pTable;             // +0x28
    unsigned char* pStackBuffer;  // +0x30
    unsigned char reserved2[0x10]; // +0x38
    unsigned int uiFlags;          // +0x48

    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const; // src: PC_PDB_2019 0x141001670
};

void CombatBlackboard::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, uiSize - uiFree);

    MapEntry* end = nullptr;
    MapEntry* pTable = this->pTable;
    MapEntry* cur = nullptr;
    MapEntry* tableEnd = nullptr;
    if (pTable != nullptr)
    {
        cur = pTable;
        tableEnd = &pTable[this->uiSize];
        while (cur < tableEnd ? cur->pNext == end : false)
            ++cur;
    }
    if (this->pTable != nullptr)
    {
        end = &pTable[this->uiSize];
    }
    while (cur != end)
    {
        if ((cur->value & 0xF0000000u) == 0)
        {
            const char* name = BSFixedString_QString(&cur->key->name);
            BGSSaveGameBuffer_SaveString(apSaveGameBuffer, name, 0);
            unsigned int started = BGSSaveGameBuffer_StartVariableSizedValue(apSaveGameBuffer);
            unsigned int pos = apSaveGameBuffer->iBufferPosition;
            cur->key->SaveObject(apSaveGameBuffer, &pStackBuffer[cur->value]);
            BGSSaveGameBuffer_SaveVariableSizedValue_2(apSaveGameBuffer, apSaveGameBuffer->iBufferPosition - pos, started);
        }
        else
        {
            BGSSaveGameBuffer_SaveString(apSaveGameBuffer, nullptr, 0);
            BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, 0);
        }
        do
            ++cur;
        while (cur < tableEnd && cur->pNext == nullptr);
    }

    unsigned int flags = uiFlags;
    unsigned int newPos = apSaveGameBuffer->iBufferPosition + 4;
    if (newPos > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newPos);
    *(unsigned int*)(&apSaveGameBuffer->pBuffer[apSaveGameBuffer->iBufferPosition]) = flags;
    apSaveGameBuffer->iBufferPosition = newPos;
}
}   // namespace f4m_141001670

// @f4 0x141001ad0
// CombatBlackboardManager::GetMember   combatblackboard.cpp:175
namespace f4m_141001ae0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_141001ae0 { uint64_t key; void* value; Entry_141001ae0* next; };

struct Table_141001ae0 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_141001ae0* sentinel;
    uint8_t pad18[0x8];
    Entry_141001ae0* entries;

    __forceinline Entry_141001ae0* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_141001ae0* result = 0;
        if (entries) {
            Entry_141001ae0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_141001ae0 {
    uint8_t pad0[0x8];
    Table_141001ae0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_141001ae0(Owner_141001ae0* table, const uint64_t& key)
{
    void* value = 0;
    Entry_141001ae0* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_141001ae0

// @f4 0x141001b60
// CombatBlackboardManager::AddMember   combatblackboard.cpp:184
namespace f4m_141001b70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    uint64_t m8;
};

struct Object2
{
    uint8_t pad0[0x8];
    uint64_t m8;
};

struct Object3
{
    uint64_t m0;
};

struct Object4
{
    uint8_t pad0[0x20];
    void* m20;
};

unsigned char BSTScatterTableKernel_SetAt(Object4*, void*, int, Object3*, void*, void*);
void BSTScatterTableBase_Rehash(Object4*);
void BSCRC32_GenerateCRC(void*, uint64_t, int);

void CombatBlackboardManager_AddMember(Object2* apArg1, Object* apArg2)
{
    int tmp;
    char tmp2;
    Object3* sub = (Object3*)&apArg2->m8;
    Object4* sub2 = (Object4*)&apArg1->m8;
    BSCRC32_GenerateCRC(&tmp, sub->m0, 0);
    int value3 = tmp;
    if ((BSTScatterTableKernel_SetAt(sub2, sub2->m20, tmp, sub, &apArg2, &tmp2)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash(sub2);
        } while (0 == (BSTScatterTableKernel_SetAt(sub2, sub2->m20, value3, sub, &apArg2, &tmp2)));
    }
}
}   // namespace f4m_141001b70

// @f4 0x141001c00
// CombatBlackboardManager::GetFlag   combatblackboard.cpp:193
namespace f4m_141001c10 {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_141001c10 { uint32_t key; void* value; Entry_141001c10* next; };

struct Table_141001c10 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_141001c10* sentinel;
    uint8_t pad18[0x8];
    Entry_141001c10* entries;

    __forceinline Entry_141001c10* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        Entry_141001c10* result = 0;
        if (entries) {
            Entry_141001c10* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_141001c10 {
    uint8_t pad0[0x38];
    Table_141001c10 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_141001c10(Owner_141001c10* table, uint32_t key)
{
    void* value = 0;
    Entry_141001c10* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_141001c10

// @f4 0x141001c80
// CombatBlackboardManager::AddFlag   combatblackboard.cpp:202
namespace f4m_141001c90 {
// src: PDB 1.10.155
class CombatBlackboardFlag
{
public:
    char Name[8];
    unsigned int uiFlag;
};

class FlagScatterTable
{
public:
    char pad[0x20];
    void* pTable;
};

class CombatBlackboardManager  // src: PDB 1.10.155
{
public:
    char pad[0x38];
    FlagScatterTable FlagMap;

    void AddFlag(const CombatBlackboardFlag* apFlag);
};

class NoOpPreviousValueFunctor
{
};

void __cdecl BSCRC32_GenerateCRC_2(int* crcOut, int key, int zero);
bool __cdecl BSTScatterTableKernel_SetAt_2(FlagScatterTable* table, void* buckets, unsigned int hash, unsigned int* key, const CombatBlackboardFlag** value, NoOpPreviousValueFunctor* previous);
void __cdecl BSTScatterTableBase_Rehash_2(FlagScatterTable* table);

void CombatBlackboardManager::AddFlag(const CombatBlackboardFlag* apFlag)  // src: PC_PDB_2019 0x141001c90
{
    FlagScatterTable* table = &FlagMap;
    unsigned int aKey = apFlag->uiFlag;
    int aiCRC;
    BSCRC32_GenerateCRC_2(&aiCRC, aKey, 0);
    unsigned int hash = aiCRC;
    NoOpPreviousValueFunctor previous;
    while (!BSTScatterTableKernel_SetAt_2(table, table->pTable, hash, &aKey, &apFlag, &previous))
    {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_141001c90

// @f4 0x141001d40
// <lambda_de2af57245d2cf9302920a367d85bd9e>::operator()   combatblackboard.cpp:73
namespace f4m_141001d50 {
// lambda_de2af572_op_call: copies one blackboard member's value from a source blackboard into this one, giving the member a
// slot in the destination's buffer first if it has none.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

// One value kept on a combat blackboard; it knows its size and how to copy itself.
class CombatBlackboardMemberBase
{
public:
    virtual ~CombatBlackboardMemberBase();
    virtual unsigned int GetSize() const;                                       // 08
    virtual void CopyConstruct(void* apDest, const void* apSource) const;       // 10
    virtual void V18();
    virtual void V20();
    virtual void Copy(void* apDest, const void* apSource) const;                // 28
};

class CombatBehaviorStack
{
public:
    void CheckBuffer(unsigned int auiSize);

    // Reserves room for a value at the end of the buffer and returns its offset.
    unsigned int Allocate(unsigned int auiSize)
    {
        const unsigned int uiNewSize = ((auiSize + 3) & ~3u) + uiSize;
        CheckBuffer(uiNewSize);
        const unsigned int uiOffset = uiSize;
        uiSize = uiNewSize;
        return uiOffset;
    }

    char* pBuffer;              // 00
    unsigned int uiCapacity;    // 08
    unsigned int uiSize;        // 0c
};

class CombatBlackboard
{
public:
    BSTHashMap<const CombatBlackboardMemberBase*, unsigned int> MemberOffsets;   // 00
    CombatBehaviorStack Buffer;                                                 // 30
};

// Copies the members of one blackboard into another.
struct CopyBlackboardMemberFunctor
{
    BSContainer::ForEachResult lambda_de2af572_op_call(const CombatBlackboardMemberBase* apMember, unsigned int auiSourceOffset);

    CombatBlackboard* pDest;    // 00
    CombatBlackboard* pSource;  // 08
};

BSContainer::ForEachResult CopyBlackboardMemberFunctor::lambda_de2af572_op_call(const CombatBlackboardMemberBase* apMember, unsigned int auiSourceOffset)
{
    unsigned int uiOffset;
    if (pDest->MemberOffsets.GetValue(apMember, uiOffset))
    {
        apMember->Copy(pDest->Buffer.pBuffer + uiOffset, pSource->Buffer.pBuffer + auiSourceOffset);
    }
    else
    {
        uiOffset = pDest->Buffer.Allocate(apMember->GetSize());
        apMember->CopyConstruct(pDest->Buffer.pBuffer + uiOffset, pSource->Buffer.pBuffer + auiSourceOffset);
        pDest->MemberOffsets.SetAt(apMember, uiOffset);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_141001d50

// @f4 0x141001f00
// <lambda_32632f4dce88e84a16f59050515ed382>::operator()   combatblackboard.cpp:137
namespace f4m_141001f10 {
struct FixedString
{
    const char* text;
};

struct SaveBuffer
{
    void* context;
    char* bytes;
    uint32_t capacity;
    uint32_t position;
};

struct StateArena
{
    std::aligned_storage<0x30, 8>::type arenaState;
    const char* data;
};

struct StateOffset
{
    uint32_t value;
};

struct Procedure;
struct ProcedureDispatch
{
    void (*operations[6])();
    void (*saveState)(Procedure* procedure, SaveBuffer* buffer, const void* state);
};

struct Procedure
{
    const ProcedureDispatch* dispatch;
    FixedString name;
};

struct ProcedureSaveContext
{
    const StateArena* arena;
    SaveBuffer* const* writer;
};

const char* BSFixedString_QString(const FixedString* value);
void BGSSaveGameBuffer_SaveString(SaveBuffer* writer, const char* text, bool force);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(SaveBuffer* writer);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(SaveBuffer* writer, uint32_t length, uint32_t sizePosition);
void BGSSaveGameBuffer_SaveVariableSizedValue(SaveBuffer* writer, uint32_t value);

int lambda_32632f4d_op_call(ProcedureSaveContext* context, Procedure* const& procedure, const StateOffset& offset)
{
    const uint32_t offsetFlags = 0xf0000000;
    if (!(offset.value & offsetFlags))
    {
        BGSSaveGameBuffer_SaveString(*context->writer, BSFixedString_QString(&procedure->name), false);
        const uint32_t sizePosition = BGSSaveGameBuffer_StartVariableSizedValue(*context->writer);
        SaveBuffer* writer = *context->writer;
        const uint32_t previousPosition = writer->position;
        procedure->dispatch->saveState(procedure, writer, context->arena->data + offset.value);
        writer = *context->writer;
        BGSSaveGameBuffer_SaveVariableSizedValue_2(writer, writer->position - previousPosition, sizePosition);
    }
    else
    {
        BGSSaveGameBuffer_SaveString(*context->writer, 0, false);
        BGSSaveGameBuffer_SaveVariableSizedValue(*context->writer, 0);
    }
    return 1;
}
}   // namespace f4m_141001f10

// @f4 0x141001ff0
// BSTScatterTableBase<BSTScatterTableTraits<CombatBlackboardMemberBase const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>,BSTScatte   bstscattertable.h:1505
namespace f4m_141002000 {
int lambda_32632f4d_op_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = lambda_32632f4d_op_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_141002000

// @f4 0x141002090
// BSTScatterTableBase<BSTScatterTableTraits<CombatBlackboardMemberBase const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>,BSTScatte   bstscattertable.h:1505
namespace f4m_1410020a0 {
extern "C" uint32_t lambda_de2af572_op_call(void* visitor, uint64_t key, uint32_t val);

struct _1410020a0_Entry {
    uint64_t key;
    uint32_t val;
    uint32_t padVal;
    _1410020a0_Entry* next;
};

struct _1410020a0_Iter {
    _1410020a0_Entry* cur;
    _1410020a0_Entry* end;

    _1410020a0_Iter(_1410020a0_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _1410020a0_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _1410020a0_Entry* entries;

    _1410020a0_Iter Begin() const {
        return _1410020a0_Iter(entries, cap);
    }

    _1410020a0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied key/value hash-table entries until visitor returns 0.
// src: reasoned name
void _1410020a0_TraverseEntries(_1410020a0_Table* table, void* visitor) {
    _1410020a0_Iter it = table->Begin();
    _1410020a0_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_de2af572_op_call(visitor, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_1410020a0

// @f4 0x141002130
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,CombatBlackboardFlag const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:342
namespace f4m_141002140 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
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
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_141002140

// @f4 0x1410021a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,CombatBlackboardMemberBase const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocato   bstscattertable.h:342
namespace f4m_1410021b0 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool BSTScatterTableKernel_GetAt_2(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_1410021b0

// @f4 0x141002210
// BSTScatterTableBase<BSTScatterTableTraits<CombatBlackboardMemberBase const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>,BSTScatte   bstscattertable.h:962
namespace f4m_141002220 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_141002220

// @f4 0x1410022d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,CombatBlackboardFlag const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:438
namespace f4m_1410022e0 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1410022e0

// @f4 0x141002440
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,CombatBlackboardMemberBase const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocato   bstscattertable.h:438
namespace f4m_141002450 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_141002450
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_141002450* m_next;     // 10

	ScatterEntry_141002450(const BSFixedString& a_key, void* const& a_value, ScatterEntry_141002450* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry(ScatterEntry_141002450* a_entry, ScatterEntry_141002450* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_141002450
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_141002450* m_eolPtr;   // 10

	ScatterEntry_141002450* BSTScatterTableKernel_GetNewEntry_2(ScatterEntry_141002450* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_141002450* Find(ScatterEntry_141002450* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_141002450* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt(ScatterEntry_141002450* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_141002450::BSTScatterTableKernel_SetAt(ScatterEntry_141002450* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_141002450* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_141002450(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_141002450* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_141002450* freeEntry = BSTScatterTableKernel_GetNewEntry_2(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_141002450* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_141002450* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_141002450), entry, sizeof(ScatterEntry_141002450));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_141002450

// @f4 0x1410025b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,CombatBlackboardFlag const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1058
namespace f4m_1410025c0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_2(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_2(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_2(object);
}
}   // namespace f4m_1410025c0

// @f4 0x141002640
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,CombatBlackboardMemberBase const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<   bstscattertable.h:1058
namespace f4m_141002650 {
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
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_141002650

// @f4 0x141002790
// BSTScatterTableDefaultKVStorage<BSFixedString,CombatBlackboardMemberBase const *>::BSTScatterTableDefaultKVStorage<BSFixedString,CombatBlackboardMemberBase const *>   bstscattertable.h:1611
namespace f4m_1410027a0 {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_2(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1410027a0

// @f4 0x1410027e0
// BSTScatterTableEntry<BSFixedString,CombatBlackboardMemberBase const *,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,CombatBlackboardMemberBase const *,BSTScatterTableDefaultKVSt   bstscattertable.h:70
namespace f4m_1410027f0 {
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_2(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1410027f0

// @f4 0x1410028e0
// BSTScatterTableBase<BSTScatterTableTraits<CombatBlackboardMemberBase const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>,BSTScatte   bstscattertable.h:1024
namespace f4m_1410028f0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1410028f0

// @f4 0x1410029e0
// CombatBehaviorStack::~CombatBehaviorStack   combatbehaviorstack.inl:19
namespace f4m_1410029f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void CombatBehaviorStack_dtor(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1410029f0

// @f4 0x141002a90
// BSTScatterTableEntry<CombatBlackboardMemberBase const *,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_141002aa0 {
struct Object
{
    void *field00;
    void *field08;
    void *value;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void *allocator, int *state);
void MemoryManager_Deallocate(void *allocator, void *memory, unsigned int flags);

Object *BSTScatterTableEntry_scalar_deleting_destructor(Object *object, unsigned char flags)
{
    object->value = 0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141002aa0

// @f4 0x141002ae0
// CombatBlackboardMemberBase::`scalar deleting destructor'
namespace f4m_141002af0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d5a0a8[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* CombatBlackboardMemberBase_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_142d5a0a8;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 8);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141002af0

// @f4 0x141002b50
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,CombatBlackboardFlag const *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141002b60 {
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
}   // namespace f4m_141002b60

// @f4 0x141002ba0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,CombatBlackboardMemberBase const *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_141002bb0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141002bb0

// @f4 0x141002cb0
// CombatBehaviorStack::Clear   combatbehaviorstack.inl:179
namespace f4m_141002cc0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141002cc0 {
    void* head;
    void* unk08;
};

extern "C" void CombatBehaviorStack_Clear(Cls_141002cc0* self)
{
    void* node = self->head;
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, node, false);
    self->head = nullptr;
    self->unk08 = nullptr;
}
}   // namespace f4m_141002cc0

// @f4 0x141002d30
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,CombatBlackboardMemberBase const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocato   bstscattertable.h:209
namespace f4m_141002d40 {
// src: PDB 1.10.155
struct CombatBlackboardMemberBase;

// src: PDB 1.10.155 -- Bethesda ref-counted string, a single data pointer.
struct BSFixedString {
    const void* data;
};

// src: PDB 1.10.155 -- BSFixedString::BSFixedString(BSFixedString* dst, const BSFixedString* src)
extern void BSFixedString_ctor_2(BSFixedString* dst, const BSFixedString* src);

// src: PDB 1.10.155 -- BSTScatterTableEntry<BSFixedString, const CombatBlackboardMemberBase*>
struct BSTScatterTableEntry {
    BSFixedString Key;                        // 0x00
    const CombatBlackboardMemberBase* Value;  // 0x08
    BSTScatterTableEntry* pNext;              // 0x10
};

// src: PDB 1.10.155 -- BSTScatterTableKernel<...>::ConstructEntry
void BSTScatterTableKernel_ConstructEntry(BSTScatterTableEntry* apEntry,
                   BSTScatterTableEntry* apNext,
                   const BSFixedString* aKey,
                   const CombatBlackboardMemberBase** aValue)
{
    if (apEntry)
    {
        BSFixedString_ctor_2(&apEntry->Key, aKey);
        const CombatBlackboardMemberBase* value = *aValue;
        apEntry->pNext = apNext;
        apEntry->Value = value;
    }
}
}   // namespace f4m_141002d40

// @f4 0x141002e60
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,CombatBlackboardFlag const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:301
namespace f4m_141002e70 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_3(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_3(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_141002e70

// @f4 0x141002ec0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,CombatBlackboardMemberBase const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocato   bstscattertable.h:301
namespace f4m_141002ed0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_4(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_141002ed0

// @f4 0x141002f20
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,CombatBlackboardFlag const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1133
namespace f4m_141002f30 {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_141002f30
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_141002f30* next;
};

struct HashMap_141002f30
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_141002f30* sentinel;
    uint64_t unk18;
    HashMapEntry_141002f30* entries;
};

bool BSTScatterTableBase_GetAtImpl(const HashMap_141002f30* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, a_key, 0);

    const HashMapEntry_141002f30* found = 0;
    if (a_map->entries) {
        const HashMapEntry_141002f30* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_141002f30

// @f4 0x141002fd0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,CombatBlackboardMemberBase const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<   bstscattertable.h:1133
namespace f4m_141002fe0 {
void BSCRC32_GenerateCRC(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_2(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_141002fe0

// @f4 0x141003070
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,CombatBlackboardFlag const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:236
namespace f4m_141003080 {
// BSTScatterTableEntry<uint, CombatBlackboardFlag*>: one slot of the hash table.
struct UintCombatBlackboardFlagEntry {
    uint32_t key;
    void* value;
    UintCombatBlackboardFlagEntry* next;
};

// BSTScatterTableKernel for keys uint and values CombatBlackboardFlag*: the counts of a hash table.
struct UintCombatBlackboardFlagEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintCombatBlackboardFlagEntry* GetNewEntry(UintCombatBlackboardFlagEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintCombatBlackboardFlagEntry* UintCombatBlackboardFlagEntryKernel::GetNewEntry(UintCombatBlackboardFlagEntry* entries)
{
    UintCombatBlackboardFlagEntry* entry = nullptr;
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
}   // namespace f4m_141003080

// @f4 0x1410030d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,CombatBlackboardMemberBase const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocato   bstscattertable.h:236
namespace f4m_1410030e0 {
// BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase*>: one slot of the hash table.
struct BSFixedStringCombatBlackboardMemberBaseEntry {
    void* key;
    void* value;
    BSFixedStringCombatBlackboardMemberBaseEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values CombatBlackboardMemberBase*: the counts of a hash table.
struct BSFixedStringCombatBlackboardMemberBaseEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringCombatBlackboardMemberBaseEntry* GetNewEntry(BSFixedStringCombatBlackboardMemberBaseEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringCombatBlackboardMemberBaseEntry* BSFixedStringCombatBlackboardMemberBaseEntryKernel::GetNewEntry(BSFixedStringCombatBlackboardMemberBaseEntry* entries)
{
    BSFixedStringCombatBlackboardMemberBaseEntry* entry = nullptr;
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
}   // namespace f4m_1410030e0

// @f4 0x141003230
// BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>,BSTScat   bstscattertable.h:148
namespace f4m_141003240 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_141003240

// @f4 0x141003240
// BSTHashMapBase<BSTHashMapTraits<CombatBlackboardMemberBase const *,unsigned int,BSTDefaultScatterTable<CombatBlackboardMemberBase const *,unsigned int> > >::QSize   bsthashmap.h:309
namespace f4m_141003250 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141003250

// @f4 0x141003250
// BSTScatterTableBase<BSTScatterTableTraits<CombatBlackboardMemberBase const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>,BSTScatte   bstscattertable.h:1243
namespace f4m_141003260 {
struct Record_141003260
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl(const Record_141003260* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_141003260

// @f4 0x141003260
// BSTScatterTableKernel<BSTScatterTableTraits<CombatBlackboardMemberBase const *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<CombatBlackboardMemberBase const *>,BSTScat   bstscattertable.h:163
namespace f4m_141003270 {
extern char DAT_1437b5038;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_1437b5038;
}
}   // namespace f4m_141003270

// @f4 0x141003270
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,CombatBlackboardFlag const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:916
namespace f4m_141003280 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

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

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_3(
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

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_2();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_2() {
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
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_3(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_141003280

// @f4 0x141003380
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,CombatBlackboardMemberBase const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<   bstscattertable.h:916
namespace f4m_141003390 {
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
extern "C" void BSTScatterTableKernel_SetAt_4(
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
                BSTScatterTableKernel_SetAt_4(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_141003390

// @f4 0x1410034b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,CombatBlackboardFlag const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:370
namespace f4m_1410034c0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1410034c0

// @f4 0x141003600
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,CombatBlackboardMemberBase const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocato   bstscattertable.h:370
namespace f4m_141003610 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_141003610

// @f4 0x141003750
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,CombatBlackboardFlag const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1077
namespace f4m_141003760 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141003760
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_141003760* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_2(HashMap_141003760* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_3(HashMap_141003760* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_2(map);
    }
}
}   // namespace f4m_141003760

// @f4 0x1410037e0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,CombatBlackboardMemberBase const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<   bstscattertable.h:1077
namespace f4m_1410037f0 {
struct HashMap_1410037f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1410037f0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1410037f0* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_1410037f0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1410037f0
