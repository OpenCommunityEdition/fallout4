#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x1412d4b30
// GameScript::FragmentSystem::SetQuestFragment   bgsgamescriptfragmentsystem.cpp:25
namespace f4m_1412d4b40 {
extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static __forceinline void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        T* object = other.pPtr;
        if (object)
            Manager::Acquire(object);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            Manager::Release(pPtr);
    }
    BSTSmartPointer(T* object) : pPtr(object)
    {
        if (pPtr)
            Manager::Acquire(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    BSTSmartPointer& operator=(T* object)
    {
        T* previous = pPtr;
        if (previous != object) {
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* pData;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern char DAT_14380b258[];

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        new (&entry.first) K(key);
        new (&entry.second) V(value);
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    BSTScatterTableHeapAllocator() {}

    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    BSTScatterTableKernel(Entry* marker) : size(0), freeCount(0), lastFree(0), sentinel(marker) {}

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1412da370
// @f4-second-body 0x1412daa00
// @f4-second-body 0x1412da850
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase() : BSTScatterTableKernel<Traits>(reinterpret_cast<typename Kernel::Entry*>(DAT_14380b258)) { this->entries = 0; }
    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        unsigned int hash = crc;
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

public:
    template <class F>
    void Destroy(F& destroy) { KillTable(destroy, true); }
private:
    template <class F>
    void KillTable(F& destroy, bool release);
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace GameScript {
class FragmentSystem {
public:
    class Fragment;
    class QuestStageFragments;
    class QuestFragments;

    void SetQuestFragment(unsigned int auiQuestFormID, unsigned int auiStageID, unsigned int auiItemID, const BSFixedString& asObjectName, const BSFixedString& asFunctionName);

private:
    void GetOrCreateQuestFragments(unsigned int auiQuestFormID, BSTSmartPointer<QuestFragments>& aspFragments);

    BSTHashMap<unsigned int, BSTSmartPointer<QuestFragments>, BSTDefaultScatterTable> kQuestFragments;
    BSSpinLock kQuestFragmentSpinLock;
};
}

void BSTScatterTableKernel_NoOpFunctor(const unsigned int& key, const BSTSmartPointer<GameScript::FragmentSystem::Fragment>& value);
void BSTScatterTableKernel_NoOpFunctor_2(const unsigned int& key, const BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments>& value);

class GameScript::FragmentSystem::Fragment : public BSIntrusiveRefCounted {
public:
    Fragment(const BSFixedString& asObjectName, const BSFixedString& asFunctionName) : sObjectName(asObjectName), sFunctionName(asFunctionName) {}

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSFixedString sObjectName;
    BSFixedString sFunctionName;
};

class GameScript::FragmentSystem::QuestStageFragments : public BSIntrusiveRefCounted {
public:
    QuestStageFragments() {}
    ~QuestStageFragments() { kFragments.table.Destroy(BSTScatterTableKernel_NoOpFunctor); }

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSTHashMap<unsigned int, BSTSmartPointer<Fragment>, BSTDefaultScatterTable> kFragments;
};

class GameScript::FragmentSystem::QuestFragments : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    ~QuestFragments() { kStageFragments.table.Destroy(BSTScatterTableKernel_NoOpFunctor_2); }

    BSTHashMap<unsigned int, BSTSmartPointer<QuestStageFragments>, BSTDefaultScatterTable> kStageFragments;
};

// @f4-second-body 0x1412d8830
inline void GameScript::FragmentSystem::GetOrCreateQuestFragments(unsigned int auiQuestFormID, BSTSmartPointer<QuestFragments>& aspFragments)
{
    if (!kQuestFragments.GetAt(auiQuestFormID, aspFragments) || !aspFragments) {
        AutoMemContext context(0x16);
        aspFragments = new QuestFragments;
        kQuestFragments.SetAt(auiQuestFormID, aspFragments);
    }
}

// src: PC_PDB_2019 0x1412d4b40
void GameScript::FragmentSystem::SetQuestFragment(unsigned int auiQuestFormID, unsigned int auiStageID, unsigned int auiItemID, const BSFixedString& asObjectName, const BSFixedString& asFunctionName)
{
    AutoMemContext context(0x16);
    BSAutoLock<BSSpinLock> lock(kQuestFragmentSpinLock);
    BSTSmartPointer<QuestFragments> kquest;
    GetOrCreateQuestFragments(auiQuestFormID, kquest);
    BSTSmartPointer<QuestStageFragments> kstage;
    if (!kquest->kStageFragments.GetAt(auiStageID, kstage) || !kstage) {
        kstage = new QuestStageFragments;
        kquest->kStageFragments.SetAt(auiStageID, kstage);
    }
    BSTSmartPointer<Fragment> kfragment(new Fragment(asObjectName, asFunctionName));
    kstage->kFragments.SetAt(auiItemID, kfragment);
}
}   // namespace f4m_1412d4b40

// @f4 0x1412d5270
// GameScript::FragmentSystem::SetTopicInfoBeginFragment   bgsgamescriptfragmentsystem.cpp:71
namespace f4m_1412d5280 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& a_other);
    ~BSFixedString();
    const char* data;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            delete ptr;
        }
    }
    const BSTSmartPointer& operator=(T* a_ptr);
    T* operator->() const { return ptr; }

    T* ptr;
};

extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope_1412d5280 {
    explicit MemoryContextScope_1412d5280(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope_1412d5280() { etMemContextS = saved; }
    uint32_t saved;
};

namespace GameScript {

class FragmentSystem {
public:
    class Fragment {
    public:
        Fragment(const BSFixedString& a_objectName, const BSFixedString& a_functionName)
            : refCount(0), objectName(a_objectName), functionName(a_functionName) {}
        static void* operator new(size_t a_size) throw() { return MemoryManager::Instance().Allocate(a_size, 0, false); }
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSFixedString objectName;                                               // +0x08
        BSFixedString functionName;                                             // +0x10
    };

    class BeginEndFragments {
    public:
        ~BeginEndFragments();
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> begin;      // +0x08
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> end;        // +0x10
    };

    void SetTopicInfoBeginFragment(uint32_t auiTopicInfoFormID, const BSFixedString& asObjectName,
                                   const BSFixedString& asFunctionName);

private:
    // Q14: noalias stands in for what the game's compiler saw (the body is in the same file: it fills the pointer and
    // keeps no address of it), so the pointer stays in a register across the later calls, as in the game.
    __declspec(noalias) void GetOrCreateTopicInfoFragments(uint32_t auiTopicInfoFormID,
                                       BSTSmartPointer<BeginEndFragments, BSTSmartPointerIntrusiveRefCount>& arFragments);

    uint8_t unk00[0x68];
    BSSpinLock dataLock;                                                        // +0x68
};

// src: PC_PDB_2019 0x1412d5280
// Sets the script fragment run when a topic info begins: under the system's lock, with the thread's memory context set
// to 0x16 meanwhile, the topic info's fragment pair is found or made and its begin fragment replaced.
void FragmentSystem::SetTopicInfoBeginFragment(uint32_t auiTopicInfoFormID, const BSFixedString& asObjectName,
                                               const BSFixedString& asFunctionName)
{
    MemoryContextScope_1412d5280 context(0x16);
    BSAutoLock<BSSpinLock> guard(dataLock);
    BSTSmartPointer<BeginEndFragments, BSTSmartPointerIntrusiveRefCount> fragments;
    GetOrCreateTopicInfoFragments(auiTopicInfoFormID, fragments);
    fragments->begin = new Fragment(asObjectName, asFunctionName);
}

}  // namespace GameScript
}   // namespace f4m_1412d5280

// @f4 0x1412d53e0
// GameScript::FragmentSystem::SetTopicInfoEndFragment   bgsgamescriptfragmentsystem.cpp:84
namespace f4m_1412d53f0 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& a_other);
    ~BSFixedString();
    const char* data;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            delete ptr;
        }
    }
    const BSTSmartPointer& operator=(T* a_ptr);
    T* operator->() const { return ptr; }

    T* ptr;
};

extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope_1412d53f0 {
    explicit MemoryContextScope_1412d53f0(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope_1412d53f0() { etMemContextS = saved; }
    uint32_t saved;
};

namespace GameScript {

class FragmentSystem {
public:
    class Fragment {
    public:
        Fragment(const BSFixedString& a_objectName, const BSFixedString& a_functionName)
            : refCount(0), objectName(a_objectName), functionName(a_functionName) {}
        static void* operator new(size_t a_size) throw() { return MemoryManager::Instance().Allocate(a_size, 0, false); }
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSFixedString objectName;                                               // +0x08
        BSFixedString functionName;                                             // +0x10
    };

    class BeginEndFragments {
    public:
        ~BeginEndFragments();
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> begin;      // +0x08
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> end;        // +0x10
    };

    void SetTopicInfoEndFragment(uint32_t auiTopicInfoFormID, const BSFixedString& asObjectName,
                                   const BSFixedString& asFunctionName);

private:
    // Q14: noalias stands in for what the game's compiler saw (the body is in the same file: it fills the pointer and
    // keeps no address of it), so the pointer stays in a register across the later calls, as in the game.
    __declspec(noalias) void GetOrCreateTopicInfoFragments(uint32_t auiTopicInfoFormID,
                                       BSTSmartPointer<BeginEndFragments, BSTSmartPointerIntrusiveRefCount>& arFragments);

    uint8_t unk00[0x68];
    BSSpinLock dataLock;                                                        // +0x68
};

// src: PC_PDB_2019 0x1412d53f0
// Sets the script fragment run when a topic info ends: under the system's lock, with the thread's memory context set
// to 0x16 meanwhile, the topic info's fragment set is found or made and its end fragment replaced.
void FragmentSystem::SetTopicInfoEndFragment(uint32_t auiTopicInfoFormID, const BSFixedString& asObjectName,
                                               const BSFixedString& asFunctionName)
{
    MemoryContextScope_1412d53f0 context(0x16);
    BSAutoLock<BSSpinLock> guard(dataLock);
    BSTSmartPointer<BeginEndFragments, BSTSmartPointerIntrusiveRefCount> fragments;
    GetOrCreateTopicInfoFragments(auiTopicInfoFormID, fragments);
    fragments->end = new Fragment(asObjectName, asFunctionName);
}

}  // namespace GameScript
}   // namespace f4m_1412d53f0

