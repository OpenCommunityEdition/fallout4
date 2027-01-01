#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include <stdlib.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"

// @f4 0x14270a110
// BSScript::ICachedErrorMessage::ICachedErrorMessage   bsscripterrorlogger.cpp:48
namespace f4m_14270a120 {
struct DispatchObject14270a120 { const void* dispatch; };
extern const char DAT_14307b6f0[];

DispatchObject14270a120* BSScript_ICachedErrorMessage_ctor(DispatchObject14270a120* self)
{
    self->dispatch = DAT_14307b6f0;
    return self;
}
}   // namespace f4m_14270a120

// @f4 0x14270a130
// BSScript::ICachedErrorMessage::~ICachedErrorMessage   bsscripterrorlogger.cpp:54
namespace f4m_14270a140 {
extern char DAT_14307b6f0;

void BSScript_ICachedErrorMessage_dtor(void *object) {
  *reinterpret_cast<char **>(object) = &DAT_14307b6f0;
}
}   // namespace f4m_14270a140

// @f4 0x14270a150
// BSScript::ErrorLogger::ErrorLogger   bsscripterrorlogger.cpp:64
namespace f4m_14270a160 {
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

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// Sends events of one type to the sinks registered for them.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class Event>
class BSTEventSource {
public:
    BSTEventSource() : notifying(false) {}

    BSReadWriteLock lock;
    BSTArray sinks;
    BSTArray pendingRegisters;
    BSTArray pendingUnregisters;
    bool notifying;
};

// A string kept once in the engine's string table.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSFixedString {
public:
    BSFixedString(const char* text);

    const char* data;
};

// The end mark of a hash map's chains.  src: reasoned (.data)
extern uint32_t DAT_1438bd980;

// A hash map with open chains in one block.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(&DAT_1438bd980), entries(0) {}

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};

namespace BSScript {
// A script log line.  src: modding community (Buffout 4 PDB, name)
struct LogEvent;

// Writes script errors to a log and tells listeners about them.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ErrorLogger : public BSTEventSource<LogEvent> {
public:
    ErrorLogger(const char* logName);
    virtual ~ErrorLogger();

    BSFixedString logName;
    BSReadWriteLock dataLock;
    BSTHashMap errorCounts;
};

// src: modding community (Buffout 4 PDB)
ErrorLogger::ErrorLogger(const char* logName) : logName(logName)
{
}
}
}   // namespace f4m_14270a160

// @f4 0x14270a210
// BSScript::ErrorLogger::~ErrorLogger   bsscripterrorlogger.cpp:69
namespace f4m_14270a220 {
uint64_t BSTScatterTableBase_dtor(uint64_t);
uint64_t BSFixedString_dtor(uint64_t);
uint64_t BSTEventSource_dtor(uint64_t);

extern unsigned char DAT_14307b708[];

uint64_t BSScript_ErrorLogger_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x78) - 0x78) = reinterpret_cast<uintptr_t>(DAT_14307b708);
    BSTScatterTableBase_dtor((arg1 + 0x78));
    BSFixedString_dtor(arg1 + 0x60);
    return BSTEventSource_dtor(arg1 + 0x8);
}
}   // namespace f4m_14270a220

// @f4 0x14270a250
// BSScript::ErrorLogger::GetThreadFatalCount   bsscripterrorlogger.cpp:75
namespace f4m_14270a260 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

namespace BSCRC32
{
    void GenerateCRC(uint32_t& out, uint32_t data, uint32_t seed) throw();
}

struct PerThreadErrorCounts
{
    uint32_t fatalCount;
    volatile uint32_t m4;
    volatile uint32_t m8;
};

struct Entry
{
    uint32_t key;
    PerThreadErrorCounts value;
    Entry* next;
};

struct AutoLock
{
    explicit AutoLock(BSSpinLock* l) throw() : lock(l) { lock->Lock(0); }
    ~AutoLock() throw()
    {
        if (lock)
            lock->Unlock();
    }
    BSSpinLock* lock;
};

struct HashTable
{
    char pad00[0x0c];
    uint32_t capacity;
    char pad10[8];
    Entry* sentinel;
    char pad20[8];
    Entry* entries;

    bool Find(uint32_t key, PerThreadErrorCounts& out) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        Entry* tbl = entries;
        Entry* found = 0;
        if (tbl)
        {
            Entry* e = tbl + (uint64_t)((capacity - 1) & hash);
            if (e && e->next)
            {
                do
                {
                    if (e->key == key)
                        break;
                    e = e->next;
                    if (e && e == sentinel)
                        e = 0;
                } while (e);
                found = e;
            }
        }
        if (found)
        {
            out = found->value;
            return true;
        }
        return false;
    }
};

struct ErrorLogger
{
    char pad00[0x68];
    BSSpinLock DataLock;
    HashTable ThreadErrors;

    unsigned int BSScript_ErrorLogger_GetThreadFatalCount() const;
};

unsigned int ErrorLogger::BSScript_ErrorLogger_GetThreadFatalCount() const
{
    AutoLock lock((BSSpinLock*)&DataLock);
    PerThreadErrorCounts errorCounts;
    errorCounts.fatalCount = 0;
    uint32_t threadId = GetCurrentThreadId();
    ThreadErrors.Find(threadId, errorCounts);
    return errorCounts.fatalCount;
}
}   // namespace f4m_14270a260

// @f4 0x14270a330
// BSScript::ErrorLogger::GetThreadErrorCount   bsscripterrorlogger.cpp:88
namespace f4m_14270a340 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed) throw();

