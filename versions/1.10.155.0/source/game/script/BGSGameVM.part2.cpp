#include "f4_common.h"
#include <memory>
#include "BSSpinLock.h"
#include <new>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"
#include <type_traits>
#include <typeinfo>
#include "Setting.h"
#include <windows.h>
#include <stdint.h>
#include <stdlib.h>
#include <functional>
#include <utility>

// @f4 0x141371e60
// GameVM::SaveStackCallback   bgsgamevm.cpp:1007
namespace f4m_141371e70 {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

private:
    const void* entry;
};

struct BSIntrusiveRefCounted
{
    mutable unsigned int refCount;
};

namespace BSStorageDefs
{
    enum ErrorCode { kSuccess };
    enum SeekMode { kBegin, kCurrent, kEnd };

    class StreamBuffer
    {
    public:
        void Write(const unsigned char& value)
        {
            *current++ = value;
        }

    private:
        size_t capacity;
        void* buffer;
        unsigned char* current;
    };
}

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const;
    virtual size_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(int64_t offset, BSStorageDefs::SeekMode origin) const;
    virtual BSStorageDefs::ErrorCode Read(size_t size, unsigned char* data) const;
    virtual BSStorageDefs::ErrorCode Write(size_t size, const unsigned char* data);

    template <class T> bool WriteValue(T value)
    {
        if (UseStreamBuffer && upStreamBuffer) {
            const BSStorageDefs::ErrorCode result = PrepareStreamBuffer(sizeof(T));
            if (result == BSStorageDefs::kSuccess) {
                upStreamBuffer->Write(value);
            }
            return result == BSStorageDefs::kSuccess;
        }
        return Write(sizeof(T), reinterpret_cast<const unsigned char*>(&value)) == BSStorageDefs::kSuccess;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t size);
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

private:
    T* pPtr;
};

namespace BSScript
{
    class IStackCallbackFunctor
    {
    public:
        virtual ~IStackCallbackFunctor();
        virtual void Slot01();
        virtual void Slot02();
        virtual void Slot03();
        virtual void Slot04();
        virtual void Slot05();
        virtual bool CanSave() const;
        bool BaseCallbackAdapter_Save(BSStorage& aStorage) const;
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
    };

    namespace Internal
    {
        template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T text) : message(text) {}
            virtual const BSFixedString& GetMessage() const;

        private:
            T message;
            BSFixedString cachedMessage;
        };
    }

    class ErrorLogger
    {
    public:
        enum Severity { kInfo, kWarning, kError };
    };

    class IVirtualMachine
    {
    public:
        void PostCachedErrorToLogger(const ICachedErrorMessage& message, ErrorLogger::Severity severity) const
        {
            vtable->PostCachedErrorToLogger(this, message, severity);
        }

    private:
        struct VTable
        {
            const void* precedingMethods[0x1e8 / sizeof(void*)];
            void (*PostCachedErrorToLogger)(const IVirtualMachine*, const ICachedErrorMessage&, ErrorLogger::Severity);
        };

        const VTable* vtable;
    };
}

class GameVM
{
public:
    virtual ~GameVM();
    virtual bool SaveStackCallback(BSStorage& aStorage, const BSTSmartPointer<BSScript::IStackCallbackFunctor>& aCallback) const;

private:
    char precedingSaveInterfaceData[0xa0];
    BSScript::IVirtualMachine* virtualMachine;
};

// src: PC_PDB_2019 0x141371e70
bool GameVM::SaveStackCallback(BSStorage& aStorage, const BSTSmartPointer<BSScript::IStackCallbackFunctor>& aCallback) const
{
    const bool hasCallback = aCallback;
    if (hasCallback && aCallback->CanSave()) {
        return aCallback->BaseCallbackAdapter_Save(aStorage);
    }
    if (hasCallback) {
        const BSScript::IVirtualMachine* vm = virtualMachine;
        const BSScript::Internal::CachedErrorMessageImpl<const char*> message(
            "Attempting to save callback that cannot be saved");
        vm->PostCachedErrorToLogger(message, BSScript::ErrorLogger::kError);
    }
    return aStorage.WriteValue(static_cast<unsigned char>(0));
}
}   // namespace f4m_141371e70

// @f4 0x141371fc0
// GameVM::UpdateTime   bgsgamevm.cpp:1049
namespace f4m_141371fd0 {
class Calendar {
public:
    float GetDaysPassedExact() const;
};

struct GameState_141371fd0 {
    uint8_t unk000[0x1d0];
    bool menuMode;      // +0x1d0
};

extern float DAT_145b5b6d0;
extern GameState_141371fd0* appMain;
extern Calendar* DAT_1458d0ac0;

class GameVM {
public:
    void UpdateTime();

    uint8_t unk000[0x5f8];
    BSSpinLock pauseLock;      // +0x5f8
    bool paused;               // +0x600
    uint8_t unk601[3];
    BSSpinLock timeLock;       // +0x604
    uint32_t gameTime;         // +0x60c
    uint32_t realTime;         // +0x610
    uint32_t calendarTime;     // +0x614
};

// src: PC_PDB_2019 0x141371fd0
// Adds the frame time (in milliseconds) to the script clocks unless paused, and stores the calendar time.
void GameVM::UpdateTime()
{
    bool isPaused;
    {
        BSAutoLock<BSSpinLock> guard(pauseLock);
        isPaused = paused;
    }
    BSAutoLock<BSSpinLock> guard(timeLock);
    if (!isPaused) {
        const float seconds = DAT_145b5b6d0 > 0.0f ? DAT_145b5b6d0 : 0.0f;
        const uint32_t milliseconds = static_cast<uint32_t>(seconds * 1000.0f);
        realTime += milliseconds;
        if (!appMain->menuMode) {
            gameTime += milliseconds;
        }
    }
    calendarTime = static_cast<uint32_t>(DAT_1458d0ac0->GetDaysPassedExact() * 1000.0f);
}
}   // namespace f4m_141371fd0

// @f4 0x1413726d0
// GameVM::OpenUserLog   bgsgamevm.cpp:1225
namespace f4m_1413726e0 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(etMemContextS) {
    etMemContextS = id;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
class BSFixedString {
public:
  const char *entry;
  BSFixedString(const char *);
  const char *QString() const;
};
namespace BSScript {
class ErrorLogger {
public:
  ErrorLogger(const char *);
  virtual ~ErrorLogger();
  char loggerState[152];
};
} // namespace BSScript
class BSLog;
namespace GameScript {
class Logger : public BSScript::ErrorLogger {
public:
  BSFixedString sLogFolder;
  BSLog *pLog;
  virtual ~Logger();
  Logger(const char *name)
      : ErrorLogger(name), sLogFolder("Logs/Script/User"), pLog(0) {}
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(DAT_1438cc980), size,
                         0, false);
  }
};
} // namespace GameScript
extern bool ValidateUserLogName(const BSFixedString &);
extern void BSCRC32_GenerateCRC(unsigned &, unsigned __int64, unsigned);
extern bool BSTScatterTableKernel_SetAt(void *, void *, unsigned, const BSFixedString &,
                          BSScript::ErrorLogger *const &, void *);
extern void BSTScatterTableBase_Rehash(void *);
struct LoggerMap {
  struct Entry {
    BSFixedString key;
    BSScript::ErrorLogger *value;
    Entry *next;
  };
  unsigned tableFlags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline Entry *find(const BSFixedString &key) const {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, reinterpret_cast<size_t>(key.entry), 0);
    Entry *found = 0;
    if (entries) {
      Entry *entry = entries + (hash & (capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key.entry == key.entry) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found;
  }

  __forceinline bool get(const BSFixedString &key,
                         BSScript::ErrorLogger *&out) const {
    Entry *entry = find(key);
    bool found = entry != 0;
    if (found)
      out = entry->value;
    return found;
  }
  __forceinline void set(const BSFixedString &name,
                         BSScript::ErrorLogger *const &value) {
    unsigned hash;
    BSCRC32_GenerateCRC(hash, reinterpret_cast<size_t>(name.entry), 0);
    unsigned hashValue = hash;
    struct NoOpPreviousValueFunctor {
    } previous;
    while (!BSTScatterTableKernel_SetAt(this, entries, hashValue, name, value, &previous))
      BSTScatterTableBase_Rehash(this);
  }
};
class GameVM {
public:
  char stateAndQueues[0x8750];
  BSSpinLock kUserLogLock;
  void *logMapPolicy;
  LoggerMap kUserLogs;
  bool OpenUserLog(const BSFixedString &asLogName);
};
// src: PC_PDB_2019 0x1413726e0
bool GameVM::OpenUserLog(const BSFixedString &asLogName) {
  bool valid = ValidateUserLogName(asLogName);
  BSAutoLock<BSSpinLock> lock(kUserLogLock);
  BSScript::ErrorLogger *logger = 0;
  bool result = (valid && (!kUserLogs.get(asLogName, logger) || !logger));
  if (result) {
    MemoryContext context(18);
    BSScript::ErrorLogger *pnewLogger =
        new GameScript::Logger(asLogName.QString());
    kUserLogs.set(asLogName, pnewLogger);
  }
  return result;
}
}   // namespace f4m_1413726e0