// @f4 0x1412d5550
// GameScript::FragmentSystem::GetTopicInfoBeginFragment   bgsgamescriptfragmentsystem.cpp:98
namespace f4m_1412d5560 {
namespace BSStringPool { struct Entry; }

class BSFixedString;
extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
void QEmptyString_2_destroy_empty();

class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);

    static const BSFixedString& QEmptyString()
    {
        if (!(DAT_1458d4178 & 1)) {
            DAT_1458d4178 |= 1;
            new (&DAT_1458d4170) BSFixedString("");
            atexit(QEmptyString_2_destroy_empty);
        }
        return DAT_1458d4170;
    }

    BSStringPool::Entry* pData;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned int, unsigned int); }

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            pPtr = object;
            if (object)
                RefManager::Acquire(object);
            if (previous)
                RefManager::Release(previous);
        }
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey) const
    {
        const entry_type* pFound = 0;
        if (apTable) {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, V& arValue) const
    {
        const entry_type* pEntry = GetAt(apTable, auiHashValue, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

protected:
    bool GetAtImpl(const key_type& arKey, value_type& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return this->GetAt(pTable, uiHash, arKey, arValue);
    }

    entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    typedef typename Traits::table_type table_type;

    bool GetAt(const typename table_type::key_type& arKey, typename table_type::value_type& arValue) const
    {
        return this->GetAtImpl(arKey, arValue);
    }
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

namespace GameScript
{
class FragmentSystem
{
public:
    bool GetTopicInfoBeginFragment(unsigned int auiTopicInfoFormID, BSFixedString& arsObjectName,
                                 BSFixedString& arsFunctionName) const;

    class QuestFragments;

    class Fragment : public BSIntrusiveRefCounted
    {
    public:
        const BSFixedString& QObjectName() const { return sObjectName; }
        const BSFixedString& QFunctionName() const { return sFunctionName; }
        BSFixedString sObjectName;
        BSFixedString sFunctionName;
    };

    class BeginEndFragments : public BSIntrusiveRefCounted
    {
    public:
        ~BeginEndFragments();

        static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

        BSTSmartPointer<Fragment> spFragment0;
        BSTSmartPointer<Fragment> spFragment1;
    };

private:
    BSTHashMap<unsigned int, BSTSmartPointer<QuestFragments>, BSTDefaultScatterTable> kQuestFragments;
    BSSpinLock kQuestFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments>, BSTDefaultScatterTable> kTopicInfoFragments;
    mutable BSSpinLock kTopicInfoFragmentSpinLock;
};
}

// src: PC_PDB_2019 0x1412d5560
bool GameScript::FragmentSystem::GetTopicInfoBeginFragment(unsigned int auiTopicInfoFormID, BSFixedString& arsObjectName,
                                             BSFixedString& arsFunctionName) const
{
    BSAutoLock<BSSpinLock> lock(kTopicInfoFragmentSpinLock);
    BSTSmartPointer<BeginEndFragments> fragments;
    bool found = kTopicInfoFragments.GetAt(auiTopicInfoFormID, fragments) && fragments && fragments->spFragment0;
    arsObjectName = found ? fragments->spFragment0->sObjectName : BSFixedString::QEmptyString();
    arsFunctionName = found ? fragments->spFragment0->sFunctionName : BSFixedString::QEmptyString();
    return found;
}
}   // namespace f4m_1412d5560

// @f4 0x1412d5720
// GameScript::FragmentSystem::GetTopicInfoEndFragment   bgsgamescriptfragmentsystem.cpp:115
namespace f4m_1412d5730 {
namespace BSStringPool { struct Entry; }

class BSFixedString;
extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
void QEmptyString_2_destroy_empty();

class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);

    static const BSFixedString& QEmptyString()
    {
        if (!(DAT_1458d4178 & 1)) {
            DAT_1458d4178 |= 1;
            new (&DAT_1458d4170) BSFixedString("");
            atexit(QEmptyString_2_destroy_empty);
        }
        return DAT_1458d4170;
    }

    BSStringPool::Entry* pData;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned int, unsigned int); }

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            pPtr = object;
            if (object)
                RefManager::Acquire(object);
            if (previous)
                RefManager::Release(previous);
        }
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey) const
    {
        const entry_type* pFound = 0;
        if (apTable) {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, V& arValue) const
    {
        const entry_type* pEntry = GetAt(apTable, auiHashValue, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

protected:
    bool GetAtImpl(const key_type& arKey, value_type& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return this->GetAt(pTable, uiHash, arKey, arValue);
    }

    entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    typedef typename Traits::table_type table_type;

    bool GetAt(const typename table_type::key_type& arKey, typename table_type::value_type& arValue) const
    {
        return this->GetAtImpl(arKey, arValue);
    }
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

namespace GameScript
{
class FragmentSystem
{
public:
    bool GetTopicInfoEndFragment(unsigned int auiTopicInfoFormID, BSFixedString& arsObjectName,
                                 BSFixedString& arsFunctionName) const;

    class QuestFragments;

    class Fragment : public BSIntrusiveRefCounted
    {
    public:
        const BSFixedString& QObjectName() const { return sObjectName; }
        const BSFixedString& QFunctionName() const { return sFunctionName; }
        BSFixedString sObjectName;
        BSFixedString sFunctionName;
    };

    class BeginEndFragments : public BSIntrusiveRefCounted
    {
    public:
        ~BeginEndFragments();
        static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
        bool HasEnd() const { return spEndFragment.pPtr != 0; }
        const BSFixedString& EndObjectName() const { return spEndFragment->sObjectName; }
        const BSFixedString& EndFunctionName() const { return spEndFragment->sFunctionName; }
        BSTSmartPointer<Fragment> spBeginFragment;
        BSTSmartPointer<Fragment> spEndFragment;
    };

private:
    BSTHashMap<unsigned int, BSTSmartPointer<QuestFragments>, BSTDefaultScatterTable> kQuestFragments;
    BSSpinLock kQuestFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments>, BSTDefaultScatterTable> kTopicInfoFragments;
    mutable BSSpinLock kTopicInfoFragmentSpinLock;
};
}

// src: PC_PDB_2019 0x1412d5730
bool GameScript::FragmentSystem::GetTopicInfoEndFragment(unsigned int auiTopicInfoFormID, BSFixedString& arsObjectName,
                                             BSFixedString& arsFunctionName) const
{
    BSAutoLock<BSSpinLock> lock(kTopicInfoFragmentSpinLock);
    BSTSmartPointer<BeginEndFragments> fragments;
    bool found = kTopicInfoFragments.GetAt(auiTopicInfoFormID, fragments) && fragments && fragments->spEndFragment;
    arsObjectName = found ? fragments->spEndFragment->sObjectName : BSFixedString::QEmptyString();
    arsFunctionName = found ? fragments->spEndFragment->sFunctionName : BSFixedString::QEmptyString();
    return found;
}
}   // namespace f4m_1412d5730

// @f4 0x1412d58f0
// GameScript::FragmentSystem::SetSceneBeginFragment   bgsgamescriptfragmentsystem.cpp:131
namespace f4m_1412d5900 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& a_other);
    ~BSFixedString();
    const char* data;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            delete ptr;
        }
    }
    const BSTSmartPointer& operator=(T* a_ptr);
    T* operator->() const { return ptr; }

    T* ptr;
};

extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope_1412d5900 {
    explicit MemoryContextScope_1412d5900(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope_1412d5900() { etMemContextS = saved; }
    uint32_t saved;
};

namespace GameScript {

class FragmentSystem {
public:
    class Fragment {
    public:
        Fragment(const BSFixedString& a_objectName, const BSFixedString& a_functionName)
            : refCount(0), objectName(a_objectName), functionName(a_functionName) {}
        static void* operator new(size_t a_size) throw() { return MemoryManager::Instance().Allocate(a_size, 0, false); }
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSFixedString objectName;                                               // +0x08
        BSFixedString functionName;                                             // +0x10
    };

    class SceneFragments {
    public:
        ~SceneFragments();
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> begin;      // +0x08
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> end;        // +0x10
    };

    void SetSceneBeginFragment(uint32_t auiSceneFormID, const BSFixedString& asObjectName,
                                   const BSFixedString& asFunctionName);

private:
    // Q14: noalias stands in for what the game's compiler saw (the body is in the same file: it fills the pointer and
    // keeps no address of it), so the pointer stays in a register across the later calls, as in the game.
    __declspec(noalias) void GetOrCreateSceneFragments(uint32_t auiSceneFormID,
                                       BSTSmartPointer<SceneFragments, BSTSmartPointerIntrusiveRefCount>& arFragments);

    uint8_t unk00[0xa0];
    BSSpinLock dataLock;                                                        // +0xa0
};

// src: PC_PDB_2019 0x1412d5900
// Sets the script fragment run when a scene begins: under the system's lock, with the thread's memory context set
// to 0x16 meanwhile, the scene's fragment set is found or made and its begin fragment replaced.
void FragmentSystem::SetSceneBeginFragment(uint32_t auiSceneFormID, const BSFixedString& asObjectName,
                                               const BSFixedString& asFunctionName)
{
    MemoryContextScope_1412d5900 context(0x16);
    BSAutoLock<BSSpinLock> guard(dataLock);
    BSTSmartPointer<SceneFragments, BSTSmartPointerIntrusiveRefCount> fragments;
    GetOrCreateSceneFragments(auiSceneFormID, fragments);
    fragments->begin = new Fragment(asObjectName, asFunctionName);
}

}  // namespace GameScript
}   // namespace f4m_1412d5900

// @f4 0x1412d5a60
// GameScript::FragmentSystem::SetSceneEndFragment   bgsgamescriptfragmentsystem.cpp:144
namespace f4m_1412d5a70 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& a_other);
    ~BSFixedString();
    const char* data;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            delete ptr;
        }
    }
    const BSTSmartPointer& operator=(T* a_ptr);
    T* operator->() const { return ptr; }

    T* ptr;
};

extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope_1412d5a70 {
    explicit MemoryContextScope_1412d5a70(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope_1412d5a70() { etMemContextS = saved; }
    uint32_t saved;
};

namespace GameScript {

class FragmentSystem {
public:
    class Fragment {
    public:
        Fragment(const BSFixedString& a_objectName, const BSFixedString& a_functionName)
            : refCount(0), objectName(a_objectName), functionName(a_functionName) {}
        static void* operator new(size_t a_size) throw() { return MemoryManager::Instance().Allocate(a_size, 0, false); }
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSFixedString objectName;                                               // +0x08
        BSFixedString functionName;                                             // +0x10
    };

    class SceneFragments {
    public:
        ~SceneFragments();
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> begin;      // +0x08
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> end;        // +0x10
    };

    void SetSceneEndFragment(uint32_t auiSceneFormID, const BSFixedString& asObjectName,
                                   const BSFixedString& asFunctionName);

private:
    // Q14: noalias stands in for what the game's compiler saw (the body is in the same file: it fills the pointer and
    // keeps no address of it), so the pointer stays in a register across the later calls, as in the game.
    __declspec(noalias) void GetOrCreateSceneFragments(uint32_t auiSceneFormID,
                                       BSTSmartPointer<SceneFragments, BSTSmartPointerIntrusiveRefCount>& arFragments);

    uint8_t unk00[0xa0];
    BSSpinLock dataLock;                                                        // +0xa0
};

// src: PC_PDB_2019 0x1412d5a70
// Sets the script fragment run when a scene ends: under the system's lock, with the thread's memory context set
// to 0x16 meanwhile, the scene's fragment set is found or made and its end fragment replaced.
void FragmentSystem::SetSceneEndFragment(uint32_t auiSceneFormID, const BSFixedString& asObjectName,
                                               const BSFixedString& asFunctionName)
{
    MemoryContextScope_1412d5a70 context(0x16);
    BSAutoLock<BSSpinLock> guard(dataLock);
    BSTSmartPointer<SceneFragments, BSTSmartPointerIntrusiveRefCount> fragments;
    GetOrCreateSceneFragments(auiSceneFormID, fragments);
    fragments->end = new Fragment(asObjectName, asFunctionName);
}

}  // namespace GameScript
}   // namespace f4m_1412d5a70