// Holds the spin lock for its scope.
struct BSAutoLock_14270a340
{
    explicit BSAutoLock_14270a340(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock_14270a340() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct ThreadData_14270a340
{
    ThreadData_14270a340() throw() : first(0), second(0), third(0) {}

    uint32_t first;
    uint32_t second;
    uint32_t third;
};

struct Entry_14270a340
{
    uint32_t key;                       // 0x00: thread id
    ThreadData_14270a340 value;         // 0x04
    Entry_14270a340* next;              // 0x10: null when the slot is empty
};

// Finds the entry for the key in the hashed bucket chain, or null.
static Entry_14270a340* Find_14270a340(Entry_14270a340* entries, uint32_t capacity, Entry_14270a340* sentinel,
                                       uint32_t hash, uint32_t key)
{
    Entry_14270a340* result = 0;
    if (entries)
    {
        Entry_14270a340* entry = &entries[hash & (capacity - 1)];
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
    return result;
}

struct Owner_14270a340
{
    uint32_t BSScript_ErrorLogger_GetThreadErrorCount();

    char pad00[0x68];
    BSSpinLock lock;                    // 0x68
    char pad70[0xc];
    uint32_t capacity;                  // 0x7c
    char pad80[8];
    Entry_14270a340* sentinel;          // 0x88
    char pad90[8];
    Entry_14270a340* entries;           // 0x98
};

// Under the lock, looks up the current thread's data and returns its second field (0 when absent).
uint32_t Owner_14270a340::BSScript_ErrorLogger_GetThreadErrorCount()
{
    BSAutoLock_14270a340 guard(&lock);
    ThreadData_14270a340 data;
    uint32_t threadId = GetCurrentThreadId();
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, threadId, 0);
    Entry_14270a340* found = Find_14270a340(entries, capacity, sentinel, hash, threadId);
    if (found)
        data = found->value;
    return data.second;
}
}   // namespace f4m_14270a340

// @f4 0x14270a500
// BSScript::ErrorLogger::GetGlobalFatalCount   bsscripterrorlogger.cpp:129
namespace f4m_14270a510 {
template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    static bool IsFreeEntry(const Entry* apEntry, const Entry* apEntryEnd)
    {
        return apEntry < apEntryEnd && !apEntry->pNext;
    }

    struct ConstIterator
    {
        const Entry* pEntry;
        const Entry* pEntryEnd;

        ConstIterator() : pEntry(0), pEntryEnd(0) {}
        ConstIterator(const Entry* apEntry, const Entry* apEntryEnd) : pEntry(apEntry), pEntryEnd(apEntryEnd) {}
        ConstIterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEntryEnd && !pEntry->pNext);
            return *this;
        }
        const Entry& operator*() const { return *pEntry; }
        bool operator!=(const ConstIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    };

    template <class Functor>
    void ForEach(Functor& arFunctor) const
    {
        for (ConstIterator iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
            arFunctor(*iter);
    }

    ConstIterator begin() const
    {
        ConstIterator iter;
        if (pEntries)
        {
            iter.pEntryEnd = pEntries + uiCapacity;
            iter.pEntry = pEntries;
            while (IsFreeEntry(iter.pEntry, iter.pEntryEnd))
                ++iter.pEntry;
        }
        return iter;
    }
    ConstIterator end() const
    {
        if (pEntries)
            return ConstIterator(pEntries + uiCapacity, pEntries + uiCapacity);
        return ConstIterator();
    }

    uint64_t uiHashPolicy;
    uint32_t uiSize;
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t uiFreeIndex;
    Entry* pEndOfList;
    uint64_t uiAllocator;
    Entry* pEntries;
};

namespace BSScript
{
    struct LogEvent;

    template <class Event>
    class BSTEventSource
    {
    public:
        uint64_t SinkStorage[11];
    };

    class ErrorLogger : public BSTEventSource<LogEvent>
    {
    public:
        struct PerThreadErrorCounts
        {
            uint32_t uiFatalCount;
            uint32_t uiErrorCount;
            uint32_t uiWarningCount;
        };

        virtual ~ErrorLogger();

        unsigned int GetGlobalFatalCount() const;

        struct FatalCountFunctor
        {
            unsigned int uiFatalCount;
            FatalCountFunctor() : uiFatalCount(0) {}
            void operator()(const BSTHashMap<unsigned int, PerThreadErrorCounts>::Entry& arEntry) { uiFatalCount += arEntry.value.uiFatalCount; }
        };

        const BSFixedString sLogName;
        mutable BSSpinLock DataLock;
        BSTHashMap<unsigned int, PerThreadErrorCounts> ThreadErrors;
    };

    // src: PC_PDB_2019 0x14270a510
    unsigned int ErrorLogger::GetGlobalFatalCount() const
    {
        BSAutoLock<BSSpinLock> DataLocker(DataLock);
        FatalCountFunctor kCounter;
        ThreadErrors.ForEach(kCounter);
        return kCounter.uiFatalCount;
    }
}
}   // namespace f4m_14270a510

// @f4 0x14270a5d0
// BSScript::ErrorLogger::GetGlobalErrorCount   bsscripterrorlogger.cpp:154
namespace f4m_14270a5e0 {
template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    static bool IsFreeEntry(const Entry* apEntry, const Entry* apEntryEnd)
    {
        return apEntry < apEntryEnd && !apEntry->pNext;
    }

    struct ConstIterator
    {
        const Entry* pEntry;
        const Entry* pEntryEnd;

        ConstIterator() : pEntry(0), pEntryEnd(0) {}
        ConstIterator(const Entry* apEntry, const Entry* apEntryEnd) : pEntry(apEntry), pEntryEnd(apEntryEnd) {}
        ConstIterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEntryEnd && !pEntry->pNext);
            return *this;
        }
        const Entry& operator*() const { return *pEntry; }
        bool operator!=(const ConstIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    };

    template <class Functor>
    void ForEach(Functor& arFunctor) const
    {
        for (ConstIterator iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
            arFunctor(*iter);
    }

    ConstIterator begin() const
    {
        ConstIterator iter;
        if (pEntries)
        {
            iter.pEntryEnd = pEntries + uiCapacity;
            iter.pEntry = pEntries;
            while (IsFreeEntry(iter.pEntry, iter.pEntryEnd))
                ++iter.pEntry;
        }
        return iter;
    }
    ConstIterator end() const
    {
        if (pEntries)
            return ConstIterator(pEntries + uiCapacity, pEntries + uiCapacity);
        return ConstIterator();
    }

    uint64_t uiHashPolicy;
    uint32_t uiSize;
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t uiFreeIndex;
    Entry* pEndOfList;
    uint64_t uiAllocator;
    Entry* pEntries;
};

namespace BSScript
{
    struct LogEvent;

    template <class Event>
    class BSTEventSource
    {
    public:
        uint64_t SinkStorage[11];
    };

    class ErrorLogger : public BSTEventSource<LogEvent>
    {
    public:
        struct PerThreadErrorCounts
        {
            uint32_t uiWarningCount;
            uint32_t uiErrorCount;
        };

        virtual ~ErrorLogger();

        unsigned int GetGlobalErrorCount() const;

        struct ErrorCountFunctor
        {
            unsigned int uiErrorCount;
            ErrorCountFunctor() : uiErrorCount(0) {}
            void operator()(const BSTHashMap<unsigned int, PerThreadErrorCounts>::Entry& arEntry) { uiErrorCount += arEntry.value.uiErrorCount; }
        };

        const BSFixedString sLogName;
        mutable BSSpinLock DataLock;
        BSTHashMap<unsigned int, PerThreadErrorCounts> ThreadErrors;
    };