// @f4 0x141372930
// GameVM::CloseUserLog   bgsgamevm.cpp:1257
namespace f4m_141372940 {
// GameVM::CloseUserLog (0x141372940): closes a script user log and forgets it.

extern __declspec(thread) unsigned int etMemContextS;   // the thread's memory context id

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    unsigned int uiPrevious;
};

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

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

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

    entry_type* FindIn(entry_type* apEntries, unsigned int uiHash, const key_type& kKey) const
    {
        entry_type* pFound = 0;
        if (apEntries)
        {
            entry_type* pEntry = &apEntries[uiHash & (uiCapacity - 1)];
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

public:
    template <class V>
    __forceinline bool GetValueData(const key_type& kKey, unsigned __int64 aulData, V& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        return GetValueImpl(kKey, uiHash, rValue);
    }

protected:

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindIn(pEntries, uiHash, kKey);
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

    // Copies out the key's value; false when the key is not there.
    template <class V>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& akKey, V& arValue) const;

    template <class V>
    __forceinline bool GetAt(const key_type& akKey, V& arValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        return GetAt(this->pEntries, uiHash, akKey, arValue);
    }

    // Removes whatever entry the key has.
    struct AlwaysMatchFunctor
    {
    };

    __forceinline void Remove(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchFunctor kFunctor;
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    // Hands the removed value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(value_type* apValue) : pValue(apValue) {}

        value_type* pValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor);

    __forceinline void RemoveAtData(const key_type& akKey, unsigned __int64 aulData, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void RemoveAtHash(const key_type& akKey, unsigned int auiHash, value_type& arValue)
    {
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, auiHash, akKey, kFunctor);
    }

    __forceinline value_type RemoveAndGet(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        value_type kValue;
        AlwaysMatchExtractValueFunctor kFunctor(&kValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
        return kValue;
    }

    __forceinline void RemoveAt(const key_type& akKey, value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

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

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    // Lets go of the object, deleting it with its last reference.
    void Reset()
    {
        T* pOld = pPtr;
        if (pOld)
        {
            pPtr = 0;
            if (!_InterlockedDecrement(&pOld->uiRefCount))
                delete pOld;
        }
    }

    T* pPtr;
};

namespace BSScript
{
    class ErrorLogger
    {
    public:
        virtual ~ErrorLogger();
    };
}

class GameVM
{
public:
    void CloseUserLog(const BSFixedString& asLogName);

    char cPad0000[0x8750];
    BSSpinLock kUserLogLock;                                        // 8750
    BSTHashMap<BSFixedString, BSScript::ErrorLogger*> kUserLogs;    // 8758 (table at 8760)
};

// src: PC_PDB_2019 0x141372940
void GameVM::CloseUserLog(const BSFixedString& asLogName)
{
    BSAutoLock<BSSpinLock> kLock(kUserLogLock);
    const BSFixedString* const& rpName = &asLogName;
    BSScript::ErrorLogger* pLog;
    if (kUserLogs.GetValue(*rpName, pLog))
    {
        MemoryContextScope kContext(0x12);
        delete pLog;
        kUserLogs.Remove(*rpName);
    }
}
}   // namespace f4m_141372940

// @f4 0x141372bd0
// GameVM::UnregisterForAllEvents   bgsgamevm.cpp:1289
namespace f4m_141372be0 {
// src: PC_PDB_2019, script object reference-counting methods.
namespace BSScript {
class Object {
public:
    ~Object() throw(); // Q14: Script object lifetime operations are nonthrowing.
    void IncRef() throw(); // Q14: Intrusive reference increment.
    unsigned int DecRef() throw(); // Q14: Intrusive reference decrement.

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}

    void Attach(const BSTSmartPointer& other)
    {
        pointer = other.pointer;
        if (pointer)
            pointer->IncRef();
    }

    void Release()
    {
        T* object = pointer;
        if (object && object->DecRef() == 0)
            delete object;
    }

    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: PC_PDB_2019, scrap allocator used by the arena.
class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase() throw(); // Q14: The constructor acquires the thread scrap allocator.
    ~BSTObjectArenaScrapAllocBase() throw(); // Q14: Scrap allocator teardown.

protected:
    ScrapHeap* scrapHeap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    void* Allocate(unsigned int size) const;
    void Deallocate(void* memory) const throw(); // Q14: Scrap page release.
};

// src: PC_PDB_2019, arena of fixed-capacity linked pages.
template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena {
    union Storage {
        typename std::aligned_storage<sizeof(T), __alignof(T)>::type raw;
        T* Item() { return reinterpret_cast<T*>(&raw); }
    };

    struct Page {
        Storage slots[PageSize];
        Page* next;
    };

public:
    class Iterator {
    public:
        Iterator(Storage* item, Page* page)
        {
            currentPage = page;
            current = item;
        }
        explicit Iterator(Storage* end) : current(end), currentPage(nullptr) {}
        Iterator(const Iterator& other) : current(other.current), currentPage(other.currentPage) {}
        ~Iterator() {}

        bool operator!=(const Iterator& other) const { return current != other.current; }
        const T& operator*() const { return *current->Item(); }

        void operator++()
        {
            ++current;
            if (current >= currentPage->slots + PageSize) {
                currentPage = currentPage->next;
                if (currentPage)
                    current = currentPage->slots;
            }
        }

    private:
        Storage* current;
        Page* currentPage;
    };

    void AcquireAllocator()
    {
        new (&allocatorStorage) Allocator;
    }

    void Initialize()
    {
        freePages = nullptr;
        nextSlot = nullptr;
        firstPage = nullptr;
        lastPage = nullptr;
        tailLink = &firstPage;
        firstSlot = nullptr;
        size = 0;
    }

    __forceinline void Release()
    {
        while (size)
            ClearFront();
        while (firstPage)
            RemoveHeadPage();
        Reset();
        while (freePages) {
            Page* next = freePages->next;
            GetAllocator().Deallocate(freePages);
            freePages = next;
        }
        GetAllocator().BSTObjectArenaScrapAllocBase::~BSTObjectArenaScrapAllocBase();
    }

    const Iterator begin() const
    {
        return firstSlot == nextSlot
            ? end()
            : Iterator(firstPage ? firstSlot : nullptr, firstPage);
    }

    const Iterator end() const
    {
        Storage* endSlot = nextSlot;
        if (lastPage && endSlot >= lastPage->slots + PageSize && lastPage->next)
            endSlot = lastPage->next->slots;
        return Iterator(endSlot);
    }

private:
    Allocator& GetAllocator() { return *reinterpret_cast<Allocator*>(&allocatorStorage); }

    void ClearFront()
    {
        firstSlot->Item()->Release();
        ++firstSlot;
        if (firstSlot >= firstPage->slots + PageSize)
            RemoveHeadPage();
        --size;
    }

    void RemoveHeadPage()
    {
        Page* page = firstPage;
        Page* next = page->next;
        if (page == lastPage) {
            nextSlot = nullptr;
            firstSlot = nullptr;
            tailLink = &firstPage;
            lastPage = nullptr;
        } else {
            firstSlot = next->slots;
        }
        GetAllocator().Deallocate(page);
        firstPage = next;
    }

    void Reset()
    {
        lastPage = nullptr;
        nextSlot = nullptr;
        tailLink = &firstPage;
        firstSlot = nullptr;
    }

    typename std::aligned_storage<sizeof(Allocator), __alignof(Allocator)>::type allocatorStorage;
    Page* firstPage;
    Page** tailLink;
    Page* lastPage;
    Page* freePages;
    Storage* nextSlot;
    Storage* firstSlot;
    unsigned int size;
};

namespace BSContainer {
enum ForEachResult { kContinue, kStop };
}

typedef BSTObjectArena<BSTSmartPointer<BSScript::Object>, BSTObjectArenaScrapAlloc, 32>
    UnregisterObjectArena;

template <class Signature> class BSTThreadScrapFunction;

// src: PC_PDB_2019, in-place storage for the bound-object visitor.
template <>
class __declspec(align(16)) BSTThreadScrapFunction<BSContainer::ForEachResult(BSScript::Object*)> {
public:
    struct Callable;
    struct Operations {
        Callable* (*copy)(const Callable*, void*);
        Callable* (*move)(Callable*, void*);
        BSContainer::ForEachResult (*invoke)(Callable*, BSScript::Object*&);
        const std::type_info& (*targetType)(const Callable*);
        void (*destroy)(Callable*, bool);
    };

    struct Callable {
        const Operations* operations;
        UnregisterObjectArena* objects;
        struct VisitorScrapAllocator {} allocator;
    };

    explicit BSTThreadScrapFunction(UnregisterObjectArena& objects);

    void Reset() throw()
    {
        if (target)
            target->operations->destroy(target, target != &storage);
    }

private:
    Callable storage;
    Callable* target;
};

typedef BSTThreadScrapFunction<BSContainer::ForEachResult(BSScript::Object*)> BoundObjectVisitor;
extern const BoundObjectVisitor::Operations DAT_142d934f8;

inline BoundObjectVisitor::BSTThreadScrapFunction(UnregisterObjectArena& objects)
{
    storage.operations = &DAT_142d934f8;
    storage.objects = &objects;
    target = &storage;
}

namespace BSScript {
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void SetLinkedCallback() = 0;
    virtual void TraceStack() = 0;
    virtual void Update(float) = 0;
    virtual void UpdateTasklets(float) = 0;
    virtual void TasksToJobs() = 0;
    virtual void SetOverstressed() = 0;
    virtual void IsCompletelyFrozen() = 0;
    virtual void RegisterObjectType() = 0;
    virtual void GetScriptObjectTypeByID() = 0;
    virtual void GetScriptObjectTypeByName() = 0;
    virtual void GetScriptObjectTypeNoLoadByID() = 0;
    virtual void GetScriptObjectTypeNoLoadByName() = 0;
    virtual void GetScriptObjectsWithATypeID() = 0;
    virtual void GetParentNativeType() = 0;
    virtual void TypeIsValid() = 0;
    virtual void ReloadType() = 0;
    virtual void CalculateFullReloadList() = 0;
    virtual void GetScriptStructTypeNoLoad() = 0;
    virtual void GetChildStructTypes() = 0;
    virtual void CreateObject() = 0;
    virtual void CreateObjectWithProperties() = 0;
    virtual void InitObjectProperties() = 0;
    virtual void CreateStruct() = 0;
    virtual void CreateArray() = 0;
    virtual void BindNativeMethod() = 0;
    virtual void SetCallableFromTasklets() = 0;
    virtual void SetPropertyCallableFromTasklets() = 0;
    virtual void FindBoundObject() = 0;
    virtual void GetBoundHandle() = 0;
    virtual void ForEachBoundObject(
        uint64_t handle, const BSTThreadScrapFunction<BSContainer::ForEachResult(Object*)>& callback) throw() = 0; // Q14: Bound object enumeration.
};

class IClientVM { public: virtual ~IClientVM(); };
class IStackCallbackSaveInterface { public: virtual ~IStackCallbackSaveInterface(); };
struct StatsEvent;
}

namespace GameScript { struct StatsEvent; }
struct InputEnableLayerDestroyedEvent;
struct PositionPlayerEvent;
struct TESFormDeleteEvent;
struct TESFormIDRemapEvent;
struct TESInitScriptEvent;
struct TESResolveNPCTemplatesEvent;
struct TESUniqueIDChangeEvent;

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTEventSource {
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {};

    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegistrations;
    SinkArray pendingUnregistrations;
    bool notifying;
};

class BSTSingletonSDMOpStaticBuffer;
template <class T, class Storage>
class BSTSingletonSDM {
    bool singletonInitialized;
};

// src: PC_PDB_2019 0x141372be0, GameVM bases and VM implementation member.
class GameVM :
    public BSScript::IClientVM,
    public BSScript::IStackCallbackSaveInterface,
    public BSTEventSink<BSScript::StatsEvent>,
    public BSTEventSink<InputEnableLayerDestroyedEvent>,
    public BSTEventSink<PositionPlayerEvent>,
    public BSTEventSink<TESFormDeleteEvent>,
    public BSTEventSink<TESFormIDRemapEvent>,
    public BSTEventSink<TESInitScriptEvent>,
    public BSTEventSink<TESResolveNPCTemplatesEvent>,
    public BSTEventSink<TESUniqueIDChangeEvent>,
    public BSTSingletonSDM<GameVM, BSTSingletonSDMOpStaticBuffer>,
    public BSTEventSource<GameScript::StatsEvent> {
public:
    void UnregisterForAllEvents(uint64_t ahObject);
    void UnregisterForAllEvents(const BSTSmartPointer<BSScript::Object>& object) throw(); // Q14: Event registration teardown.

private:
    BSTSmartPointer<BSScript::IVirtualMachine> pImpl;
};

// src: PC_PDB_2019 0x141372be0
void GameVM::UnregisterForAllEvents(uint64_t ahObject)
{
    UnregisterObjectArena unregisterobjects;
    unregisterobjects.AcquireAllocator();
    BSScript::IVirtualMachine* vm = pImpl.operator->();
    unregisterobjects.Initialize();
    {
        BoundObjectVisitor visitor(unregisterobjects);
        vm->ForEachBoundObject(ahObject, visitor);
        visitor.Reset();
    }

    for (const auto& attachedObject : unregisterobjects) {
        BSTSmartPointer<BSScript::Object> spobj;
        spobj.Attach(attachedObject);
        UnregisterForAllEvents(spobj);
        spobj.Release();
    }

    unregisterobjects.Release();
}
}   // namespace f4m_141372be0