// @f4 0x1412d5bd0
// GameScript::FragmentSystem::SetSceneActionFragment   bgsgamescriptfragmentsystem.cpp:159
namespace f4m_1412d5be0 {
extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static __forceinline void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        T* object = other.pPtr;
        if (object)
            Manager::Acquire(object);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            Manager::Release(pPtr);
    }
    BSTSmartPointer(T* object) : pPtr(object)
    {
        if (pPtr)
            Manager::Acquire(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    BSTSmartPointer& operator=(T* object)
    {
        BSTSmartPointer temp(object);
        if (pPtr != temp.pPtr) {
            T* previous = pPtr;
            pPtr = temp.pPtr;
            temp.pPtr = previous;
        }
        return *this;
    }
    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* pData;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern char DAT_14380b258[];
extern char DAT_14380b260[];

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        new (&entry.first) K(key);
        new (&entry.second) V(value);
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    BSTScatterTableHeapAllocator() {}

    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    BSTScatterTableKernel(Entry* marker) : size(0), freeCount(0), lastFree(0), sentinel(marker) {}

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1412da370
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase(void* marker) : BSTScatterTableKernel<Traits>(static_cast<typename Kernel::Entry*>(marker)) { this->entries = 0; }
    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        unsigned int hash = crc;
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    template <class F>
    void KillTable(F& destroy, bool release);
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    BSTHashMap(void* marker) : table(marker) {}

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace GameScript {
class FragmentSystem {
public:
    class Fragment;
    class BeginEndFragments;
    class SceneFragments;

    void SetSceneActionFragment(unsigned int auiSceneFormID, unsigned int auiActionID, const BSFixedString& asObjectName, const BSFixedString& asFunctionName);

private:
    void GetOrCreateSceneFragments(unsigned int auiSceneFormID, BSTSmartPointer<SceneFragments>& aspFragments);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments>, BSTDefaultScatterTable> kSceneFragments;
    BSSpinLock kSceneFragmentSpinLock;
};
}


class GameScript::FragmentSystem::Fragment : public BSIntrusiveRefCounted {
public:
    Fragment(const BSFixedString& asObjectName, const BSFixedString& asFunctionName) : sObjectName(asObjectName), sFunctionName(asFunctionName) {}

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSFixedString sObjectName;
    BSFixedString sFunctionName;
};

class GameScript::FragmentSystem::SceneFragments : public BSIntrusiveRefCounted {
public:
    SceneFragments() : kFragments(DAT_14380b258), kPhaseFragments(DAT_14380b260) {}
    ~SceneFragments();

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSTSmartPointer<Fragment> spBeginFragment;
    BSTSmartPointer<Fragment> spEndFragment;
    BSTHashMap<unsigned int, BSTSmartPointer<Fragment>, BSTDefaultScatterTable> kFragments;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments>, BSTDefaultScatterTable> kPhaseFragments;
};

// @f4-second-body 0x1412d8b70
inline void GameScript::FragmentSystem::GetOrCreateSceneFragments(unsigned int auiSceneFormID, BSTSmartPointer<SceneFragments>& aspFragments)
{
    if (!kSceneFragments.GetAt(auiSceneFormID, aspFragments) || !aspFragments) {
        AutoMemContext context(0x16);
        aspFragments = new SceneFragments;
        kSceneFragments.SetAt(auiSceneFormID, aspFragments);
    }
}

// src: PC_PDB_2019 0x1412d5be0
void GameScript::FragmentSystem::SetSceneActionFragment(unsigned int auiSceneFormID, unsigned int auiActionID, const BSFixedString& asObjectName, const BSFixedString& asFunctionName)
{
    AutoMemContext context(0x16);
    BSAutoLock<BSSpinLock> lock(kSceneFragmentSpinLock);
    BSTSmartPointer<SceneFragments> pfragments;
    GetOrCreateSceneFragments(auiSceneFormID, pfragments);
    pfragments->kFragments.SetAt(auiActionID, BSTSmartPointer<Fragment>(new Fragment(asObjectName, asFunctionName)));
}
}   // namespace f4m_1412d5be0

// @f4 0x1412d5e30
// GameScript::FragmentSystem::SetScenePhaseBeginFragment   bgsgamescriptfragmentsystem.cpp:174
namespace f4m_1412d5e40 {
extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static __forceinline void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        T* object = other.pPtr;
        if (object)
            Manager::Acquire(object);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            Manager::Release(pPtr);
    }
    BSTSmartPointer(T* object) : pPtr(object)
    {
        if (pPtr)
            Manager::Acquire(pPtr);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    const BSTSmartPointer& operator=(T* object)
    {
        T* previous = pPtr;
        if (previous != object) {
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* pData;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern char DAT_14380b258[];
extern char DAT_14380b260[];

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        new (&entry.first) K(key);
        new (&entry.second) V(value);
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    BSTScatterTableHeapAllocator() {}

    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    BSTScatterTableKernel(Entry* marker) : size(0), freeCount(0), lastFree(0), sentinel(marker) {}

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1412da000
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase(void* marker) : BSTScatterTableKernel<Traits>(static_cast<typename Kernel::Entry*>(marker)) { this->entries = 0; }
    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        unsigned int hash = crc;
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    template <class F>
    void KillTable(F& destroy, bool release);
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    BSTHashMap(void* marker) : table(marker) {}

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace GameScript {
class FragmentSystem {
public:
    class Fragment;
    class BeginEndFragments;
    class SceneFragments;

    void SetScenePhaseBeginFragment(unsigned int auiSceneFormID, unsigned int auiPhaseIndex, const BSFixedString& asObjectName, const BSFixedString& asFunctionName);

private:
    void GetOrCreateSceneFragments(unsigned int auiSceneFormID, BSTSmartPointer<SceneFragments>& aspFragments);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments>, BSTDefaultScatterTable> kSceneFragments;
    BSSpinLock kSceneFragmentSpinLock;
};
}

void BSTScatterTableKernel_NoOpFunctor(const unsigned int& key, const BSTSmartPointer<GameScript::FragmentSystem::Fragment>& value);

class GameScript::FragmentSystem::Fragment : public BSIntrusiveRefCounted {
public:
    Fragment(const BSFixedString& asObjectName, const BSFixedString& asFunctionName) : sObjectName(asObjectName), sFunctionName(asFunctionName) {}

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSFixedString sObjectName;
    BSFixedString sFunctionName;
};

class GameScript::FragmentSystem::BeginEndFragments : public BSIntrusiveRefCounted {
public:
    ~BeginEndFragments();

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSTSmartPointer<Fragment> spBeginFragment;
    BSTSmartPointer<Fragment> spEndFragment;
};

class GameScript::FragmentSystem::SceneFragments : public BSIntrusiveRefCounted {
public:
    SceneFragments() : kFragments(DAT_14380b258), kPhaseFragments(DAT_14380b260) {}
    ~SceneFragments();

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSTSmartPointer<Fragment> spBeginFragment;
    BSTSmartPointer<Fragment> spEndFragment;
    BSTHashMap<unsigned int, BSTSmartPointer<Fragment>, BSTDefaultScatterTable> kFragments;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments>, BSTDefaultScatterTable> kPhaseFragments;
};

// @f4-second-body 0x1412d8b70
inline void GameScript::FragmentSystem::GetOrCreateSceneFragments(unsigned int auiSceneFormID, BSTSmartPointer<SceneFragments>& aspFragments)
{
    if (!kSceneFragments.GetAt(auiSceneFormID, aspFragments) || !aspFragments) {
        AutoMemContext context(0x16);
        aspFragments = new SceneFragments;
        kSceneFragments.SetAt(auiSceneFormID, aspFragments);
    }
}

// src: PC_PDB_2019 0x1412d5e40
void GameScript::FragmentSystem::SetScenePhaseBeginFragment(unsigned int auiSceneFormID, unsigned int auiPhaseIndex, const BSFixedString& asObjectName, const BSFixedString& asFunctionName)
{
    AutoMemContext context(0x16);
    BSAutoLock<BSSpinLock> lock(kSceneFragmentSpinLock);
    BSTSmartPointer<SceneFragments> pfragments;
    GetOrCreateSceneFragments(auiSceneFormID, pfragments);
    BSTSmartPointer<BeginEndFragments> pbeginEndFragments;
    if (!pfragments->kPhaseFragments.GetAt(auiPhaseIndex, pbeginEndFragments) || !pbeginEndFragments) {
        pbeginEndFragments = new BeginEndFragments;
        pfragments->kPhaseFragments.SetAt(auiPhaseIndex, pbeginEndFragments);
    }
    pbeginEndFragments->spBeginFragment = new Fragment(asObjectName, asFunctionName);
}
}   // namespace f4m_1412d5e40

// @f4 0x1412d6150
// GameScript::FragmentSystem::SetScenePhaseEndFragment   bgsgamescriptfragmentsystem.cpp:195
namespace f4m_1412d6160 {
class BSFixedString {
public:
  BSFixedString(const BSFixedString &);
  const char *text;
};
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern __declspec(thread) unsigned etMemContextS;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
extern void BSCRC32_GenerateCRC(unsigned &, unsigned, unsigned);
extern void BSTScatterTableBase_Rehash(void *);
extern void *BSTSmartPointer_op_assign(void *, void *);

inline MemoryManager *GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer(const BSTSmartPointer &rhs) : ptr(rhs.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refs);
  }
  ~BSTSmartPointer() {
    if (ptr && !_InterlockedDecrement(&ptr->refs)) {
      T *dead = ptr;
      dead->~T();
      MemoryManager_Deallocate(GetMemoryManager(), dead, false);
    }
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    if (ptr != rhs.ptr) {
      T *fresh = rhs.ptr;
      if (fresh)
        _InterlockedIncrement(&fresh->refs);
      T *old = ptr;
      if (old && !_InterlockedDecrement(&old->refs)) {
        old->~T();
        MemoryManager_Deallocate(GetMemoryManager(), old, false);
      }
      ptr = fresh;
    }
    return *this;
  }
  void reset(T *fresh) {
    T *old = ptr;
    if (fresh != old) {
      if (fresh)
        _InterlockedIncrement(&fresh->refs);
      ptr = fresh;
      if (old && !_InterlockedDecrement(&old->refs)) {
        old->~T();
        MemoryManager_Deallocate(GetMemoryManager(), old, false);
      }
    }
  }
};
struct BSTScatterTableDefaultKVStorage {};
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class Storage> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry *next;
  void create(const K &k, const V &v, BSTScatterTableEntry *link) {
    key = k;
    new (&value) V(v);
    next = link;
  }
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S, class H, class A, unsigned N>
struct BSTScatterTableTraits {
  typedef BSTScatterTableEntry<K, V, S> Entry;
  typedef K Key;
  typedef V Value;
};
extern void *BSTScatterTableKernel_GetNewEntry(void *, void *);
template <class Traits> class BSTScatterTableKernel {
public:
  typedef typename Traits::Entry Entry;
  typedef typename Traits::Key Key;
  typedef typename Traits::Value Value;
  unsigned metadata, size, available, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  unsigned __int64 reserved;
  struct NoOpPreviousValueFunctor {};
  template <class Previous>
  bool SetAt(Entry *table, unsigned hash, const Key &key, const Value &v,
             Previous &) {
    if (!table)
      return false;
    Entry *bucket = table + (hash & (size - 1));
    if (!bucket->next) {
      bucket->create(key, v, sentinel);
      --available;
      return true;
    }
    for (Entry *entry = bucket; entry != sentinel; entry = entry->next) {
      if (entry->key == key) {
        entry->value.reset(v.ptr);
        return true;
      }
    }
    Entry *free = static_cast<Entry *>(BSTScatterTableKernel_GetNewEntry(this, table));
    if (!free)
      return false;
    unsigned homeHash;
    BSCRC32_GenerateCRC(homeHash, bucket->key, 0);
    Entry *home = table + (homeHash & (size - 1));
    if (bucket == home) {
      free->create(key, v, bucket->next);
      bucket->next = free;
    } else {
      while (home->next != bucket)
        home = home->next;
      memcpy_s(free, sizeof(Entry), bucket, sizeof(Entry));
      home->next = free;
      bucket->create(key, v, sentinel);
    }
    return true;
  }
  const Entry *Find(const Entry *table, unsigned hash, const Key &key) const {
    const Entry *found = 0;
    if (table) {
      const Entry *e = table + (hash & (size - 1));
      if (e && e->next) {
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return found;
  }
  bool GetAt(const Key &key, Value &out) const {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, key, 0);
    const Entry *found = Find(entries, hash, key);
    const bool exists = found != 0;
    if (exists)
      out = found->value;
    return exists;
  }
};
namespace GameScript {
class FragmentSystem {
public:
  struct Fragment {
    long refs;
    BSFixedString objectName, functionName;
    Fragment(const BSFixedString &object, const BSFixedString &function)
        : refs(0), objectName(object), functionName(function) {}
    static void *operator new(size_t size) throw() {
      return MemoryManager_Allocate(GetMemoryManager(), size, 0, false);
    }
  };
  class BeginEndFragments {
  public:
    long refs;
    Fragment *begin, *end;
    BeginEndFragments() : refs(0), begin(0), end(0) {}
    ~BeginEndFragments();
    static void *operator new(size_t size) throw() {
      return MemoryManager_Allocate(GetMemoryManager(), size, 0, false);
    }
  };
  typedef BSTSmartPointer<BeginEndFragments> PhaseRef;
  typedef BSTScatterTableEntry<unsigned, PhaseRef,
                               BSTScatterTableDefaultKVStorage>
      PhaseEntry;
  typedef BSTScatterTableTraits<unsigned, PhaseRef,
                                BSTScatterTableDefaultKVStorage,
                                BSTScatterTableDefaultHashPolicy<unsigned>,
                                BSTScatterTableHeapAllocator<PhaseEntry>, 8>
      PhaseTraits;
  typedef BSTScatterTableKernel<PhaseTraits> PhaseMap;
  struct SceneFragments {
    long refs;
    char sceneData[76];
    PhaseMap phases;
    ~SceneFragments();
  };
  void SetScenePhaseEndFragment(unsigned, unsigned, const BSFixedString &,
                                const BSFixedString &);
  char kQuestFragments[48];
  BSSpinLock kQuestFragmentSpinLock;
  char kTopicInfoFragments[48];
  BSSpinLock kTopicInfoFragmentSpinLock;
  char kSceneFragments[48];
  BSSpinLock kSceneFragmentSpinLock;
};

extern void GameScript_FragmentSystem_GetOrCreateSceneFragments(void *, unsigned, void *);
struct FragmentMemoryContext {
  unsigned previous;
  FragmentMemoryContext() : previous(etMemContextS) { etMemContextS = 22; }
  ~FragmentMemoryContext() { etMemContextS = previous; }
};
// src: PC_PDB_2019 0x1412d6160
void FragmentSystem::SetScenePhaseEndFragment(
    unsigned auiSceneFormID, unsigned auiPhaseIndex,
    const BSFixedString &asObjectName, const BSFixedString &asFunctionName) {
  FragmentMemoryContext context;
  {
    BSAutoLock<BSSpinLock> guard(kSceneFragmentSpinLock);
    BSTSmartPointer<SceneFragments> pfragments;
    GameScript_FragmentSystem_GetOrCreateSceneFragments(this, auiSceneFormID, &pfragments);
    PhaseRef pbeginEndFragments;
    PhaseMap &phases = pfragments.ptr->phases;
    const bool found = phases.GetAt(auiPhaseIndex, pbeginEndFragments);
    if (!found || !pbeginEndFragments.ptr) {
      pbeginEndFragments.reset(new BeginEndFragments);
      unsigned insertHash;
      BSCRC32_GenerateCRC(insertHash, auiPhaseIndex, 0);
      const unsigned probe = insertHash;
      PhaseMap::NoOpPreviousValueFunctor previous;
      while (!phases.SetAt(phases.entries, probe, auiPhaseIndex,
                           pbeginEndFragments, previous))
        BSTScatterTableBase_Rehash(&phases);
    }
    BSTSmartPointer_op_assign(&pbeginEndFragments.ptr->end,
                  new Fragment(asObjectName, asFunctionName));
  }
}
} // namespace GameScript
}   // namespace f4m_1412d6160

// @f4 0x1412d6470
// GameScript::FragmentSystem::GetSceneBeginFragment   bgsgamescriptfragmentsystem.cpp:215
namespace f4m_1412d6480 {
namespace BSStringPool { struct Entry; }

class BSFixedString;
extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
void QEmptyString_2_destroy_empty();

class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);

    static const BSFixedString& QEmptyString()
    {
        if (!(DAT_1458d4178 & 1)) {
            DAT_1458d4178 |= 1;
            new (&DAT_1458d4170) BSFixedString("");
            atexit(QEmptyString_2_destroy_empty);
        }
        return DAT_1458d4170;
    }

    BSStringPool::Entry* pData;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned int, unsigned int); }

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            pPtr = object;
            if (object)
                RefManager::Acquire(object);
            if (previous)
                RefManager::Release(previous);
        }
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey) const
    {
        const entry_type* pFound = 0;
        if (apTable) {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, V& arValue) const
    {
        const entry_type* pEntry = GetAt(apTable, auiHashValue, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

protected:
    bool GetAtImpl(const key_type& arKey, value_type& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return this->GetAt(pTable, uiHash, arKey, arValue);
    }

    entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    typedef typename Traits::table_type table_type;

    bool GetAt(const typename table_type::key_type& arKey, typename table_type::value_type& arValue) const
    {
        return this->GetAtImpl(arKey, arValue);
    }
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

namespace GameScript
{
class FragmentSystem
{
public:
    bool GetSceneBeginFragment(unsigned int auiSceneFormID, BSFixedString& arsObjectName,
                                 BSFixedString& arsFunctionName) const;

    class QuestFragments;
    class BeginEndFragments;

    class Fragment : public BSIntrusiveRefCounted
    {
    public:
        const BSFixedString& QObjectName() const { return sObjectName; }
        const BSFixedString& QFunctionName() const { return sFunctionName; }
        BSFixedString sObjectName;
        BSFixedString sFunctionName;
    };

    class SceneFragments : public BSIntrusiveRefCounted
    {
    public:
        ~SceneFragments();

        static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

        BSTSmartPointer<Fragment> spFragment0;
        BSTSmartPointer<Fragment> spFragment1;
    };

private:
    BSTHashMap<unsigned int, BSTSmartPointer<QuestFragments>, BSTDefaultScatterTable> kQuestFragments;
    BSSpinLock kQuestFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments>, BSTDefaultScatterTable> kTopicInfoFragments;
    mutable BSSpinLock kTopicInfoFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments>, BSTDefaultScatterTable> kSceneFragments;
    mutable BSSpinLock kSceneFragmentSpinLock;
};
}

// src: PC_PDB_2019 0x1412d6480
bool GameScript::FragmentSystem::GetSceneBeginFragment(unsigned int auiSceneFormID, BSFixedString& arsObjectName,
                                             BSFixedString& arsFunctionName) const
{
    BSAutoLock<BSSpinLock> lock(kSceneFragmentSpinLock);
    BSTSmartPointer<SceneFragments> fragments;
    bool found = kSceneFragments.GetAt(auiSceneFormID, fragments) && fragments && fragments->spFragment0;
    arsObjectName = found ? fragments->spFragment0->sObjectName : BSFixedString::QEmptyString();
    arsFunctionName = found ? fragments->spFragment0->sFunctionName : BSFixedString::QEmptyString();
    return found;
}
}   // namespace f4m_1412d6480

// @f4 0x1412d6640
// GameScript::FragmentSystem::GetSceneEndFragment   bgsgamescriptfragmentsystem.cpp:232
namespace f4m_1412d6650 {
namespace BSStringPool { struct Entry; }

class BSFixedString;
extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
void QEmptyString_2_destroy_empty();

class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);

    static const BSFixedString& QEmptyString()
    {
        if (!(DAT_1458d4178 & 1)) {
            DAT_1458d4178 |= 1;
            new (&DAT_1458d4170) BSFixedString("");
            atexit(QEmptyString_2_destroy_empty);
        }
        return DAT_1458d4170;
    }

    BSStringPool::Entry* pData;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned int, unsigned int); }

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            pPtr = object;
            if (object)
                RefManager::Acquire(object);
            if (previous)
                RefManager::Release(previous);
        }
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey) const
    {
        const entry_type* pFound = 0;
        if (apTable) {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, V& arValue) const
    {
        const entry_type* pEntry = GetAt(apTable, auiHashValue, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

protected:
    bool GetAtImpl(const key_type& arKey, value_type& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return this->GetAt(pTable, uiHash, arKey, arValue);
    }

    entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    typedef typename Traits::table_type table_type;

    bool GetAt(const typename table_type::key_type& arKey, typename table_type::value_type& arValue) const
    {
        return this->GetAtImpl(arKey, arValue);
    }
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

namespace GameScript
{
class FragmentSystem
{
public:
    bool GetSceneEndFragment(unsigned int auiSceneFormID, BSFixedString& arsObjectName,
                                 BSFixedString& arsFunctionName) const;

    class QuestFragments;
    class BeginEndFragments;

    class Fragment : public BSIntrusiveRefCounted
    {
    public:
        const BSFixedString& QObjectName() const { return sObjectName; }
        const BSFixedString& QFunctionName() const { return sFunctionName; }
        BSFixedString sObjectName;
        BSFixedString sFunctionName;
    };

    class SceneFragments : public BSIntrusiveRefCounted
    {
    public:
        ~SceneFragments();

        static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

        BSTSmartPointer<Fragment> spFragment0;
        BSTSmartPointer<Fragment> spFragment1;
    };

private:
    BSTHashMap<unsigned int, BSTSmartPointer<QuestFragments>, BSTDefaultScatterTable> kQuestFragments;
    BSSpinLock kQuestFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments>, BSTDefaultScatterTable> kTopicInfoFragments;
    mutable BSSpinLock kTopicInfoFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments>, BSTDefaultScatterTable> kSceneFragments;
    mutable BSSpinLock kSceneFragmentSpinLock;
};
}

// src: PC_PDB_2019 0x1412d6650
bool GameScript::FragmentSystem::GetSceneEndFragment(unsigned int auiSceneFormID, BSFixedString& arsObjectName,
                                             BSFixedString& arsFunctionName) const
{
    BSAutoLock<BSSpinLock> lock(kSceneFragmentSpinLock);
    BSTSmartPointer<SceneFragments> fragments;
    bool found = kSceneFragments.GetAt(auiSceneFormID, fragments) && fragments && fragments->spFragment1;
    arsObjectName = found ? fragments->spFragment1->sObjectName : BSFixedString::QEmptyString();
    arsFunctionName = found ? fragments->spFragment1->sFunctionName : BSFixedString::QEmptyString();
    return found;
}
}   // namespace f4m_1412d6650

// @f4 0x1412d6aa0
// GameScript::FragmentSystem::GetScenePhaseBeginFragment   bgsgamescriptfragmentsystem.cpp:272
namespace f4m_1412d6ab0 {
// src: PC_PDB_2019 0x1412d6ab0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method and parameter names, layouts; the hash map's and scatter table's
// types and members, the smart pointer and its reference policy, the memory manager)

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// src: PDB 1.10.155 (Instance, Deallocate, UpdateInitState and their parameters); the main heap's instance buffer and
// init fence are the placeholders of Instance's statics
class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
};

// src: PDB 1.10.155 (the game's global delete over the memory manager, its parameter)
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (member, QString)
struct BSStringPool
{
    struct Entry;
};

// src: PDB 1.10.155 (member, the constructor from a C string, the destructor, the assignment, QEmptyString with its
// local empty)
class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);

    // the one empty string every caller shares
    static const BSFixedString& QEmptyString();

    BSStringPool::Entry* pData;
};

