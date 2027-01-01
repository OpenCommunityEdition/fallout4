#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stddef.h>

// @f4 0x141c9c940
// BSMaterialDB::DBTraits::Create   bsmaterialdb.cpp:46
namespace f4m_141c9c950 {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
    unsigned previous;
    explicit MemoryContextScope(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
};

namespace BSResource {
class Stream {
public:
    virtual ~Stream();
    unsigned totalSize;
};
}
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
public:
    T* ptr;
};
typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;
class BSIOStreamTraits {
public:
    StreamPtr spStream;
    bool bValid;
    BSFixedString FileName;
    unsigned Read(void* apDest, unsigned auiBytes);
};
class BSIStream {
public:
    BSIStream(const StreamPtr&, bool);
    virtual ~BSIStream();
    BSIOStreamTraits traits;
};
namespace BSStreamer {
class ScrapAllocator {
protected:
    void Allocate();
    void Free();
public:
    char* pBuffer;
    unsigned uiSize;
};
class ScrapStreamer : public ScrapAllocator {
public:
    char* pCursor;
    unsigned short usVersion;
    explicit ScrapStreamer(unsigned size) {
        uiSize = size;
        Allocate();
        pCursor = pBuffer;
        usVersion = 0;
    }
    ~ScrapStreamer() { Free(); }
};
}
namespace BSShaderManager {
enum ShaderEnum { Effect = 0, Lighting = 8 };
}
extern void* op_new(size_t);
class BSShaderData {
    unsigned char materialData[0x1e0];
public:
    static void* operator new(size_t size) throw() { return op_new(size); }
    BSShaderData();
    bool LoadFromJSONStream(const char*, BSShaderManager::ShaderEnum);
    void LoadBinary(const BSStreamer::ScrapStreamer&, BSShaderManager::ShaderEnum);
};
namespace BSMaterialDB {
struct DBTraits {
    struct ArgsType { bool effectMaterial; };
    static void Create(StreamPtr&, const char*, const ArgsType&, BSShaderData*&);
};
}
// src: PC_PDB_2019 0x141c9c950
void BSMaterialDB::DBTraits::Create(StreamPtr& arspStream, const char*, const ArgsType& arArgs, BSShaderData*& arpResult) {
    MemoryContextScope context(15);
    if (!arspStream.ptr->totalSize)
        return;
    BSIStream instream(arspStream, true);
    if (!instream.traits.bValid || !instream.traits.spStream.ptr)
        return;
    const unsigned size = instream.traits.spStream.ptr->totalSize;
    if (!size)
        return;
    char firstCharacter = 0;
    instream.traits.Read(&firstCharacter, 1);
    arpResult = new BSShaderData;
    if (firstCharacter == '{') {
        MemoryManager::AutoScrapBuffer buffer(size + 1, 8);
        char* text = static_cast<char*>(buffer.pPtr);
        text[0] = firstCharacter;
        instream.traits.Read(text + 1, size - 1);
        text[size] = 0;
        for (unsigned i = 0; i < size; ++i) {
            if (text[i] == '\\' && text[i + 1] != '\\')
                text[i] = '/';
        }
        arpResult->LoadFromJSONStream(text, arArgs.effectMaterial ? BSShaderManager::Effect : BSShaderManager::Lighting);
    } else {
        BSStreamer::ScrapStreamer streamer(size);
        char* data = streamer.pBuffer;
        data[0] = firstCharacter;
        instream.traits.Read(data + 1, size - 1);
        arpResult->LoadBinary(streamer, arArgs.effectMaterial ? BSShaderManager::Effect : BSShaderManager::Lighting);
    }
}
}   // namespace f4m_141c9c950

