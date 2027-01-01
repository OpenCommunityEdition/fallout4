#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "TESForm.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x1408bf7a0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1408bf7b0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408bf7b0

// @f4 0x1408bf7f0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1408bf800 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1408bf800

// @f4 0x1408bf890
// CombatPosition::SaveGame   combatpositionmap.cpp:53
namespace f4m_1408bf8a0 {
struct Vector4_1408bf8a0 {
    float x;
    float y;
    float z;
    float w;
};

struct Writer_1408bf8a0 {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t* data;
    uint32_t capacity;
    uint32_t used;
};

void BGSSaveGameBuffer_ExpandBuffer(void* writer, uint32_t size);

void CombatPosition_SaveGame(Vector4_1408bf8a0* value, Writer_1408bf8a0* writer)
{
    float x = value->x;
    float y = value->y;
    float z = value->z;

    uint32_t end = writer->used + 12;
    if (end > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, end);

    float* at = (float*)&writer->data[writer->used];
    at[0] = x;
    at[1] = y;
    at[2] = z;
    writer->used = end;

    float w = value->w;
    end = writer->used + 4;
    if (end > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, end);

    *(float*)&writer->data[writer->used] = w;
    writer->used = end;
}
}   // namespace f4m_1408bf8a0

// @f4 0x1408bf940
// CombatPosition::LoadGame   combatpositionmap.cpp:61
namespace f4m_1408bf950 {
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* src, uint32_t size, uint32_t align);

extern "C" void CombatPosition_LoadGame(void* self, void* writer)
{
    BGSLoadGameBuffer_LoadDataEndian(writer, self, 0xC, 4);
    BGSLoadGameBuffer_LoadDataEndian(writer, reinterpret_cast<uint8_t*>(self) + 0xC, 4, 4);
}
}   // namespace f4m_1408bf950

// @f4 0x1408bf990
// CombatPositionMap::CombatPositionMap   combatpositionmap.cpp:68
namespace f4m_1408bf9a0 {
class CombatPosition;
class CombatPositionMap;
extern "C" CombatPositionMap* DAT_145a5cd58;

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Policy> struct BSTSDMTraits { typedef Policy Storage; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Storage {};
template <class T> class BSTSingletonSDM
    : BSTSingletonSDMBase<BSTSDMTraits<T, BSTSingletonSDMOpStaticBuffer<T>>> {
protected:
    BSTSingletonSDM() { Instance() = static_cast<T*>(this); }

private:
    static T*& Instance();
};

template <> inline CombatPositionMap*& BSTSingletonSDM<CombatPositionMap>::Instance()
{
    return DAT_145a5cd58;
}

class BSReadWriteLock {
    uint32_t writerThread;
    volatile uint32_t lockState;

public:
    BSReadWriteLock();
};

template <class Key, class Value> struct BSTScatterTableEntry;
template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value> class BSTScatterTableKernel
    : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key> {
    typedef BSTScatterTableEntry<Key, Value> Entry;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const Entry* terminator;

protected:
    explicit BSTScatterTableKernel(const Entry* endEntry)
        : uiSize(0), uiFree(0), uiLastFree(0), terminator(endEntry) {}
};

template <class Key, class Value> class BSTDefaultScatterTable : BSTScatterTableKernel<Key, Value> {
    typedef BSTScatterTableEntry<Key, Value> Entry;
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* entries;

protected:
    explicit BSTDefaultScatterTable(const Entry* endEntry)
        : BSTScatterTableKernel<Key, Value>(endEntry), entries(nullptr) {}
};

template <class Key, class Value> struct BSTHashMapTraits {};
template <class Key, class Value> class BSTHashMap
    : BSTHashMapTraits<Key, Value>, BSTDefaultScatterTable<Key, Value> {
public:
    explicit BSTHashMap(const BSTScatterTableEntry<Key, Value>* terminator)
        : BSTDefaultScatterTable<Key, Value>(terminator) {}
};

class CombatPositionMap : public BSTSingletonSDM<CombatPositionMap> {
public:
    class Key;
    CombatPositionMap();

private:
    BSTHashMap<Key, CombatPosition> positions;
    BSReadWriteLock lock;
};

extern "C" const BSTScatterTableEntry<CombatPositionMap::Key, CombatPosition> DAT_143756e10;

// src: PC_PDB_2019 0x1408bf9a0
CombatPositionMap::CombatPositionMap()
    : positions(&DAT_143756e10), lock(BSReadWriteLock())
{
    static_assert(offsetof(CombatPositionMap, lock) == 0x38, "position map lock layout");
}
}   // namespace f4m_1408bf9a0

// @f4 0x1408bf9e0
// CombatPositionMap::~CombatPositionMap   combatpositionmap.cpp:73
namespace f4m_1408bf9f0 {
extern "C" {
    void BSTScatterTableBase_dtor(void* param_rcx);
    extern uint64_t DAT_145a5cd58;
}

void CombatPositionMap_dtor(void* param_rcx)
{
    void* param_rcx_adj = (void*)((uint8_t*)param_rcx + 0x10);
    BSTScatterTableBase_dtor(param_rcx_adj);
    DAT_145a5cd58 = 0;
}
}   // namespace f4m_1408bf9f0

// @f4 0x1408c0750
// CombatPositionMap::ReservePosition   combatpositionmap.cpp:284
namespace f4m_1408c0760 {
// src: PC_PDB_2019 0x1408c0760

namespace BSCRC32 {
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSize) throw();
}

extern SettingT<GameSettingCollection> fCombatPositionRadiusBuffer;

template <unsigned int Bits, unsigned int Shift>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->m_handle = other.m_handle; }
};