extern unsigned int DAT_1458d4178;   // QEmptyString's guard bit
extern BSFixedString DAT_1458d4170;  // QEmptyString's empty (src: PDB 1.10.155)
void QEmptyString_2_destroy_empty();                // empty's destructor, run at exit

// The function-local static of BSFixedString::QEmptyString, which the game inlines here, written out as the compiler
// generates it (guard bit, construction, registration), because the checker binds only placeholders.
inline const BSFixedString& BSFixedString::QEmptyString()
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString("");
        atexit(QEmptyString_2_destroy_empty);
    }
    return DAT_1458d4170;
}

// src: PDB 1.10.155 (function and parameter names)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (member, IncRef, DecRef): a count the object keeps itself
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire, Release and its parameter): the last release deletes the object
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* object)
    {
        object->IncRef();
        return object;
    }
    static void Release(T* apPtr)
    {
        if (apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, the assignment, GetPtr, operator->)
template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }

    // nothing to do for the same object; else the new one is acquired before the old one is released
    const BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        if (pPtr != other.pPtr)
        {
            T* object = other.pPtr;
            if (object)
                RefManager<T>::Acquire(object);
            T* old = pPtr;
            pPtr = object;
            if (old)
                RefManager<T>::Release(old);
        }
        return *this;
    }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (the scatter table's types, members, methods and their parameters): an int's hash is its CRC
template <class Keyed>
struct BSTScatterTableDefaultHashPolicy;

template <>
struct BSTScatterTableDefaultHashPolicy<unsigned int>
{
    unsigned int Hash(const unsigned int& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        return uiCRC;
    }
};

template <class Keyed, class Stored>
struct BSTScatterTableEntry
{
    const Keyed& QKey() const { return key; }
    const Stored& QValue() const { return value; }

    Keyed key;
    Stored value;
    BSTScatterTableEntry* pNext;
};

template <class Keyed, class Stored>
class BSTScatterTableKernel : public BSTScatterTableDefaultHashPolicy<Keyed>
{
public:
    typedef BSTScatterTableEntry<Keyed, Stored> Entry;

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }
    const Entry* HashToEntry(const Entry* apTable, unsigned int auiHashValue) const
    {
        return &apTable[HashToIndex(auiHashValue)];
    }

    // the entry of aKey: its slot's chain is walked to the terminator; an empty slot has no next entry
    const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, const Keyed& aKey) const
    {
        const Entry* presult = 0;
        if (apTable) {
            const Entry* pentry = HashToEntry(apTable, aHashValue);
            if (pentry && pentry->pNext) {
                do {
                    if (pentry->QKey() == aKey) {
                        presult = pentry;
                        break;
                    }
                    pentry = pentry->pNext;
                } while (pentry && pentry != pTerminator);
            }
        }
        return presult;
    }

    uint8_t unknown000[0x4];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
};

template <class Keyed, class Stored>
class BSTScatterTableBase : public BSTScatterTableKernel<Keyed, Stored>
{
public:
    bool GetAtImpl(const Keyed& aKey, Stored& aValue) const
    {
        const typename BSTScatterTableKernel<Keyed, Stored>::Entry* pentry = this->GetAt(pTable, this->Hash(aKey), aKey);
        bool bfound = pentry != 0;
        if (bfound)
            aValue = pentry->QValue();
        return bfound;
    }

    uint8_t unknown018[0x8];
    typename BSTScatterTableKernel<Keyed, Stored>::Entry* pTable;
};

template <class Keyed, class Stored>
struct BSTDefaultScatterTable : public BSTScatterTableBase<Keyed, Stored>
{
};

template <class Keyed, class Stored, class Table>
struct BSTHashMapTraits
{
};

template <class Traits, class Keyed, class Stored, class Table>
class BSTHashMapBase : public Traits, private Table
{
public:
    bool GetAt(const Keyed& aKey, Stored& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

template <class Keyed, class Stored, template <class, class> class Table>
class BSTHashMap
    : public BSTHashMapBase<BSTHashMapTraits<Keyed, Stored, Table<Keyed, Stored> >, Keyed, Stored, Table<Keyed, Stored> >
{
};

namespace GameScript
{
    // src: PDB 1.10.155 (members, Fragment, BeginEndFragments and SceneFragments with their bases, members, accessors
    // and destructors, GetScenePhaseBeginFragment): the script fragments of quests, scenes, topics and the rest
    class FragmentSystem
    {
    public:
        struct Fragment : public BSIntrusiveRefCounted
        {
            const BSFixedString& QObjectName() const { return sObjectName; }
            const BSFixedString& QFunctionName() const { return sFunctionName; }

            BSFixedString sObjectName;
            BSFixedString sFunctionName;
        };

        struct BeginEndFragments : public BSIntrusiveRefCounted
        {
            ~BeginEndFragments();

            BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> pBeginFragment;
            BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> pEndFragment;
        };

        struct SceneFragments : public BSIntrusiveRefCounted
        {
            ~SceneFragments();

            BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> pBeginFragment;
            BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> pEndFragment;
            BSTHashMap<unsigned int, BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>
                kActionFragments;
            BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments, BSTSmartPointerIntrusiveRefCount>,
                BSTDefaultScatterTable> kPhaseFragments;
        };

        bool GetScenePhaseBeginFragment(unsigned int auiSceneFormID, unsigned int auiPhaseIndex,
            BSFixedString& arsObjectName, BSFixedString& arsFunctionName) const;

    private:
        uint8_t unknown000[0x70];
        BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>
            kSceneFragments;
        mutable BSSpinLock kSceneFragmentSpinLock;
    };

    // The script object and function of a scene phase's begin fragment; both names empty when the scene, the phase or
    // the fragment is missing.
    bool FragmentSystem::GetScenePhaseBeginFragment(unsigned int auiSceneFormID, unsigned int auiPhaseIndex,
        BSFixedString& arsObjectName, BSFixedString& arsFunctionName) const
    {
        BSAutoLock<BSSpinLock> lock(kSceneFragmentSpinLock);

        BSTSmartPointer<SceneFragments, BSTSmartPointerIntrusiveRefCount> scene;
        const bool sceneFound = kSceneFragments.GetAt(auiSceneFormID, scene) && scene.GetPtr();
        BSTSmartPointer<BeginEndFragments, BSTSmartPointerIntrusiveRefCount> phase;
        const bool found = sceneFound && scene->kPhaseFragments.GetAt(auiPhaseIndex, phase) && phase.GetPtr() &&
            phase->pBeginFragment.GetPtr();

        arsObjectName = found ? phase->pBeginFragment->QObjectName() : BSFixedString::QEmptyString();
        arsFunctionName = found ? phase->pBeginFragment->QFunctionName() : BSFixedString::QEmptyString();
        return found;
    }
}
}   // namespace f4m_1412d6ab0

// @f4 0x1412d6d30
// GameScript::FragmentSystem::GetScenePhaseEndFragment   bgsgamescriptfragmentsystem.cpp:294
namespace f4m_1412d6d40 {
// src: PC_PDB_2019 0x1412d6d40 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method and parameter names, layouts; the hash map's and scatter table's
// types and members, the smart pointer and its reference policy, the memory manager)

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// src: PDB 1.10.155 (Instance, Deallocate, UpdateInitState and their parameters); the main heap's instance buffer and
// init fence are the placeholders of Instance's statics
class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
};

// src: PDB 1.10.155 (the game's global delete over the memory manager, its parameter)
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (member, QString)
struct BSStringPool
{
    struct Entry;
};

// src: PDB 1.10.155 (member, the constructor from a C string, the destructor, the assignment, QEmptyString with its
// local empty)
class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);

    // the one empty string every caller shares
    static const BSFixedString& QEmptyString();

    BSStringPool::Entry* pData;
};