// @f4 0x141c9cbe0
// BSMaterialDB::InitSDM   bsmaterialdb.cpp:115
namespace f4m_141c9cbf0 {
// BSMaterialDB::InitSDM, ported from the InitSDM twins 0x1427b6750 and 0x1407cbd30 (registers two extensions)

extern __declspec(thread) uint32_t etMemContextS;

struct Scope141c9cbf0 {
    Scope141c9cbf0(uint32_t a_type) : saved(etMemContextS) { etMemContextS = a_type; }
    ~Scope141c9cbf0() { etMemContextS = saved; }
    uint32_t saved;
};

struct EntryDB141c9cbf0 {
    void* vtbl;
    uint8_t pad8[0xf8];
    void* root;
};

extern EntryDB141c9cbf0* DAT_1458cf070;
extern uint32_t DAT_145efe564;
extern uint32_t DAT_145efe574;
extern char DAT_145efe580[];
EntryDB141c9cbf0* BSResource_EntryDB_ctor(void*);
void BSResource_GetLocationRoot(void** out, bool flag);
void BSResource_RegisterDBForExtension(uint32_t id, EntryDB141c9cbf0* db);

static inline void Help_1()
{
    if (!DAT_1458cf070)
        DAT_1458cf070 = BSResource_EntryDB_ctor(DAT_145efe580);
}

void BSMaterialDB_InitSDM()
{
    Scope141c9cbf0 scope(9);
    void* root = 0;
    Help_1();
    BSResource_GetLocationRoot(&root, false);
    DAT_1458cf070->root = root;
    BSResource_RegisterDBForExtension(DAT_145efe564, DAT_1458cf070);
    BSResource_RegisterDBForExtension(DAT_145efe574, DAT_1458cf070);
}
}   // namespace f4m_141c9cbf0

// @f4 0x141ca0710
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> > >::EmptyLoadQueue   bsresourceentrydb.h:976
namespace f4m_141ca0720 {
// src: PDB 1.10.155

class BSFixedString {
public:
    const char* data;
    BSFixedString();
    ~BSFixedString();
};

class BSShaderData;
namespace BSMaterialDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase {};

template <class DBTraitsT>
class EntryDB {};

template <class DBTraitsT, class EntryDBT>
struct EntryDBTraits {
    struct CArgs {
        bool unk00;
        uint8_t unk01[7];
        BSFixedString name;
        __forceinline CArgs() : unk00(false) {}
    };
};

template <class DataT, class ArgsT>
class Entry : public EntryBase {};

template <class EntryT, class EntryDBT>
class RHandleType {};

template <class HandleT, unsigned int N>
class Streamer {
public:
    typedef Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits>>::CArgs> EntryT;
    typedef EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits>>::CArgs ArgsT;
    EntryT* PopBestRequest(ArgsT& args);
};

template <class EntryT>
class EntryQueue {
public:
    uint8_t unk00[0x18];
    void Push(EntryT* pEntry);
};

class EntryDBBaseUtil {
public:
    enum TryFailAction {
        kAction0 = 0,
        kAction1 = 1
    };
    static TryFailAction TryFailEntryAction(EntryBase* pEntry);
};

template <class EntryT, unsigned int N>
struct EntryBucketQueue {
    EntryQueue<EntryT> buckets[N];
    volatile uint32_t uiStep;
    __forceinline void Push(EntryT* pEntry) {
        uint32_t s = uiStep + (N - 1U);
        buckets[static_cast<size_t>(s) & (N - 1U)].Push(pEntry);
    }
};

template <class TraitsT>
class EntryDBBase {
public:
    typedef Entry<BSShaderData*, typename TraitsT::CArgs> EntryT;
    uint8_t unk00[0x100];
    Streamer<RHandleType<EntryT, EntryDB<BSMaterialDB::DBTraits>>, 8192> streamer;
    uint8_t unk101[1050112 - 0x101];
    EntryBucketQueue<EntryT, 32> loadQueue;

    void EmptyLoadQueue_141ca0720();
};
}

template <>
void BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>>::EmptyLoadQueue_141ca0720() {
    typedef EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits>>::CArgs ArgsT;
    ArgsT args;
    while (EntryT* entry = streamer.PopBestRequest(args)) {
        if (EntryDBBaseUtil::TryFailEntryAction(entry) == EntryDBBaseUtil::kAction1) {
            loadQueue.Push(entry);
        }
    }
}
}   // namespace f4m_141ca0720

// @f4 0x141ca0aa0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,BSResource::EntryDB   bsresourcestreamer.h:598
namespace f4m_141ca0ab0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_141ca0ab0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_141ca0ab0 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_141ca0ab0* pLeft;
    StreamRequest_141ca0ab0* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_141ca0ab0** ppSlot;
    Entry_141ca0ab0* pEntry;
};