// @f4 0x1413730a0
// GameVM::QueueRenderSafeCall   bgsgamevm.cpp:1333
namespace f4m_1413730b0 {
extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope_1413730b0 {
    explicit MemoryContextScope_1413730b0(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope_1413730b0() { etMemContextS = saved; }
    uint32_t saved;
};

namespace GameScript { class DelayFunctor; }
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer { public: T* ptr; };
typedef BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> ObjectPtr_1413730b0;

class FunctorQueue_1413730b0 {
public:
    virtual void Unk_00();
    virtual bool Push(const ObjectPtr_1413730b0& a_object);
};

class GameVM {
public:
    bool QueueRenderSafeCall(const ObjectPtr_1413730b0& apFunctor);


    uint8_t unk0000[0x8720];
    BSSpinLock lock;              // +0x8720
    uint64_t unk8728;
    FunctorQueue_1413730b0* policy;     // +0x8730
};

// src: PC_PDB_2019 0x1413730b0
// Queues the functor on the render-safe queue (under the lock, memory context 0x12); true when it was queued.
bool GameVM::QueueRenderSafeCall(const ObjectPtr_1413730b0& apFunctor)
{
    MemoryContextScope_1413730b0 context(0x12);
    BSAutoLock<BSSpinLock> guard(lock);
    return apFunctor.ptr && policy->Push(apFunctor);
}
}   // namespace f4m_1413730b0

// @f4 0x141373160
// GameVM::QueuePostRenderCall   bgsgamevm.cpp:1345
namespace f4m_141373170 {
extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope_141373170 {
    explicit MemoryContextScope_141373170(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope_141373170() { etMemContextS = saved; }
    uint32_t saved;
};

namespace GameScript { class DelayFunctor; }
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer { public: T* ptr; };
typedef BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> ObjectPtr_141373170;

class FunctorQueue_141373170 {
public:
    virtual void Unk_00();
    virtual bool Push(const ObjectPtr_141373170& a_object);
};

class GameVM {
public:
    bool QueuePostRenderCall(const ObjectPtr_141373170& apFunctor);


    uint8_t unk0000[0x8738];
    BSSpinLock lock;              // +0x8738
    uint64_t unk8740;
    FunctorQueue_141373170* queue;     // +0x8748
};

// src: PC_PDB_2019 0x141373170
// Queues the functor on the post-render queue (under the lock, memory context 0x12); true when it was queued.
bool GameVM::QueuePostRenderCall(const ObjectPtr_141373170& apFunctor)
{
    MemoryContextScope_141373170 context(0x12);
    BSAutoLock<BSSpinLock> guard(lock);
    return apFunctor.ptr && queue->Push(apFunctor);
}
}   // namespace f4m_141373170

// @f4 0x1413737e0
// GameVM::ProcessEvent   bgsgamevm.cpp:1547
namespace f4m_1413737f0 {
extern __declspec(thread) int etMemContextS;  // thread-local VM processing marker

unsigned __int64 GameScript_HandlePolicy_GetHandleForFormID(unsigned int auiFormID);
unsigned __int64 GameScript_HandlePolicy_GetHandleForInventoryID(unsigned __int16 ausUniqueID, unsigned int auiContainerFormID);
void GameScript_ObjectBindPolicy_InitInventoryItemScripts(void* apBindPolicy, unsigned __int64 auiHandle, unsigned __int64 auiObjectHandle);
void GameVM_ForceReleaseObject(void* apVM, unsigned __int64 auiHandle);
void GameVM_HandleChanged(void* apVM, unsigned __int64 auiOldHandle, unsigned __int64 auiNewHandle);

enum NotifyControl_1413737f0 {
    kNotifyContinue_1413737f0 = 0,
    kNotifyStop_1413737f0 = 1
};

struct UniqueIDEvent_1413737f0 {
    unsigned int uiOldBaseID;         // 0x00
    unsigned int uiNewBaseID;         // 0x04
    unsigned int uiObjectID;          // 0x08
    unsigned __int16 usOldUniqueID;   // 0x0C
    unsigned __int16 usNewUniqueID;   // 0x0E
};

template <class Event> struct EventSource_1413737f0;

template <class Event> struct EventSink_1413737f0 {
    virtual NotifyControl_1413737f0 ProcessEvent(const Event& arEvent, EventSource_1413737f0<Event>* apSource);
};

struct ScriptStatsEvent_1413737f0 {};
struct InputLayerEvent_1413737f0 {};
struct PositionPlayerEvent_1413737f0 {};
struct FormDeleteEvent_1413737f0 {};
struct FormRemapEvent_1413737f0 {};
struct InitScriptEvent_1413737f0 {};
struct ResolveNpcEvent_1413737f0 {};

// The script object handle policy; slot 6 is the empty-handle value.
struct HandlePolicyBase_1413737f0 {
    virtual void PolicySlot0();
    virtual void PolicySlot1();
    virtual void PolicySlot2();
    virtual void PolicySlot3();
    virtual void PolicySlot4();
    virtual void PolicySlot5();
    virtual unsigned __int64 EmptyHandle() const;
};

struct HandlePolicy_1413737f0 : HandlePolicyBase_1413737f0 {
    unsigned char ucUnused[160];  // persist and remap maps
};

struct BindPolicy_1413737f0 {
    unsigned char ucUnused[216];
};

struct ClientVmBase_1413737f0 {
    virtual void ClientSlot0();
    virtual void ClientSlot1();
    virtual void ClientSlot2();
};

struct SaveInterfaceBase_1413737f0 {
    virtual void SaveSlot0();
    virtual void SaveSlot1();
    virtual void SaveSlot2();
};

template <class Event> struct EventSourceOf_1413737f0 {
    unsigned char ucUnused[88];
};

// The singleton's static storage, an empty-base stand-in of 8 bytes.
struct SingletonStorage_1413737f0 {
    unsigned char ucStorage[8];
};

// Saves a thread-local marker for the lifetime of the scope.
struct TlsMarkerScope_1413737f0 {
    int iSaved;
    TlsMarkerScope_1413737f0(int iValue) : iSaved(etMemContextS) { etMemContextS = iValue; }
    ~TlsMarkerScope_1413737f0() { etMemContextS = iSaved; }
};

struct GameVMStub_1413737f0 :
    ClientVmBase_1413737f0,                                  // 0x00
    SaveInterfaceBase_1413737f0,                // 0x08
    EventSink_1413737f0<ScriptStatsEvent_1413737f0>,                   // 0x10
    EventSink_1413737f0<InputLayerEvent_1413737f0>,       // 0x18
    EventSink_1413737f0<PositionPlayerEvent_1413737f0>,                  // 0x20
    EventSink_1413737f0<FormDeleteEvent_1413737f0>,                   // 0x28
    EventSink_1413737f0<FormRemapEvent_1413737f0>,                  // 0x30
    EventSink_1413737f0<InitScriptEvent_1413737f0>,                   // 0x38
    EventSink_1413737f0<ResolveNpcEvent_1413737f0>,          // 0x40
    EventSink_1413737f0<UniqueIDEvent_1413737f0>,               // 0x48
    SingletonStorage_1413737f0,                             // 0x50
    EventSourceOf_1413737f0<ScriptStatsEvent_1413737f0>                // 0x58
{
    unsigned char ucInterface[24];            // 0xB0
    unsigned char ucMemoryPagePolicy[48];     // 0xC8
    unsigned char ucScriptLoader[56];         // 0xF8
    unsigned char ucLogger[176];              // 0x130
    HandlePolicy_1413737f0 kHandlePolicy;     // 0x1E0
    BindPolicy_1413737f0 kObjectBindPolicy;  // 0x288

    NotifyControl_1413737f0 ProcessEvent(const UniqueIDEvent_1413737f0& arEvt, EventSource_1413737f0<UniqueIDEvent_1413737f0>* apSource);
};

// Handles a change of a reference's unique ID: releases the stale handle and rebinds or rewires the scripts.
// GameVMStub_1413737f0::ProcessEvent  // src: PC_PDB_2019 0x1413737f0
NotifyControl_1413737f0 GameVMStub_1413737f0::ProcessEvent(const UniqueIDEvent_1413737f0& arEvt, EventSource_1413737f0<UniqueIDEvent_1413737f0>* apSource)
{
    TlsMarkerScope_1413737f0 scope(18);

    unsigned __int64 uiOldHandle = kHandlePolicy.EmptyHandle();
    unsigned __int64 uiNewHandle = kHandlePolicy.EmptyHandle();

    bool bOldIsNull = false;
    bool bNewIsNull = false;

    if (arEvt.usOldUniqueID == 0)
    {
        bOldIsNull = (arEvt.uiOldBaseID == 0);
        uiOldHandle = GameScript_HandlePolicy_GetHandleForFormID(arEvt.uiOldBaseID);
    }
    else
    {
        uiOldHandle = GameScript_HandlePolicy_GetHandleForInventoryID(arEvt.usOldUniqueID, arEvt.uiOldBaseID);
    }

    if (arEvt.usNewUniqueID == 0)
    {
        bNewIsNull = (arEvt.uiNewBaseID == 0);
        uiNewHandle = GameScript_HandlePolicy_GetHandleForFormID(arEvt.uiNewBaseID);
    }
    else
    {
        uiNewHandle = GameScript_HandlePolicy_GetHandleForInventoryID(arEvt.usNewUniqueID, arEvt.uiNewBaseID);
    }

    unsigned __int64 uiReleaseHandle = bNewIsNull ? uiOldHandle : uiNewHandle;
    if (uiReleaseHandle != kHandlePolicy.EmptyHandle())
    {
        GameVM_ForceReleaseObject(this, uiReleaseHandle);
    }

    if (bOldIsNull)
    {
        unsigned __int64 uiObjectHandle = GameScript_HandlePolicy_GetHandleForFormID(arEvt.uiObjectID);
        GameScript_ObjectBindPolicy_InitInventoryItemScripts(&kObjectBindPolicy, uiNewHandle, uiObjectHandle);
    }
    else if (!bNewIsNull)
    {
        GameVM_HandleChanged(this, uiOldHandle, uiNewHandle);
    }

    return kNotifyContinue_1413737f0;
}
}   // namespace f4m_1413737f0

// @f4 0x141373aa0
// GameVM::SaveGame   bgsgamevm.cpp:1665
namespace f4m_141373ab0 {
class BSStorage;
class GameVM;
namespace BSStorageDefs {
enum ErrorCode {};
}
void GameVM_SaveGame(uint8_t *self,uint8_t *a1);
class BSStorage {
    friend void GameVM_SaveGame(uint8_t *self,uint8_t *a1);
protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64);
};
class GameVM {
    friend void GameVM_SaveGame(uint8_t *self,uint8_t *a1);
public:
    bool IsCompletelyFrozen() const;
private:
    bool SaveGameImpl(BSStorage &, bool);
};

extern uint8_t DAT_142d8dce0;
extern int64_t pSaveLoadManager;
extern __declspec(thread) uint32_t etMemContextS;

void BSScript_ErrorLogger_PostError(uint8_t *, char *, uint32_t);
uint8_t BSFixedString_ctor(uint8_t *);
void BSFixedString_dtor(uint8_t *);
uint8_t BSScript_ICachedErrorMessage_ctor(uint8_t *);
void BSScript_ICachedErrorMessage_dtor(uint8_t *);
void BSScript_ErrorLogger_PostCachedError(uint8_t *, uint8_t *, uint32_t);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void GameVM_SaveGame(uint8_t *self,uint8_t *a1)
{
    int64_t *v2;
    int64_t v3;
    bool v4;
    bool v5;
    uint32_t EVar6;
    uint16_t home_18;
    struct { uint8_t **f0; char *f1; } m_s38;
    uint8_t s28[16];

    MemoryContextScope ctx0(0x12);
    v4 = ((GameVM *)(self))->IsCompletelyFrozen();
    if (v4) {
        if (*(int64_t *)(self + 0xb8) != 0) {
            v4 = *(bool *)(pSaveLoadManager + 0x3c);
            v5 = ((GameVM *)(self))->SaveGameImpl(*(BSStorage *)(a1), v4);
            if (!v5) {
                BSScript_ErrorLogger_PostError ((uint8_t *)(self + 0x130), "Errors occurred while saving the Papyrus save game data",2);
            }
            if (v4 == false) {
                (*(void (**)(int64_t *))(**(int64_t **)(self + 0xb8) + 0x28))(*(int64_t **)(self + 0xb8));
                return;
            }
        }
    }
    else {
        BSScript_ICachedErrorMessage_ctor((uint8_t *)&m_s38.f0);
        m_s38.f0 = (uint8_t **)(&DAT_142d8dce0);
        m_s38.f1 = "Someone tried to save without freezing the Papyrus VM first. Script save will be flagged as invalid!" ;
        BSFixedString_ctor(s28);
        BSScript_ErrorLogger_PostCachedError((uint8_t *)(self + 0x130),(uint8_t *)&m_s38.f0,2);
        BSFixedString_dtor(s28);
        BSScript_ICachedErrorMessage_dtor((uint8_t *)&m_s38.f0);
        v2 = *(int64_t **)(self + 0xb8);
        if (v2 != (int64_t *)0x0) {
            (*(void (**)(int64_t *, uint8_t *))(*v2 + 0x18))(v2,a1);
            home_18 = 0xffff;
            if (!((a1[0x18] == (uint8_t)0x0) || (*(int64_t *)(a1 + 0x10) == 0))) {
                EVar6 = ((uint32_t)(((BSStorage *)(a1))->PrepareStreamBuffer(2)));
                if (EVar6 == 0) {
                    v3 = *(int64_t *)(a1 + 0x10);
                    **(uint16_t **)(v3 + 0x10) = home_18;
                    v2 = (int64_t *)(v3 + 0x10);
                    *v2 = *v2 + 2;
                    return;
                }
            }
            else {
                (*(void (**)(uint8_t *, uint64_t, uint16_t *))(*(int64_t *)a1 + 0x28))(a1,2,&home_18);
            }
        }
    }
    return;
}
}   // namespace f4m_141373ab0

// @f4 0x141373c40
// GameVM::LoadGame   bgsgamevm.cpp:1784
namespace f4m_141373c50 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* data;
};

class BSStorage;

// The engine's main heap.
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(uint64_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

namespace BSScript {

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T aMessage) : errorMessage(aMessage) {}
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

private:
    T errorMessage;
    BSFixedString cachedMessage;
};
}

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };

    void PostError(const char* apMessage, Severity aeSeverity) {
        PostCachedError(Internal::CachedErrorMessageImpl<const char*>(apMessage), aeSeverity);
    }

private:
    void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity);
};

class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void CleanupSave();
    virtual void CleanupLoad();
};
}

class GameVM;

// Binds the scripts of every reference in a cell (the lambda of GameVM::LoadGame).
struct InitScriptsFunctor {
    GameVM* pVM;
};

class TESObjectCELL {
public:
    bool IsAttached() const { return cCellState == 8; }

    BSContainer::ForEachResult TESObjectCELL_ForEachReference(InitScriptsFunctor& arFunctor);

    char aUnknown00[0x44];
    uint8_t cCellState;
};

struct GridCell {
    TESObjectCELL* pCell;
};

class GridCellArray {
public:
    GridCell* Get(uint32_t auiX, uint32_t auiY) const;

    char aUnknown00[0x10];
    uint32_t uiDimension;
};

class TES {
public:
    TESObjectCELL* GetSkyCell() const;

    char aUnknown00[0x18];
    GridCellArray* pGridCells;
    char aUnknown20[0x38];
    TESObjectCELL* pInteriorCell;
};

extern TES* tes_f;

// The game's message box callback: a vtable and a reference count. The vtable pointer is a plain member here because
// the one class built in this function, ExitToMainMenuCallback, is local to the game's GameVM.cpp and its vtable can
// only be referenced by address.
class IMessageBoxCallback {
public:
    IMessageBoxCallback() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }

    const void* pVTable;
    uint32_t uiRefCount;
};

// The vtable of the game's ExitToMainMenuCallback (a class local to GameVM.cpp).
extern const void* const DAT_142d92b08[];

// Returns to the main menu when the message box is closed.
class ExitToMainMenuCallback : public IMessageBoxCallback {
public:
    ExitToMainMenuCallback() { pVTable = DAT_142d92b08; }
};

enum WARNING_TYPES {
    WARNING_SAVE_LOAD = 6
};

class MessageMenuManager {
public:
    void CreateOKMessage(const char* apTitle, const char* apMessage, IMessageBoxCallback* apCallback, WARNING_TYPES aeWarning,
                         bool abShowAgain);
};

extern MessageMenuManager* DAT_1458d0ae8;
extern const char DAT_142c4bb83[];
extern SettingT<GameSettingCollection> sSaveGameCorruptMenuMessage;

class GameVM {
public:
    void LoadGame(const BSStorage& aStorage);
    void UpdateGameTime();

private:
    bool LoadGameImpl(const BSStorage& aStorage, bool& abFatalLoad);

public:
    char aUnknown00[0xb8];
    BSScript::IVMSaveLoadInterface* pSaveLoadInterface;
    char aUnknownC0[0x70];
    BSScript::ErrorLogger kLogger;
};