extern unsigned int DAT_1458d4178;   // QEmptyString's guard bit
extern BSFixedString DAT_1458d4170;  // QEmptyString's empty (src: PDB 1.10.155)
void QEmptyString_2_destroy_empty();                // empty's destructor, run at exit

// The function-local static of BSFixedString::QEmptyString, which the game inlines here, written out as the compiler
// generates it (guard bit, construction, registration), because the checker binds only placeholders.
inline const BSFixedString& BSFixedString::QEmptyString()
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString("");
        atexit(QEmptyString_2_destroy_empty);
    }
    return DAT_1458d4170;
}

// src: PDB 1.10.155 (function and parameter names)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (member, IncRef, DecRef): a count the object keeps itself
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire, Release and its parameter): the last release deletes the object
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* object)
    {
        object->IncRef();
        return object;
    }
    static void Release(T* apPtr)
    {
        if (apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, the assignment, GetPtr, operator->)
template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }

    // nothing to do for the same object; else the new one is acquired before the old one is released
    const BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        if (pPtr != other.pPtr)
        {
            T* object = other.pPtr;
            if (object)
                RefManager<T>::Acquire(object);
            T* old = pPtr;
            pPtr = object;
            if (old)
                RefManager<T>::Release(old);
        }
        return *this;
    }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (the scatter table's types, members, methods and their parameters): an int's hash is its CRC
template <class Keyed>
struct BSTScatterTableDefaultHashPolicy;

template <>
struct BSTScatterTableDefaultHashPolicy<unsigned int>
{
    unsigned int Hash(const unsigned int& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        return uiCRC;
    }
};

template <class Keyed, class Stored>
struct BSTScatterTableEntry
{
    const Keyed& QKey() const { return key; }
    const Stored& QValue() const { return value; }

    Keyed key;
    Stored value;
    BSTScatterTableEntry* pNext;
};

template <class Keyed, class Stored>
class BSTScatterTableKernel : public BSTScatterTableDefaultHashPolicy<Keyed>
{
public:
    typedef BSTScatterTableEntry<Keyed, Stored> Entry;

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }
    const Entry* HashToEntry(const Entry* apTable, unsigned int auiHashValue) const
    {
        return &apTable[HashToIndex(auiHashValue)];
    }

    // the entry of aKey: its slot's chain is walked to the terminator; an empty slot has no next entry
    const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, const Keyed& aKey) const
    {
        const Entry* presult = 0;
        if (apTable) {
            const Entry* pentry = HashToEntry(apTable, aHashValue);
            if (pentry && pentry->pNext) {
                do {
                    if (pentry->QKey() == aKey) {
                        presult = pentry;
                        break;
                    }
                    pentry = pentry->pNext;
                } while (pentry && pentry != pTerminator);
            }
        }
        return presult;
    }

    uint8_t unknown000[0x4];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
};

template <class Keyed, class Stored>
class BSTScatterTableBase : public BSTScatterTableKernel<Keyed, Stored>
{
public:
    bool GetAtImpl(const Keyed& aKey, Stored& aValue) const
    {
        const typename BSTScatterTableKernel<Keyed, Stored>::Entry* pentry = this->GetAt(pTable, this->Hash(aKey), aKey);
        bool bfound = pentry != 0;
        if (bfound)
            aValue = pentry->QValue();
        return bfound;
    }

    uint8_t unknown018[0x8];
    typename BSTScatterTableKernel<Keyed, Stored>::Entry* pTable;
};

template <class Keyed, class Stored>
struct BSTDefaultScatterTable : public BSTScatterTableBase<Keyed, Stored>
{
};

template <class Keyed, class Stored, class Table>
struct BSTHashMapTraits
{
};

template <class Traits, class Keyed, class Stored, class Table>
class BSTHashMapBase : public Traits, private Table
{
public:
    bool GetAt(const Keyed& aKey, Stored& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

template <class Keyed, class Stored, template <class, class> class Table>
class BSTHashMap
    : public BSTHashMapBase<BSTHashMapTraits<Keyed, Stored, Table<Keyed, Stored> >, Keyed, Stored, Table<Keyed, Stored> >
{
};

namespace GameScript
{
    // src: PDB 1.10.155 (members, Fragment, BeginEndFragments and SceneFragments with their bases, members, accessors
    // and destructors, GetScenePhaseEndFragment): the script fragments of quests, scenes, topics and the rest
    class FragmentSystem
    {
    public:
        struct Fragment : public BSIntrusiveRefCounted
        {
            const BSFixedString& QObjectName() const { return sObjectName; }
            const BSFixedString& QFunctionName() const { return sFunctionName; }

            BSFixedString sObjectName;
            BSFixedString sFunctionName;
        };

        struct BeginEndFragments : public BSIntrusiveRefCounted
        {
            ~BeginEndFragments();

            BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> pBeginFragment;
            BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> pEndFragment;
        };

        struct SceneFragments : public BSIntrusiveRefCounted
        {
            ~SceneFragments();

            BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> pBeginFragment;
            BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> pEndFragment;
            BSTHashMap<unsigned int, BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>
                kActionFragments;
            BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments, BSTSmartPointerIntrusiveRefCount>,
                BSTDefaultScatterTable> kPhaseFragments;
        };

        bool GetScenePhaseEndFragment(unsigned int auiSceneFormID, unsigned int auiPhaseIndex,
            BSFixedString& arsObjectName, BSFixedString& arsFunctionName) const;

    private:
        uint8_t unknown000[0x70];
        BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>
            kSceneFragments;
        mutable BSSpinLock kSceneFragmentSpinLock;
    };

    // The script object and function of a scene phase's end fragment; both names empty when the scene, the phase or
    // the fragment is missing.
    bool FragmentSystem::GetScenePhaseEndFragment(unsigned int auiSceneFormID, unsigned int auiPhaseIndex,
        BSFixedString& arsObjectName, BSFixedString& arsFunctionName) const
    {
        BSAutoLock<BSSpinLock> lock(kSceneFragmentSpinLock);

        BSTSmartPointer<SceneFragments, BSTSmartPointerIntrusiveRefCount> scene;
        const bool sceneFound = kSceneFragments.GetAt(auiSceneFormID, scene) && scene.GetPtr();
        BSTSmartPointer<BeginEndFragments, BSTSmartPointerIntrusiveRefCount> phase;
        const bool found = sceneFound && scene->kPhaseFragments.GetAt(auiPhaseIndex, phase) && phase.GetPtr() &&
            phase->pEndFragment.GetPtr();

        arsObjectName = found ? phase->pEndFragment->QObjectName() : BSFixedString::QEmptyString();
        arsFunctionName = found ? phase->pEndFragment->QFunctionName() : BSFixedString::QEmptyString();
        return found;
    }
}
}   // namespace f4m_1412d6d40

// @f4 0x1412d6fc0
// GameScript::FragmentSystem::SetPackageBeginFragment   bgsgamescriptfragmentsystem.cpp:313
namespace f4m_1412d6fd0 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& a_other);
    ~BSFixedString();
    const char* data;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            delete ptr;
        }
    }
    const BSTSmartPointer& operator=(T* a_ptr);
    T* operator->() const { return ptr; }

    T* ptr;
};

extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope_1412d6fd0 {
    explicit MemoryContextScope_1412d6fd0(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope_1412d6fd0() { etMemContextS = saved; }
    uint32_t saved;
};

namespace GameScript {

class FragmentSystem {
public:
    class Fragment {
    public:
        Fragment(const BSFixedString& a_objectName, const BSFixedString& a_functionName)
            : refCount(0), objectName(a_objectName), functionName(a_functionName) {}
        static void* operator new(size_t a_size) throw() { return MemoryManager::Instance().Allocate(a_size, 0, false); }
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSFixedString objectName;                                               // +0x08
        BSFixedString functionName;                                             // +0x10
    };

    class PackageFragments {
    public:
        ~PackageFragments();
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> begin;      // +0x08
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> end;        // +0x10
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> change;     // +0x18
    };

    void SetPackageBeginFragment(uint32_t auiPackageFormID, const BSFixedString& asObjectName,
                                   const BSFixedString& asFunctionName);

private:
    // Q14: noalias stands in for what the game's compiler saw (the body is in the same file: it fills the pointer and
    // keeps no address of it), so the pointer stays in a register across the later calls, as in the game.
    __declspec(noalias) void GetOrCreatePackageFragments(uint32_t auiPackageFormID,
                                       BSTSmartPointer<PackageFragments, BSTSmartPointerIntrusiveRefCount>& arFragments);

    uint8_t unk00[0xd8];
    BSSpinLock dataLock;                                                        // +0xd8
};

// src: PC_PDB_2019 0x1412d6fd0
// Sets the script fragment run when a package begins: under the system's lock, with the thread's memory context set
// to 0x16 meanwhile, the package's fragment set is found or made and its begin fragment replaced.
void FragmentSystem::SetPackageBeginFragment(uint32_t auiPackageFormID, const BSFixedString& asObjectName,
                                               const BSFixedString& asFunctionName)
{
    MemoryContextScope_1412d6fd0 context(0x16);
    BSAutoLock<BSSpinLock> guard(dataLock);
    BSTSmartPointer<PackageFragments, BSTSmartPointerIntrusiveRefCount> fragments;
    GetOrCreatePackageFragments(auiPackageFormID, fragments);
    fragments->begin = new Fragment(asObjectName, asFunctionName);
}

}  // namespace GameScript
}   // namespace f4m_1412d6fd0

// @f4 0x1412d7130
// GameScript::FragmentSystem::SetPackageEndFragment   bgsgamescriptfragmentsystem.cpp:326
namespace f4m_1412d7140 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& a_other);
    ~BSFixedString();
    const char* data;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            delete ptr;
        }
    }
    const BSTSmartPointer& operator=(T* a_ptr);
    T* operator->() const { return ptr; }

    T* ptr;
};

extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope_1412d7140 {
    explicit MemoryContextScope_1412d7140(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope_1412d7140() { etMemContextS = saved; }
    uint32_t saved;
};

namespace GameScript {

class FragmentSystem {
public:
    class Fragment {
    public:
        Fragment(const BSFixedString& a_objectName, const BSFixedString& a_functionName)
            : refCount(0), objectName(a_objectName), functionName(a_functionName) {}
        static void* operator new(size_t a_size) throw() { return MemoryManager::Instance().Allocate(a_size, 0, false); }
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSFixedString objectName;                                               // +0x08
        BSFixedString functionName;                                             // +0x10
    };

    class PackageFragments {
    public:
        ~PackageFragments();
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> begin;      // +0x08
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> end;        // +0x10
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> change;     // +0x18
    };

    void SetPackageEndFragment(uint32_t auiPackageFormID, const BSFixedString& asObjectName,
                                   const BSFixedString& asFunctionName);

private:
    // Q14: noalias stands in for what the game's compiler saw (the body is in the same file: it fills the pointer and
    // keeps no address of it), so the pointer stays in a register across the later calls, as in the game.
    __declspec(noalias) void GetOrCreatePackageFragments(uint32_t auiPackageFormID,
                                       BSTSmartPointer<PackageFragments, BSTSmartPointerIntrusiveRefCount>& arFragments);

    uint8_t unk00[0xd8];
    BSSpinLock dataLock;                                                        // +0xd8
};

// src: PC_PDB_2019 0x1412d7140
// Sets the script fragment run when a package ends: under the system's lock, with the thread's memory context set
// to 0x16 meanwhile, the package's fragment set is found or made and its end fragment replaced.
void FragmentSystem::SetPackageEndFragment(uint32_t auiPackageFormID, const BSFixedString& asObjectName,
                                               const BSFixedString& asFunctionName)
{
    MemoryContextScope_1412d7140 context(0x16);
    BSAutoLock<BSSpinLock> guard(dataLock);
    BSTSmartPointer<PackageFragments, BSTSmartPointerIntrusiveRefCount> fragments;
    GetOrCreatePackageFragments(auiPackageFormID, fragments);
    fragments->end = new Fragment(asObjectName, asFunctionName);
}

}  // namespace GameScript
}   // namespace f4m_1412d7140