struct LightLock_141ca0ab0 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_141ca0ab0 {
    LightLock_141ca0ab0* pLock;
    explicit AutoLightLock_141ca0ab0(LightLock_141ca0ab0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_141ca0ab0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_141ca0ab0 {
    const char* pData;
    BSFixedString_141ca0ab0& operator=(const BSFixedString_141ca0ab0& rhs);
};

struct CArgs_141ca0ab0 {
    uint8_t bFlag;
    BSFixedString_141ca0ab0 str;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule(void* streamer, BSResource::StreamRequest_141ca0ab0** appDeadHead);
extern BSResource::StreamRequest_141ca0ab0* BSResource_Streamer_PruneHeadProcessed(void* streamer, BSResource::StreamRequest_141ca0ab0** appDeadHead);
extern void* BSFixedString_op_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove(BSResource::StreamRequest_141ca0ab0* pReq);
extern void BSResource_Streamer_ReleaseRequestList(void* streamer, BSResource::StreamRequest_141ca0ab0*& arpDeadHead);

inline BSResource::BSFixedString_141ca0ab0& BSResource::BSFixedString_141ca0ab0::operator=(const BSResource::BSFixedString_141ca0ab0& rhs) {
    BSFixedString_op_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_141ca0ab0 {
    uint8_t pad00[0x20000];
    StreamRequest_141ca0ab0 aRequests[1];
    uint8_t padMid[0xc03c0];
    CArgs_141ca0ab0 aArgs[8192];
    LightLock_141ca0ab0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_141ca0ab0* pBestNode;
    StreamRequest_141ca0ab0* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_141ca0ab0* PopBestRequest(CArgs_141ca0ab0* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x141ca0ab0
Entry_141ca0ab0* Streamer_141ca0ab0::PopBestRequest(CArgs_141ca0ab0* apArgs) {
    Entry_141ca0ab0* pResult = 0;
    StreamRequest_141ca0ab0* pDeadHead = 0;

    BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead);
    do {
        {
            AutoLightLock_141ca0ab0 guard(kLock);
            StreamRequest_141ca0ab0* pReq = BSResource_Streamer_PruneHeadProcessed(this, &pDeadHead);
            if (pReq) {
                pResult = pReq->pEntry;
                *apArgs = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_141ca0ab0* right = pReq->pRight;
                    StreamRequest_141ca0ab0* cur = pReq;
                    StreamRequest_141ca0ab0* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_141ca0ab0* parent = (StreamRequest_141ca0ab0*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_141ca0ab0*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove(pReq);
                StreamRequest_141ca0ab0** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_141ca0ab0* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead));

    BSResource_Streamer_ReleaseRequestList(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_141ca0ab0

// @f4 0x141ca0c50
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> > >::PopIfSameOrBetter   bsresourceentrydb.h:947
namespace f4m_141ca0c60 {
class BSShaderData;
namespace BSMaterialDB { struct DBTraits; }
namespace BSStringPool { struct Entry; }

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    BSStringPool::Entry* pData;
};

namespace BSResource {
template <class Storage, class Args> class Entry;
template <class Traits> class EntryDB;

template <class Traits, class Database> struct EntryDBTraits {
    struct CArgs {
        CArgs() : args() {}

        bool args;
        BSFixedString name;
    };
};

template <class E, class Database> class RHandleType {
public:
    typedef E EntryType;
    typedef Database DBType;
};

template <class Handle, unsigned Capacity> class Streamer {
public:
    typedef typename Handle::EntryType EntryType;
    typedef typename Handle::DBType Database;
    EntryType* PopRequestIfSameOrBetter(unsigned int priority, typename Database::CArgs& args);

private:
    EntryType* requestTable[2 * Capacity];
};

template <class Traits> class EntryDBBase;

template <> class EntryDB<BSMaterialDB::DBTraits> {
public:
    typedef EntryDBTraits<BSMaterialDB::DBTraits, EntryDB>::CArgs CArgs;
};

typedef EntryDB<BSMaterialDB::DBTraits> MaterialDB;
typedef EntryDBTraits<BSMaterialDB::DBTraits, MaterialDB> MaterialTraits;
typedef Entry<BSShaderData*, MaterialTraits::CArgs> MaterialEntry;
typedef RHandleType<MaterialEntry, MaterialDB> MaterialHandle;

template <> class EntryDBBase<MaterialTraits> {
protected:
    bool PopIfSameOrBetter(unsigned int priority, bool keepResource);

private:
    bool LoadEntryFromQueue(MaterialEntry* entry, const MaterialTraits::CArgs& args, bool keepResource);

    unsigned char entryIndex[0x100];
    Streamer<MaterialHandle, 8192> streamer;
};

// src: PC_PDB_2019 0x141ca0c60
bool EntryDBBase<MaterialTraits>::PopIfSameOrBetter(unsigned int priority, bool keepResource)
{
    MaterialTraits::CArgs args;
    MaterialEntry* entry = streamer.PopRequestIfSameOrBetter(priority, args);
    bool popped = entry != nullptr;
    if (popped && !LoadEntryFromQueue(entry, args, keepResource)) {
        entry = streamer.PopRequestIfSameOrBetter(priority, args);
        while (entry) {
            if (LoadEntryFromQueue(entry, args, keepResource))
                break;
            entry = streamer.PopRequestIfSameOrBetter(priority, args);
        }
    }
    return popped;
}
}
}   // namespace f4m_141ca0c60

// @f4 0x141ca0d30
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,BSResource::EntryDB   bsresourcestreamer.h:626
namespace f4m_141ca0d40 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_141ca0d40 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_141ca0d40 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_141ca0d40* pLeft;
    StreamRequest_141ca0d40* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_141ca0d40** ppSlot;
    Entry_141ca0d40* pEntry;
};

struct LightLock_141ca0d40 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_141ca0d40 {
    LightLock_141ca0d40* pLock;
    explicit AutoLightLock_141ca0d40(LightLock_141ca0d40& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_141ca0d40() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_141ca0d40 {
    const char* pData;
    BSFixedString_141ca0d40& operator=(const BSFixedString_141ca0d40& rhs);
};

struct CArgs_141ca0d40 {
    uint8_t bFlag;
    BSFixedString_141ca0d40 str;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule(void* streamer, BSResource::StreamRequest_141ca0d40** appDeadHead);
extern BSResource::StreamRequest_141ca0d40* BSResource_Streamer_PruneHeadProcessed(void* streamer, BSResource::StreamRequest_141ca0d40** appDeadHead);
extern void* BSFixedString_op_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove(BSResource::StreamRequest_141ca0d40* pReq);
extern void BSResource_Streamer_ReleaseRequestList(void* streamer, BSResource::StreamRequest_141ca0d40*& arpDeadHead);

inline BSResource::BSFixedString_141ca0d40& BSResource::BSFixedString_141ca0d40::operator=(const BSResource::BSFixedString_141ca0d40& rhs) {
    BSFixedString_op_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_141ca0d40 {
    uint8_t pad00[0x20000];
    StreamRequest_141ca0d40 aRequests[1];
    uint8_t padMid[0xc03c0];
    CArgs_141ca0d40 aArgs[8192];
    LightLock_141ca0d40 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_141ca0d40* pBestNode;
    StreamRequest_141ca0d40* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_141ca0d40* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_141ca0d40* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x141ca0d40
Entry_141ca0d40* Streamer_141ca0d40::PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_141ca0d40* apArgs) {
    Entry_141ca0d40* pResult = 0;
    StreamRequest_141ca0d40* pDeadHead = 0;

    BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead);
    do {
        {
            AutoLightLock_141ca0d40 guard(kLock);
            StreamRequest_141ca0d40* pReq = BSResource_Streamer_PruneHeadProcessed(this, &pDeadHead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= auiPriority) {
                pResult = pReq->pEntry;
                *apArgs = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_141ca0d40* right = pReq->pRight;
                    StreamRequest_141ca0d40* cur = pReq;
                    StreamRequest_141ca0d40* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_141ca0d40* parent = (StreamRequest_141ca0d40*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_141ca0d40*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove(pReq);
                StreamRequest_141ca0d40** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_141ca0d40* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead));

    BSResource_Streamer_ReleaseRequestList(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_141ca0d40