// Loads the script state of a save game.
// src: PC_PDB_2019 0x141373c50
void GameVM::LoadGame(const BSStorage& aStorage) {
    if (pSaveLoadInterface) {
        UpdateGameTime();
        TES* pTES = tes_f;
        {
            InitScriptsFunctor kInitScripts = {this};
            if (pTES->pInteriorCell) {
                pTES->pInteriorCell->TESObjectCELL_ForEachReference(kInitScripts);
            } else {
                GridCellArray* pGrid = pTES->pGridCells;
                BSContainer::ForEachResult eResult = BSContainer::kContinue;
                for (uint32_t uiX = 0; uiX < pGrid->uiDimension && eResult == BSContainer::kContinue; ++uiX) {
                    for (uint32_t uiY = 0; uiY < pGrid->uiDimension && eResult == BSContainer::kContinue; ++uiY) {
                        TESObjectCELL* pCell = pGrid->Get(uiX, uiY)->pCell;
                        if (pCell && pCell->IsAttached()) {
                            eResult = pCell->TESObjectCELL_ForEachReference(kInitScripts);
                        }
                    }
                }
                if (eResult == BSContainer::kContinue) {
                    TESObjectCELL* pSkyCell = pTES->GetSkyCell();
                    if (pSkyCell && pSkyCell->IsAttached()) {
                        pSkyCell->TESObjectCELL_ForEachReference(kInitScripts);
                    }
                }
            }
        }
        {
            bool bfatalLoad = false;
            if (!LoadGameImpl(aStorage, bfatalLoad)) {
                kLogger.PostError("Errors occurred while loading the Papyrus save game data", BSScript::ErrorLogger::kFatal);
            }
            if (bfatalLoad) {
                DAT_1458d0ae8->CreateOKMessage(DAT_142c4bb83, sSaveGameCorruptMenuMessage.uValue.str, new ExitToMainMenuCallback,
                                               WARNING_SAVE_LOAD, false);
            }
        }
        pSaveLoadInterface->CleanupLoad();
    }
}
}   // namespace f4m_141373c50

// @f4 0x141373e70
// GameVM::Revert   bgsgamevm.cpp:1830
namespace f4m_141373e80 {
class BSFixedString {
public:
    ~BSFixedString();
    void* data;
};

struct CachedString_FUN_141b41ca0 {
    CachedString_FUN_141b41ca0();
    BSFixedString str;
};

class ErrorMessageCore_FUN_14270a120 {
public:
    ErrorMessageCore_FUN_14270a120();
    virtual void Unk00();
};

class ErrorMessage_FUN_14270a140 : public ErrorMessageCore_FUN_14270a120 {
public:
    ~ErrorMessage_FUN_14270a140();
};

namespace BSScript {
namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ErrorMessage_FUN_14270a140 {
public:
    CachedErrorMessageImpl(T m) : message(m) {}
    virtual void Unk00();
    T message;
    CachedString_FUN_141b41ca0 cached;
};
}
}

typedef BSScript::Internal::CachedErrorMessageImpl<const char*> ErrorText;

class ErrorLog;
void BSScript_ErrorLogger_PostCachedError(ErrorLog* log, ErrorText& error, int severity);
void GameScript_ObjectBindPolicy_ResetAllScripts(void* p);

class VMHost {
public:
    void GameVM_DropAllRunningData();
    void GameVM_Revert();
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* errorLog;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* subsystem;
};

void VMHost::GameVM_Revert()
{
    {
        ErrorText error("Reverting game...");
        BSScript_ErrorLogger_PostCachedError((ErrorLog*)&errorLog, error, 0);
    }
    GameVM_DropAllRunningData();
    GameScript_ObjectBindPolicy_ResetAllScripts(&subsystem);
}
}   // namespace f4m_141373e80

// @f4 0x141373ef0
// GameVM::DumpRunningStacksToLog   bgsgamevm.cpp:1848
namespace f4m_141373f00 {
// src: reasoned timer factors and timeout diagnostic referenced by the stack dump.
extern const float BSPrecisionTimer_fFrequencyMS;
extern const float DAT_142c87544;
extern const char DAT_142d92e20[];

// src: PC_PDB_2019 0x141b158f0
class BSPrecisionTimer {
public:
    static int64_t GetTimer();
};

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

namespace BSScript {

// src: PC_PDB_2019 0x14270a120
class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& message) const = 0;
};

namespace Internal {

// src: RTTI
template <class Message>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    explicit CachedErrorMessageImpl(Message message) : message(message) {}
    virtual void GetErrorMsg(BSFixedString& result) const;

private:
    Message message;
    mutable BSFixedString cachedMessage;
};

} // namespace Internal

// src: PC_PDB_2019 0x14270a8f0
class ErrorLogger {
public:
    virtual ~ErrorLogger();

    enum Severity { kInfo, kWarning, kError, kFatal };

    template <class Message>
    void PostError(Message message, Severity severity) {
        Internal::CachedErrorMessageImpl<Message> cachedError(message);
        PostCachedError(cachedError, severity);
    }

private:
    void PostCachedError(const ICachedErrorMessage& message, Severity severity);
};

// src: RTTI and the VM update and freeze calls.
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void SetLinkedCallback();
    virtual void TraceStack();
    virtual void Update(float seconds);
    virtual void UpdateTasklets(float seconds);
    virtual void SetFrozen(bool frozen);
    virtual bool IsCompletelyFrozen() const;
};

// src: RTTI and the stack dump call.
class IVMDebugInterface {
public:
    virtual ~IVMDebugInterface();
    virtual void DumpRunningStacksToLog();
};

class IVMSaveLoadInterface;

} // namespace BSScript

namespace GameScript {

// src: RTTI and the GameVM member layout.
class Logger : public BSScript::ErrorLogger {
private:
    std::aligned_storage<168, 8>::type loggerState;
};

} // namespace GameScript

// src: PC_PDB_2019 GameVM base layout and the event source's sink lists.
struct GameVMEventSource {
    struct SinkArray {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };

    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegistrations;
    SinkArray pendingUnregistrations;
    bool notifying;
};

// src: PC_PDB_2019 GameVM layout through bFrozen.
class GameVM {
public:
    void DumpRunningStacksToLog();
    void Update(float seconds);

private:
    const void* clientVMVtable;
    const void* stackCallbackSaveVtable;
    const void* scriptStatsSinkVtable;
    const void* inputLayerDestroyedSinkVtable;
    const void* positionPlayerSinkVtable;
    const void* formDeleteSinkVtable;
    const void* formIDRemapSinkVtable;
    const void* initScriptSinkVtable;
    const void* resolveNPCTemplatesSinkVtable;
    const void* uniqueIDChangeSinkVtable;
    bool singletonInitialized;
    GameVMEventSource statsEventSource;
    BSScript::IVirtualMachine* pImpl;
    BSScript::IVMSaveLoadInterface* pSaveLoadInterface;
    BSScript::IVMDebugInterface* pDebugInterface;
    std::aligned_storage<48, 8>::type kMemoryPagePolicy;
    std::aligned_storage<56, 8>::type kScriptLoader;
    GameScript::Logger kLogger;
    std::aligned_storage<168, 8>::type kHandlePolicy;
    std::aligned_storage<216, 8>::type kObjectBindPolicy;
    const void* pScriptStore;
    std::aligned_storage<392, 8>::type kFragmentSystem;
    std::aligned_storage<256, 8>::type kProfiler;
    std::aligned_storage<8, 8>::type kSavePatcher;
    BSSpinLock kFreezeLock;
    bool bFrozen;
};

// src: reasoned alias for the atomic lock operations' count type.
typedef volatile long InterlockedCount;

// src: PC_PDB_2019 0x141373f00
void GameVM::DumpRunningStacksToLog() {
    if (pDebugInterface == nullptr) {
        return;
    }

    {
        BSAutoLock<BSSpinLock> guard(kFreezeLock);
        bFrozen = true;
    }

    const int64_t startTime = BSPrecisionTimer::GetTimer();
    bool timedOut = false;
    const int64_t timeout = static_cast<int64_t>(DAT_142c87544 * BSPrecisionTimer_fFrequencyMS);
    BSSpinLock* freezeLock = &kFreezeLock;
    for (;;) {
        bool frozen = false;
        const uint32_t threadID = GetCurrentThreadId();
        InterlockedCount* count = reinterpret_cast<InterlockedCount*>(&freezeLock->lockCount);
        if (freezeLock->owningThread == threadID) {
            _InterlockedIncrement(count);
        } else {
            unsigned int spins = 0;
            while (_InterlockedCompareExchange(count, 1, 0) != 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
            }
            freezeLock->owningThread = threadID;
            _mm_mfence();
        }

        if (bFrozen) {
            frozen = pImpl->IsCompletelyFrozen();
        }
        freezeLock->Unlock();

        if (frozen || timedOut) {
            break;
        }

        Update(0.0f);
        pImpl->UpdateTasklets(0.0f);
        if (BSPrecisionTimer::GetTimer() - startTime > timeout) {
            kLogger.PostError(DAT_142d92e20, BSScript::ErrorLogger::kError);
            timedOut = true;
        }
    }

    if (!timedOut) {
        pDebugInterface->DumpRunningStacksToLog();
    }

    {
        BSAutoLock<BSSpinLock> guard(kFreezeLock);
        bFrozen = false;
    }
}
}   // namespace f4m_141373f00

// @f4 0x141374830
// GameVM::ReloadScripts   bgsgamevm.cpp:2034
namespace f4m_141374840 {
// src: PC_PDB_2019 0x141374840

extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
public:
    static MemoryManager& GetSingleton();
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

void BSFixedString_ctor(BSFixedString* apString);
void BSFixedString_dtor(BSFixedString* apString);
const char* BSFixedString_QString(const BSFixedString* apString);

int BSsprintf(char* apBuffer, size_t auiSize, const char* apFormat, ...);

extern const void* const DAT_142d8dce0[];
extern const char DAT_142d92f48[];
extern const char DAT_142d92fa0[];
extern const char DAT_142d92fb0[];
extern const char DAT_142d92fc8[];
extern const char DAT_142d92fe0[];
extern const void* const DAT_142d8dfc8[];

struct ICachedErrorMessage {
    const void* const* pVTable;
};
void BSScript_ICachedErrorMessage_ctor(ICachedErrorMessage* apMessage);
void BSScript_ICachedErrorMessage_dtor(ICachedErrorMessage* apMessage);

struct CachedStringErrorMessage : ICachedErrorMessage {
    explicit CachedStringErrorMessage(const char* apText)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        pVTable = DAT_142d8dce0;
        pText = apText;
        BSFixedString_ctor(&sCached);
    }
    ~CachedStringErrorMessage()
    {
        BSFixedString_dtor(&sCached);
        BSScript_ICachedErrorMessage_dtor(this);
    }
    const char* pText;
    BSFixedString sCached;
};

struct CachedBufferErrorMessage : ICachedErrorMessage {
    explicit CachedBufferErrorMessage(char* apText)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        pVTable = DAT_142d8dfc8;
        pText = apText;
        BSFixedString_ctor(&sCached);
    }
    ~CachedBufferErrorMessage()
    {
        BSFixedString_dtor(&sCached);
        BSScript_ICachedErrorMessage_dtor(this);
    }
    char* pText;
    BSFixedString sCached;
};

class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning = 1, kError = 2 };
};
void BSScript_ErrorLogger_PostCachedError(ErrorLogger* apLogger, const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity);

class BSStorage {
public:
    enum SeekMode { kSeekSet = 0 };
    BSStorage() : uiRefCount(0), pStreamBuffer(0) {}
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual int Seek(uint64_t auiOffset, SeekMode aeMode) const;

    uint32_t uiRefCount;
    void* pStreamBuffer;
};
uint64_t BSCounterStorage_GetSize(const BSStorage* apStorage);
void BSStorage_dtor(BSStorage* apStorage);

extern const void* const DAT_142d92260[];

struct BSCounterStorage {
    BSCounterStorage()
    {
        pVTable = DAT_142d92260;
        uiRefCount = 0;
        pStreamBuffer = 0;
        bFlag = false;
        uiCount = 0;
        uiPosition = 0;
    }
    ~BSCounterStorage() { BSStorage_dtor(reinterpret_cast<BSStorage*>(this)); }
    BSStorage& AsStorage() { return *reinterpret_cast<BSStorage*>(this); }

    const void* const* pVTable;
    uint32_t uiRefCount;
    void* pStreamBuffer;
    bool bFlag;
    uint64_t uiCount;
    uint64_t uiPosition;
};

class BSMemStorageHeapAllocator {
};

template <class Allocator>
class BSMemStorageAllocated : public BSStorage {
public:
    void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    explicit BSMemStorageAllocated(uint64_t auiSize);
    char pad20[0x38 - 0x18];
};

struct BSTObjectArenaScrapAllocBase {
    void* pAllocator;
};
void BSTObjectArenaScrapAllocBase_ctor(BSTObjectArenaScrapAllocBase* apThis);

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAlloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

void BSTObjectArena_dtor(void* apArena);

template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    struct Page {
        char aData[N * sizeof(T)];
        Page* pNext;
    };

    class iterator {
    public:
        iterator(T* apCurr, Page* apPage) : pCurr(apCurr), pPage(apPage) {}
        T& operator*() const { return *pCurr; }
        bool operator!=(const iterator& aRhs) const { return pCurr != aRhs.pCurr; }
        iterator& operator++()
        {
            ++pCurr;
            if ((char*)pCurr >= pPage->aData + sizeof(pPage->aData)) {
                pPage = pPage->pNext;
                if (pPage)
                    pCurr = (T*)pPage->aData;
            }
            return *this;
        }

        T* pCurr;
        Page* pPage;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena() { BSTObjectArena_dtor(this); }

    char* GetAddPos() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->aData + sizeof(pCurr->aData) && pCurr->pNext)
            pPos = pCurr->pNext->aData;
        return pPos;
    }
    iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : iterator(pHead ? (T*)pCurrHeadPos : 0, pHead);
    }
    iterator end() const { return iterator((T*)GetAddPos(), 0); }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};