    // src: PC_PDB_2019 0x14270a5e0
    unsigned int ErrorLogger::GetGlobalErrorCount() const
    {
        BSAutoLock<BSSpinLock> DataLocker(DataLock);
        ErrorCountFunctor kCounter;
        ThreadErrors.ForEach(kCounter);
        return kCounter.uiErrorCount;
    }
}
}   // namespace f4m_14270a5e0

// @f4 0x14270a6a0
// BSScript::ErrorLogger::GetGlobalWarningCount   bsscripterrorlogger.cpp:179
namespace f4m_14270a6b0 {
template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    static bool IsFreeEntry(const Entry* apEntry, const Entry* apEntryEnd)
    {
        return apEntry < apEntryEnd && !apEntry->pNext;
    }

    struct ConstIterator
    {
        const Entry* pEntry;
        const Entry* pEntryEnd;

        ConstIterator() : pEntry(0), pEntryEnd(0) {}
        ConstIterator(const Entry* apEntry, const Entry* apEntryEnd) : pEntry(apEntry), pEntryEnd(apEntryEnd) {}
        ConstIterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEntryEnd && !pEntry->pNext);
            return *this;
        }
        const Entry& operator*() const { return *pEntry; }
        bool operator!=(const ConstIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    };

    template <class Functor>
    void ForEach(Functor& arFunctor) const
    {
        for (ConstIterator iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
            arFunctor(*iter);
    }

    ConstIterator begin() const
    {
        ConstIterator iter;
        if (pEntries)
        {
            iter.pEntryEnd = pEntries + uiCapacity;
            iter.pEntry = pEntries;
            while (IsFreeEntry(iter.pEntry, iter.pEntryEnd))
                ++iter.pEntry;
        }
        return iter;
    }
    ConstIterator end() const
    {
        if (pEntries)
            return ConstIterator(pEntries + uiCapacity, pEntries + uiCapacity);
        return ConstIterator();
    }

    uint64_t uiHashPolicy;
    uint32_t uiSize;
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t uiFreeIndex;
    Entry* pEndOfList;
    uint64_t uiAllocator;
    Entry* pEntries;
};

namespace BSScript
{
    struct LogEvent;

    template <class Event>
    class BSTEventSource
    {
    public:
        uint64_t SinkStorage[11];
    };

    class ErrorLogger : public BSTEventSource<LogEvent>
    {
    public:
        struct PerThreadErrorCounts
        {
            uint32_t uiFatalCount;
            uint32_t uiErrorCount;
            uint32_t uiWarningCount;
        };

        virtual ~ErrorLogger();

        unsigned int GetGlobalWarningCount() const;

        struct WarningCountFunctor
        {
            unsigned int uiWarningCount;
            WarningCountFunctor() : uiWarningCount(0) {}
            void operator()(const BSTHashMap<unsigned int, PerThreadErrorCounts>::Entry& arEntry) { uiWarningCount += arEntry.value.uiWarningCount; }
        };

        const BSFixedString sLogName;
        mutable BSSpinLock DataLock;
        BSTHashMap<unsigned int, PerThreadErrorCounts> ThreadErrors;
    };

    // src: PC_PDB_2019 0x14270a6b0
    unsigned int ErrorLogger::GetGlobalWarningCount() const
    {
        BSAutoLock<BSSpinLock> DataLocker(DataLock);
        WarningCountFunctor kCounter;
        ThreadErrors.ForEach(kCounter);
        return kCounter.uiWarningCount;
    }
}
}   // namespace f4m_14270a6b0

// @f4 0x14270ab10
// BSScript::ErrorLogger::PostCachedError   bsscripterrorlogger.cpp:267
namespace f4m_14270ab20 {
struct CachedString {
    const char* data;
};

// Values the error text is built from when the message is first read.
struct ErrorCapture {
    const void* object;
    const void* name;
    uint32_t severity;
};

// Stack copy of a cached error message: vtable, the captured values, the cached text.
struct CachedErrorMessage {
    const void* const* vtable;
    const ErrorCapture* capture;
    CachedString message;
};

extern const void* DAT_14307b798[];

void BSFixedString_ctor(CachedString* text);
void BSFixedString_dtor(CachedString* text);

struct ErrorLogger {
    void BSScript_ErrorLogger_PostCachedError(CachedErrorMessage* message, uint32_t severity);
    void BSScript_ErrorLogger_PostCachedError_2(const void* name, const void* object, uint32_t severity);
};

// Builds a cached error message for the object and logs it with the given severity.
void ErrorLogger::BSScript_ErrorLogger_PostCachedError_2(const void* name, const void* object, uint32_t severity) {
    ErrorCapture capture = {object, name, severity};
    CachedErrorMessage message;
    message.vtable = DAT_14307b798;
    message.capture = &capture;
    BSFixedString_ctor(&message.message);
    BSScript_ErrorLogger_PostCachedError(&message, severity);
    BSFixedString_dtor(&message.message);
}
}   // namespace f4m_14270ab20

// @f4 0x14270ab80
// BSScript::ErrorLogger::PostCachedError   bsscripterrorlogger.cpp:297
namespace f4m_14270ab90 {
// src: PC_PDB_2019 0x14270ab90

extern "C" char DAT_14307b7b0[];

class BSFixedString {
public:
    void* m_data;
    BSFixedString() throw();
    ~BSFixedString() throw();
};

namespace BSScript {
    class ICachedErrorMessage;

    class ErrorLogger {
    public:
        enum Severity : unsigned int {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };

    private:
        void PostCachedError(ICachedErrorMessage const& aErrorFunctor, Severity aSeverity) throw();

        void PostCachedError(
            ICachedErrorMessage const& aErrorFunctor,
            char const* aFilename,
            unsigned int aLineNumber,
            Severity aSeverity) throw();
    };
}

struct LambdaClosure {
    char const* aFilename;
    unsigned int aLineNumber;
    BSScript::ICachedErrorMessage const* aErrorFunctor;
    BSScript::ErrorLogger::Severity aSeverity;

    LambdaClosure(
        char const* fn,
        unsigned int ln,
        BSScript::ICachedErrorMessage const& ef,
        BSScript::ErrorLogger::Severity sev) :
        aFilename(fn),
        aLineNumber(ln),
        aErrorFunctor(&ef),
        aSeverity(sev)
    {}
};

struct CachedErrorMessageWrapper {
    void const* vtable;
    LambdaClosure const* m_functor;
    BSFixedString m_msg;