class Actor {
public:
    BSPointerHandle<Actor> GetActorHandle() throw();
    float GetRadius() const throw();
};

class BSReadWriteLock {
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
    uint32_t uiThreadID;
    uint32_t uiLockCount;
};

template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

class CombatPosition {
public:
    NiPoint3 Location;
    float fRadius;
};

struct BSTScatterTableDefaultKVStorage {
    template <class K, class V>
    struct Storage {
        K key;
        V value;
    };
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const K& arKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
        return uiHash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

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
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor {
        void operator()(const mapped_type&) {}
    };

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;

    template <class Functor>
    bool SetAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor) throw();
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    uint64_t padAlloc;
    entry_type* pTable;

    template <class Functor>
    bool SetAtImpl(const key_type& arKey, const mapped_type& arValue, Functor& arFunctor) {
        unsigned int uiHash = hash_policy::Hash(arKey);
        while (!this->SetAt(pTable, uiHash, arKey, arValue, arFunctor)) {
            Rehash();
        }
        return true;
    }

    bool SetAtImpl(const key_type& arKey, const mapped_type& arValue) {
        NoOpPreviousValueFunctor functor;
        return SetAtImpl(arKey, arValue, functor);
    }

private:
    void Rehash() throw();
};

template <class K, class V>
struct BSTDefaultScatterTable {
    typedef BSTScatterTableBase<
        BSTScatterTableTraits<
            K,
            V,
            BSTScatterTableDefaultKVStorage,
            BSTScatterTableDefaultHashPolicy<K>,
            BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >,
            8> >
        TableType;
};

template <class K, class V, template <class, class> class TablePolicy>
struct BSTHashMapTraits {
    typedef typename TablePolicy<K, V>::TableType table_type;
};

template <class Traits>
class BSTHashMapBase {
public:
    uint64_t pad00;
    typename Traits::table_type Table;
};

template <class K, class V, template <class, class> class TablePolicy = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, TablePolicy> > {
public:
    bool SetAt(const K& arKey, const V& arValue) {
        return this->Table.SetAtImpl(arKey, arValue);
    }
};

template <class T, class Op>
class BSTSingletonSDM {
    uint8_t pad00;
};

class BSTSingletonSDMOpStaticBuffer {};

class CombatPositionMap : public BSTSingletonSDM<CombatPositionMap, BSTSingletonSDMOpStaticBuffer> {
public:
    enum POSITION {
        POS_0 = 0,
        POS_1 = 1,
        POS_COUNT = 2
    };

    class Key {
    public:
        BSPointerHandle<Actor> hActor;
        POSITION ePosition;
    };

    void ReservePosition(Actor* apActor, NiPoint3 const& arLocation, CombatPositionMap::POSITION aePosition);

    BSTHashMap<CombatPositionMap::Key, CombatPosition, BSTDefaultScatterTable> Map;
    BSReadWriteLock Lock;
};

void CombatPositionMap::ReservePosition(Actor* apActor, NiPoint3 const& arLocation, CombatPositionMap::POSITION aePosition)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(Lock);
    BSPointerHandle<Actor> hactor = apActor->GetActorHandle();
    float radius = apActor->GetRadius();

    CombatPosition pos;
    pos.Location = arLocation;
    pos.fRadius = fCombatPositionRadiusBuffer.uValue.f + radius;

    Key key;
    key.hActor = hactor;
    key.ePosition = aePosition;

    Map.SetAt(key, pos);
}
}   // namespace f4m_1408c0760

// @f4 0x1408c0880
// CombatPositionMap::UnreservePosition   combatpositionmap.cpp:294
namespace f4m_1408c0890 {
// src: reasoned name. What the lookup fills in.
struct LookupScratch {
    void* value;  // 00
};

void* Actor_GetActorHandle(void* key, LookupScratch* scratch);           // looks the key up
void* CombatPositionMap_UnreservePosition(void* owner, void* found, uint32_t flags);    // handles what was found

// src: reasoned name. Looks the key up and hands the result to the owner with the flags.
void* CombatPositionMap_UnreservePosition_2(void* owner, void* key, uint32_t flags)
{
    LookupScratch scratch;
    return CombatPositionMap_UnreservePosition(owner, Actor_GetActorHandle(key, &scratch), flags);
}
}   // namespace f4m_1408c0890