struct BSTScatterTableDefaultHashPolicy;
template <class T, class Policy>
class BSTSet;

class IVirtualMachine {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual bool ReloadType(const char* apTypeName);
    virtual void V17();
    virtual void GetScriptsToReload(const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy>& akScriptFiles, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arFullReloadList);
    virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59(); virtual void V60();
    virtual void PostError(const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity);
};

class IVMSaveLoadInterface {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void CleanupSave();
    virtual void CleanupLoad();
};

class GameVM;
void GameVM_FreezeAndWait(GameVM* apThis);
bool GameVM_IsCompletelyFrozen(const GameVM* apThis);
void GameVM_EndSaveLoad(GameVM* apThis);
void GameVM_UnregisterForAllGameEvents(GameVM* apThis);
void GameVM_DropAllRunningData(GameVM* apThis);
bool GameVM_SaveGameImpl(GameVM* apThis, BSStorage& arStorage, bool abCounting);
bool GameVM_LoadGameImpl(GameVM* apThis, const BSStorage& aStorage, bool& arbFatalLoad);
void GameScript_ObjectBindPolicy_StartSaveLoad(void* apPolicy);
void GameScript_ObjectBindPolicy_ResetAllScripts(void* apPolicy);

class GameVM {
public:
    char pad000[0xb0];
    IVirtualMachine* pImpl;
    IVMSaveLoadInterface* pSaveLoadInterface;
    char pad0c0[0x130 - 0xc0];
    ErrorLogger kLogger;
    char pad131[0x288 - 0x131];
    char kObjectBindPolicy[0xd8];
    char pad360[0x619 - 0x360];
    bool bSaveLoad;

    void ReloadScripts(const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy>& akScriptFiles, bool abKeepData, uint32_t* apuiScriptsSucceeded, uint32_t* apuiScriptsFailed);
};

void GameVM::ReloadScripts(const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy>& akScriptFiles, bool abKeepData, uint32_t* apuiScriptsSucceeded, uint32_t* apuiScriptsFailed)
{
    MemoryContextScope scope(0x12);
    bool bsuccess = false;
    BSScript_ErrorLogger_PostCachedError(&kLogger, CachedStringErrorMessage(DAT_142d92f48), ErrorLogger::kInfo);
    uint32_t uiSucceeded = 0;
    uint32_t uiFailed = 0;
    BSStorage* pStorage = 0;
    if (abKeepData) {
        GameVM_FreezeAndWait(this);
        GameScript_ObjectBindPolicy_StartSaveLoad(kObjectBindPolicy);
        bSaveLoad = true;
        GameVM_UnregisterForAllGameEvents(this);
        if (GameVM_IsCompletelyFrozen(this) && pSaveLoadInterface) {
            BSCounterStorage kcounterStorage;
            bsuccess = GameVM_SaveGameImpl(this, kcounterStorage.AsStorage(), true);
            pStorage = new BSMemStorageAllocated<BSMemStorageHeapAllocator>(BSCounterStorage_GetSize(&kcounterStorage.AsStorage()));
            bsuccess = bsuccess && GameVM_SaveGameImpl(this, *pStorage, false);
            pSaveLoadInterface->CleanupSave();
        }
    } else {
        bsuccess = true;
    }
    if (bsuccess) {
        GameVM_DropAllRunningData(this);
        BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> kfullReloadList;
        pImpl->GetScriptsToReload(akScriptFiles, kfullReloadList);
        char sbuffer[1024];
        for (BSFixedString& rname : kfullReloadList) {
            IVirtualMachine* pTypeVM = pImpl;
            const char* pName = BSFixedString_QString(&rname);
            if (pTypeVM->ReloadType(pName)) {
                BSsprintf(sbuffer, sizeof(sbuffer), DAT_142d92fa0, BSFixedString_QString(&rname));
                IVirtualMachine* pVM = pImpl;
                pVM->PostError(CachedBufferErrorMessage(sbuffer), ErrorLogger::kInfo);
                ++uiSucceeded;
            } else {
                BSsprintf(sbuffer, sizeof(sbuffer), DAT_142d92fb0, BSFixedString_QString(&rname));
                IVirtualMachine* pVM = pImpl;
                pVM->PostError(CachedBufferErrorMessage(sbuffer), ErrorLogger::kError);
                ++uiFailed;
            }
        }
        GameScript_ObjectBindPolicy_ResetAllScripts(kObjectBindPolicy);
        if (abKeepData && pStorage) {
            pStorage->Seek(0, BSStorage::kSeekSet);
            bool bfatalLoad;
            bsuccess = GameVM_LoadGameImpl(this, *pStorage, bfatalLoad);
            pSaveLoadInterface->CleanupLoad();
        }
    }
    if (abKeepData)
        GameVM_EndSaveLoad(this);
    delete pStorage;
    if (!bsuccess)
        BSScript_ErrorLogger_PostCachedError(&kLogger, CachedStringErrorMessage(DAT_142d92fc8), ErrorLogger::kError);
    else
        BSScript_ErrorLogger_PostCachedError(&kLogger, CachedStringErrorMessage(DAT_142d92fe0), ErrorLogger::kInfo);

    if (apuiScriptsSucceeded)
        *apuiScriptsSucceeded = uiSucceeded;
    if (apuiScriptsFailed)
        *apuiScriptsFailed = uiFailed;
}
}   // namespace f4m_141374840

// @f4 0x141375ac0
// GameVM::SetPropertyValueLatent   bgsgamevm.cpp:2411
#pragma push_macro("BS_NOVTABLE")
namespace f4m_141375ad0 {
#define BS_NOVTABLE __declspec(novtable)

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* QString() const;

    void* pData;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject)
    {
        apObject->IncRef();
    }

    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    T* operator->() const { return pObject; }

    BSTSmartPointer(const BSTSmartPointer& arRhs) : pObject(arRhs.pObject)
    {
        if (arRhs.pObject)
            RefManager::Acquire(arRhs.pObject);
    }

    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            RefManager::Acquire(pObject);
    }

    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
            RefManager::Release(p);
    }

    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    uint32_t uiRefCount;
};

namespace BSScript
{
    class Object;
    class Variable;

    class BS_NOVTABLE IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor();

        static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    };

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0
        };

        TypeInfo() : uiData(0) { SetRawType(kNone); }
        void SetRawType(RawType aeType) { *reinterpret_cast<uint32_t*>(&uiData) = aeType; }

        uint64_t uiData;
    };

    class Variable
    {
    public:
        Variable() : uiValue(0) {}

        TypeInfo kType;
        uint64_t uiValue;
    };

    namespace ErrorLogger
    {
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };
    }

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
    };

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk0A();
        virtual void Unk0B();
        virtual void Unk0C();
        virtual void Unk0D();
        virtual void Unk0E();
        virtual void Unk0F();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Unk12();
        virtual void Unk13();
        virtual void Unk14();
        virtual void Unk15();
        virtual void Unk16();
        virtual void Unk17();
        virtual void Unk18();
        virtual void Unk19();
        virtual void Unk1A();
        virtual void Unk1B();
        virtual void Unk1C();
        virtual void Unk1D();
        virtual void Unk1E();
        virtual void Unk1F();
        virtual void Unk20();
        virtual void Unk21();
        virtual void Unk22();
        virtual bool SetPropertyValue(const BSTSmartPointer<Object>& arspObject, const char* apPropName, const Variable& arValue, const BSTSmartPointer<IStackCallbackFunctor>& arCallback);
        virtual void Unk24();
        virtual void Unk25();
        virtual void Unk26();
        virtual void Unk27();
        virtual void Unk28();
        virtual void Unk29();
        virtual void Unk2A();
        virtual void Unk2B();
        virtual void Unk2C();
        virtual void Unk2D();
        virtual void Unk2E();
        virtual void Unk2F();
        virtual void Unk30();
        virtual void Unk31();
        virtual void Unk32();
        virtual void Unk33();
        virtual void Unk34();
        virtual void Unk35();
        virtual void Unk36();
        virtual void Unk37();
        virtual void Unk38();
        virtual void Unk39();
        virtual void Unk3A();
        virtual void Unk3B();
        virtual void PostError(const ICachedErrorMessage& arMessage, uint32_t auiStackID, ErrorLogger::Severity aeSeverity);
    };
}

extern const void* const DAT_142d93440[];

struct SetPropertyErrorLambda
{
    SetPropertyErrorLambda(const BSTSmartPointer<BSScript::Object>& arspObject, const BSFixedString& arPropName)
        : rspObject(arspObject), rPropName(arPropName)
    {
    }

    const BSTSmartPointer<BSScript::Object>& rspObject;
    const BSFixedString& rPropName;
};

namespace BSScript
{
    namespace Internal
    {
        class BS_NOVTABLE CachedErrorMessageBase : public ICachedErrorMessage
        {
        protected:
            explicit CachedErrorMessageBase(const void* const* apVftable) { *reinterpret_cast<const void* const**>(this) = apVftable; }
        };

        class BS_NOVTABLE SetPropertyErrorMessage : public CachedErrorMessageBase
        {
        public:
            explicit SetPropertyErrorMessage(const SetPropertyErrorLambda& arFunctor)
                : CachedErrorMessageBase(DAT_142d93440), rFunctor(arFunctor)
            {
            }

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            const SetPropertyErrorLambda& rFunctor;
            BSFixedString sMessage;
        };
    }
}

struct SpinLockInit : public BSSpinLock
{
    SpinLockInit()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

namespace
{
    class BaseCallbackAdapter : public BSScript::IStackCallbackFunctor
    {
    public:
        BaseCallbackAdapter() : uiState(0) {}
        virtual ~BaseCallbackAdapter();

        SpinLockInit kLock;
        uint32_t uiState;
        BSScript::Variable kResult;
    };

    class LatentCallback : public BaseCallbackAdapter
    {
    public:
        struct NoReturnValueTag {};

        LatentCallback(const BSTSmartPointer<BSScript::IVirtualMachine>& arpVM, uint32_t auiStackID, NoReturnValueTag)
            : pVM(arpVM), uiStackID(auiStackID), bReturnsValue(false)
        {
        }
        virtual ~LatentCallback();

        BSTSmartPointer<BSScript::IVirtualMachine> pVM;
        uint32_t uiStackID;
        bool bReturnsValue;
    };
}

class GameVM
{
public:
    void SetPropertyValueLatent(const BSTSmartPointer<BSScript::Object>& aspObject, const BSFixedString& aPropName, const BSScript::Variable& aValue, uint32_t auiStackID);

    uint8_t pad00[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine> pImpl;
};

// src: PC_PDB_2019 0x141375ad0
void GameVM::SetPropertyValueLatent(const BSTSmartPointer<BSScript::Object>& aspObject, const BSFixedString& aPropName, const BSScript::Variable& aValue, uint32_t auiStackID)
{
    bool bFailed;
    {
        LatentCallback* pCallback = new LatentCallback(pImpl, auiStackID, LatentCallback::NoReturnValueTag());
        BSScript::IVirtualMachine* pVM = pImpl.pObject;
        BSTSmartPointer<BSScript::IStackCallbackFunctor> spCallback(pCallback);
        const char* pName = aPropName.QString();
        bFailed = !pVM->SetPropertyValue(aspObject, pName, aValue, spCallback);
    }

    if (bFailed)
    {
        pImpl->PostError(
            BSScript::Internal::SetPropertyErrorMessage(SetPropertyErrorLambda(aspObject, aPropName)),
            auiStackID, BSScript::ErrorLogger::kError);
    }
}
}   // namespace f4m_141375ad0
#pragma pop_macro("BS_NOVTABLE")

// @f4 0x141376920
// GameVM::SaveUserLogs   bgsgamevm.cpp:2624
namespace f4m_141376930 {
namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
}

class BSStorage {
public:
  virtual ~BSStorage();
  virtual unsigned __int64 GetSize() const = 0;
  virtual unsigned __int64 GetPosition() const = 0;
  virtual int Seek(unsigned __int64, int) const = 0;
  virtual int Read(unsigned __int64, unsigned char *) const = 0;
  virtual int Write(unsigned __int64, const unsigned char *) = 0;
  struct Buffer {
    char *start;
    char *end;
    char *cursor;
  };
  unsigned references;
  unsigned char streamFlags[4];
  Buffer *buffer;
  bool buffered;

protected:
  BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 aSize);

public:
  template <class T> int WriteData(T &value) {
    int error;
    if (buffered && buffer) {
      error = PrepareStreamBuffer(sizeof(T));
      if (!error) {
        Buffer *active = buffer;
        *reinterpret_cast<T *>(active->cursor) = value;
        active->cursor += sizeof(T);
      }
    } else {
      error = Write(sizeof(T), reinterpret_cast<const unsigned char *>(&value));
    }
    return error;
  }
};

namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

namespace BSScript {
class ErrorLogger;
}

struct UserLogEntry {
  BSFixedString key;
  BSScript::ErrorLogger *value;
  UserLogEntry *next;
};