    CachedErrorMessageWrapper(LambdaClosure const& c) :
        vtable(DAT_14307b7b0),
        m_functor(&c),
        m_msg()
    {}
};

// src: PC_PDB_2019 0x14270ab90
void BSScript::ErrorLogger::PostCachedError(
    ICachedErrorMessage const& aErrorFunctor,
    char const* aFilename,
    unsigned int aLineNumber,
    Severity aSeverity) throw()
{
    LambdaClosure closure(aFilename, aLineNumber, aErrorFunctor, aSeverity);
    CachedErrorMessageWrapper wrapper(closure);
    PostCachedError(*(BSScript::ICachedErrorMessage const*)&wrapper, aSeverity);
}
}   // namespace f4m_14270ab90

// @f4 0x14270b5c0
// <lambda_c7936a9edc0a96155ddae87bfa8968cb>::operator()   bsscripterrorlogger.cpp:301
namespace f4m_14270b5d0 {
// src: PC_PDB_2019 0x14270b5d0

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(BSFixedString const&);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString const&);
    BSFixedString& operator=(char const*);
    const char* QString() const;

    void* data;
};

struct MessageSink
{
    void** vtable;
};

struct ErrorLogger
{
    const char* fileName;
    unsigned int lineNumber;
    char pad0c[4];
    MessageSink* sink;
    unsigned int severity;
};

extern "C"
{
    int BSsprintf(char*, size_t, char const*, ...);
    extern BSFixedString sInfoSeverityC_f;
    extern BSFixedString sErrorSeverityC_f;
    extern BSFixedString sWarningSeverityC_f;
    extern BSFixedString sFatalSeverityC_f;
    extern BSFixedString sInvalidSeverityC_f;
}

void lambda_c7936a9e_op_call(ErrorLogger* logger, BSFixedString* arsMessage) throw()
{
    char messageBuffer[0x400];
    BSFixedString severityString;

    switch (logger->severity)
    {
    case 0: severityString = sInfoSeverityC_f; break;
    case 1: severityString = sWarningSeverityC_f; break;
    case 2: severityString = sErrorSeverityC_f; break;
    case 3: severityString = sFatalSeverityC_f; break;
    case 4: severityString = sInvalidSeverityC_f; break;
    }

    BSFixedString errMessage;
    MessageSink* sink = logger->sink;
    ((void (*)(MessageSink*, BSFixedString&))sink->vtable[1])(sink, errMessage);

    const char* errText = errMessage.QString();
    const char* severityText = severityString.QString();
    BSsprintf(messageBuffer, 0x400, "%s(%u) : %s: %s",
                  logger->fileName, logger->lineNumber, severityText, errText);
    *arsMessage = messageBuffer;
}
}   // namespace f4m_14270b5d0

// @f4 0x14270b720
// BSScript::`anonymous namespace'::CacheMessageAndCall<<lambda_96ccd3487d363b9ff44245908443dff5>,<lambda_8e345439683fae875da67355b901d158> >   bsscripterrorlogger.cpp:41
namespace f4m_14270b730 {
// The arguments of the report: how many items and where they start.
struct MessageArgs
{
    uint32_t count;      // 0x00
    uint32_t pad;        // 0x04
    void* items;         // 0x08
};

// The error message handed to the reporter: its vtable and the object it belongs to.
struct CachedErrorMessage
{
    const void* vtable;  // 0x00
    void* owner;         // 0x08
};

// A scratch object that lives for the duration of the report.
struct Scratch
{
    uint64_t first;
    uint64_t second;
};

extern const char DAT_14307b798;

void BSFixedString_ctor(Scratch* scratch);
void BSFixedString_dtor(Scratch* scratch);
void BSScript_ErrorLogger_PostCachedError(void* items, CachedErrorMessage* message, uint32_t count);

// Reports the message list through a cached error message object.
void BSScript_CacheMessageAndCall(void* owner, MessageArgs* args)
{
    CachedErrorMessage message;
    message.vtable = &DAT_14307b798;
    message.owner = owner;
    Scratch scratch;
    BSFixedString_ctor(&scratch);
    BSScript_ErrorLogger_PostCachedError(args->items, &message, args->count);
    BSFixedString_dtor(&scratch);
}
}   // namespace f4m_14270b730

// @f4 0x14270b770
// BSScript::`anonymous namespace'::CacheMessageAndCall<<lambda_c7936a9edc0a96155ddae87bfa8968cb>,<lambda_fc1d8fe833cedf7f5890bb175c73d49f> >   bsscripterrorlogger.cpp:41
namespace f4m_14270b780 {
// The dispatch-table pointer of the cached-error-message helper for the lambda in this unit.
extern void* DAT_14307b7b0;

// The argument record: a size dword and the receiving object.
struct Args {
    unsigned int field00;    // +0x00
    void* field08;           // +0x08
};

// The cached-error-message wrapper: dispatch table plus the entry it reports on.
struct CachedErrorMessageImpl {
    void* vfptr;             // +0x00
    void* owner;             // +0x08
};

// The message-queue member constructed and destroyed by the helpers.
struct Local2 {
    void* field00;           // +0x00
    void* field08;           // +0x08
};

void BSFixedString_ctor(void* dst);
void BSScript_ErrorLogger_PostCachedError(void* receiver, CachedErrorMessageImpl* message, unsigned int size);
void BSFixedString_dtor(void* dst);

// Prepares the cached-error-message wrapper for this entry, hands it to the message
// dispatcher together with the argument record's payload, and tears the queue member down.
void BSScript_CacheMessageAndCall_2(void* self, Args* arg2) {
    CachedErrorMessageImpl cemi;
    cemi.vfptr = &DAT_14307b7b0;
    cemi.owner = self;
    Local2 local2;
    BSFixedString_ctor(&local2);
    BSScript_ErrorLogger_PostCachedError(arg2->field08, &cemi, arg2->field00);
    BSFixedString_dtor(&local2);
}
}   // namespace f4m_14270b780