// @f4 0x1408c1780
// CombatPositionMap::LoadGame   combatpositionmap.cpp:605
namespace f4m_1408c1790 {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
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
        BSCRC32::GenerateCRC(hash, *reinterpret_cast<const unsigned __int64*>(&key), 0);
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

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1408c2b90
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

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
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
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

extern uint32_t BSUntypedPointerHandle_hNull;

class TESForm {
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
    uint8_t unk08[0x18];
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    bool IsHandleValid() const { return (m_uiRefCount & 0x3ff) != 0; }
    uint32_t GetHandleIndex() const { return m_uiRefCount >> 11; }
    uint32_t m_uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

struct HandleEntry {
    uint32_t m_flags;
    BSHandleRefObject* m_pointer;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() { m_handle.m_handle = BSUntypedPointerHandle_hNull; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}
    BSPointerHandle& operator=(const BSPointerHandle& other) { m_handle = other.m_handle; return *this; }
    bool IsValid() const {
        const uint32_t index = m_handle.m_handle & 0x1fffff;
        const HandleEntry& entry = BSPointerHandleManager_HandleEntries[index];
        if ((entry.m_flags & 0x4000000) && !((entry.m_flags ^ m_handle.m_handle) & 0x3e00000))
            return entry.m_pointer->GetHandleIndex() == index;
        return false;
    }
    Handle m_handle;
};

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apPointer);
    static BSPointerHandle<T> GetHandle(T* apPointer) {
        if (!apPointer || apPointer->IsHandleValid())
            return CreateHandle(apPointer);
        return BSPointerHandle<T>();
    }
};

typedef BSPointerHandle<Actor> ActorHandle;

class BGSLoadGameBuffer {
public:
    uint32_t LoadVariableSizedValue();
    bool LoadFormID(uint32_t& arFormID);
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

inline ActorHandle LoadActorHandle(BGSLoadGameBuffer* apBuffer)
{
    uint32_t uiformID = 0;
    apBuffer->LoadFormID(uiformID);
    Actor* pactor = dynamic_cast<Actor*>(TESForm::GetFormByNumericID(uiformID));
    return BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(pactor);
}

class CombatPosition {
public:
    float fX;
    float fY;
    float fZ;
    float fTime;
};

class CombatPositionMap {
public:
    class Key {
    public:
        Key() : uiIndex(0) {}
        bool operator==(const Key& o) const { return hActor.m_handle.m_handle == o.hActor.m_handle.m_handle && uiIndex == o.uiIndex; }
        ActorHandle hActor;
        uint32_t uiIndex;
    };

    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint64_t unk00;
    BSTHashMap<Key, CombatPosition, BSTDefaultScatterTable> Map;
    uint64_t Lock;
};

// src: PC_PDB_2019 0x1408c1790
void CombatPositionMap::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    uint32_t uicount = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t i = 0; i < uicount; ++i) {
        Key positionKey;
        positionKey.hActor = LoadActorHandle(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&positionKey.uiIndex, sizeof(positionKey.uiIndex), sizeof(positionKey.uiIndex));
        CombatPosition position;
        apLoadGameBuffer->LoadDataEndian(&position.fX, sizeof(float) * 3, sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&position.fTime, sizeof(position.fTime), sizeof(position.fTime));
        if (positionKey.hActor.IsValid())
            Map.SetAt(positionKey, position);
    }
}
}   // namespace f4m_1408c1790

// @f4 0x1408c1a20
// CombatPositionMap::CalculateLOFRadius   combatpositionmap.cpp:479
namespace f4m_1408c1a30 {
extern float DAT_142c4b1a0;  // the scale

float Actor_GetWidth(void* object);  // the measured value

// src: reasoned name (the first parameter is the unused owner). Returns the object's value scaled by DAT_142c4b1a0.
float CombatPositionMap_CalculateLOFRadius(void* owner, void* object)
{
    return Actor_GetWidth(object) * DAT_142c4b1a0;
}
}   // namespace f4m_1408c1a30

// @f4 0x1408c1c70
// CombatPositionMap::CalculatePositionRadius   combatpositionmap.cpp:517
namespace f4m_1408c1c80 {
extern float DAT_143720168;
extern "C" float Actor_GetRadius(void* target);

float CombatPositionMap_CalculatePositionRadius(void*, void* target)
{
    float value = Actor_GetRadius(target);
    return DAT_143720168 + value;
}
}   // namespace f4m_1408c1c80