struct UserLogIterator {
  UserLogEntry *cur;
  UserLogEntry *limit;
};

struct UserLogMap {
  __forceinline UserLogIterator Begin() const {
    UserLogIterator it = {0, 0};
    if (entries) {
      it.limit = entries + capacity;
      it.cur = entries;
      bool found = false;
      while (!found && it.cur < it.limit) {
        if (it.cur->next)
          found = true;
        else
          ++it.cur;
      }
    }
    return it;
  }

  __forceinline UserLogIterator End() const {
    UserLogIterator it;
    if (entries) {
      it.limit = entries + capacity;
      it.cur = it.limit;
    } else {
      it.cur = 0;
      it.limit = 0;
    }
    return it;
  }

  template <class F> __forceinline void ForEach(F &f) const {
    UserLogIterator it = Begin();
    UserLogIterator end = End();
    int result = 1;
    while (it.cur != end.cur && result == 1) {
      result = f(it.cur->key, it.cur->value);
      do {
        ++it.cur;
      } while (it.cur < it.limit && !it.cur->next);
    }
  }

  uint64_t pad00;
  uint32_t pad08;
  uint32_t capacity;
  uint32_t freeCount;
  uint32_t good;
  void *sentinel;
  void *allocator;
  UserLogEntry *entries;
};

struct SaveUserLogFunctor {
  bool bResult;
  BSStorage *pStorage;
  BSContainer::ForEachResult operator()(const BSFixedString &asLogName, const BSScript::ErrorLogger *apLogger);
};
extern int SaveUserLogFunctor_op_call(SaveUserLogFunctor *self, const BSFixedString &asLogName, const BSScript::ErrorLogger *apLogger);
inline BSContainer::ForEachResult SaveUserLogFunctor::operator()(const BSFixedString &asLogName, const BSScript::ErrorLogger *apLogger) {
  return static_cast<BSContainer::ForEachResult>(SaveUserLogFunctor_op_call(this, asLogName, apLogger));
}

class GameVM {
private:
  bool SaveUserLogs(BSStorage &arkStorage);
  char pad[0x8750];
  BSSpinLock kUserLogLock;
  UserLogMap kUserLogs;
};

// src: PC_PDB_2019 0x141376930
bool GameVM::SaveUserLogs(BSStorage &arkStorage) {
  BSAutoLock<BSSpinLock> kAutoLock(kUserLogLock);
  unsigned int uiCount = kUserLogs.capacity - kUserLogs.freeCount;
  bool bResult = arkStorage.WriteData(uiCount) == 0;
  if (bResult) {
    SaveUserLogFunctor kfunctor;
    kfunctor.bResult = true;
    kfunctor.pStorage = &arkStorage;
    kUserLogs.ForEach(kfunctor);
    bResult = kfunctor.bResult;
  }
  return bResult;
}
}   // namespace f4m_141376930

// @f4 0x141376bc0
// GameVM::LoadGameImpl   bgsgamevm.cpp:2684
namespace f4m_141376bd0 {
// src: PC_PDB_2019 0x141376bd0

extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

void BSFixedString_ctor(BSFixedString* apString);
void BSFixedString_dtor(BSFixedString* apString);

extern const void* const DAT_142d8dce0[];
extern const void* const DAT_142d93488[];
extern const char DAT_142d93200[];
extern const char DAT_142d93250[];

struct ICachedErrorMessage {
    const void* const* pVTable;
};
void BSScript_ICachedErrorMessage_ctor(ICachedErrorMessage* apMessage);
void BSScript_ICachedErrorMessage_dtor(ICachedErrorMessage* apMessage);

struct CachedStringErrorMessage : ICachedErrorMessage {
    explicit CachedStringErrorMessage(const char* apText)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        pVTable = DAT_142d8dce0;
        pText = apText;
        BSFixedString_ctor(&sCached);
    }
    ~CachedStringErrorMessage()
    {
        BSFixedString_dtor(&sCached);
        BSScript_ICachedErrorMessage_dtor(this);
    }
    const char* pText;
    BSFixedString sCached;
};

struct VersionErrorFunctor {
    const uint16_t* pVersion;
};

struct CachedVersionErrorMessage : ICachedErrorMessage {
    explicit CachedVersionErrorMessage(const VersionErrorFunctor& arFunctor)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        pVTable = DAT_142d93488;
        pFunctor = &arFunctor;
        BSFixedString_ctor(&sCached);
    }
    ~CachedVersionErrorMessage()
    {
        BSFixedString_dtor(&sCached);
        BSScript_ICachedErrorMessage_dtor(this);
    }
    const VersionErrorFunctor* pFunctor;
    BSFixedString sCached;
};

class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning = 1, kError = 2 };
};
void BSScript_ErrorLogger_PostCachedError(ErrorLogger* apLogger, const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity);

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual int Read(uint64_t auiSize, void* apBuffer) const;
};

struct IHandleReaderWriter {
    const void* pVTable;
    const void* pPolicy;
};
void GameScript_SaveFileHandleReaderWriter_ctor(IHandleReaderWriter* apThis, const void* apPolicy);
void BSScript_IHandleReaderWriter_dtor(IHandleReaderWriter* apThis);

struct SaveFileHandleReaderWriter : IHandleReaderWriter {
    explicit SaveFileHandleReaderWriter(const void* apPolicy) { GameScript_SaveFileHandleReaderWriter_ctor(this, apPolicy); }
    ~SaveFileHandleReaderWriter() { BSScript_IHandleReaderWriter_dtor(this); }
};

class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
    virtual void Unk01();
    virtual bool LoadGame(const BSStorage& aStorage, IHandleReaderWriter& arHandles, bool& arbDataValid, bool& arbDataMissing);
};

class TypeInfo {
public:
    enum RawType { kNone = 0 };
    TypeInfo(RawType aType) : data(0) { rawType = aType; }
    union {
        RawType rawType;
        uint64_t data;
    };
};

class Variable {
public:
    Variable() : varType(TypeInfo::kNone), uiValue(0) {}
    ~Variable() { BSScript_Variable_Cleanup(this); }
    static void BSScript_Variable_Cleanup(Variable* apThis);
    TypeInfo varType;
    uint64_t uiValue;
};

class BSScrapArrayAllocator {
public:
    void* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray()
    {
        pHeap = 0;
        pBuffer = 0;
        uiBufferSize = 0;
        BSTArrayBase_ctor(this);
    }
    ~BSScrapArray()
    {
        if (pBuffer) {
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    struct iterator {
        iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& ar) const { return p != ar.p; }
        T* p;
    };
    iterator begin() const { return iterator(!size ? 0 : (T*)pBuffer); }
    iterator end() const { return iterator(!size ? 0 : (T*)pBuffer + size); }
};

struct Handler;
extern Handler* DAT_1459da230;
extern Handler* DAT_1459da228;
extern Handler* DAT_145add090;
extern Handler* DAT_145add3c8;
extern Handler* DAT_145adcde0;
extern Handler* DAT_145adccc0;
extern Handler* DAT_145adcbb0;
extern Handler* DAT_1459da220;
extern Handler* DAT_145adcf00;
extern Handler* DAT_145add3d0;
extern Handler* DAT_145add3c0;
extern Handler* DAT_145adc8f8;
extern Handler* DAT_145adcf30;
extern Handler* DAT_145adcff0;
extern Handler* DAT_145add0c8;

bool GameScript_TimerEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const BSStorage& aStorage, bool& arbDataValid);
bool GameScript_LOSEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const IHandleReaderWriter& arHandles, uint16_t ausVersion, const BSStorage& aStorage, bool& arbDataValid);
bool GameScript_SleepEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const BSStorage& aStorage, bool& arbDataValid);
bool GameScript_TrackedStatsEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const IHandleReaderWriter& arHandles, uint16_t ausVersion, const BSStorage& aStorage, bool& arbDataValid);
bool GameScript_InventoryEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const BSStorage& aStorage, uint16_t ausVersion, bool& arbDataValid);
bool GameScript_CustomEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const BSStorage& aStorage, bool& arbDataValid);
bool GameScript_CombatEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const IHandleReaderWriter& arHandles, const BSStorage& aStorage, uint16_t ausVersion, bool& arbDataValid);
bool GameScript_DistanceEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const IHandleReaderWriter& arHandles, const BSStorage& aStorage, bool& arbDataValid);
bool GameScript_MenuEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const IHandleReaderWriter& arHandles, const BSStorage& aStorage, uint16_t ausVersion, bool& arbDataValid);
bool GameScript_WaitEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const BSStorage& aStorage, bool& arbDataValid);
bool GameScript_TeleportEventHandler_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const BSStorage& aStorage, bool& arbDataValid);
bool GameScript_LoadAllBindingData(const BSStorage& aStorage);
bool GameScript_AnimCallbackMgr_LoadGame(Handler* apThis, const IVMSaveLoadInterface& arSLI, const BSStorage& aStorage, bool& arbDataValid);
bool GameScript_PathingCallbackMgr_LoadGame(Handler* apThis, const BSStorage& aStorage);
bool GameScript_QuestCallbackMgr_LoadGame(Handler* apThis, const BSStorage& aStorage);
bool GameScript_SoundCallbackMgr_LoadGame(Handler* apThis, const BSStorage& aStorage);

class GameVM;
bool GameVM_LoadUserLogs(GameVM* apThis, const BSStorage& aStorage, bool& arbDataValid);
bool GameVM_LoadDelayedFunctors(GameVM* apThis, const BSStorage& aStorage, uint16_t ausVersion, BSScrapArray<uint32_t>& arForceReturnLatents, bool& arbDataValid);
void GameScript_ObjectBindPolicy_ResolveScriptProperties(void* apPolicy);

class VirtualMachine {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48();
    virtual void ReturnFromLatent(uint32_t auiStackID, const Variable& arValue);
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55(); virtual void V56(); virtual void V57();
    virtual void V58(); virtual void V59();
    virtual void TraceStack(const ICachedErrorMessage& arMessage, uint32_t auiStackID, ErrorLogger::Severity aeSeverity);
};

class GameVM {
public:
    char pad000[0xb0];
    VirtualMachine* pImpl;
    IVMSaveLoadInterface* pSaveLoadInterface;
    char pad0c0[0x130 - 0xc0];
    ErrorLogger kLogger;
    char pad131[0x1e0 - 0x131];
    char kHandlePolicy[0xa8];
    char kObjectBindPolicy[0xd8];

private:
    bool LoadGameImpl(const BSStorage& aStorage, bool& arbFatalLoad);
};

static inline bool ReadVersion(const BSStorage& aStorage, uint16_t& arusVersion)
{
    uint16_t usValue;
    if (aStorage.Read(sizeof(usValue), &usValue) == 0) {
        arusVersion = usValue;
        return true;
    }
    return false;
}

bool GameVM::LoadGameImpl(const BSStorage& aStorage, bool& arbFatalLoad)
{
    BSScript_ErrorLogger_PostCachedError(&kLogger, CachedStringErrorMessage("Loading game..."), ErrorLogger::kInfo);
    GameScript_ObjectBindPolicy_ResolveScriptProperties(kObjectBindPolicy);
    SaveFileHandleReaderWriter handleReaderWriter(kHandlePolicy);
    bool bdataValid = true;
    bool bdataMissing = false;
    bool bloaded = pSaveLoadInterface->LoadGame(aStorage, handleReaderWriter, bdataValid, bdataMissing);
    MemoryContextScope scope(0x12);
    uint16_t usloadedVersion = 0;
    bloaded = bloaded && ReadVersion(aStorage, usloadedVersion);
    bdataMissing = bdataMissing || usloadedVersion == 0xffff;
    BSScrapArray<uint32_t> forceReturnLatents;
    if (!bdataMissing) {
        if (usloadedVersion > 0x11) {
            VersionErrorFunctor functor = { &usloadedVersion };
            BSScript_ErrorLogger_PostCachedError(&kLogger, CachedVersionErrorMessage(functor), ErrorLogger::kError);
            bloaded = false;
        } else if (bloaded) {
            bool bok = GameScript_TimerEventHandler_LoadGame(DAT_1459da230, *pSaveLoadInterface, aStorage, bdataValid)
                && GameVM_LoadUserLogs(this, aStorage, bdataValid)
                && GameVM_LoadDelayedFunctors(this, aStorage, usloadedVersion, forceReturnLatents, bdataValid)
                && GameScript_LOSEventHandler_LoadGame(DAT_1459da228, *pSaveLoadInterface, handleReaderWriter, usloadedVersion, aStorage, bdataValid)
                && GameScript_SleepEventHandler_LoadGame(DAT_145add090, *pSaveLoadInterface, aStorage, bdataValid)
                && GameScript_TrackedStatsEventHandler_LoadGame(DAT_145add3c8, *pSaveLoadInterface, handleReaderWriter, usloadedVersion, aStorage, bdataValid)
                && GameScript_InventoryEventHandler_LoadGame(DAT_145adcde0, *pSaveLoadInterface, aStorage, usloadedVersion, bdataValid)
                && GameScript_CustomEventHandler_LoadGame(DAT_145adccc0, *pSaveLoadInterface, aStorage, bdataValid);
            if (usloadedVersion >= 2)
                bok = bok && GameScript_CombatEventHandler_LoadGame(DAT_145adcbb0, *pSaveLoadInterface, handleReaderWriter, aStorage, usloadedVersion, bdataValid);
            if (usloadedVersion >= 3)
                bok = bok && GameScript_DistanceEventHandler_LoadGame(DAT_1459da220, *pSaveLoadInterface, handleReaderWriter, aStorage, bdataValid);
            if (usloadedVersion >= 5)
                bok = bok && GameScript_MenuEventHandler_LoadGame(DAT_145adcf00, *pSaveLoadInterface, handleReaderWriter, aStorage, usloadedVersion, bdataValid);
            if (usloadedVersion >= 9)
                bok = bok && GameScript_WaitEventHandler_LoadGame(DAT_145add3d0, *pSaveLoadInterface, aStorage, bdataValid)
                    && GameScript_TeleportEventHandler_LoadGame(DAT_145add3c0, *pSaveLoadInterface, aStorage, bdataValid);
            bloaded = bok && GameScript_LoadAllBindingData(aStorage)
                && GameScript_AnimCallbackMgr_LoadGame(DAT_145adc8f8, *pSaveLoadInterface, aStorage, bdataValid)
                && GameScript_PathingCallbackMgr_LoadGame(DAT_145adcf30, aStorage)
                && GameScript_QuestCallbackMgr_LoadGame(DAT_145adcff0, aStorage)
                && GameScript_SoundCallbackMgr_LoadGame(DAT_145add0c8, aStorage);
        }
    } else {
        BSScript_ErrorLogger_PostCachedError(&kLogger, CachedStringErrorMessage(DAT_142d93200), ErrorLogger::kError);
    }
    arbFatalLoad = !bloaded || bdataMissing;
    Variable noneVal;
    for (uint32_t uiStackID : forceReturnLatents) {
        VirtualMachine* pVM = pImpl;
        pVM->TraceStack(CachedStringErrorMessage(DAT_142d93250), uiStackID, ErrorLogger::kError);
        pImpl->ReturnFromLatent(uiStackID, noneVal);
    }
    return bloaded && bdataValid;
}
}   // namespace f4m_141376bd0