// @f4 0x1412d72a0
// GameScript::FragmentSystem::SetPackageChangeFragment   bgsgamescriptfragmentsystem.cpp:339
namespace f4m_1412d72b0 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& a_other);
    ~BSFixedString();
    const char* data;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            delete ptr;
        }
    }
    const BSTSmartPointer& operator=(T* a_ptr);
    T* operator->() const { return ptr; }

    T* ptr;
};

extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope_1412d72b0 {
    explicit MemoryContextScope_1412d72b0(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope_1412d72b0() { etMemContextS = saved; }
    uint32_t saved;
};

namespace GameScript {

class FragmentSystem {
public:
    class Fragment {
    public:
        Fragment(const BSFixedString& a_objectName, const BSFixedString& a_functionName)
            : refCount(0), objectName(a_objectName), functionName(a_functionName) {}
        static void* operator new(size_t a_size) throw() { return MemoryManager::Instance().Allocate(a_size, 0, false); }
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSFixedString objectName;                                               // +0x08
        BSFixedString functionName;                                             // +0x10
    };

    class PackageFragments {
    public:
        ~PackageFragments();
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> begin;      // +0x08
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> end;        // +0x10
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> change;     // +0x18
    };

    void SetPackageChangeFragment(uint32_t auiPackageFormID, const BSFixedString& asObjectName,
                                   const BSFixedString& asFunctionName);

private:
    // Q14: noalias stands in for what the game's compiler saw (the body is in the same file: it fills the pointer and
    // keeps no address of it), so the pointer stays in a register across the later calls, as in the game.
    __declspec(noalias) void GetOrCreatePackageFragments(uint32_t auiPackageFormID,
                                       BSTSmartPointer<PackageFragments, BSTSmartPointerIntrusiveRefCount>& arFragments);

    uint8_t unk00[0xd8];
    BSSpinLock dataLock;                                                        // +0xd8
};

// src: PC_PDB_2019 0x1412d72b0
// Sets the script fragment run when a package changes: under the system's lock, with the thread's memory context set
// to 0x16 meanwhile, the package's fragment set is found or made and its change fragment replaced.
void FragmentSystem::SetPackageChangeFragment(uint32_t auiPackageFormID, const BSFixedString& asObjectName,
                                               const BSFixedString& asFunctionName)
{
    MemoryContextScope_1412d72b0 context(0x16);
    BSAutoLock<BSSpinLock> guard(dataLock);
    BSTSmartPointer<PackageFragments, BSTSmartPointerIntrusiveRefCount> fragments;
    GetOrCreatePackageFragments(auiPackageFormID, fragments);
    fragments->change = new Fragment(asObjectName, asFunctionName);
}

}  // namespace GameScript
}   // namespace f4m_1412d72b0