// @f4 0x1408c1cc0
// CombatPositionMap::CheckReservedActorValid   combatpositionmap.cpp:534
namespace f4m_1408c1cd0 {
uint8_t Actor_IsInCombatWithActor(void*, void*);

bool CombatPositionMap_CheckReservedActorValid(void*, void* object, void* object2)
{
    if (object2 != 0) {
        if (object2 != object) {
            if (Actor_IsInCombatWithActor(object, object2) == 0) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_1408c1cd0

// @f4 0x1408c2080
// CombatPositionTracker::SaveGame   combatpositionmap.cpp:689
namespace f4m_1408c2090 {
struct HandleObject
{
    virtual ~HandleObject();
    virtual void DeleteThis();
    long referenceCountAndFlags;

    void Release()
    {
        const unsigned referenceMask = 0x3ff;
        if ((_InterlockedDecrement(&referenceCountAndFlags) & referenceMask) == 0)
            DeleteThis();
    }
};

struct Actor
{
    void* formDispatch;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint64_t formState;
    HandleObject handleObject;
};

struct ActorHandle
{
    uint32_t id;
};

struct SaveWriter;
struct PositionTracker;

bool BSPointerHandleManagerInterface_GetSmartPointer(const ActorHandle* handle, Actor** actor);
void BGSSaveGameBuffer_SaveFormID(SaveWriter* writer, Actor* actor, unsigned flags);
void CombatObjectT_SaveGame(PositionTracker* tracker, SaveWriter* writer);

struct PositionTracker
{
    void* dispatch;
    uint64_t trackerState;
    ActorHandle actorHandle;

    void CombatPositionTracker_SaveGame(SaveWriter* writer);
};

void PositionTracker::CombatPositionTracker_SaveGame(SaveWriter* writer)
{
    CombatObjectT_SaveGame(this, writer);
    ActorHandle handle = actorHandle;
    Actor* resolvedActor = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&handle, &resolvedActor);

    Actor* actor = resolvedActor;
    BGSSaveGameBuffer_SaveFormID(writer, actor, 0);
    if (actor)
        actor->handleObject.Release();
}
}   // namespace f4m_1408c2090

// @f4 0x1408c2100
// CombatPositionTracker::LoadGame   combatpositionmap.cpp:698
namespace f4m_1408c2110 {
// src: PC_PDB_2019 0x1408c2110 (CombatPositionTracker::LoadGame, Game/AI/Combat/CombatPositionMap.cpp)
// After the base class has read its state, read the tracked actor's handle and, when that actor has a combat
// controller, register again for the path-state and movement events the tracker listens to.

// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSHandleRefObject: the low 10 bits of the count are references)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(NiPointer&& arPointer)
    {
        T* p = arPointer.m_pObject;
        arPointer.m_pObject = 0;
        m_pObject = p;
        return *this;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle Untyped;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

class BGSLoadGameBuffer
{
public:
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);
};

class CombatPtr
{
public:
    CombatPtr* CombatPtr_ctor(void* apObject);

    void* pThread;
    void* pObject;
};

class CombatDelegateBase
{
public:
    CombatPtr Ptr;  // 00
};

template <class Event>
class CombatDelegate : public CombatDelegateBase
{
public:
    void (*pFunction)(const CombatPtr&, const Event&);  // 10
};

class CombatPositionTracker;

class CombatEventSource
{
protected:
    void Register(unsigned int auiEventID, const CombatDelegateBase& arDelegate);

    friend class CombatPositionTracker;
};

class CombatController : public CombatEventSource
{
};

class Actor : public TESForm, public BSHandleRefObject
{
public:
    char unk30[0x328 - 0x30];
    CombatController* pCombatController;  // 328
};

// Reasoned: looks an actor up through its handle; the reference it took is held by spActor.
struct ActorLookup
{
    ActorLookup(BSPointerHandle<Actor> ahActor)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spActor);
        pActor = spActor;
    }

    NiPointer<Actor> spActor;   // 00
    Actor* pActor;              // 08
};

// Reasoned: keeps an actor looked up through its handle alive while it is used.
struct ActorReferenceLock
{
    ActorReferenceLock(BSPointerHandle<Actor> ahActor)
    {
        ActorLookup lookup(ahActor);
        pActor = lookup.pActor;
        spActor = static_cast<NiPointer<Actor>&&>(lookup.spActor);
    }

    NiPointer<Actor> spActor;   // 00
    Actor* pActor;              // 08
};

namespace CombatDelegateUtilities
{
    template <class T, class R, class A>
    class CombatDelegateFactory1
    {
    public:
        template <R (T::*FUNC)(A)>
        static void EvaluateFunction(const CombatPtr& arPtr, A arg);
    };
}

class CombatPathStateChangeEvent;
class CombatMovementEvent;

extern unsigned int CombatEventT_uiEventID;  // CombatPathStateChangeEvent's combat event ID
extern unsigned int CombatEventT_uiEventID_2;  // CombatMovementEvent's combat event ID

class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* pUnknown08;
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;

template <class Base, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public Base
{
public:
    virtual void LoadGame(LoadBuffer* apLoadGameBuffer);
};

class CombatPositionTracker
    : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) throw();

    void ProcessEvent(const CombatPathStateChangeEvent& arEvent);
    void ProcessEvent(const CombatMovementEvent& arEvent);

    BSPointerHandle<Actor> hActor;  // 10
};

void CombatPositionTracker::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) throw()
{
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadFormID(hActor);

    ActorReferenceLock spactor(hActor);
    if (spactor.pActor && spactor.pActor->pCombatController)
    {
        CombatDelegate<CombatPathStateChangeEvent> pathDelegate;
        pathDelegate.Ptr.CombatPtr_ctor(this);
        pathDelegate.pFunction = &CombatDelegateUtilities::CombatDelegateFactory1<CombatPositionTracker, void, const CombatPathStateChangeEvent&>::EvaluateFunction<&CombatPositionTracker::ProcessEvent>;
        spactor.pActor->pCombatController->Register(CombatEventT_uiEventID, pathDelegate);

        CombatDelegate<CombatMovementEvent> movementDelegate;
        movementDelegate.Ptr.CombatPtr_ctor(this);
        movementDelegate.pFunction = &CombatDelegateUtilities::CombatDelegateFactory1<CombatPositionTracker, void, const CombatMovementEvent&>::EvaluateFunction<&CombatPositionTracker::ProcessEvent>;
        spactor.pActor->pCombatController->Register(CombatEventT_uiEventID_2, movementDelegate);
    }
}
}   // namespace f4m_1408c2110