// @f4 0x1413771e0
// GameVM::LoadUserLogs   bgsgamevm.cpp:2783
namespace f4m_1413771f0 {
class BSStorage {
public:
    virtual ~BSStorage();
    virtual size_t getSize() const = 0;
    virtual size_t getPosition() const = 0;
    virtual int seek(size_t, int) const = 0;
    virtual int read(size_t, unsigned char*) const = 0;
    virtual int write(size_t, const unsigned char*) = 0;
};

class BSFixedStringCS {
public:
    BSFixedStringCS();
    BSFixedStringCS(const char*);
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS&);
    void* data;
};

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedStringCS&);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&&);
    void* data;
};

extern void** AssignStringHandle(void**, const char*);

extern BSFixedStringCS DAT_1458d0680;
extern unsigned DAT_1458d0688;
extern const char DAT_142c4bb83[];
extern void QEmptyString_2_destroy_empty();

class GameVM {
public:
    bool LoadUserLogs(const BSStorage& arStream, bool* apbSuccess);
    bool OpenUserLog(const BSFixedString& asLogName);

    char state[0x8750];
    BSSpinLock slUserLogLock;
};

template <class T>
__forceinline int ReadValue(const BSStorage& s, T& out) {
    T raw;
    int err = s.read(sizeof(T), reinterpret_cast<unsigned char*>(&raw));
    if (!err)
        out = raw;
    return err;
}

// src: PC_PDB_2019 0x1413771f0
bool GameVM::LoadUserLogs(const BSStorage& arStream, bool* apbSuccess)
{
    BSAutoLock<BSSpinLock> lock(slUserLogLock);
    unsigned uiCount = 0;
    int err = ReadValue(arStream, uiCount);
    bool bOk = err == 0;
    BSFixedString logName;
    for (unsigned i = 0; i < uiCount && bOk; ++i) {
        {
            BSFixedStringCS cs;
            unsigned length = 0;
            err = ReadValue(arStream, length);
            if (!err) {
                if (length) {
                    MemoryManager::AutoScrapBuffer buffer(length + 1u, 8);
                    char* chars = static_cast<char*>(buffer.pPtr);
                    err = arStream.read(length, reinterpret_cast<unsigned char*>(chars));
                    chars[length] = 0;
                    AssignStringHandle(&cs.data, chars);
                } else {
                    if (!(DAT_1458d0688 & 1)) {
                        DAT_1458d0688 |= 1;
                        new (&DAT_1458d0680) BSFixedStringCS(DAT_142c4bb83);
                        atexit(QEmptyString_2_destroy_empty);
                    }
                    cs = DAT_1458d0680;
                }
            }
            logName = BSFixedString(cs);
        }
        bOk = err == 0;
        if (bOk)
            *apbSuccess = OpenUserLog(logName) && *apbSuccess;
    }
    return bOk;
}
}   // namespace f4m_1413771f0

// @f4 0x141377550
// GameVM::HandleIDRemap   bgsgamevm.cpp:2936
namespace f4m_141377560 {
// src: PC_PDB_2019 0x141377560
// GameVM::HandleIDRemap: a form ID was remapped; tells the VM the old handle became the new one (allocations made
// meanwhile are tagged with memory context 0x12).

extern __declspec(thread) uint32_t etMemContextS;  // the thread's current memory context

class BSAutoMemContext
{
public:
    explicit BSAutoMemContext(uint32_t auiContext) : uiOldContext(etMemContextS) { etMemContextS = auiContext; }
    ~BSAutoMemContext() { etMemContextS = uiOldContext; }

    uint32_t uiOldContext;
};

namespace GameScript
{
class HandlePolicy
{
public:
    static uint64_t GetHandleForFormID(unsigned int aFormID);
};
}

class GameVM
{
private:
    void HandleIDRemap(unsigned int aOldID, unsigned int aNewID);
    void HandleChanged(uint64_t aOldHandle, uint64_t aNewHandle);
};

void GameVM::HandleIDRemap(unsigned int aOldID, unsigned int aNewID)
{
    BSAutoMemContext kContext(0x12);
    const uint64_t oldHandle = GameScript::HandlePolicy::GetHandleForFormID(aOldID);
    const uint64_t newHandle = GameScript::HandlePolicy::GetHandleForFormID(aNewID);
    HandleChanged(oldHandle, newHandle);
}
}   // namespace f4m_141377560

// @f4 0x141378640
// <lambda_070e0ad789e821c749ce9775d354103d>::operator()   bgsgamevm.cpp:733
namespace f4m_141378650 {
class TESObjectREFR;

// BSTArrayBase constructor and destructor (not declared in BSTArray.h yet; called as free functions on the base).
void BSTArrayBase_ctor(BSTArrayBase* apBase);
void BSTArrayBase_dtor(BSTArrayBase* apBase);

namespace BSScript {
class IVirtualMachine;

// The type of a script value.
class TypeInfo {
public:
    uint64_t uiRawType;
};

class Variable {
public:
    Variable& operator=(const Variable& arRHS)
    {
        Assign(arRHS);
        return *this;
    }

    // Moves by swapping, so the temporary releases what this held.
    Variable& operator=(Variable&& arRHS)
    {
        std::swap(arRHS.kType, kType);
        std::swap(arRHS.kValue, kValue);
        return *this;
    }

    ~Variable() { Cleanup(); }

private:
    void Cleanup();
    void Assign(const Variable& arRHS);

    TypeInfo kType;
    uint64_t kValue;   // the value union
};

}

// BSScript::Internal::CreateVarFromValue<TESObjectREFR> (not bound in the symbol map).
BSScript::Variable BSScript_Internal_CreateVarFromValue(TESObjectREFR* apValue, BSScript::IVirtualMachine& arVM);

// The scrap-heap block of a BSScrapArray.  src: symbol map (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), data(0), capacity(0) {}
    void Deallocate();

    void* pScrapHeap;   // guessed name
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    ~BSTArray()
    {
        if (this->data) {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    bool SetSize(uint32_t auiSize);

    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pEntry = static_cast<T*>(this->data) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i) {
            pEntry->~T();
            ++pEntry;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

// Sets the thread's memory context for its scope and restores the previous one (name is a guess).
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

typedef std::function<bool (BSScrapArray<BSScript::Variable>&)> ArgumentFunctor;

// What the closure refers to (layout from this function only; the first two members are not read here).
struct RefEventArguments {
    uint64_t uiUnknown00;               // meaning unknown
    uint64_t uiUnknown08;               // meaning unknown
    const ArgumentFunctor* pArgFunctor; // fills the event's own arguments
    TESObjectREFR* pRef;                // passed as the first argument
    BSScript::IVirtualMachine* pVM;
};

// The closure of a lambda in BGSGameVM.cpp: it puts the reference first, then the functor's arguments.
struct RefEventArgumentLambda {
    bool operator()(BSScrapArray<BSScript::Variable>& arArgs) const;

    const RefEventArguments& rArguments;
};

// src: PC_PDB_2019 0x141378650 (<lambda_070e0ad789e821c749ce9775d354103d>::operator(); closure type named here)
bool RefEventArgumentLambda::operator()(BSScrapArray<BSScript::Variable>& arArgs) const
{
    MemoryContextScope context(0x12);
    BSScrapArray<BSScript::Variable> eventArgsA;
    const bool bResult = (*rArguments.pArgFunctor)(eventArgsA);
    if (bResult) {
        arArgs.SetSize(eventArgsA.size + 1);
        {
            BSScript::Variable refVar = BSScript_Internal_CreateVarFromValue(rArguments.pRef, *rArguments.pVM);
            arArgs[0] = std::move(refVar);
        }
        for (uint32_t i = 0; i < eventArgsA.size; ++i) {
            arArgs[i + 1] = eventArgsA[i];
        }
    }
    return bResult;
}
}   // namespace f4m_141378650

// @f4 0x1413789a0
// <lambda_452e38260b64d797ca29636ec9f36734>::operator()   bgsgamevm.cpp:1983
namespace f4m_1413789b0 {
class BSFixedString
{
public:
	BSFixedString();
	~BSFixedString();
	BSFixedString& operator=(const char* apString);

	unsigned int QLength() const;
	const char* QString() const;

	const char* pData;
};

class FixedLengthMemoryManagementPol;

template <class CharT, int MAX_LENGTH, class MemoryPolicy>
class BSStringT
{
public:
	BSStringT() : pString(0), usLength(0), usMaxLength(0) {}
	~BSStringT() { pString = 0; }

	int SPrintF(const char* apFormat, ...);

	operator const CharT*() const { return pString ? pString : ""; }

	CharT Buffer[MAX_LENGTH];
	CharT* pString;
	unsigned short usLength;
	unsigned short usMaxLength;
};

namespace BSScript
{
	class IObjectHandlePolicy
	{
	public:
		virtual ~IObjectHandlePolicy();
		virtual void Unk08();
		virtual void Unk10();
		virtual void Unk18();
		virtual void Unk20();
		virtual void Unk28();
		virtual void Unk30();
		virtual void Unk38();
		virtual void Unk40();
		virtual void Unk48();
		virtual void Unk50();
		virtual void Unk58();
		virtual void Unk60();
		virtual void Unk68();
		virtual void Unk70();
		virtual void ConvertHandleToString(unsigned __int64 aHandle, BSFixedString& arString) const;
	};

	class VirtualMachine
	{
	public:
		unsigned char pad00[0x1e0];
		IObjectHandlePolicy HandlePolicy;
	};
}

// A closure that builds the heading for an event-registration dump: which object, and which script on it (all
// scripts when no name was given).
struct EventRegistrationHeadingLambda
{
	void lambda_452e3826_op_call(BSFixedString& arHeading) const;

	unsigned __int64 hObject;
	BSFixedString sScriptName;
	BSScript::VirtualMachine* pVM;
};

void EventRegistrationHeadingLambda::lambda_452e3826_op_call(BSFixedString& arHeading) const
{
	BSFixedString objectName;
	pVM->HandlePolicy.ConvertHandleToString(hObject, objectName);
	BSStringT<char, 1024, FixedLengthMemoryManagementPol> heading;
	if (sScriptName.QLength() == 0)
	{
		heading.SPrintF("Event registrations for all scripts on %s:", objectName.QString());
	}
	else
	{
		heading.SPrintF("Event registrations for [%s <%s>]:", sScriptName.QString(), objectName.QString());
	}
	arHeading = heading;
}
}   // namespace f4m_1413789b0

// @f4 0x14137a2b0
// TESObjectCELL::ForEachReference<<lambda_d9281a0a2b23aa21a9e0a0f8519828da> >   tesobjectcell.h:780
namespace f4m_14137a2c0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) target->Unlock();
    }
    BSSpinLock* target;
};

struct VObj14137a2c0 {
    virtual void vf0();
    virtual void vf8();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void* vf38(uint32_t a, void* item);
};

struct Self14137a2c0 {
    uint8_t unk0[0x70];
    void** data;
    uint64_t unk78;
    uint32_t count;
    uint8_t unk84[0xc0 - 0x84];
    BSSpinLock lock;
};

extern void GameScript_ObjectBindPolicy_InitScripts(void* dst, void* val);

