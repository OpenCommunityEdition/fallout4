#include "f4_common.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1406800e0
// BSFaceGenModelMap::GetAt   bsfacegenmodelmap.cpp:92
namespace f4m_1406800f0 {
// BSFaceGenModelMap::GetAt (0x1406800f0): finds a cached face model by name and marks it used.

// A key string built for the lookup through the engine's BSFixedString constructor and destructor.
class KeyString : public BSFixedString
{
public:
    KeyString() {}
    ~KeyString() { BSFixedString_dtor(); }

    KeyString* BSFixedString_ctor(const char* apString);   // BSFixedString::BSFixedString(const char*), returns this
    void BSFixedString_dtor();                       // BSFixedString::~BSFixedString()
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    volatile unsigned int uiWriterThread;
    volatile unsigned int uiLockValue;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& rhs)
    {
        T* pOld = m_pObject;
        if (pOld != rhs.m_pObject)
        {
            T* pNew = rhs.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};


class BSFaceGenModel : public NiRefObject
{
};

template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTScatterTable
{
public:
    typedef BSTScatterTableEntry<Key, Value> entry_type;

    __forceinline entry_type* FindImpl(const Key& kKey, unsigned int uiHash) const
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

    __forceinline bool GetValue(const Key& kKey, Value& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

class BSFaceGenModelMap
{
public:
    // a map entry: the model, and when it was last handed out
    class Entry : public NiRefObject
    {
    public:
        NiPointer<BSFaceGenModel> spModel;          // 10
        volatile __int64 iLastAccessTime;           // 18

        void Touch() { _InterlockedCompareExchange64(&iLastAccessTime, GetTickCount64(), iLastAccessTime); }
    };

    virtual ~BSFaceGenModelMap();

    bool GetAt(const char* apcKey, NiPointer<BSFaceGenModel>& aspModel);
    __forceinline bool GetEntry(const BSFixedString& kName, NiPointer<Entry>& rspEntry) const
    {
        BSAutoReadLock kLocker(&Lock);
        return Map.GetValue(kName, rspEntry);
    }

    BSTScatterTable<BSFixedString, NiPointer<Entry> > Map;      // 08
    mutable BSReadWriteLock Lock;                               // 30
    bool bHasFaceGenData;                                       // 38
};

// src: PC_PDB_2019 0x1406800f0
bool BSFaceGenModelMap::GetAt(const char* apcKey, NiPointer<BSFaceGenModel>& aspModel)
{
    bool bResult = false;
    if (apcKey && *apcKey)
    {
        NiPointer<Entry> spEntry;
        bool bFound;
        {
            KeyString kKey;
            bFound = GetEntry(*kKey.BSFixedString_ctor(apcKey), spEntry);
        }
        if (bFound)
        {
            spEntry->Touch();
            aspModel = spEntry->spModel;
            bHasFaceGenData = true;
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1406800f0

// @f4 0x140680250
// BSFaceGenModelMap::GetAt   bsfacegenmodelmap.cpp:112
namespace f4m_140680260 {
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    bool operator==(const BSFixedString& rhs) const { return pString == rhs.pString; }

    const char* pString;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    volatile unsigned int uiWriterThread;
    volatile unsigned int uiLockValue;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& rhs)
    {
        T* pOld = m_pObject;
        if (pOld != rhs.m_pObject)
        {
            T* pNew = rhs.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& rhs);

    T* pObject;
};

class BSFaceGenModelMeshData;

class BSFaceGenModel : public NiRefObject
{
public:
    BSTSmartPointer<BSFaceGenModelMeshData> spMeshData;
};

template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTScatterTable
{
public:
    typedef BSTScatterTableEntry<Key, Value> entry_type;

    __forceinline entry_type* FindImpl(const Key& kKey, unsigned int uiHash) const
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

    __forceinline bool GetValue(const Key& kKey, Value& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pString, 0);
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

class BSFaceGenModelMap
{
public:
    // a map entry: the model, kept alive while it is handed out
    class Entry : public NiRefObject
    {
    public:
        NiPointer<BSFaceGenModel> spModel;
    };

    virtual ~BSFaceGenModelMap();

    bool GetAt(const char* apName, NiPointer<BSFaceGenModel>& rspModel, BSTSmartPointer<BSFaceGenModelMeshData>& rspMeshData) const;
    __forceinline bool GetEntry(const BSFixedString& kName, NiPointer<Entry>& rspEntry) const
    {
        BSAutoReadLock kLocker(&kLock);
        return kMap.GetValue(kName, rspEntry);
    }

    BSTScatterTable<BSFixedString, NiPointer<Entry> > kMap;
    mutable BSReadWriteLock kLock;
};

// src: PC_PDB_2019 0x140680260
bool BSFaceGenModelMap::GetAt(const char* apName, NiPointer<BSFaceGenModel>& rspModel, BSTSmartPointer<BSFaceGenModelMeshData>& rspMeshData) const
{
    bool bResult = false;
    if (apName && *apName)
    {
        NiPointer<Entry> spEntry;
        bool bFound = GetEntry(BSFixedString(apName), spEntry);
        if (bFound)
        {
            rspModel = spEntry->spModel;
            rspMeshData = rspModel->spMeshData;
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140680260

// @f4 0x1406803c0
// BSFaceGenModelMap::RemoveAllUnusedModels   bsfacegenmodelmap.cpp:131
namespace f4m_1406803d0 {
class BSReadWriteLock {
  unsigned writerThread;
  volatile unsigned lockCount;

public:
  void UnlockWrite();
};
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *);
class BSWriteLockGuard {
  BSReadWriteLock *lock;

public:
  BSWriteLockGuard(BSReadWriteLock &l) : lock(&l) { BSReadWriteLock_LockForWrite(lock); }
  ~BSWriteLockGuard() {
    if (lock)
      lock->UnlockWrite();
  }
};

class BSFixedString {
public:
  const char *data;
  ~BSFixedString();
};
extern BSFixedString &BSFixedString_op_assign(BSFixedString *self,
                                    const BSFixedString &aRhs);
extern void BSCRC32_GenerateCRC(unsigned &aiCRC, unsigned __int64 auiData,
                          unsigned aInitialValue);

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long references;
  void AddRef() { _InterlockedIncrement(&references); }
  void Release() {
    unsigned count = _InterlockedDecrement(&references);
    if (!count)
      DeleteThis();
  }
};
template <class T> class NiPointer {
  T *ptr;

public:
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    T *old = ptr;
    if (old)
      old->Release();
  }
  T *get() const { return ptr; }
  void set(T *next) {
    if (ptr != next) {
      T *old = ptr;
      ptr = next;
      if (next)
        next->AddRef();
      if (old)
        old->Release();
    }
  }
  NiPointer &operator=(const NiPointer &other) {
    T *old = ptr;
    T *next = other.ptr;
    if (old != next) {
      if (next)
        next->AddRef();
      ptr = next;
      if (old)
        old->Release();
    }
    return *this;
  }
};
struct BSTDefaultScatterTable;
template <class K, class V, class Policy> class BSTHashMap {
public:
  struct Entry {
    K key;
    V value;
    Entry *next;
    // A null link marks the bucket free before its reference is released.
    void clear() {
      auto *old = value.get();
      next = 0;
      if (old)
        value.~V();
      key.~K();
    }
  };
  unsigned __int64 allocator;
  unsigned bucketState, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocation;
  Entry *entries;

  static bool isEmpty(Entry *e, Entry *end) { return e < end && e->next == 0; }
  struct Iterator {
    Entry *current, *limit;
    ~Iterator() {}
    bool operator!=(const Iterator &other) const {
      return current != other.current;
    }
    void skip() {
      while (isEmpty(current, limit))
        ++current;
    }
  };
  Iterator end() const {
    Entry *last = entries ? entries + capacity : 0;
    Iterator it = {last, last};
    return it;
  }
  Iterator begin() const {
    Iterator it = {0, 0};
    if (entries) {
      it.current = entries;
      it.limit = entries + capacity;
      it.skip();
    }
    return it;
  }
};

class BSFaceGenModelMap {
  class Entry : public NiRefObject {
  public:
    NiRefObject *model;
  };
  typedef BSTHashMap<BSFixedString, NiPointer<Entry>, BSTDefaultScatterTable>
      ModelTable;
  ModelTable Map;
  BSReadWriteLock Lock;
  bool bHasFaceGenData;

public:
  void RemoveAllUnusedModels();
};

// src: PC_PDB_2019 0x1406803d0
void BSFaceGenModelMap::RemoveAllUnusedModels() {
  NiPointer<Entry> model;
  BSWriteLockGuard guard(Lock);
  ModelTable::Iterator first = Map.begin();
  ModelTable::Iterator iter = {first.current, first.limit};
  while (iter != Map.end()) {
    if (iter.current)
      model.set(iter.current->value.get());
    if (model.get()->model->references == 1) {
      typedef ModelTable::Entry Bucket;
      Bucket *const &slot = iter.current;
      Bucket *next = slot;
      if (slot) {
        Bucket *vacated = slot->next;
        if (vacated) {
          if (vacated == Map.sentinel) {
            unsigned hash;
            BSCRC32_GenerateCRC(
                hash, reinterpret_cast<unsigned __int64>(slot->key.data), 0);
            Bucket *previous = Map.entries + (hash & (Map.capacity - 1));
            if (previous != slot) {
              while (previous->next != slot)
                previous = previous->next;
              previous->next = Map.sentinel;
            }
            vacated = slot;
            ++next;
          } else {
            BSFixedString_op_assign(&slot->key, vacated->key);
            slot->value = vacated->value;
            slot->next = vacated->next;
            if (vacated < slot)
              ++next;
          }
          vacated->clear();
          ++Map.freeCount;
        }
        while (ModelTable::isEmpty(next, iter.limit))
          ++next;
      }
      iter.current = next;
    } else {
      do {
        ++iter.current;
      } while (ModelTable::isEmpty(iter.current, iter.limit));
    }
  }
}
}   // namespace f4m_1406803d0

// @f4 0x140680690
// BSFaceGenModelMap::UnloadAllMeshData   bsfacegenmodelmap.cpp:155
namespace f4m_1406806a0 {
class BSReadWriteLock {
  unsigned writerThread;
  volatile unsigned lockCount;

public:
  void UnlockWrite();
};
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *);
class BSWriteLockGuard {
  BSReadWriteLock *lock;

public:
  BSWriteLockGuard(BSReadWriteLock &l) : lock(&l) { BSReadWriteLock_LockForWrite(lock); }
  ~BSWriteLockGuard() {
    if (lock)
      lock->UnlockWrite();
  }
};

class BSFixedString {
public:
  const char *data;
  ~BSFixedString();
};
extern BSFixedString &BSFixedString_op_assign(BSFixedString *self,
                                    const BSFixedString &aRhs);
extern void BSCRC32_GenerateCRC(unsigned &aiCRC, unsigned __int64 auiData,
                          unsigned aInitialValue);

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long references;
  void AddRef() { _InterlockedIncrement(&references); }
  void Release() {
    unsigned count = _InterlockedDecrement(&references);
    if (!count)
      DeleteThis();
  }
};
template <class T> class NiPointer {
  T *ptr;

public:
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    T *old = ptr;
    if (old)
      old->Release();
  }
  T *get() const { return ptr; }
  void set(T *next) {
    if (ptr != next) {
      T *old = ptr;
      ptr = next;
      if (next)
        next->AddRef();
      if (old)
        old->Release();
    }
  }
  NiPointer &operator=(const NiPointer &other) {
    T *old = ptr;
    T *next = other.ptr;
    if (old != next) {
      if (next)
        next->AddRef();
      ptr = next;
      if (old)
        old->Release();
    }
    return *this;
  }
};
struct BSTDefaultScatterTable;
template <class K, class V, class Policy> class BSTHashMap {
public:
  struct Entry {
    K key;
    V value;
    Entry *next;
    // A null link marks the bucket free before its reference is released.
    void clear() {
      auto *old = value.get();
      next = 0;
      if (old)
        value.~V();
      key.~K();
    }
  };
  unsigned __int64 allocator;
  unsigned bucketState, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocation;
  Entry *entries;

  static bool isEmpty(Entry *e, Entry *end) { return e < end && e->next == 0; }
  struct Iterator {
    Entry *current, *limit;
    ~Iterator() {}
    bool operator!=(const Iterator &other) const {
      return current != other.current;
    }
    void skip() {
      while (isEmpty(current, limit))
        ++current;
    }
  };
  Iterator end() const {
    Entry *last = entries ? entries + capacity : 0;
    Iterator it = {last, last};
    return it;
  }
  Iterator begin() const {
    Iterator it = {0, 0};
    if (entries) {
      it.current = entries;
      it.limit = entries + capacity;
      it.skip();
    }
    return it;
  }
};

class BSFaceGenModel : public NiRefObject {
public:
};
extern void BSFaceGenModel_UnloadMeshData(BSFaceGenModel *self);

class BSFaceGenModelMap {
  class Entry : public NiRefObject {
  public:
    BSFaceGenModel *model;
  };
  typedef BSTHashMap<BSFixedString, NiPointer<Entry>, BSTDefaultScatterTable>
      ModelTable;
  ModelTable Map;
  BSReadWriteLock Lock;
  bool bHasFaceGenData;

public:
  void UnloadAllMeshData();
};

// src: PC_PDB_2019 0x1406806a0
void BSFaceGenModelMap::UnloadAllMeshData() {
  NiPointer<Entry> model;
  BSWriteLockGuard guard(Lock);
  ModelTable::Iterator first = Map.begin();
  ModelTable::Iterator iter = {first.current, first.limit};
  while (iter != Map.end()) {
    if (iter.current)
      model.set(iter.current->value.get());
    if (model.get() && model.get()->model && (unsigned)model.get()->model->references > 1) {
      BSFaceGenModel_UnloadMeshData(model.get()->model);
      do {
        ++iter.current;
      } while (ModelTable::isEmpty(iter.current, iter.limit));
    } else {
      typedef ModelTable::Entry Bucket;
      Bucket *const &slot = iter.current;
      Bucket *next = slot;
      if (slot) {
        Bucket *vacated = slot->next;
        if (vacated) {
          if (vacated == Map.sentinel) {
            unsigned hash;
            BSCRC32_GenerateCRC(
                hash, reinterpret_cast<unsigned __int64>(slot->key.data), 0);
            Bucket *previous = Map.entries + (hash & (Map.capacity - 1));
            if (previous != slot) {
              while (previous->next != slot)
                previous = previous->next;
              previous->next = Map.sentinel;
            }
            vacated = slot;
            ++next;
          } else {
            BSFixedString_op_assign(&slot->key, vacated->key);
            slot->value = vacated->value;
            slot->next = vacated->next;
            if (vacated < slot)
              ++next;
          }
          vacated->clear();
          ++Map.freeCount;
        }
        while (ModelTable::isEmpty(next, iter.limit))
          ++next;
      }
      iter.current = next;
    }
  }
}
}   // namespace f4m_1406806a0

// @f4 0x140680910
// BSFaceGenModelMap::GetAt   bsfacegenmodelmap.cpp:41
namespace f4m_140680920 {
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct BSReadWriteLock_140680920
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140680920
{
    explicit BSAutoWriteLock_140680920(BSReadWriteLock_140680920* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock_140680920() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock_140680920* lock;
};

struct HashEntry;
struct RefPtr_140680d40;

struct HashTable
{
    // size 0x28 (lock follows in Owner)
    bool Get(HashEntry* entries, uint32_t hash, const uint64_t* key, RefPtr_140680d40& out);

    char pad00[0x20];
    HashEntry* entries;             // 0x20
};

struct Owner_140680920
{
    bool BSFaceGenModelMap_GetAt(const uint64_t* key, RefPtr_140680d40& out);

    char pad00[8];
    HashTable table;                // 0x08
    BSReadWriteLock_140680920 lock; // 0x30
};

bool Owner_140680920::BSFaceGenModelMap_GetAt(const uint64_t* key, RefPtr_140680d40& out)
{
    BSAutoWriteLock_140680920 guard(&lock);
    HashTable* t = &table;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    return t->Get(t->entries, hash, key, out);
}
}   // namespace f4m_140680920

// @f4 0x1406809a0
// BSFaceGenModelMap::SetAt   bsfacegenmodelmap.cpp:50
namespace f4m_1406809b0 {
void BSReadWriteLock_LockForWrite(void* lock);
void BSReadWriteLock_UnlockWrite(void* lock);
bool BSTScatterTableBase_SetAtImpl(void* object, void* key, void* value);

struct ScopedWriteLock_1406809b0 {
    ScopedWriteLock_1406809b0(void* lock) : held(lock)
    {
        BSReadWriteLock_LockForWrite(lock);
    }

    ~ScopedWriteLock_1406809b0()
    {
        if (held != 0)
            BSReadWriteLock_UnlockWrite(held);
    }

    void* held;
};

struct Owner_1406809b0 {
    uint8_t unk00[0x8];
    uint8_t table[0x28];
    uint8_t lock[0x8];
};

bool BSFaceGenModelMap_SetAt(Owner_1406809b0* owner, void* key, void* value)
{
    ScopedWriteLock_1406809b0 scope(owner->lock);
    return BSTScatterTableBase_SetAtImpl(owner->table, key, value);
}
}   // namespace f4m_1406809b0