// @f4 0x1408c2200
// CombatPositionTracker::GetObjectType   combatpositionmap.cpp:682
namespace f4m_1408c2210 {
extern uint32_t DAT_145a5cf34;
extern const char DAT_142d0f7a8[];
extern uint32_t DAT_145a5cf30;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatPositionTracker_GetObjectType()
{
    if ((DAT_145a5cf34 & 1) == 0) {
        DAT_145a5cf34 |= 1;
        DAT_145a5cf30 = CombatObjectBase_GenerateClassType(DAT_142d0f7a8);
    }
    return DAT_145a5cf30;
}
}   // namespace f4m_1408c2210

// @f4 0x1408c2280
// <lambda_183adfb86279ef46929eaefd6eddf79d>::operator()   combatpathingrequest.h:70
namespace f4m_1408c2290 {
struct Node_1408c2290
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1408c2290* a_node, Node_1408c2290* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_1408c2290
{
    Node_1408c2290* node;
};

uint32_t lambda_183adfb8_op_call(NodeRef_1408c2290* a_this, Node_1408c2290* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1408c2290

// @f4 0x1408c22f0
// <lambda_ed91ea8ffed691f066bf0c6abe94e573>::operator()   combatpathingrequest.h:71
namespace f4m_1408c2300 {
struct Node_1408c2300
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1408c2300* a_node, Node_1408c2300* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_1408c2300
{
    Node_1408c2300* node;
};

uint32_t lambda_ed91ea8f_op_call(NodeRef_1408c2300* a_this, Node_1408c2300* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1408c2300

// @f4 0x1408c2360
// <lambda_84a3d0a858fa78c6f1dc3fd363f88f15>::operator()   combatpathingrequest.h:72
namespace f4m_1408c2370 {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** CombatMathUtilities_pCheckIntersectionFunctionArray;  // a collision pair dispatch table, indexed by the two shape types

// src: reasoned name. The head of a collision shape: its type index at +2 and flags at +3.
struct CollisionShapeHeader {
    uint16_t unk00;  // 00
    uint8_t type;    // 02
    uint8_t flags;   // 03
};

// src: reasoned name. A query holding the shape tested against.
struct CollisionPairQuery {
    CollisionShapeHeader* other;  // 00
};

// Looks up the pair handler for the two shape types and asks it about the pair.
inline bool Handle_145a5cf50(CollisionShapeHeader* shape, CollisionShapeHeader* other)
{
    return reinterpret_cast<bool (*)(CollisionShapeHeader*, CollisionShapeHeader*)>(
        CombatMathUtilities_pCheckIntersectionFunctionArray[shape->type][other->type])(shape, other);
}

// src: reasoned name (one instance of a collision filter template). 1 unless the shape takes part (flag 0x80) and the pair handler disagrees with its expected answer (flag bit 0).
uint32_t lambda_84a3d0a8_op_call(CollisionPairQuery* query, CollisionShapeHeader* shape)
{
    if (shape->flags & 0x80) {
        if (Handle_145a5cf50(shape, query->other) != (shape->flags & 1)) {
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_1408c2370

// @f4 0x1408c23d0
// <lambda_522c9eb88a9daa13a9fb81cd1238e5b2>::operator()   combatpositionmap.cpp:599
namespace f4m_1408c23e0 {
class BGSSaveGameBuffer;
class CombatPosition;
class TESForm;
uint64_t lambda_522c9eb8_op_call(uint64_t *a1,uint32_t *a2,uint8_t *a3);
class BGSSaveGameBuffer {
public:
    void SaveFormID(TESForm const *, unsigned int);
    void SaveDataEndian(void const *, unsigned int, unsigned int, unsigned int);
};
class CombatPosition {
public:
    void SaveGame(BGSSaveGameBuffer *) const;
};

bool BSPointerHandleManagerInterface_GetSmartPointer(uint8_t *, uint8_t *);

// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

uint64_t lambda_522c9eb8_op_call(uint64_t *a1,uint32_t *a2,uint8_t *a3)
{
    uint8_t *self;
    struct { uint8_t *v; } w_v3;
    uint32_t home_8;
    uint8_t *home_10;

    home_8 = *a2;
    self = *(uint8_t **)*a1;
    home_10 = (uint8_t *)0x0;
    BSPointerHandleManagerInterface_GetSmartPointer((uint8_t *)&home_8, (uint8_t *)&home_10);
    w_v3.v = home_10;
    ((BGSSaveGameBuffer *)(self))->SaveFormID((TESForm const *)(home_10), 0);
    if (w_v3.v != (uint8_t *)0x0) {
        DecRefCount(w_v3.v + 0x20);
    }
    ((BGSSaveGameBuffer *)(*(uint8_t **)*a1))->SaveDataEndian((void const *)((uint8_t *)(a2 + 1)), 4, 4, 0);
    ((CombatPosition *)(a3))->SaveGame((BGSSaveGameBuffer *)(*(uint8_t **)*a1));
    return 1;
}
}   // namespace f4m_1408c23e0

// @f4 0x1408c24a0
// <lambda_6450b810d50690e3358abde7586319be>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1408c24b0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_6450b810_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408c24b0

// @f4 0x1408c2520
// <lambda_62b0af7d1a45bbbc93095cda73f78e72>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1408c2530 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_62b0af7d_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408c2530

// @f4 0x1408c25b0
// <lambda_aa1eb00c8eb87ffd4a87cbbd5e8d054f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1408c25c0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_aa1eb00c_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1408c25c0

// @f4 0x1408c25d0
// <lambda_aa1eb00c8eb87ffd4a87cbbd5e8d054f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1408c25e0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_aa1eb00c(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1408c25e0

// @f4 0x1408c2620
// <lambda_b0cc88739e7e64d0236b6d8d7a2e6ef9>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1408c2630 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b0cc8873_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1408c2630

// @f4 0x1408c2670
// <lambda_b0cc88739e7e64d0236b6d8d7a2e6ef9>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1408c2680 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b0cc8873(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1408c2680

// @f4 0x1408c2770
// BSTScatterTableKernel<BSTScatterTableTraits<CombatPositionMap::Key,CombatPosition,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<CombatPositionMap::Key>,BSTScatterTableHeapAllocator<   bstscattertable.h:606
namespace f4m_1408c2780 {
struct ScatterKey
{
    uint32_t low;   // 00
    uint32_t high;  // 04
};

struct ScatterEntry
{
    ScatterKey key;       // 00
    uint64_t value;       // 08
    uint64_t extra;       // 10
    ScatterEntry* next;   // 18
};

struct ScatterTable
{
    uint32_t unk00;           // 00
    uint32_t capacity;        // 04
    uint32_t freeCount;       // 08
    uint32_t unk0C;           // 0C
    ScatterEntry* sentinel;   // 10

    bool BSTScatterTableKernel_ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key);
};

// Removes the entry with the given key from its bucket chain; returns whether one was found.
bool ScatterTable::BSTScatterTableKernel_ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key)
{
    bool removed = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (entry->next) {
            ScatterEntry* previous = 0;
            do {
                if (entry->key.low == key.low && entry->key.high == key.high) {
                    ScatterEntry* end = sentinel;
                    removed = true;
                    if (entry->next == end) {
                        if (previous)
                            previous->next = end;
                        entry->next = 0;
                    } else {
                        ScatterEntry* next = entry->next;
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1408c2780

// @f4 0x1408c2840
// CombatDelegateUtilities::CombatDelegateFactory1<CombatPositionTracker,void,CombatMovementEvent const &>::CreateDelegate<&CombatPositionTracker::ProcessEvent>   combatdelegate.h:88
namespace f4m_1408c2850 {
void CombatPtr_ctor(void*);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction(void);

struct Object {
    uint8_t pad0[0x10];
    void* vtable;
};

void* CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate(void* apArg1)
{
    CombatPtr_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->vtable = &CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction;
    return apArg1;
}
}   // namespace f4m_1408c2850

// @f4 0x1408c2870
// CombatDelegateUtilities::CombatDelegateFactory1<CombatPositionTracker,void,CombatPathStateChangeEvent const &>::CreateDelegate<&CombatPositionTracker::ProcessEvent>   combatdelegate.h:88
namespace f4m_1408c2880 {
void CombatPtr_ctor(void*);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_2(void);

struct Object {
    uint8_t pad0[0x10];
    void* vtable;
};

void* CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_2(void* apArg1)
{
    CombatPtr_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->vtable = &CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_2;
    return apArg1;
}
}   // namespace f4m_1408c2880

// @f4 0x1408c28a0
// CombatDelegateUtilities::CombatDelegateFactory1<CombatPositionTracker,void,CombatMovementEvent const &>::EvaluateFunction<&CombatPositionTracker::ProcessEvent>   combatdelegate.h:88
namespace f4m_1408c28b0 {
struct Arg1;

struct Member8_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned __int64 u0;
	Member8_Arg1 k8;
};

extern unsigned __int64 DAT_145a5cd58;
void CombatPtr_GetObjectA();
void CombatPositionMap_ReservePosition(unsigned __int64, unsigned __int64, void*, unsigned int);

void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction(void*, Arg1* apArg1)
{
	CombatPtr_GetObjectA();
	CombatPositionMap_ReservePosition(DAT_145a5cd58, apArg1->u0, &apArg1->k8, 0);
}
}   // namespace f4m_1408c28b0

// @f4 0x1408c28d0
// CombatDelegateUtilities::CombatDelegateFactory1<CombatPositionTracker,void,CombatPathStateChangeEvent const &>::EvaluateFunction<&CombatPositionTracker::ProcessEvent>   combatdelegate.h:88
namespace f4m_1408c28e0 {
void CombatPositionTracker_ProcessEvent(void*, void*);
void* CombatPtr_GetObjectA(void*, void*);

void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_2(void* apArg1, void* apArg2)
{
    void* result = CombatPtr_GetObjectA(apArg1, apArg2);
    CombatPositionTracker_ProcessEvent(result, apArg2);
}
}   // namespace f4m_1408c28e0

// @f4 0x1408c2900
// BSTScatterTableBase<BSTScatterTableTraits<CombatPositionMap::Key,CombatPosition,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<CombatPositionMap::Key>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:1505
namespace f4m_1408c2910 {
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

// The map of combat positions.  src: modding community (Buffout 4 PDB, name)
class CombatPositionMap {
public:
    // The key of a combat position.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (8 bytes)
    struct Key {
        uint32_t data[2];
    };
};

// A combat position.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct CombatPosition {
    uint32_t data[4];
};

// A hash table: combat position keys to positions.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class PositionTable {
public:
    struct Entry {
        CombatPositionMap::Key key;
        CombatPosition value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_522c9eb88a9daa13a9fb81cd1238e5b2_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_522c9eb88a9daa13a9fb81cd1238e5b2_: the work done on each position (its type has no name in C++).
struct Work522c9eb8 {
    // _lambda_522c9eb88a9daa13a9fb81cd1238e5b2_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult lambda_522c9eb8_op_call(CombatPositionMap::Key& key, CombatPosition& value);

    BSContainer::ForEachResult operator()(CombatPositionMap::Key& key, CombatPosition& value) { return lambda_522c9eb8_op_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void PositionTable::BSTScatterTableBase_ForEachImpl<Work522c9eb8>(Work522c9eb8& functor)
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
}   // namespace f4m_1408c2910

// @f4 0x1408c2d60
// BSTScatterTableBase<BSTScatterTableTraits<CombatPositionMap::Key,CombatPosition,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<CombatPositionMap::Key>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:1058
namespace f4m_1408c2d70 {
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
}   // namespace f4m_1408c2d70

// @f4 0x1408c2e00
// AutoRegisterCombatObject<CombatPositionTracker>::AutoRegisterCombatObject<CombatPositionTracker>   combatobject.h:106
namespace f4m_1408c2e10 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d0f810;
extern char DAT_142d0f850;
extern unsigned int DAT_145a5cf30;
extern unsigned int DAT_145a5cf34;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_2(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_2(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_ctor(Registrant* object)
{
    if ((DAT_145a5cf34 & 1) == 0) {
        DAT_145a5cf34 |= 1;
        DAT_145a5cf30 = CombatObjectBase_GenerateClassType("CombatPositionTracker");
    }
    unsigned int handle;
    unsigned int id = DAT_145a5cf30;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d0f810;
    Manager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_2(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_2(manager);
    }
    object->vtable = &DAT_142d0f850;
    return object;
}
}   // namespace f4m_1408c2e10

// @f4 0x1408c3130
// CombatDelegate<void __cdecl(CombatMovementEvent const &)>::CombatDelegate<void __cdecl(CombatMovementEvent const &)>   combatdelegate.h:87
namespace f4m_1408c3140 {
extern "C" {
    void CombatPtr_ctor(void* param);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
    uint64_t unk_field_3;
};

TargetObject* CombatDelegate_ctor(TargetObject* self, void* unk_arg1, void* unk_arg2) {
    CombatPtr_ctor(self);
    ((TargetObject*)self)->unk_field_2 = unk_arg2;
    return self;
}
}   // namespace f4m_1408c3140

// @f4 0x1408c3660
// AutoRegisterCombatObject<CombatPositionTracker>::`scalar deleting destructor'
namespace f4m_1408c3670 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCombatObject_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1408c3670

// @f4 0x1408c37f0
// CombatPositionTracker::`scalar deleting destructor'
namespace f4m_1408c3800 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CombatPositionTracker_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPositionTracker_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CombatPositionTracker_dtor(apArg1, apArg2);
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
}   // namespace f4m_1408c3800

// @f4 0x1408c3980
// BSTDerivedCreator<CombatPositionTracker,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_1408c3990 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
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

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile NiRefObject_ms_uiObjects;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

// A counted pointer to a NiRefObject.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T>
struct NiPointer {
    NiPointer() : object(0) {}

    T* object;
};

// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// Tracks where a combat target was.  src: RTTI (vtable name); layout src: reasoned
class CombatPositionTracker : public CombatObjectBase {
public:
    CombatPositionTracker()
    {
    }
    ~CombatPositionTracker();

    Counter count;
};

// Allocates and constructs a new CombatPositionTracker.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatPositionTracker, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x18, 0, false);  // sizeof(CombatPositionTracker)
    return memory ? new (memory) CombatPositionTracker : 0;
}
}   // namespace f4m_1408c3990

// @f4 0x1408c3c50
// CombatPositionTracker::GetClassType   combatpositionmap.h:101
namespace f4m_1408c3c60 {
extern uint32_t DAT_145a5cf34;
extern const char DAT_142d0f7a8[];
extern uint32_t DAT_145a5cf30;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatPositionTracker_GetClassType()
{
    if ((DAT_145a5cf34 & 1) == 0) {
        DAT_145a5cf34 |= 1;
        DAT_145a5cf30 = CombatObjectBase_GenerateClassType(DAT_142d0f7a8);
    }
    return DAT_145a5cf30;
}
}   // namespace f4m_1408c3c60

// @f4 0x1408c3da0
// CombatMovementEvent::QActor   combatevents.h:137
namespace f4m_1408c3db0 {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatMovementEvent_QActor(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace f4m_1408c3db0

// @f4 0x1408c3db0
// CombatPositionMap::Key::QActor   combatpositionmap.h:54
namespace f4m_1408c3dc0 {
// A four-byte value returned through memory.
struct Value_1408c3dc0
{
    Value_1408c3dc0(const Value_1408c3dc0& other) : value(other.value) {}

    uint32_t value;
};

struct Object_1408c3dc0
{
    Value_1408c3dc0 CombatPositionMap_Key_QActor() const;

    Value_1408c3dc0 value; // 0x00
};

// Returns a copy of the value.
Value_1408c3dc0 Object_1408c3dc0::CombatPositionMap_Key_QActor() const
{
    return value;
}
}   // namespace f4m_1408c3dc0

// @f4 0x1408c3dc0
// PlayerCharacter::QBulletAutoAim   playercharacter.h:1094
namespace f4m_1408c3dd0 {
// src: reasoned name. An owner with an embedded member at +0x720.
struct MemberOwner720 {
    char unk00[0x720];
    char member[1];  // 720
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* PlayerCharacter_QBulletAutoAim(MemberOwner720* owner)
{
    return owner->member;
}
}   // namespace f4m_1408c3dd0

// @f4 0x1408c3f20
// CombatInventory::QRawMaxRange   combatinventory.h:126
namespace f4m_1408c3f30 {
struct Record_1408c3f30 { unsigned char unknown[0x1b0]; float first; float unknown2[2]; float second; };

float CombatInventory_QRawMaxRange(const Record_1408c3f30* self)
{
    return self->first - self->second;
}
}   // namespace f4m_1408c3f30

// @f4 0x1408c4180
// BSTScatterTableKernel<BSTScatterTableTraits<CombatPositionMap::Key,CombatPosition,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<CombatPositionMap::Key>,BSTScatterTableHeapAllocator<   bstscattertable.h:370
namespace f4m_1408c4190 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_3(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_1408c4190

// @f4 0x142a727e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a727f0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a727f0

// @f4 0x142a72810
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a72820 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a72820

// @f4 0x142a72820
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a72830 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a72830

// @f4 0x142a72830
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a72840 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a72840

// @f4 0x142a72840
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a72850 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a72850

// @f4 0x142a72850
// `dynamic initializer for 'CombatEventT<CombatMovementEvent>::uiEventID''   combatevent.inl:23
namespace f4m_142a72860 {
extern uint32_t DAT_145a594e0;
extern uint32_t CombatEventT_uiEventID_2;

void init_uiEventID()
{
    uint32_t value = DAT_145a594e0;
    CombatEventT_uiEventID_2 = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a72860

// @f4 0x142a72870
// `dynamic initializer for 'CombatEventT<CombatPathStateChangeEvent>::uiEventID''   combatevent.inl:23
namespace f4m_142a72880 {
extern uint32_t DAT_145a594e0;
extern uint32_t CombatEventT_uiEventID;

void init_uiEventID_2()
{
    uint32_t value = DAT_145a594e0;
    CombatEventT_uiEventID = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a72880

// @f4 0x142a72930
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a72940 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a72940

// @f4 0x142a729a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a729b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a729b0

// @f4 0x142a729c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a729d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a729d0

// @f4 0x142a729e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a729f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a729f0

// @f4 0x142a72a00
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a72a10 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a72a10

// @f4 0x142a72a20
// `anonymous namespace'::`dynamic initializer for 'registerCombatPositionTracker''   combatpositionmap.cpp:39
namespace f4m_142a72a30 {
extern unsigned char DAT_145a5cef0[];
void AutoRegisterCombatObject_ctor(void*);
void atexit_f(void (*)());
void destroy_registerCombatPositionTracker();

void init_registerCombatPositionTracker()
{
    AutoRegisterCombatObject_ctor(DAT_145a5cef0);
    atexit_f(destroy_registerCombatPositionTracker);
}
}   // namespace f4m_142a72a30

// @f4 0x142a72a40
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a72a50 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a5cf24;
extern float DAT_145a5cf28;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a5cf24 = fBS2HkScaleSC_f;
	DAT_145a5cf28 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a72a50

// @f4 0x142a72a70
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a72a80 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a5cf14;
extern float DAT_145a5cf18;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a5cf14 = fHk2BSScaleSC;
	DAT_145a5cf18 = fHk2BSScaleSC;
}
}   // namespace f4m_142a72a80

// @f4 0x142bc5b20
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc5b30 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bc5b30() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc5b30

// @f4 0x142bc5b80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc5b90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc5b90

// @f4 0x142bc5b90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc5ba0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bc5ba0

// @f4 0x142bc5ba0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc5bb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc5bb0

// @f4 0x142bc5bf0
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatPositionTracker''
namespace f4m_142bc5c00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145a5cef0;

void destroy_registerCombatPositionTracker()
{
    DAT_145a5cef0 = &DAT_142d096b8;
}
}   // namespace f4m_142bc5c00