int TESObjectCELL_ForEachReference(Self14137a2c0* self, uint8_t** arg2) {
    LockGuard guard(&self->lock);
    for (int64_t i = static_cast<int32_t>(self->count) - 1; i >= 0; --i) {
        void* item = self->data[i];
        if (item) {
            VObj14137a2c0* v = reinterpret_cast<VObj14137a2c0*>(*arg2 + 0x1e0);
            void* r = v->vf38(0x40, item);
            GameScript_ObjectBindPolicy_InitScripts(*arg2 + 0x288, r);
        }
    }
    return 1;
}
}   // namespace f4m_14137a2c0

// @f4 0x14137bd20
// BSScript::IVirtualMachine::PostErrorToLogger<char const [83]>   bsscriptivirtualmachine.h:548
namespace f4m_14137bd30 {

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_14137bd30

// @f4 0x14137bdb0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_4483c9eba9e8e929c6fbe34db5737047> >   bsscriptivirtualmachine.h:548
namespace f4m_14137bdc0 {

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d93410;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d93410;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_2(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_14137bdc0

// @f4 0x14137be40
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_4b1b555910ca3777fc5821bc75fb556c> >   bsscriptivirtualmachine.h:548
namespace f4m_14137be50 {

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d93458;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d93458;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_3(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_14137be50

// @f4 0x14137bed0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_70e12aa87cdb5e4e1e3e37e250caedc3> >   bsscriptivirtualmachine.h:548
namespace f4m_14137bee0 {

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d93428;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d93428;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_4(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_14137bee0

// @f4 0x14137bf60
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_ad1e7e20c912169c90e4c6fa3cb88592> >   bsscriptivirtualmachine.h:548
namespace f4m_14137bf70 {

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d93440;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d93440;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_5(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_14137bf70

// @f4 0x14137f900
// `anonymous namespace'::ScriptFoundCallback::operator()   bgsgamevm.cpp:180
namespace f4m_14137f910 {
class BSStringPool { public: class Entry; };
class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

namespace BSResource
{
    struct FileID { uint32_t uiFile, uiExt; };
    struct ID : FileID { uint32_t uiDir; };
    class ArchiveFoundStreamCB
    {
    public:
        virtual ~ArchiveFoundStreamCB();
        virtual void operator()(const char*, const char*, const ID&) = 0;
    };
}

extern uint32_t DAT_145add334;

template <class K, class V> struct BSTSetKeyValuePolicy;
template <class K, class V, template<class, class> class P> struct BSTScatterTableEntry;
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, template<class, class> class P, class H, class A, unsigned N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef BSTScatterTableEntry<K, V, P> entry_type;
    typedef H hash_policy;
    typedef A allocator;
};

template <class T>
class BSTScatterTableKernel : public T, public T::hash_policy
{
    unsigned uiSize, uiFree, uiLastFree;
    typename T::entry_type* pTerminator;
};

template <class T>
class BSTScatterTableBase : public BSTScatterTableKernel<T>
{
protected:
    bool SetAtImpl(const typename T::key_type&, const typename T::key_type&);
    typename T::allocator allocator;
    typename T::entry_type* pTable;
};

template <class K, template<class> class Hash, template<class> class Alloc>
struct BSTSetTraits
{
    typedef K key_type;
    typedef BSTScatterTableTraits<K, K, BSTSetKeyValuePolicy, Hash<K>,
        Alloc<BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> >, 8> table_traits;
};

template <class T>
class BSTSetBase : public T, public BSTScatterTableBase<typename T::table_traits>
{
public:
    // The insertion helper name is inferred from RemoveElement.
    bool AddElement(const typename T::key_type& key) { return this->SetAtImpl(key, key); }
};

template <class K, template<class> class H = BSTScatterTableDefaultHashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<K, H, BSTScatterTableHeapAllocator> > {};

// Scope guard name is inferred.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

namespace
{
    class ScriptFoundCallback : public BSResource::ArchiveFoundStreamCB
    {
    public:
        virtual void operator()(const char*, const char* apName, const BSResource::ID& arID);
        BSSpinLock lock;
        BSTSet<BSFixedString> scriptNames; // member name is a guess
    };

    // src: PC_PDB_2019 0x14137f910
    void ScriptFoundCallback::operator()(const char*, const char* apName, const BSResource::ID& arID)
    {
        if (arID.uiExt != DAT_145add334)
            return;

        char sbuffer[1024]; // script filename buffer
        strcpy_s(sbuffer, sizeof(sbuffer), apName);
        unsigned int length = static_cast<unsigned int>(strlen(sbuffer));
        if (length > 4)
            length -= 4;
        sbuffer[length] = 0;

        MemoryContextScope context(18);
        BSAutoLock<BSSpinLock> guard(lock);
        scriptNames.AddElement(BSFixedString(sbuffer));
    }
}
}   // namespace f4m_14137f910

// @f4 0x142ad5480
// `dynamic initializer for 'bVMAssertOnOverflow''   bgsgamevm.cpp:71
namespace f4m_142ad5490 {
// src: PC_PDB_2019 0x142ad5490: bVMAssertOnOverflow. One definition, two functions: its dynamic initializer 0x142ad5490 and its atexit
// destructor 0x142bf7f70.
SettingT<INISettingCollection> bVMAssertOnOverflow("bAssertOnOverflow:Papyrus", false);
}   // namespace f4m_142ad5490

// @f4 0x142ad54e0
// `dynamic initializer for 'bVMEnableProfiling''   bgsgamevm.cpp:70
namespace f4m_142ad54f0 {
// src: PC_PDB_2019 0x142ad54f0: bVMEnableProfiling. One definition, two functions: its dynamic initializer 0x142ad54f0 and its atexit
// destructor 0x142bf7fb0.
SettingT<INISettingCollection> bVMEnableProfiling("bEnableProfiling:Papyrus", false);
}   // namespace f4m_142ad54f0

// @f4 0x142ad5540
// `dynamic initializer for 'bVMLoadDebugInfo''   bgsgamevm.cpp:69
namespace f4m_142ad5550 {
// src: PC_PDB_2019 0x142ad5550: bVMLoadDebugInfo. One definition, two functions: its dynamic initializer 0x142ad5550 and its atexit
// destructor 0x142bf7ff0.
SettingT<INISettingCollection> bVMLoadDebugInfo("bLoadDebugInformation:Papyrus", false);
}   // namespace f4m_142ad5550

// @f4 0x142ad5770
// `dynamic initializer for 'iVMMaxAllocatedMemoryBytes''   bgsgamevm.cpp:67
namespace f4m_142ad5780 {
// src: PC_PDB_2019 0x142ad5780: iVMMaxAllocatedMemoryBytes. One definition, two functions: its dynamic initializer 0x142ad5780 and its atexit
// destructor 0x142bf80f0.
SettingT<INISettingCollection> iVMMaxAllocatedMemoryBytes("iMaxAllocatedMemoryBytes:Papyrus", 153600);
}   // namespace f4m_142ad5780

// @f4 0x142ad57d0
// `dynamic initializer for 'iVMMaxMemoryPageSize''   bgsgamevm.cpp:66
namespace f4m_142ad57e0 {
// src: PC_PDB_2019 0x142ad57e0: iVMMaxMemoryPageSize. One definition, two functions: its dynamic initializer 0x142ad57e0 and its atexit
// destructor 0x142bf8130.
SettingT<INISettingCollection> iVMMaxMemoryPageSize("iMaxMemoryPageSize:Papyrus", 512);
}   // namespace f4m_142ad57e0

// @f4 0x142ad5830
// `dynamic initializer for 'iVMMaxStackDepth''   bgsgamevm.cpp:68
namespace f4m_142ad5840 {
// src: PC_PDB_2019 0x142ad5840: iVMMaxStackDepth. One definition, two functions: its dynamic initializer 0x142ad5840 and its atexit
// destructor 0x142bf8170.
SettingT<INISettingCollection> iVMMaxStackDepth("iMaxStackDepth:Papyrus", 100);
}   // namespace f4m_142ad5840

// @f4 0x142ad5890
// `dynamic initializer for 'iVMMinMemoryPageSize''   bgsgamevm.cpp:65
namespace f4m_142ad58a0 {
// src: PC_PDB_2019 0x142ad58a0: iVMMinMemoryPageSize. One definition, two functions: its dynamic initializer 0x142ad58a0 and its atexit
// destructor 0x142bf81b0.
SettingT<INISettingCollection> iVMMinMemoryPageSize("iMinMemoryPageSize:Papyrus", 128);
}   // namespace f4m_142ad58a0

// @f4 0x142bf7f60
// `dynamic atexit destructor for 'bVMAssertOnOverflow''
namespace f4m_142bf7f70 {
// src: PC_PDB_2019 0x142ad5490: bVMAssertOnOverflow. One definition, two functions: its dynamic initializer 0x142ad5490 and its atexit
// destructor 0x142bf7f70.
SettingT<INISettingCollection> bVMAssertOnOverflow("bAssertOnOverflow:Papyrus", false);
}   // namespace f4m_142bf7f70

// @f4 0x142bf7fa0
// `dynamic atexit destructor for 'bVMEnableProfiling''
namespace f4m_142bf7fb0 {
// src: PC_PDB_2019 0x142ad54f0: bVMEnableProfiling. One definition, two functions: its dynamic initializer 0x142ad54f0 and its atexit
// destructor 0x142bf7fb0.
SettingT<INISettingCollection> bVMEnableProfiling("bEnableProfiling:Papyrus", false);
}   // namespace f4m_142bf7fb0

// @f4 0x142bf7fe0
// `dynamic atexit destructor for 'bVMLoadDebugInfo''
namespace f4m_142bf7ff0 {
// src: PC_PDB_2019 0x142ad5550: bVMLoadDebugInfo. One definition, two functions: its dynamic initializer 0x142ad5550 and its atexit
// destructor 0x142bf7ff0.
SettingT<INISettingCollection> bVMLoadDebugInfo("bLoadDebugInformation:Papyrus", false);
}   // namespace f4m_142bf7ff0

// @f4 0x142bf8020
// `dynamic atexit destructor for 'fVMExtraTaskletBudgetMS''
namespace f4m_142bf8030 {
// src: PC_PDB_2019 0x142ad5630: fVMExtraTaskletBudgetMS. One definition, two functions: its dynamic initializer 0x142ad5630 and its atexit
// destructor 0x142bf8030.
SettingT<INISettingCollection> fVMExtraTaskletBudgetMS("fExtraTaskletBudgetMS:Papyrus", 1.2f);
}   // namespace f4m_142bf8030

// @f4 0x142bf8060
// `dynamic atexit destructor for 'fVMPostLoadUpdateTimeMS''
namespace f4m_142bf8070 {
// src: PC_PDB_2019 0x142ad56a0: fVMPostLoadUpdateTimeMS. One definition, two functions: its dynamic initializer 0x142ad56a0 and its atexit
// destructor 0x142bf8070.
SettingT<INISettingCollection> fVMPostLoadUpdateTimeMS("fPostLoadUpdateTimeMS:Papyrus", 500.0f);
}   // namespace f4m_142bf8070

// @f4 0x142bf80a0
// `dynamic atexit destructor for 'fVMUpdateBudgetMS''
namespace f4m_142bf80b0 {
// src: PC_PDB_2019 0x142ad5710: fVMUpdateBudgetMS. One definition, two functions: its dynamic initializer 0x142ad5710 and its atexit
// destructor 0x142bf80b0.
SettingT<INISettingCollection> fVMUpdateBudgetMS("fUpdateBudgetMS:Papyrus", 1.2f);
}   // namespace f4m_142bf80b0

// @f4 0x142bf80e0
// `dynamic atexit destructor for 'iVMMaxAllocatedMemoryBytes''
namespace f4m_142bf80f0 {
// src: PC_PDB_2019 0x142ad5780: iVMMaxAllocatedMemoryBytes. One definition, two functions: its dynamic initializer 0x142ad5780 and its atexit
// destructor 0x142bf80f0.
SettingT<INISettingCollection> iVMMaxAllocatedMemoryBytes("iMaxAllocatedMemoryBytes:Papyrus", 153600);
}   // namespace f4m_142bf80f0

// @f4 0x142bf8120
// `dynamic atexit destructor for 'iVMMaxMemoryPageSize''
namespace f4m_142bf8130 {
// src: PC_PDB_2019 0x142ad57e0: iVMMaxMemoryPageSize. One definition, two functions: its dynamic initializer 0x142ad57e0 and its atexit
// destructor 0x142bf8130.
SettingT<INISettingCollection> iVMMaxMemoryPageSize("iMaxMemoryPageSize:Papyrus", 512);
}   // namespace f4m_142bf8130

// @f4 0x142bf8160
// `dynamic atexit destructor for 'iVMMaxStackDepth''
namespace f4m_142bf8170 {
// src: PC_PDB_2019 0x142ad5840: iVMMaxStackDepth. One definition, two functions: its dynamic initializer 0x142ad5840 and its atexit
// destructor 0x142bf8170.
SettingT<INISettingCollection> iVMMaxStackDepth("iMaxStackDepth:Papyrus", 100);
}   // namespace f4m_142bf8170

// @f4 0x142bf81a0
// `dynamic atexit destructor for 'iVMMinMemoryPageSize''
namespace f4m_142bf81b0 {
// src: PC_PDB_2019 0x142ad58a0: iVMMinMemoryPageSize. One definition, two functions: its dynamic initializer 0x142ad58a0 and its atexit
// destructor 0x142bf81b0.
SettingT<INISettingCollection> iVMMinMemoryPageSize("iMinMemoryPageSize:Papyrus", 128);
}   // namespace f4m_142bf81b0
