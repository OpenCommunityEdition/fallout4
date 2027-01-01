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