// @f4 0x1412d7410
// GameScript::FragmentSystem::GetPackageBeginFragment   bgsgamescriptfragmentsystem.cpp:353
namespace f4m_1412d7420 {
namespace BSStringPool { struct Entry; }

class BSFixedString;
extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
void QEmptyString_2_destroy_empty();

class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);

    static const BSFixedString& QEmptyString()
    {
        if (!(DAT_1458d4178 & 1)) {
            DAT_1458d4178 |= 1;
            new (&DAT_1458d4170) BSFixedString("");
            atexit(QEmptyString_2_destroy_empty);
        }
        return DAT_1458d4170;
    }

    BSStringPool::Entry* pData;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned int, unsigned int); }

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            pPtr = object;
            if (object)
                RefManager::Acquire(object);
            if (previous)
                RefManager::Release(previous);
        }
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey) const
    {
        const entry_type* pFound = 0;
        if (apTable) {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, V& arValue) const
    {
        const entry_type* pEntry = GetAt(apTable, auiHashValue, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

protected:
    bool GetAtImpl(const key_type& arKey, value_type& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return this->GetAt(pTable, uiHash, arKey, arValue);
    }

    entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    typedef typename Traits::table_type table_type;

    bool GetAt(const typename table_type::key_type& arKey, typename table_type::value_type& arValue) const
    {
        return this->GetAtImpl(arKey, arValue);
    }
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

namespace GameScript
{
class FragmentSystem
{
public:
    bool GetPackageBeginFragment(unsigned int auiPackageFormID, BSFixedString& arsObjectName,
                                 BSFixedString& arsFunctionName) const;

    class QuestFragments;
    class BeginEndFragments;
    class SceneFragments;

    class Fragment : public BSIntrusiveRefCounted
    {
    public:
        const BSFixedString& QObjectName() const { return sObjectName; }
        const BSFixedString& QFunctionName() const { return sFunctionName; }
        BSFixedString sObjectName;
        BSFixedString sFunctionName;
    };

    class PackageFragments : public BSIntrusiveRefCounted
    {
    public:
        ~PackageFragments();

        static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

        BSTSmartPointer<Fragment> spFragment0;
        BSTSmartPointer<Fragment> spFragment1;
        BSTSmartPointer<Fragment> spFragment2;
    };

private:
    BSTHashMap<unsigned int, BSTSmartPointer<QuestFragments>, BSTDefaultScatterTable> kQuestFragments;
    BSSpinLock kQuestFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments>, BSTDefaultScatterTable> kTopicInfoFragments;
    mutable BSSpinLock kTopicInfoFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments>, BSTDefaultScatterTable> kSceneFragments;
    mutable BSSpinLock kSceneFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<PackageFragments>, BSTDefaultScatterTable> kPackageFragments;
    mutable BSSpinLock kPackageFragmentSpinLock;
};
}

// src: PC_PDB_2019 0x1412d7420
bool GameScript::FragmentSystem::GetPackageBeginFragment(unsigned int auiPackageFormID, BSFixedString& arsObjectName,
                                             BSFixedString& arsFunctionName) const
{
    BSAutoLock<BSSpinLock> lock(kPackageFragmentSpinLock);
    BSTSmartPointer<PackageFragments> fragments;
    bool found = kPackageFragments.GetAt(auiPackageFormID, fragments) && fragments && fragments->spFragment0;
    arsObjectName = found ? fragments->spFragment0->sObjectName : BSFixedString::QEmptyString();
    arsFunctionName = found ? fragments->spFragment0->sFunctionName : BSFixedString::QEmptyString();
    return found;
}
}   // namespace f4m_1412d7420

// @f4 0x1412d75f0
// GameScript::FragmentSystem::GetPackageEndFragment   bgsgamescriptfragmentsystem.cpp:370
namespace f4m_1412d7600 {
namespace BSStringPool { struct Entry; }

class BSFixedString;
extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
void QEmptyString_2_destroy_empty();

class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);

    static const BSFixedString& QEmptyString()
    {
        if (!(DAT_1458d4178 & 1)) {
            DAT_1458d4178 |= 1;
            new (&DAT_1458d4170) BSFixedString("");
            atexit(QEmptyString_2_destroy_empty);
        }
        return DAT_1458d4170;
    }

    BSStringPool::Entry* pData;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned int, unsigned int); }

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            pPtr = object;
            if (object)
                RefManager::Acquire(object);
            if (previous)
                RefManager::Release(previous);
        }
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey) const
    {
        const entry_type* pFound = 0;
        if (apTable) {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, V& arValue) const
    {
        const entry_type* pEntry = GetAt(apTable, auiHashValue, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

protected:
    bool GetAtImpl(const key_type& arKey, value_type& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return this->GetAt(pTable, uiHash, arKey, arValue);
    }

    entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    typedef typename Traits::table_type table_type;

    bool GetAt(const typename table_type::key_type& arKey, typename table_type::value_type& arValue) const
    {
        return this->GetAtImpl(arKey, arValue);
    }
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

namespace GameScript
{
class FragmentSystem
{
public:
    bool GetPackageEndFragment(unsigned int auiPackageFormID, BSFixedString& arsObjectName,
                                 BSFixedString& arsFunctionName) const;

    class QuestFragments;
    class BeginEndFragments;
    class SceneFragments;

    class Fragment : public BSIntrusiveRefCounted
    {
    public:
        const BSFixedString& QObjectName() const { return sObjectName; }
        const BSFixedString& QFunctionName() const { return sFunctionName; }
        BSFixedString sObjectName;
        BSFixedString sFunctionName;
    };

    class PackageFragments : public BSIntrusiveRefCounted
    {
    public:
        ~PackageFragments();

        static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

        BSTSmartPointer<Fragment> spFragment0;
        BSTSmartPointer<Fragment> spFragment1;
        BSTSmartPointer<Fragment> spFragment2;
    };

private:
    BSTHashMap<unsigned int, BSTSmartPointer<QuestFragments>, BSTDefaultScatterTable> kQuestFragments;
    BSSpinLock kQuestFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments>, BSTDefaultScatterTable> kTopicInfoFragments;
    mutable BSSpinLock kTopicInfoFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments>, BSTDefaultScatterTable> kSceneFragments;
    mutable BSSpinLock kSceneFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<PackageFragments>, BSTDefaultScatterTable> kPackageFragments;
    mutable BSSpinLock kPackageFragmentSpinLock;
};
}

// src: PC_PDB_2019 0x1412d7600
bool GameScript::FragmentSystem::GetPackageEndFragment(unsigned int auiPackageFormID, BSFixedString& arsObjectName,
                                             BSFixedString& arsFunctionName) const
{
    BSAutoLock<BSSpinLock> lock(kPackageFragmentSpinLock);
    BSTSmartPointer<PackageFragments> fragments;
    bool found = kPackageFragments.GetAt(auiPackageFormID, fragments) && fragments && fragments->spFragment1;
    arsObjectName = found ? fragments->spFragment1->sObjectName : BSFixedString::QEmptyString();
    arsFunctionName = found ? fragments->spFragment1->sFunctionName : BSFixedString::QEmptyString();
    return found;
}
}   // namespace f4m_1412d7600

// @f4 0x1412d77d0
// GameScript::FragmentSystem::GetPackageChangeFragment   bgsgamescriptfragmentsystem.cpp:387
namespace f4m_1412d77e0 {
namespace BSStringPool { struct Entry; }

class BSFixedString;
extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
void QEmptyString_2_destroy_empty();

class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);

    static const BSFixedString& QEmptyString()
    {
        if (!(DAT_1458d4178 & 1)) {
            DAT_1458d4178 |= 1;
            new (&DAT_1458d4170) BSFixedString("");
            atexit(QEmptyString_2_destroy_empty);
        }
        return DAT_1458d4170;
    }

    BSStringPool::Entry* pData;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned int, unsigned int); }

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            pPtr = object;
            if (object)
                RefManager::Acquire(object);
            if (previous)
                RefManager::Release(previous);
        }
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey) const
    {
        const entry_type* pFound = 0;
        if (apTable) {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, V& arValue) const
    {
        const entry_type* pEntry = GetAt(apTable, auiHashValue, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

protected:
    bool GetAtImpl(const key_type& arKey, value_type& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return this->GetAt(pTable, uiHash, arKey, arValue);
    }

    entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    typedef typename Traits::table_type table_type;

    bool GetAt(const typename table_type::key_type& arKey, typename table_type::value_type& arValue) const
    {
        return this->GetAtImpl(arKey, arValue);
    }
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

namespace GameScript
{
class FragmentSystem
{
public:
    bool GetPackageChangeFragment(unsigned int auiPackageFormID, BSFixedString& arsObjectName,
                                 BSFixedString& arsFunctionName) const;

    class QuestFragments;
    class BeginEndFragments;
    class SceneFragments;

    class Fragment : public BSIntrusiveRefCounted
    {
    public:
        const BSFixedString& QObjectName() const { return sObjectName; }
        const BSFixedString& QFunctionName() const { return sFunctionName; }
        BSFixedString sObjectName;
        BSFixedString sFunctionName;
    };

    class PackageFragments : public BSIntrusiveRefCounted
    {
    public:
        ~PackageFragments();

        static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

        BSTSmartPointer<Fragment> spFragment0;
        BSTSmartPointer<Fragment> spFragment1;
        BSTSmartPointer<Fragment> spFragment2;
    };

private:
    BSTHashMap<unsigned int, BSTSmartPointer<QuestFragments>, BSTDefaultScatterTable> kQuestFragments;
    BSSpinLock kQuestFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments>, BSTDefaultScatterTable> kTopicInfoFragments;
    mutable BSSpinLock kTopicInfoFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments>, BSTDefaultScatterTable> kSceneFragments;
    mutable BSSpinLock kSceneFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<PackageFragments>, BSTDefaultScatterTable> kPackageFragments;
    mutable BSSpinLock kPackageFragmentSpinLock;
};
}

// src: PC_PDB_2019 0x1412d77e0
bool GameScript::FragmentSystem::GetPackageChangeFragment(unsigned int auiPackageFormID, BSFixedString& arsObjectName,
                                             BSFixedString& arsFunctionName) const
{
    BSAutoLock<BSSpinLock> lock(kPackageFragmentSpinLock);
    BSTSmartPointer<PackageFragments> fragments;
    bool found = kPackageFragments.GetAt(auiPackageFormID, fragments) && fragments && fragments->spFragment2;
    arsObjectName = found ? fragments->spFragment2->sObjectName : BSFixedString::QEmptyString();
    arsFunctionName = found ? fragments->spFragment2->sFunctionName : BSFixedString::QEmptyString();
    return found;
}
}   // namespace f4m_1412d77e0

// @f4 0x1412d79b0
// GameScript::FragmentSystem::SetPerkEntryFragment   bgsgamescriptfragmentsystem.cpp:405
namespace f4m_1412d79c0 {
extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static __forceinline void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        T* object = other.pPtr;
        if (object)
            Manager::Acquire(object);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            Manager::Release(pPtr);
    }
    BSTSmartPointer(T* object) : pPtr(object)
    {
        if (pPtr)
            Manager::Acquire(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    BSTSmartPointer& operator=(T* object)
    {
        BSTSmartPointer temp(object);
        if (pPtr != temp.pPtr) {
            T* previous = pPtr;
            pPtr = temp.pPtr;
            temp.pPtr = previous;
        }
        return *this;
    }
    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* pData;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern char DAT_14380b258[];

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        new (&entry.first) K(key);
        new (&entry.second) V(value);
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    BSTScatterTableHeapAllocator() {}

    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    BSTScatterTableKernel(Entry* marker) : size(0), freeCount(0), lastFree(0), sentinel(marker) {}

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1412da370
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase() : BSTScatterTableKernel<Traits>(reinterpret_cast<typename Kernel::Entry*>(DAT_14380b258)) { this->entries = 0; }
    ~BSTScatterTableBase() { KillTable(BSTScatterTableKernel_NoOpFunctor, true); }

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        unsigned int hash = crc;
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    template <class F>
    void KillTable(F& destroy, bool release);
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace GameScript {
class FragmentSystem {
public:
    class Fragment;
    class PerkFragments;

    void SetPerkEntryFragment(unsigned int auiPerkFormID, unsigned int auiEntryID, const BSFixedString& asObjectName, const BSFixedString& asFunctionName);

private:
    void GetOrCreatePerkFragments(unsigned int auiPerkFormID, BSTSmartPointer<PerkFragments>& aspFragments);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    BSTHashMap<unsigned int, BSTSmartPointer<PerkFragments>, BSTDefaultScatterTable> kPerkFragments;
    BSSpinLock kPerkFragmentSpinLock;
};
}

void BSTScatterTableKernel_NoOpFunctor(const unsigned int& key, const BSTSmartPointer<GameScript::FragmentSystem::Fragment>& value);

class GameScript::FragmentSystem::Fragment : public BSIntrusiveRefCounted {
public:
    Fragment(const BSFixedString& asObjectName, const BSFixedString& asFunctionName) : sObjectName(asObjectName), sFunctionName(asFunctionName) {}

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSFixedString sObjectName;
    BSFixedString sFunctionName;
};

class GameScript::FragmentSystem::PerkFragments : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSTHashMap<unsigned int, BSTSmartPointer<Fragment>, BSTDefaultScatterTable> kFragments;
};

// @f4-second-body 0x1412d8ed0
inline void GameScript::FragmentSystem::GetOrCreatePerkFragments(unsigned int auiPerkFormID, BSTSmartPointer<PerkFragments>& aspFragments)
{
    if (!kPerkFragments.GetAt(auiPerkFormID, aspFragments) || !aspFragments) {
        AutoMemContext context(0x16);
        aspFragments = new PerkFragments;
        kPerkFragments.SetAt(auiPerkFormID, aspFragments);
    }
}

// src: PC_PDB_2019 0x1412d79c0
void GameScript::FragmentSystem::SetPerkEntryFragment(unsigned int auiPerkFormID, unsigned int auiEntryID, const BSFixedString& asObjectName, const BSFixedString& asFunctionName)
{
    AutoMemContext context(0x16);
    BSAutoLock<BSSpinLock> lock(kPerkFragmentSpinLock);
    BSTSmartPointer<PerkFragments> pfragments;
    GetOrCreatePerkFragments(auiPerkFormID, pfragments);
    pfragments->kFragments.SetAt(auiEntryID, BSTSmartPointer<Fragment>(new Fragment(asObjectName, asFunctionName)));
}
}   // namespace f4m_1412d79c0

// @f4 0x1412d7eb0
// GameScript::FragmentSystem::SetTerminalMenuItemFragment   bgsgamescriptfragmentsystem.cpp:441
namespace f4m_1412d7ec0 {
extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static __forceinline void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        T* object = other.pPtr;
        if (object)
            Manager::Acquire(object);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            Manager::Release(pPtr);
    }
    BSTSmartPointer(T* object) : pPtr(object)
    {
        if (pPtr)
            Manager::Acquire(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    BSTSmartPointer& operator=(T* object)
    {
        BSTSmartPointer temp(object);
        if (pPtr != temp.pPtr) {
            T* previous = pPtr;
            pPtr = temp.pPtr;
            temp.pPtr = previous;
        }
        return *this;
    }
    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* pData;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern char DAT_14380b258[];

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        new (&entry.first) K(key);
        new (&entry.second) V(value);
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    BSTScatterTableHeapAllocator() {}

    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    BSTScatterTableKernel(Entry* marker) : size(0), freeCount(0), lastFree(0), sentinel(marker) {}

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1412da370
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase() : BSTScatterTableKernel<Traits>(reinterpret_cast<typename Kernel::Entry*>(DAT_14380b258)) { this->entries = 0; }
    ~BSTScatterTableBase() { KillTable(BSTScatterTableKernel_NoOpFunctor, true); }

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        unsigned int hash = crc;
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    template <class F>
    void KillTable(F& destroy, bool release);
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace GameScript {
class FragmentSystem {
public:
    class Fragment;
    class TerminalFragments;

    void SetTerminalMenuItemFragment(unsigned int auiTerminalFormID, unsigned int auiMenuItemID, const BSFixedString& asObjectName, const BSFixedString& asFunctionName);

private:
    void GetOrCreateTerminalFragments(unsigned int auiTerminalFormID, BSTSmartPointer<TerminalFragments>& aspFragments);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    BSTHashMap<unsigned int, BSTSmartPointer<TerminalFragments>, BSTDefaultScatterTable> kTerminalFragments;
    BSSpinLock kTerminalFragmentSpinLock;
};
}

void BSTScatterTableKernel_NoOpFunctor(const unsigned int& key, const BSTSmartPointer<GameScript::FragmentSystem::Fragment>& value);

class GameScript::FragmentSystem::Fragment : public BSIntrusiveRefCounted {
public:
    Fragment(const BSFixedString& asObjectName, const BSFixedString& asFunctionName) : sObjectName(asObjectName), sFunctionName(asFunctionName) {}

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSFixedString sObjectName;
    BSFixedString sFunctionName;
};

class GameScript::FragmentSystem::TerminalFragments : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSTHashMap<unsigned int, BSTSmartPointer<Fragment>, BSTDefaultScatterTable> kFragments;
};

// @f4-second-body 0x1412d9080
inline void GameScript::FragmentSystem::GetOrCreateTerminalFragments(unsigned int auiTerminalFormID, BSTSmartPointer<TerminalFragments>& aspFragments)
{
    if (!kTerminalFragments.GetAt(auiTerminalFormID, aspFragments) || !aspFragments) {
        AutoMemContext context(0x16);
        aspFragments = new TerminalFragments;
        kTerminalFragments.SetAt(auiTerminalFormID, aspFragments);
    }
}

// src: PC_PDB_2019 0x1412d7ec0
void GameScript::FragmentSystem::SetTerminalMenuItemFragment(unsigned int auiTerminalFormID, unsigned int auiMenuItemID, const BSFixedString& asObjectName, const BSFixedString& asFunctionName)
{
    AutoMemContext context(0x16);
    BSAutoLock<BSSpinLock> lock(kTerminalFragmentSpinLock);
    BSTSmartPointer<TerminalFragments> pfragments;
    GetOrCreateTerminalFragments(auiTerminalFormID, pfragments);
    pfragments->kFragments.SetAt(auiMenuItemID, BSTSmartPointer<Fragment>(new Fragment(asObjectName, asFunctionName)));
}
}   // namespace f4m_1412d7ec0

// @f4 0x1412d83b0
// GameScript::FragmentSystem::SetFragmentBoundInfo   bgsgamescriptfragmentsystem.cpp:474
namespace f4m_1412d83c0 {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void BSTScatterTableEntry_dtor();
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    struct AlwaysMatchFunctor {
        bool operator()(const Value&) const { return true; }
    };

    template <class F>
    bool ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor);

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1412da1e0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

// @f4-second-body 0x1412d9320
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor)
{
    bool removed = false;
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (!entry->IsEmpty()) {
            Entry* previous = 0;
            do {
                if (Traits::Hasher::Equal(entry->GetKey(), key)) {
                    if (functor(entry->GetValue())) {
                        Entry* next = entry->GetNext();
                        removed = true;
                        if (next == sentinel) {
                            if (previous)
                                previous->SetNext(sentinel);
                            entry->BSTScatterTableEntry_dtor();
                        } else {
                            entry->BSTScatterTableEntry_dtor();
                            entry->Relocate(*next);
                            next->SetNext(0);
                        }
                        ++freeCount;
                    }
                    break;
                }
                previous = entry;
                entry = entry->GetNext();
            } while (entry != sentinel);
        }
    }
    return removed;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::AlwaysMatchFunctor functor;
        return Kernel::ConditionalRemoveAt(this->entries, hash, key, functor);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool RemoveAt(const K& key) { return table.RemoveAt(key); }
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

struct BSTSmartPointerIntrusiveRefCount {
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

namespace BSScript {
class BoundScript;
}

namespace GameScript {
class FragmentSystem {
public:
    void SetFragmentBoundInfo(unsigned int auiFormID, BSTSmartPointer<BSScript::BoundScript>& akBoundScript);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    BSTHashMap<unsigned int, BSTSmartPointer<BSScript::BoundScript>, BSTDefaultScatterTable> kBoundScripts;
    BSSpinLock kBindInfoSpinLock;
};
}

// src: PC_PDB_2019 0x1412d83c0
void GameScript::FragmentSystem::SetFragmentBoundInfo(unsigned int auiFormID, BSTSmartPointer<BSScript::BoundScript>& akBoundScript)
{
    BSAutoLock<BSSpinLock> lock(kBindInfoSpinLock);
    if (akBoundScript)
        kBoundScripts.SetAt(auiFormID, akBoundScript);
    else
        kBoundScripts.RemoveAt(auiFormID);
}
}   // namespace f4m_1412d83c0

// @f4 0x1412d8820
// GameScript::FragmentSystem::GetOrCreateQuestFragments   bgsgamescriptfragmentsystem.cpp:528
namespace f4m_1412d8830 {
// src: PC_PDB_2019 0x1412d8830

extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" char DAT_1438cc980[1];
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_14380b25c[1];

namespace BSCRC32 {
    void GenerateCRC(uint32_t& auiCRC, uint32_t auiVal, uint32_t auiSeed);
}

class MemoryManager {
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
public:
    static __forceinline MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMem, bool abAligned);
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
    __forceinline BSTSmartPointer(T* apObj) : pObject(apObj) {
        if (pObject) _InterlockedIncrement(&pObject->iRefCount);
    }
    __forceinline ~BSTSmartPointer() {
        if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0) {
            pObject->Destroy();
        }
    }
    __forceinline BSTSmartPointer& operator=(T* apObj) {
        BSTSmartPointer tmp(apObj);
        if (pObject != tmp.pObject) {
            T* pOld = pObject;
            pObject = tmp.pObject;
            tmp.pObject = pOld;
        }
        return *this;
    }
};

struct BSTScatterTableDefaultKVStorage {};
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class T> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S> struct BSTScatterTableEntry {};
template <class K, class V, class S, class H, class A, unsigned int N> struct BSTScatterTableTraits {};

namespace GameScript {
class FragmentSystem {
public:
    class QuestStageFragments {};
    class QuestFragments;
private:
    void GetOrCreateQuestFragments(uint32_t auiQuestFormID, BSTSmartPointer<QuestFragments>& arspFragments);
};
}

template <class Traits>
struct BSTScatterTableBase {
    uint32_t uiPad0;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    void* pSentinel;
    uint64_t uiPad2;
    void* pEntries;
protected:
    bool GetAtImpl(const uint32_t& arKey, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments>& arVal) const;
private:
    void Rehash();
    template <class Fn>
    void KillTable(Fn& afn, bool abFree);
public:
    __forceinline bool GetAt(const uint32_t& arKey, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments>& arVal) const {
        return GetAtImpl(arKey, arVal);
    }
    __forceinline void DoRehash() { Rehash(); }
    template <class Fn>
    __forceinline void ClearTable(Fn& afn, bool abFree) { KillTable<Fn>(afn, abFree); }
};

typedef BSTScatterTableTraits<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments>, BSTScatterTableDefaultKVStorage> >, 8> StageMapTraits;
typedef BSTScatterTableTraits<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::QuestFragments>, BSTScatterTableDefaultKVStorage> >, 8> QuestMapTraits;

extern "C" void BSTScatterTableKernel_NoOpFunctor_2(const uint32_t&, const BSTSmartPointer<GameScript::FragmentSystem::QuestStageFragments>&);
extern "C" bool BSTScatterTableKernel_SetAt(void* apTable, void* apEntries, uint32_t auiHash, const uint32_t* apKey, const void* apVal, bool* apOut);