// @f4 0x14270b8c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSScript::ErrorLogger::PerThreadErrorCounts,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAll   bstscattertable.h:1520
namespace f4m_14270b8d0 {
// BSTScatterTableBase<..uint, ErrorLogger::PerThreadErrorCounts..>::ForEachImpl<BSScript::ErrorLogger::TotalErrorFunctor>
// src: PC_PDB_2019 0x14270b8d0

namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableBase
{
public:
	typedef typename Traits::EntryType Entry;

	static bool IsFreeEntry(const Entry* apEntry, const Entry* apEntryEnd)
	{
		return apEntry < apEntryEnd && !apEntry->pNext;
	}

	struct ConstIterator
	{
		const Entry* pEntry;
		const Entry* pEntryEnd;

		ConstIterator() : pEntry(0), pEntryEnd(0) {}
		ConstIterator(const Entry* apEntry, const Entry* apEntryEnd) : pEntry(apEntry), pEntryEnd(apEntryEnd) {}
		ConstIterator& operator++()
		{
			do
			{
				++pEntry;
			} while (pEntry < pEntryEnd && !pEntry->pNext);
			return *this;
		}
		const Entry& operator*() const { return *pEntry; }
		bool operator!=(const ConstIterator& aRhs) const { return pEntry != aRhs.pEntry; }
	};

	ConstIterator begin() const
	{
		ConstIterator iter;
		if (kAllocator.pEntries)
		{
			iter.pEntryEnd = kAllocator.pEntries + uiCapacity;
			iter.pEntry = kAllocator.pEntries;
			while (IsFreeEntry(iter.pEntry, iter.pEntryEnd))
				++iter.pEntry;
		}
		return iter;
	}
	ConstIterator end() const
	{
		if (kAllocator.pEntries)
			return ConstIterator(kAllocator.pEntries + uiCapacity, kAllocator.pEntries + uiCapacity);
		return ConstIterator();
	}

protected:
	template <class Functor>
	void ForEachImpl(Functor& aFunctor) const;

public:
	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

namespace BSScript
{
	class ErrorLogger
	{
	public:
		struct PerThreadErrorCounts
		{
			unsigned int uiFatalCount;
			unsigned int uiErrorCount;
			unsigned int uiWarningCount;
		};

		class TotalErrorFunctor
		{
		public:
			template <class Entry>
			BSContainer::ForEachResult operator()(const Entry& arEntry)
			{
				uiTotal += arEntry.value.uiErrorCount;
				return BSContainer::kContinue;
			}

			unsigned int uiTotal;
		};
	};
}

typedef BSTScatterTableEntry<unsigned int, BSScript::ErrorLogger::PerThreadErrorCounts, BSTScatterTableDefaultKVStorage> ErrorEntry;
typedef BSTScatterTableTraits<unsigned int, BSScript::ErrorLogger::PerThreadErrorCounts, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<ErrorEntry>, 8> ErrorTraits;

// Iterator begin()/end() as in the matched ErrorLogger::GetGlobalErrorCount 0x14270a5e0. The game keeps the functor
// total in a register (load once, add, store each pass); the inlined functor body is written with the total in a local.
// No compiler hints used.
template <>
template <>
void BSTScatterTableBase<ErrorTraits>::ForEachImpl<BSScript::ErrorLogger::TotalErrorFunctor>(
	BSScript::ErrorLogger::TotalErrorFunctor& aFunctor) const
{
	ConstIterator iter = begin();
	ConstIterator iterEnd = end();
	if (iter != iterEnd)
	{
		unsigned int uiTotal = aFunctor.uiTotal;
		for (; iter != iterEnd; ++iter)
		{
			uiTotal += (*iter).value.uiErrorCount;
			aFunctor.uiTotal = uiTotal;
		}
	}
}
}   // namespace f4m_14270b8d0

// @f4 0x14270b930
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSScript::ErrorLogger::PerThreadErrorCounts,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAll   bstscattertable.h:1520
namespace f4m_14270b940 {
namespace BSScript
{
namespace ErrorLogger
{
// src: PC_PDB_2019 0x14270b940
struct PerThreadErrorCounts
{
	unsigned int uiFatalCount;
	unsigned int uiErrorCount;
	unsigned int uiWarningCount;
};

// src: PC_PDB_2019 0x14270b940
struct TotalFatalFunctor
{
	unsigned int uiTotal;
};
} // namespace ErrorLogger
} // namespace BSScript

// src: PDB 1.10.155
struct BSTScatterTableEntry
{
	unsigned int key;
	BSScript::ErrorLogger::PerThreadErrorCounts value;
	BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155
struct BSTScatterTableKernel
{
	char gap0;
	unsigned int uiSize;
	unsigned int uiFree;
	unsigned int uiLastFree;
	BSTScatterTableEntry* pTerminator;
};

// src: PDB 1.10.155
struct BSTScatterTableBase : BSTScatterTableKernel
{
	char gap18;
	BSTScatterTableEntry* pTable;
};

// Walks the occupied slots of a scatter table.  src: reasoned
struct ScatterIterator
{
	BSTScatterTableEntry* entry;
	BSTScatterTableEntry* stop;

	ScatterIterator() :
		entry(nullptr), stop(nullptr)
	{
	}