namespace GameScript {
class FragmentSystem::QuestFragments {
public:
    volatile long iRefCount;
    uint32_t uiPad04;
    uint64_t uiPad08;
    BSTScatterTableBase<StageMapTraits> kStages;

    __forceinline QuestFragments() : iRefCount(0) {
        (&kStages.pSentinel)[0] = DAT_14380b25c;
        kStages.uiSize = 0;
        kStages.uiFreeCount = 0;
        kStages.uiLastFree = 0;
        kStages.pEntries = 0;
    }
    __forceinline void Destroy() {
        kStages.ClearTable(BSTScatterTableKernel_NoOpFunctor_2, true);
        MemoryManager::GetSingleton()->Deallocate(this, false);
    }
    static __forceinline void* operator new(size_t auiSize) {
        return MemoryManager::GetSingleton()->Allocate(auiSize, 0, false);
    }
};
}

struct BSAutoMemContext {
    uint32_t uiOld;
    __forceinline BSAutoMemContext(uint32_t uiNew) : uiOld(etMemContextS) { etMemContextS = uiNew; }
    __forceinline ~BSAutoMemContext() { etMemContextS = uiOld; }
};

void GameScript::FragmentSystem::GetOrCreateQuestFragments(uint32_t auiQuestFormID, BSTSmartPointer<QuestFragments>& arspFragments) {
    BSTScatterTableBase<QuestMapTraits>* pMap = reinterpret_cast<BSTScatterTableBase<QuestMapTraits>*>(reinterpret_cast<char*>(this) + 8);
    if (!pMap->GetAt(auiQuestFormID, arspFragments) || !arspFragments.pObject) {
        BSAutoMemContext memCtx(0x16);
        arspFragments = new QuestFragments();
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, auiQuestFormID, 0);
        uint32_t uiH = uiHash;
        bool bOut;
        while (!BSTScatterTableKernel_SetAt(pMap, pMap->pEntries, uiH, &auiQuestFormID, &arspFragments, &bOut)) {
            pMap->DoRehash();
        }
    }
}
}   // namespace f4m_1412d8830

// @f4 0x1412d8ec0
// GameScript::FragmentSystem::GetOrCreatePerkFragments   bgsgamescriptfragmentsystem.cpp:580
namespace f4m_1412d8ed0 {
// src: PC_PDB_2019 0x1412d8ed0

extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" char DAT_1438cc980[1];
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_14380b258[1];

namespace BSCRC32 {
    void GenerateCRC(uint32_t& auiCRC, uint32_t auiVal, uint32_t auiSeed);
}

class MemoryManager {
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
public:
    static __forceinline MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMem, bool abAligned);
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
    __forceinline BSTSmartPointer(T* apObj) : pObject(apObj) {
        if (pObject) _InterlockedIncrement(&pObject->iRefCount);
    }
    __forceinline ~BSTSmartPointer() {
        if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0) {
            pObject->Destroy();
        }
    }
    __forceinline BSTSmartPointer& operator=(T* apObj) {
        BSTSmartPointer tmp(apObj);
        if (pObject != tmp.pObject) {
            T* pOld = pObject;
            pObject = tmp.pObject;
            tmp.pObject = pOld;
        }
        return *this;
    }
};

struct BSTScatterTableDefaultKVStorage {};
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class T> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S> struct BSTScatterTableEntry {};
template <class K, class V, class S, class H, class A, unsigned int N> struct BSTScatterTableTraits {};

namespace GameScript {
class FragmentSystem {
public:
    class Fragment {};
    class PerkFragments;
private:
    void GetOrCreatePerkFragments(uint32_t auiFormID, BSTSmartPointer<PerkFragments>& arspFragments);
};
}

template <class Traits>
struct BSTScatterTableBase {
    uint32_t uiPad0;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    void* pSentinel;
    uint64_t uiPad2;
    void* pEntries;
protected:
    bool GetAtImpl(const uint32_t& arKey, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments>& arVal) const;
private:
    void Rehash();
    template <class Fn>
    void KillTable(Fn& afn, bool abFree);
public:
    __forceinline bool GetAt(const uint32_t& arKey, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments>& arVal) const {
        return GetAtImpl(arKey, arVal);
    }
    __forceinline void DoRehash() { Rehash(); }
    template <class Fn>
    __forceinline void ClearTable(Fn& afn, bool abFree) { KillTable<Fn>(afn, abFree); }
};

typedef BSTScatterTableTraits<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::Fragment>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::Fragment>, BSTScatterTableDefaultKVStorage> >, 8> InnerMapTraits;
typedef BSTScatterTableTraits<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::PerkFragments>, BSTScatterTableDefaultKVStorage> >, 8> OuterMapTraits;

extern "C" void BSTScatterTableKernel_NoOpFunctor(const uint32_t&, const BSTSmartPointer<GameScript::FragmentSystem::Fragment>&);
extern "C" bool BSTScatterTableKernel_SetAt_2(void* apTable, void* apEntries, uint32_t auiHash, const uint32_t* apKey, const void* apVal, bool* apOut);

namespace GameScript {
class FragmentSystem::PerkFragments {
public:
    volatile long iRefCount;
    uint32_t uiPad04;
    uint64_t uiPad08;
    BSTScatterTableBase<InnerMapTraits> kInner;

    __forceinline PerkFragments() : iRefCount(0) {
        (&kInner.pSentinel)[0] = DAT_14380b258;
        kInner.uiSize = 0;
        kInner.uiFreeCount = 0;
        kInner.uiLastFree = 0;
        kInner.pEntries = 0;
    }
    __forceinline void Destroy() {
        kInner.ClearTable(BSTScatterTableKernel_NoOpFunctor, true);
        MemoryManager::GetSingleton()->Deallocate(this, false);
    }
    static __forceinline void* operator new(size_t auiSize) {
        return MemoryManager::GetSingleton()->Allocate(auiSize, 0, false);
    }
};
}

struct BSAutoMemContext {
    uint32_t uiOld;
    __forceinline BSAutoMemContext(uint32_t uiNew) : uiOld(etMemContextS) { etMemContextS = uiNew; }
    __forceinline ~BSAutoMemContext() { etMemContextS = uiOld; }
};

void GameScript::FragmentSystem::GetOrCreatePerkFragments(uint32_t auiFormID, BSTSmartPointer<PerkFragments>& arspFragments) {
    BSTScatterTableBase<OuterMapTraits>* pMap = reinterpret_cast<BSTScatterTableBase<OuterMapTraits>*>(reinterpret_cast<char*>(this) + 0xe8);
    if (!pMap->GetAt(auiFormID, arspFragments) || !arspFragments.pObject) {
        BSAutoMemContext memCtx(0x16);
        arspFragments = new PerkFragments();
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, auiFormID, 0);
        uint32_t uiH = uiHash;
        bool bOut;
        while (!BSTScatterTableKernel_SetAt_2(pMap, pMap->pEntries, uiH, &auiFormID, &arspFragments, &bOut)) {
            pMap->DoRehash();
        }
    }
}
}   // namespace f4m_1412d8ed0

// @f4 0x1412d9070
// GameScript::FragmentSystem::GetOrCreateTerminalFragments   bgsgamescriptfragmentsystem.cpp:593
namespace f4m_1412d9080 {
// src: PC_PDB_2019 0x1412d9080

extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" char DAT_1438cc980[1];
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_14380b258[1];

namespace BSCRC32 {
    void GenerateCRC(uint32_t& auiCRC, uint32_t auiVal, uint32_t auiSeed);
}

class MemoryManager {
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
public:
    static __forceinline MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMem, bool abAligned);
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
    __forceinline BSTSmartPointer(T* apObj) : pObject(apObj) {
        if (pObject) _InterlockedIncrement(&pObject->iRefCount);
    }
    __forceinline ~BSTSmartPointer() {
        if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0) {
            pObject->Destroy();
        }
    }
    __forceinline BSTSmartPointer& operator=(T* apObj) {
        BSTSmartPointer tmp(apObj);
        if (pObject != tmp.pObject) {
            T* pOld = pObject;
            pObject = tmp.pObject;
            tmp.pObject = pOld;
        }
        return *this;
    }
};

struct BSTScatterTableDefaultKVStorage {};
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class T> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S> struct BSTScatterTableEntry {};
template <class K, class V, class S, class H, class A, unsigned int N> struct BSTScatterTableTraits {};

namespace GameScript {
class FragmentSystem {
public:
    class Fragment {};
    class TerminalFragments;
private:
    void GetOrCreateTerminalFragments(uint32_t auiFormID, BSTSmartPointer<TerminalFragments>& arspFragments);
};
}

template <class Traits>
struct BSTScatterTableBase {
    uint32_t uiPad0;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    void* pSentinel;
    uint64_t uiPad2;
    void* pEntries;
protected:
    bool GetAtImpl(const uint32_t& arKey, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments>& arVal) const;
private:
    void Rehash();
    template <class Fn>
    void KillTable(Fn& afn, bool abFree);
public:
    __forceinline bool GetAt(const uint32_t& arKey, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments>& arVal) const {
        return GetAtImpl(arKey, arVal);
    }
    __forceinline void DoRehash() { Rehash(); }
    template <class Fn>
    __forceinline void ClearTable(Fn& afn, bool abFree) { KillTable<Fn>(afn, abFree); }
};

typedef BSTScatterTableTraits<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::Fragment>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::Fragment>, BSTScatterTableDefaultKVStorage> >, 8> InnerMapTraits;
typedef BSTScatterTableTraits<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, BSTSmartPointer<GameScript::FragmentSystem::TerminalFragments>, BSTScatterTableDefaultKVStorage> >, 8> OuterMapTraits;

extern "C" void BSTScatterTableKernel_NoOpFunctor(const uint32_t&, const BSTSmartPointer<GameScript::FragmentSystem::Fragment>&);
extern "C" bool BSTScatterTableKernel_SetAt_3(void* apTable, void* apEntries, uint32_t auiHash, const uint32_t* apKey, const void* apVal, bool* apOut);

namespace GameScript {
class FragmentSystem::TerminalFragments {
public:
    volatile long iRefCount;
    uint32_t uiPad04;
    uint64_t uiPad08;
    BSTScatterTableBase<InnerMapTraits> kInner;

    __forceinline TerminalFragments() : iRefCount(0) {
        (&kInner.pSentinel)[0] = DAT_14380b258;
        kInner.uiSize = 0;
        kInner.uiFreeCount = 0;
        kInner.uiLastFree = 0;
        kInner.pEntries = 0;
    }
    __forceinline void Destroy() {
        kInner.ClearTable(BSTScatterTableKernel_NoOpFunctor, true);
        MemoryManager::GetSingleton()->Deallocate(this, false);
    }
    static __forceinline void* operator new(size_t auiSize) {
        return MemoryManager::GetSingleton()->Allocate(auiSize, 0, false);
    }
};
}

struct BSAutoMemContext {
    uint32_t uiOld;
    __forceinline BSAutoMemContext(uint32_t uiNew) : uiOld(etMemContextS) { etMemContextS = uiNew; }
    __forceinline ~BSAutoMemContext() { etMemContextS = uiOld; }
};

void GameScript::FragmentSystem::GetOrCreateTerminalFragments(uint32_t auiFormID, BSTSmartPointer<TerminalFragments>& arspFragments) {
    BSTScatterTableBase<OuterMapTraits>* pMap = reinterpret_cast<BSTScatterTableBase<OuterMapTraits>*>(reinterpret_cast<char*>(this) + 0x120);
    if (!pMap->GetAt(auiFormID, arspFragments) || !arspFragments.pObject) {
        BSAutoMemContext memCtx(0x16);
        arspFragments = new TerminalFragments();
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, auiFormID, 0);
        uint32_t uiH = uiHash;
        bool bOut;
        while (!BSTScatterTableKernel_SetAt_3(pMap, pMap->pEntries, uiH, &auiFormID, &arspFragments, &bOut)) {
            pMap->DoRehash();
        }
    }
}
}   // namespace f4m_1412d9080

// @f4 0x1412e0160
// BSTSmartPointerIntrusiveRefCount<GameScript::FragmentSystem::Fragment>::Release   bstsmartpointer.h:428
namespace f4m_1412e0170 {
// An interned engine string: only its destruction is needed here.
// src: RTTI (??1BSFixedString@@QEAA@XZ)
class BSFixedString {
public:
    ~BSFixedString();

    void* data;  // 0x00
};

// src: shared symbol (?Deallocate@MemoryManager@@QEAAXPEAX_N@Z)
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern "C" MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

// A reference-counted object holding two interned strings above its count.
// src: reasoned name (the count at +0x00 and the two string members)
struct RefObject {
    volatile long refCount;  // 0x00
    uint32_t pad004;         // 0x04
    BSFixedString first;     // 0x08
    BSFixedString second;    // 0x10

    void Release();          // src: reasoned name (reference-counted release)

    ~RefObject()
    {
    }
};

// Drops the reference count; on the last reference, destroys the two strings
// and returns the block to the engine heap.  src: reasoned name
void RefObject::Release()
{
    if (this != NULL && _InterlockedDecrement(&refCount) == 0)
    {
        this->~RefObject();

        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        DAT_1438cc980.Deallocate(this, false);
    }
}
}   // namespace f4m_1412e0170