	void seek()
	{
		while (keepSeeking(entry, stop))
			++entry;
	}

private:
	static bool keepSeeking(BSTScatterTableEntry* current, BSTScatterTableEntry* stop)
	{
		return current < stop && current->pNext == nullptr;
	}
};

// src: reasoned
static ScatterIterator tableBegin(BSTScatterTableEntry* entries, unsigned int uiSize)
{
	ScatterIterator it;
	if (entries != nullptr)
	{
		it.stop = entries + uiSize;
		it.entry = entries;
		it.seek();
	}
	return it;
}

// src: reasoned
static ScatterIterator tableEnd(BSTScatterTableEntry* entries, unsigned int uiSize)
{
	ScatterIterator it;
	if (entries != nullptr)
	{
		it.entry = entries + uiSize;
	}
	return it;
}

// Adds the fatal count of every occupied entry to the functor's running total.
void BSTScatterTableBase_ForEachImpl(const BSTScatterTableBase* table, BSScript::ErrorLogger::TotalFatalFunctor* functor)
{
	BSTScatterTableEntry* pTable = table->pTable;
	ScatterIterator current = tableBegin(pTable, table->uiSize);
	ScatterIterator last = tableEnd(pTable, table->uiSize);

	if (current.entry != last.entry)
	{
		unsigned int uiTotal = functor->uiTotal;
		do
		{
			uiTotal += current.entry->value.uiFatalCount;
			functor->uiTotal = uiTotal;
			do
			{
				++current.entry;
			} while (current.entry < current.stop && current.entry->pNext == nullptr);
		} while (current.entry != last.entry);
	}
}
}   // namespace f4m_14270b940

// @f4 0x14270b9a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSScript::ErrorLogger::PerThreadErrorCounts,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAll   bstscattertable.h:1520
namespace f4m_14270b9b0 {
// BSTScatterTableBase<..uint, ErrorLogger::PerThreadErrorCounts..>::ForEachImpl<BSScript::ErrorLogger::TotalWarningFunctor>
// src: PC_PDB_2019 0x14270b9b0

namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableBase
{
public:
	typedef typename Traits::EntryType Entry;

	static bool IsFreeEntry(const Entry* apEntry, const Entry* apEntryEnd)
	{
		return apEntry < apEntryEnd && !apEntry->pNext;
	}

	struct ConstIterator
	{
		const Entry* pEntry;
		const Entry* pEntryEnd;

		ConstIterator() : pEntry(0), pEntryEnd(0) {}
		ConstIterator(const Entry* apEntry, const Entry* apEntryEnd) : pEntry(apEntry), pEntryEnd(apEntryEnd) {}
		ConstIterator& operator++()
		{
			do
			{
				++pEntry;
			} while (pEntry < pEntryEnd && !pEntry->pNext);
			return *this;
		}
		const Entry& operator*() const { return *pEntry; }
		bool operator!=(const ConstIterator& aRhs) const { return pEntry != aRhs.pEntry; }
	};

	ConstIterator begin() const
	{
		ConstIterator iter;
		if (kAllocator.pEntries)
		{
			iter.pEntryEnd = kAllocator.pEntries + uiCapacity;
			iter.pEntry = kAllocator.pEntries;
			while (IsFreeEntry(iter.pEntry, iter.pEntryEnd))
				++iter.pEntry;
		}
		return iter;
	}
	ConstIterator end() const
	{
		if (kAllocator.pEntries)
			return ConstIterator(kAllocator.pEntries + uiCapacity, kAllocator.pEntries + uiCapacity);
		return ConstIterator();
	}

protected:
	template <class Functor>
	void ForEachImpl(Functor& aFunctor) const;

public:
	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

namespace BSScript
{
	class ErrorLogger
	{
	public:
		struct PerThreadErrorCounts
		{
			unsigned int uiFatalCount;
			unsigned int uiErrorCount;
			unsigned int uiWarningCount;
		};

		class TotalWarningFunctor
		{
		public:
			template <class Entry>
			BSContainer::ForEachResult operator()(const Entry& arEntry)
			{
				uiTotal += arEntry.value.uiWarningCount;
				return BSContainer::kContinue;
			}

			unsigned int uiTotal;
		};
	};
}

typedef BSTScatterTableEntry<unsigned int, BSScript::ErrorLogger::PerThreadErrorCounts, BSTScatterTableDefaultKVStorage> ErrorEntry;
typedef BSTScatterTableTraits<unsigned int, BSScript::ErrorLogger::PerThreadErrorCounts, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<ErrorEntry>, 8> ErrorTraits;

// Iterator begin()/end() as in the matched ErrorLogger::GetGlobalErrorCount 0x14270a5e0. The game keeps the functor
// total in a register (load once, add, store each pass); the inlined functor body is written with the total in a local.
// No compiler hints used.
template <>
template <>
void BSTScatterTableBase<ErrorTraits>::ForEachImpl<BSScript::ErrorLogger::TotalWarningFunctor>(
	BSScript::ErrorLogger::TotalWarningFunctor& aFunctor) const
{
	ConstIterator iter = begin();
	ConstIterator iterEnd = end();
	if (iter != iterEnd)
	{
		unsigned int uiTotal = aFunctor.uiTotal;
		for (; iter != iterEnd; ++iter)
		{
			uiTotal += (*iter).value.uiWarningCount;
			aFunctor.uiTotal = uiTotal;
		}
	}
}
}   // namespace f4m_14270b9b0

// @f4 0x14270bc00
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSScript::ErrorLogger::PerThreadErrorCounts,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapA   bstscattertable.h:438
namespace f4m_14270bc10 {
struct Value {
    uint32_t first;
    uint32_t second;
    uint32_t third;
};

struct Entry {
    uint32_t key;
    Value value;
    Entry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t field_0c;
    Entry* sentinel;
};

Entry* BSTScatterTableKernel_GetNewEntry(Table* table, Entry* entries);
void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, int flags);

inline void Fill(Entry* entry, Entry* next, const uint32_t* key, const Value* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline Entry* Find(Table* table, Entry* start, const uint32_t* key)
{
    Entry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->sentinel);
    return 0;
}

// Inserts or updates an entry in a chained scatter table.
bool BSTScatterTableKernel_SetAt(Table* table, Entry* entries, uint32_t hash, const uint32_t* key, const Value* value)
{
    bool inserted = false;
    if (entries) {
        Entry* slot = &entries[size_t(hash) & (table->capacity - 1)];
        if (!slot->next) {
            Fill(slot, table->sentinel, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            Entry* found = Find(table, slot, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                Entry* fresh = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (fresh) {
                    uint32_t occupantHash;
                    BSCRC32_GenerateCRC(&occupantHash, slot->key, 0);
                    Entry* home = &entries[size_t(occupantHash) & (table->capacity - 1)];
                    if (slot == home) {
                        Fill(fresh, slot->next, key, value);
                        slot->next = fresh;
                    } else {
                        while (home->next != slot) {
                            home = home->next;
                        }
                        memcpy_s(fresh, sizeof(*fresh), slot, sizeof(*slot));
                        home->next = fresh;
                        Fill(slot, table->sentinel, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_14270bc10

// @f4 0x14270bda0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSScript::ErrorLogger::PerThreadErrorCounts,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAll   bstscattertable.h:1058
namespace f4m_14270bdb0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_14270bdb0

// @f4 0x14270c000
// BSScript::Internal::CachedErrorMessageImpl<<lambda_96ccd3487d363b9ff44245908443dff5> >::CachedErrorMessageImpl<<lambda_96ccd3487d363b9ff44245908443dff5> >   bsscripterrorlogger.h:159
namespace f4m_14270c010 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	Member10_Object k10;
};

extern void* DAT_14307b798[];
void BSFixedString_ctor(void*);

Object* Internal_CachedErrorMessageImpl_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u8 = auiArg1;
	apThis->pVtable = DAT_14307b798;
	BSFixedString_ctor(&apThis->k10);
	return apThis;
}
}   // namespace f4m_14270c010

// @f4 0x14270c030
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c7936a9edc0a96155ddae87bfa8968cb> >::CachedErrorMessageImpl<<lambda_c7936a9edc0a96155ddae87bfa8968cb> >   bsscripterrorlogger.h:159
namespace f4m_14270c040 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	Member10_Object k10;
};

extern void* DAT_14307b7b0[];
void BSFixedString_ctor(void*);

Object* Internal_CachedErrorMessageImpl_ctor_2(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u8 = auiArg1;
	apThis->pVtable = DAT_14307b7b0;
	BSFixedString_ctor(&apThis->k10);
	return apThis;
}
}   // namespace f4m_14270c040

// @f4 0x14270c070
// BSScript::LogEvent::LogEvent   bsscriptevents.h:29
namespace f4m_14270c080 {
struct Name_FUN_141b41d70
{
    const char* data;
};

void BSFixedString_ctor_2(Name_FUN_141b41d70* self, const char* s) throw();

struct Obj_14270c080
{
    void* owner;            // 0x00
    uint32_t id;            // 0x08
    uint32_t pad0c;
    Name_FUN_141b41d70 name;   // 0x10
};

Obj_14270c080* BSScript_LogEvent_ctor(Obj_14270c080* self, void* owner, uint32_t id, const char* name)
{
    self->owner = owner;
    self->id = id;
    BSFixedString_ctor_2(&self->name, name);
    return self;
}
}   // namespace f4m_14270c080

// @f4 0x14270c140
// BSTEventSource<BSScript::LogEvent>::~BSTEventSource<BSScript::LogEvent>
namespace f4m_14270c150 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_14270c150

// @f4 0x14270c300
// BSScript::Internal::CachedErrorMessageImpl<<lambda_96ccd3487d363b9ff44245908443dff5> >::~CachedErrorMessageImpl<<lambda_96ccd3487d363b9ff44245908443dff5> >
namespace f4m_14270c310 {
void BSFixedString_dtor(char*);
extern char DAT_14307b6f0[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void Internal_CachedErrorMessageImpl_dtor(char* arg0)
{
    BSFixedString_dtor((arg0 + 0x10));
    *reinterpret_cast<char**>(arg0) = DAT_14307b6f0;
}
}   // namespace f4m_14270c310

// @f4 0x14270c330
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c7936a9edc0a96155ddae87bfa8968cb> >::~CachedErrorMessageImpl<<lambda_c7936a9edc0a96155ddae87bfa8968cb> >
namespace f4m_14270c340 {
void BSFixedString_dtor(char*);
extern char DAT_14307b6f0[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void Internal_CachedErrorMessageImpl_dtor_2(char* arg0)
{
    BSFixedString_dtor((arg0 + 0x10));
    *reinterpret_cast<char**>(arg0) = DAT_14307b6f0;
}
}   // namespace f4m_14270c340

// @f4 0x14270c490
// BSScript::Internal::CachedErrorMessageImpl<<lambda_96ccd3487d363b9ff44245908443dff5> >::`scalar deleting destructor'
namespace f4m_14270c4a0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_96ccd348 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_96ccd348* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
extern const void* const DAT_14307b6f0[]; // BSScript::ICachedErrorMessage vtable

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_96ccd348* CachedErrorMessageImpl_96ccd348::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    vtable = DAT_14307b6f0; // inlined ICachedErrorMessage destructor
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14270c4a0

// @f4 0x14270c500
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c7936a9edc0a96155ddae87bfa8968cb> >::`scalar deleting destructor'
namespace f4m_14270c510 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_c7936a9e {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_c7936a9e* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
extern const void* const DAT_14307b6f0[]; // BSScript::ICachedErrorMessage vtable

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_c7936a9e* CachedErrorMessageImpl_c7936a9e::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    vtable = DAT_14307b6f0; // inlined ICachedErrorMessage destructor
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14270c510

// @f4 0x14270c570
// BSScript::ErrorLogger::`scalar deleting destructor'
namespace f4m_14270c580 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x57];
    unsigned char m60; // +0x60
    uint8_t pad61[0x17];
    unsigned char m78; // +0x78
};

extern int DAT_1438cce00;
extern unsigned char DAT_14307b708[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* BSTEventSource_dtor(void*);
void* BSTScatterTableBase_dtor(void*, int);

void* BSScript_ErrorLogger_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_14307b708;
    BSTScatterTableBase_dtor(&apArg1->m78, apArg2);
    BSFixedString_dtor(&apArg1->m60);
    BSTEventSource_dtor(&apArg1->m8);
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
}   // namespace f4m_14270c580

// @f4 0x14270c5f0
// BSScript::ICachedErrorMessage::`scalar deleting destructor'
namespace f4m_14270c600 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14307b6f0[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSScript_ICachedErrorMessage_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_14307b6f0;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14270c600

// @f4 0x14270c9a0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_96ccd3487d363b9ff44245908443dff5> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14270c9b0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor_3(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_96ccd348_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_96ccd348_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_14270c9b0

// @f4 0x14270ca20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_c7936a9edc0a96155ddae87bfa8968cb> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_14270ca30 {
struct InternedName
{
    const char* entry;
};

struct NameSource;

extern InternedName DAT_1458d4170;
extern uint32_t DAT_1458d4178;

void BSFixedString_ctor_3(InternedName* name, const char* text);
InternedName& BSFixedString_op_assign(InternedName* name, const InternedName& source);
void lambda_c7936a9e_op_call(NameSource* source, InternedName& name);
int atexit_f(void (*cleanup)());
void QEmptyString_2_destroy_empty_2();

struct NamedObject
{
    const void* vtable;
    NameSource* source;
    InternedName name;

    InternedName& Internal_CachedErrorMessageImpl_GetErrorMsg_2(InternedName& output);
};

InternedName& NamedObject::Internal_CachedErrorMessageImpl_GetErrorMsg_2(InternedName& output)
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_3(&DAT_1458d4170, "");
        atexit_f(QEmptyString_2_destroy_empty_2);
    }

    if (name.entry == DAT_1458d4170.entry)
        lambda_c7936a9e_op_call(source, name);

    return BSFixedString_op_assign(&output, name);
}
}   // namespace f4m_14270ca30

// @f4 0x142b47d10
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142b47d20 {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sBaseObjectNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor_3(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142b47d20

// @f4 0x142b47d40
// BSScript::`anonymous namespace'::`dynamic initializer for 'sEmptyStackTraceC''   bsscripterrorlogger.cpp:23
namespace f4m_142b47d50 {
struct FixedString
{
    const char* entry;
};

extern FixedString sEmptyStackTraceC_f;
void BSScript_destroy_sEmptyStackTraceC();
void BSFixedString_ctor_3(FixedString* string, const char* text);
int atexit_f(void (*cleanup)());

void BSScript_init_sEmptyStackTraceC()
{
    BSFixedString_ctor_3(&sEmptyStackTraceC_f, "<empty stack>");
    atexit_f(BSScript_destroy_sEmptyStackTraceC);
}
}   // namespace f4m_142b47d50

// @f4 0x142b47d70
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142b47d80 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor_3(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor_3(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142b47d80

// @f4 0x142b47da0
// BSScript::`anonymous namespace'::`dynamic initializer for 'sErrorSeverityC''   bsscripterrorlogger.cpp:26
namespace f4m_142b47db0 {
class BSFixedString;

extern BSFixedString sErrorSeverityC_f;
extern BSFixedString* BSFixedString_ctor_3(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void BSScript_destroy_sErrorSeverityC();

// src: The initializer's string literal supplies the name.
void InitializeErrorFixedString()
{
    BSFixedString_ctor_3(&sErrorSeverityC_f, "error");
    atexit_f(BSScript_destroy_sErrorSeverityC);
}
}   // namespace f4m_142b47db0

// @f4 0x142b47dd0
// BSScript::`anonymous namespace'::`dynamic initializer for 'sFatalSeverityC''   bsscripterrorlogger.cpp:28
namespace f4m_142b47de0 {
class BSFixedString;

extern BSFixedString sFatalSeverityC_f;
extern BSFixedString* BSFixedString_ctor_3(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void BSScript_destroy_sFatalSeverityC();

// src: The initializer's string literal supplies the name.
void InitializeFatalFixedString()
{
    BSFixedString_ctor_3(&sFatalSeverityC_f, "fatal");
    atexit_f(BSScript_destroy_sFatalSeverityC);
}
}   // namespace f4m_142b47de0

// @f4 0x142b47e00
// BSScript::`anonymous namespace'::`dynamic initializer for 'sInfoSeverityC''   bsscripterrorlogger.cpp:25
namespace f4m_142b47e10 {
class BSFixedString;

extern BSFixedString sInfoSeverityC_f;
extern BSFixedString* BSFixedString_ctor_3(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void BSScript_destroy_sInfoSeverityC();

// src: The initializer's string literal supplies the name.
void InitializeInfoFixedString()
{
    BSFixedString_ctor_3(&sInfoSeverityC_f, "info");
    atexit_f(BSScript_destroy_sInfoSeverityC);
}
}   // namespace f4m_142b47e10

// @f4 0x142b47e30
// BSScript::`anonymous namespace'::`dynamic initializer for 'sInvalidSeverityC''   bsscripterrorlogger.cpp:29
namespace f4m_142b47e40 {
class BSFixedString;

extern BSFixedString sInvalidSeverityC_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void BSScript_destroy_sInvalidSeverityC();
extern int atexit_f(void (*cleanup)());

void BSScript_init_sInvalidSeverityC()
{
    BSFixedString_ctor_3(&sInvalidSeverityC_f, "invalid severity");
    atexit_f(BSScript_destroy_sInvalidSeverityC);
}
}   // namespace f4m_142b47e40

// @f4 0x142b47e60
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142b47e70 {
extern const char DAT_142c56c48[];    // "self"
extern unsigned char sSelfVarNameC_f[]; // sSelfVarNameC

void BSFixedString_ctor_3(unsigned char* self, const char* text);   // BSFixedString::BSFixedString // src: PDB 1.10.155
__int64 atexit_f(void (*func)());                        // atexit // src: PDB 1.10.155
void BSScript_Constants_destroy_sSelfVarNameC();                                         // dynamic atexit destructor for sSelfVarNameC // src: PDB 1.10.155

void BSScript_Constants_init_sSelfVarNameC()   // BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''  // src: PDB 1.10.155
{
    BSFixedString_ctor_3(sSelfVarNameC_f, DAT_142c56c48);
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142b47e70

// @f4 0x142b47e90
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142b47ea0 {
class BSFixedString;

extern BSFixedString sStateVarNameC_f;
extern void BSFixedString_ctor_3(BSFixedString* value, const char* text);
extern void BSScript_Constants_destroy_sStateVarNameC();
extern int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor_3(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142b47ea0

// @f4 0x142b47ec0
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142b47ed0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor_3(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor_3(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142b47ed0

// @f4 0x142b47ef0
// BSScript::`anonymous namespace'::`dynamic initializer for 'sWarningSeverityC''   bsscripterrorlogger.cpp:27
namespace f4m_142b47f00 {
class BSFixedString;

extern BSFixedString sWarningSeverityC_f;
extern BSFixedString* BSFixedString_ctor_3(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void BSScript_destroy_sWarningSeverityC();

// src: The initializer's string literal supplies the name.
void InitializeWarningFixedString()
{
    BSFixedString_ctor_3(&sWarningSeverityC_f, "warning");
    atexit_f(BSScript_destroy_sWarningSeverityC);
}
}   // namespace f4m_142b47f00

// @f4 0x142c07550
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142c07560 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142c07560

// @f4 0x142c07560
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sEmptyStackTraceC''
namespace f4m_142c07570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStackTraceC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sEmptyStackTraceC_2() { BSFixedString_dtor(&sEmptyStackTraceC_f); }
}   // namespace f4m_142c07570

// @f4 0x142c07570
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142c07580 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142c07580

// @f4 0x142c07580
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sErrorSeverityC''
namespace f4m_142c07590 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sErrorSeverityC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sErrorSeverityC() { BSFixedString_dtor(&sErrorSeverityC_f); }
}   // namespace f4m_142c07590

// @f4 0x142c07590
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sFatalSeverityC''
namespace f4m_142c075a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sFatalSeverityC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sFatalSeverityC() { BSFixedString_dtor(&sFatalSeverityC_f); }
}   // namespace f4m_142c075a0

// @f4 0x142c075a0
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sInfoSeverityC''
namespace f4m_142c075b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sInfoSeverityC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sInfoSeverityC() { BSFixedString_dtor(&sInfoSeverityC_f); }
}   // namespace f4m_142c075b0

// @f4 0x142c075b0
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sInvalidSeverityC''
namespace f4m_142c075c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sInvalidSeverityC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sInvalidSeverityC() { BSFixedString_dtor(&sInvalidSeverityC_f); }
}   // namespace f4m_142c075c0

// @f4 0x142c075c0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142c075d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142c075d0

// @f4 0x142c075d0
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142c075e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142c075e0

// @f4 0x142c075e0
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142c075f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142c075f0

// @f4 0x142c075f0
// BSScript::`anonymous namespace'::`dynamic atexit destructor for 'sWarningSeverityC''
namespace f4m_142c07600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sWarningSeverityC_f;
void BSFixedString_dtor(void *object);

void BSScript_destroy_sWarningSeverityC() { BSFixedString_dtor(&sWarningSeverityC_f); }
}   // namespace f4m_142c07600
