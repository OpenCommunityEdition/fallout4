#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiPointer_NiTexture.h"
#include <cstdint>
#include <new>
#include "BSFixedString.h"

// @f4 0x141c95ab0
// BSTextureDB::DBTraits::Create   bstexturedb.cpp:88
namespace f4m_141c95ac0 {
enum MEM_CONTEXT { kTextureContext = 0x40 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }
    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;

private:
    const char* m_data;
};

namespace BSResource {
enum ErrorCode : int;
enum SeekMode : int;
class Info;
class AsyncStream;

class Stream {
public:
    virtual ~Stream();
    virtual ErrorCode DoOpen();
    virtual void DoClose();
    virtual uint64_t DoGetKey() const;
    virtual ErrorCode DoGetInfo(Info& info);
    virtual ErrorCode DoClone(Stream*& stream) const;
    virtual ErrorCode DoRead(void* buffer, uint64_t size, uint64_t& read) const;
    virtual ErrorCode DoReadAt(void* buffer, uint64_t position, uint64_t size, uint64_t& read) const;
    virtual ErrorCode DoWrite(const void* buffer, uint64_t size, uint64_t& written) const;
    virtual ErrorCode DoSeek(int64_t position, SeekMode mode, uint64_t& newPosition) const;
    virtual ErrorCode DoSetEndOfStream();
    virtual ErrorCode DoPrefetchAt(uint64_t position, uint64_t size, unsigned int priority) const;
    virtual ErrorCode DoCreateAsync(AsyncStream*& stream) const;
    virtual unsigned int DoGetReadAlignment() const;
    virtual ErrorCode DoPrefetchAll(unsigned int priority) const;
    virtual bool DoGetName(BSFixedString& name) const;
};
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> class BSTSmartPointer {
public:
    T* operator->() const { return m_ptr; }

private:
    T* m_ptr;
};
typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> TextureStreamPtr;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }

private:
    volatile long m_uiRefCount;
};

class NiTexture : public NiRefObject {
public:
    static unsigned int QLoadLevel();
    static void SetLoadLevel(unsigned int level);
    static NiTexture* Create(const TextureStreamPtr& stream, const char* path, bool defaultFormat,
                             bool streamable, bool allowDeferredLoading);
};

template <class T> class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* previous = m_pObject;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

private:
    T* m_pObject;
};

namespace BSTextureDB {
struct DBTraits {
    class ArgsType;
    static void Create(TextureStreamPtr& stream, const char* path, const ArgsType& args, NiPointer<NiTexture>& texture);
};

class DBTraits::ArgsType {
public:
    unsigned int GetLoadLevel() const { return loadLevel; }
    bool IsDefaultFormat() const { return defaultFormat; }
    bool IsStreamable() const { return streamable; }
    bool IsDeferredLoadingAllowed() const { return allowDeferredLoading; }

private:
    unsigned int loadLevel;
    uint16_t loadOptions;
    bool defaultFormat;
    bool streamable;
    bool allowDeferredLoading;
};

// src: PC_PDB_2019 0x141c95ac0
void DBTraits::Create(TextureStreamPtr& stream, const char* path, const ArgsType& args, NiPointer<NiTexture>& texture)
{
    AutoMemContext context(kTextureContext, false, __FILE__, __LINE__);
    const unsigned int previousLevel = NiTexture::QLoadLevel();
    NiTexture::SetLoadLevel(args.GetLoadLevel());
    if (!path || !*path) {
        BSFixedString streamName;
        if (stream->DoGetName(streamName))
            path = streamName.QString();
    }
    texture = NiTexture::Create(stream, path, args.IsDefaultFormat(), args.IsStreamable(), args.IsDeferredLoadingAllowed());
    NiTexture::SetLoadLevel(previousLevel);
}
}
}   // namespace f4m_141c95ac0

// @f4 0x141c95bb0
// BSTextureDB::DBTraits::Destroy   bstexturedb.cpp:155
namespace f4m_141c95bc0 {
// src: PC_PDB_2019 0x141c95bc0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts)

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GB_TEXTURE = 0x40
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (members, virtual slots 0 and 1, IncRefCount, DecRefCount); the decremented count in a named
// local; a private stand-in until include/ has it
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }

protected:
    unsigned int m_uiRefCount;
};

class NiTexture : public NiRefObject
{
};

// src: PDB 1.10.155 (member, assignment and its parameter): takes a reference to the new object before it lets go of
// the old one
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* previous = m_pObject;
        if (previous != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (Destroy and its parameter)
class BSTextureDB
{
public:
    struct DBTraits
    {
        static void Destroy(NiPointer<NiTexture>& arpTexture);
    };
};

// Lets the database's texture go, inside the texture memory context.
void BSTextureDB::DBTraits::Destroy(NiPointer<NiTexture>& arpTexture)
{
    AutoMemContext memContext(MC_GB_TEXTURE, false, __FILE__, __LINE__);
    arpTexture = 0;
}
}   // namespace f4m_141c95bc0

// @f4 0x141c95c60
// BSTextureDB::DBTraits::UserWaitForEntry   bstexturedb.cpp:113
namespace f4m_141c95c70 {
class NiTexture;
template <class T> class NiPointer {
public:
    T* m_pObject;
};

namespace BSTextureDB {
    struct DBTraits;
}

namespace BSResource {
    struct ID {
        uint32_t uiFile;
        uint32_t uiExt;
        uint32_t uiDir;
    };


    struct EntryBase {
        ID NameID;
        volatile long Ctrl;
        void* pStream;
    };

    template <class T, class A> class Entry : public EntryBase {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> Buckets[N];
        uint32_t uiStep;

        // Puts the entry in the bucket before the current step.
        void Push(T* apEntry) {
            const uint32_t& ruiPrev = uiStep + (N - 1);
            Buckets[ruiPrev & (N - 1)].Push(apEntry);
        }
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        RHandleType(T* apEntry) {
            _InterlockedIncrement(&apEntry->Ctrl);
            pEntry = apEntry;
        }
        ~RHandleType();
    };
}

typedef BSResource::EntryDB<BSTextureDB::DBTraits> TextureDB;
typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, TextureDB>::CArgs> TextureEntry;
typedef BSResource::RHandleType<TextureEntry, TextureDB> TextureHandle;

namespace BSResource {
    template <> class EntryDB<BSTextureDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryBucketQueue<TextureEntry, 64> ReleaseQueue;
    };
}

extern "C" TextureDB* DAT_1458d0800;

template <>
inline TextureHandle::~RHandleType() {
    TextureEntry* pEntry = this->pEntry;
    if (pEntry) {
        TextureDB* pDB = DAT_1458d0800;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pEntry))
            pDB->ReleaseQueue.Push(pEntry);
    }
}

namespace BSTextureStreamer {
    bool ExistsIn(const BSResource::ID& arID);
}

// BSTextureStreamer::EscalateHandle
void BSTextureStreamer_WaitForStreamedHandle(TextureHandle& arHandle);

namespace BSTextureDB {
    struct DBTraits {
        static bool UserWaitForEntry(BSResource::EntryBase* apEntry, unsigned int aMaxPriority);
    };
}

// src: PC_PDB_2019 0x141c95c70
bool BSTextureDB::DBTraits::UserWaitForEntry(BSResource::EntryBase* apEntry, unsigned int aMaxPriority) {
    bool bExists = BSTextureStreamer::ExistsIn(apEntry->NameID);
    if (bExists) {
        TextureHandle h(static_cast<TextureEntry*>(apEntry));
        BSTextureStreamer_WaitForStreamedHandle(h);
    }
    return bExists;
}
}   // namespace f4m_141c95c70

// @f4 0x141c95d50
// BSTextureDB::InitSDM   bstexturedb.cpp:192
namespace f4m_141c95d60 {
class MemoryManager;
namespace BSResource {
class IEntryDB;
class Location;
}
namespace BSResource { void GetLocationRoot(BSResource::Location *&, bool); }
namespace BSResource { void RegisterDBForExtension(unsigned int, BSResource::IEntryDB *); }
namespace BSTextureDB { void InitNullTextures(); }
namespace BSTextureDB { void InitSDM(); }
class MemoryManager {
    friend void BSTextureDB::InitSDM();
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_142e2e090;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint8_t * DAT_1458d0800;
extern uint64_t * ITextureDB_pHandler;
extern uint64_t * DAT_145edb748;
extern uint8_t DAT_145edb760;
extern __declspec(thread) uint32_t etMemContextS;
uint8_t * BSTSingletonImplicit_QInstance();

uint64_t BSResource_EntryDB_ctor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x141c95d60
void BSTextureDB::InitSDM()
{
    uint8_t *v2;
    uint8_t *v3;
    uint8_t *home_8;

    home_8 = (uint8_t *)0x0;
    MemoryContextScope ctx0(0x11);
    BSResource::GetLocationRoot(*(BSResource::Location * *)(&home_8), false);
    if (DAT_1458d0800 == (uint8_t *)0x0) {
        DAT_1458d0800 = (uint8_t *)BSResource_EntryDB_ctor((uint8_t *)&DAT_145edb760);
    }
    *(uint8_t **)(DAT_1458d0800 + 0x100) = home_8;
    BSTextureDB::InitNullTextures();
    v2 = DAT_1458d0800;
    v3 = BSTSingletonImplicit_QInstance();
    BSResource::RegisterDBForExtension(*(uint32_t *)(v3 + 4), (BSResource::IEntryDB *)(v2));
    v2 = DAT_1458d0800;
    v3 = BSTSingletonImplicit_QInstance();
    BSResource::RegisterDBForExtension(*(uint32_t *)(v3 + 0x10), (BSResource::IEntryDB *)(v2));
    v2 = DAT_1458d0800;
    v3 = BSTSingletonImplicit_QInstance();
    BSResource::RegisterDBForExtension(*(uint32_t *)(v3 + 0x1c), (BSResource::IEntryDB *)(v2));
    if (ITextureDB_pHandler == (uint64_t *)0x0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        uint64_t *p = (uint64_t *)((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(8, 0, false)));
        if (p != (uint64_t *)0x0) {
            *p = (uint64_t)(&DAT_142e2e090);
        }
        DAT_145edb748 = p;
        ITextureDB_pHandler = p;
    }
    return;
}
}   // namespace f4m_141c95d60

// @f4 0x141c961d0
// BSTextureDB::Request   bstexturedb.cpp:617
namespace f4m_141c961e0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager *, int *);
void *BSResource_DAP_Allocate(unsigned);
void BSResource_DAP_Deallocate(void *);

template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void releaseWriter(T desired) {
    _mm_mfence();
    _InterlockedExchange((long *)&value, desired);
  }
  void decrement() { _InterlockedDecrement((long *)&value); }
  void increment() { _InterlockedIncrement((long *)&value); }
};
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool BSResource_SDirectory2_Retrieve(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void BSResource_EntryBase_ctor(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { BSResource_EntryBase_ctor(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> class Entry : public EntryBase {
public:
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw() : EntryBase(arID), pNext(0) {
    Data.m_pObject = 0;
    UserFlags = 0;
  }
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> class EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> class REntryCache {
public:
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
};
} // namespace BSResource
namespace BSTextureDB {
struct DBTraits;
}
namespace BSResource {
typedef EntryCacheTraits<
    NiPointer<NiTexture>,
    EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
} // namespace BSResource
class CursorInitializer {
public:
  BSResource::SDirectory2::Cursor *&cursor;
  void operator()(BSResource::ResourceEntry &entry) const {
    BSResource::SDirectory2::BSResource_SDirectory2_Retrieve(*cursor, entry.pStream);
  }
};
namespace BSResource {

extern ResourceEntry DAT_1436f10c8;
ResourceEntry **BSResource_REntryCache_Search(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones(Cache *);

// The cache is the receiver and the final argument holds the captured cursor.
// @f4-second-body 0x141c987d0
ResourceEntry *BSResource_REntryCache_Acquire(Cache *cache, const ID &arID,
              const CursorInitializer &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    cache->AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search(cache, arID, &DAT_1436f10c8);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &DAT_1436f10c8;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      cache->Ctrl.decrement();
    } else if (slot && cache->Active + 1 < cache->MaxActive) {
      if (!cache->TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create(cache, arID);
      arFunctor(*result);
      if (cache->TableSize > 32 &&
          cache->TombstoneCount > cache->TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones(cache);
        cache->insert(cache->ppTable, cache->TableSize, result);
      } else {
        *slot = result;
        cache->TombstoneCount -= reused;
      }
      ++cache->Active;
      ++cache->Misses;
      cache->Ctrl.releaseWriter(0);
    } else {
      if (!cache->TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = cache->TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < cache->TableSize; ++i) {
        ResourceEntry *const &old = cache->ppTable[i];
        if (old && old != &DAT_1436f10c8)
          cache->insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      cache->insert(slots, count, result);
      BSResource_DAP_Deallocate(cache->ppTable);
      cache->TableSize = count;
      cache->ppTable = slots;
      cache->TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      cache->MaxActive = limit < 16 ? 16 : limit;
      ++cache->Active;
      ++cache->Misses;
      cache->Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource

namespace BSTextureDB {
struct DBTraits {
  class ArgsType {
  public:
    unsigned uiLoadLevel;
    bool bIsCubeMap, bReplicateCubeMap, bIsDDX, bIsSRGB, AllowDegrade;
  };
};
} // namespace BSTextureDB

namespace BSResource {
struct ID;
enum ErrorCode { Success, NotFound, Busy = 6 };
template <class Traits> class EntryDB;

template <class Value, class Args> class Entry;
template <class E, class DB> class RHandleType {
public:
  E *pEntry;
  RHandleType &operator=(E *);
};
namespace SDirectory2 {
class Cursor;
struct ReaderHandlePolicy;
} // namespace SDirectory2
} // namespace BSResource

namespace BSTextureDB {
using namespace BSResource;
typedef EntryDB<DBTraits> Database;
typedef Entry<NiPointer<NiTexture>, EntryDBTraits<DBTraits, Database>::CArgs>
    TextureEntry;
typedef RHandleType<TextureEntry, Database> TextureHandle;
} // namespace BSTextureDB

namespace BSResource {
template <> class EntryDB<BSTextureDB::DBTraits> {
public:
  char dbState[0x100];
  struct EntryDBBase {
    struct EntryDBBaseUtil {
      char state[0x80];
    } utility;
    Cache cache;
  } base;
};
} // namespace BSResource

using namespace BSTextureDB;
using namespace BSResource;
extern Database *DAT_1458d0800;
extern TextureEntry *BSResource_REntryCache_AcquireIfExist(void *, const ID &);
extern void SDirectory2_HandlePolicy_ReleaseReader(SDirectory2::Cursor *);
template <class T, class Policy> class BSTSmartPointer;
template <>
class BSTSmartPointer<SDirectory2::Cursor, SDirectory2::ReaderHandlePolicy> {
public:
  SDirectory2::Cursor *ptr;
  ~BSTSmartPointer() { SDirectory2_HandlePolicy_ReleaseReader(ptr); }
};
typedef BSTSmartPointer<SDirectory2::Cursor, SDirectory2::ReaderHandlePolicy>
    Reader;
namespace BSResource {
namespace SDirectory2 {
Reader GetReader();
}
} // namespace BSResource
extern bool BSResource_SDirectory2_Exists(SDirectory2::Cursor &, const ID &);

extern ErrorCode BSResource_EntryDBBaseUtil_RequestEntryAction(void *, TextureEntry *, int &, unsigned);
extern ErrorCode BSResource_EntryDBBase_QueueToStreamer(void *, const char *, TextureEntry *, unsigned,
                               const DBTraits::ArgsType &);
extern void (*DAT_1436d8c38)();

namespace BSTextureDB {
extern ErrorCode StreamerRequest(TextureHandle &, const ID &, bool, unsigned,
                                 unsigned, bool);
static __forceinline ErrorCode requestEntry(const ID &arID,
                                            TextureHandle &arResult,
                                            const DBTraits::ArgsType &args,
                                            unsigned auiPriority) {
  ErrorCode result = NotFound;
  Database::EntryDBBase &db = DAT_1458d0800->base;
  TextureEntry *entry = BSResource_REntryCache_AcquireIfExist(&db.cache, arID);
  if (!entry) {
    Reader reader = SDirectory2::GetReader();
    if (BSResource_SDirectory2_Exists(*reader.ptr, arID)) {
      CursorInitializer init = {reader.ptr};
      entry = BSResource_REntryCache_Acquire(&db.cache, arID, init);
    }
  }
  if (entry) {
    if (arResult.pEntry == entry)
      arResult = 0;
    int action = 0;
    result = BSResource_EntryDBBaseUtil_RequestEntryAction(&db.utility, entry, action, auiPriority);
    arResult = entry;
    if (action == 1)
      result = BSResource_EntryDBBase_QueueToStreamer(&db.utility, 0, entry, auiPriority, args);
    if (result == Busy)
      DAT_1436d8c38();
  }
  return result;
}

// src: PC_PDB_2019 0x141c961e0
ErrorCode Request(const ID &arID, TextureHandle &arResult, bool abIsCubeMap,
                  unsigned auiLoadLevel, unsigned auiPriority,
                  bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade) {
  ErrorCode result = BSTextureDB::StreamerRequest(
      arResult, arID, abIsSRGB, auiLoadLevel, auiPriority, aAllowDegrade);
  if (result == NotFound) {
    DBTraits::ArgsType args;
    args.AllowDegrade = aAllowDegrade;
    args.uiLoadLevel = auiLoadLevel;
    args.bIsCubeMap = abIsCubeMap;
    args.bReplicateCubeMap = abReplicateCubeMap;
    args.bIsDDX = false;
    args.bIsSRGB = abIsSRGB;
    result = requestEntry(arID, arResult, args, auiPriority);
  }
  if (result != Success && result != Busy)
    arResult = 0;
  return result;
}
} // namespace BSTextureDB
}   // namespace f4m_141c961e0

// @f4 0x141c97ee0
// BSTextureDB::QueuedHandles::AddRequest   bstexturedb.cpp:422
namespace f4m_141c97ef0 {
// src: PC_PDB_2019 0x141c97ef0

class NiTexture;
template <class T> class NiPointer { public: T* m_pObject; };

class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* apStr);
    BSFixedString(BSFixedString&& arOther);
    ~BSFixedString();
};

namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
enum ErrorCode {
    E_ERROR_NONE = 0,
    E_ERROR_BUSY = 6
};
struct EntryBase {
    uint64_t aHeader;
};
struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};
template <class T, class ArgsT>
class Entry : public EntryBase {
public:
    T data;
};
template <class TraitsT>
class EntryDB;
template <class TraitsT, class DBT>
struct EntryDBTraits {
    struct CArgs {};
};
template <class EntryT>
class EntryQueue {
public:
    uint64_t aLinks[3];
    void Push(EntryT* apEntry);
};
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline RHandleType() : pEntry(0) {}
    __forceinline RHandleType(RHandleType&& arOther) : pEntry(arOther.pEntry) {
        arOther.pEntry = 0;
    }
    __forceinline ~RHandleType();
};

typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSTextureDB::DBTraits> > TargetHandle;

template <>
class EntryDB<BSTextureDB::DBTraits> {
public:
    uint64_t aStorage[0x22700 / 8];
    EntryBucketQueue<TargetEntry, 64> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* DAT_1458d0800;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_1458d0800;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

namespace BSTextureDB {
BSResource::ErrorCode Request(const char* apName, BSResource::TargetHandle& arHandle, bool ab1, bool ab2, uint32_t aui3, uint32_t auiPriority, bool ab4, bool ab5, bool ab6);
}

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacityAndFlags;
    uint32_t uiPad04;
    union {
        void* pHeap;
        uint8_t aLocal[N];
    };
    __forceinline void* GetData() {
        if (uiCapacityAndFlags & 0x80000000u) {
            return aLocal;
        }
        return pHeap;
    }
};

template <class T, class AllocT>
class BSTArray : public AllocT {
public:
    uint32_t uiSize;
    uint32_t Add(T&& arVal);
};

template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t uiPad14;

        __forceinline HandleEntry(BSResource::TargetHandle&& amHandle, BSFixedString&& amName)
            : hEntry(static_cast<BSResource::TargetHandle&&>(amHandle))
            , kName(static_cast<BSFixedString&&>(amName))
            , iNextBusy(-1)
        {}
    };

    uint64_t uiBase00;
    uint32_t uiBase08;
    uint16_t usBase0c;
    uint8_t ucBase0e;
    uint8_t ucPriority;
    uint64_t aBase10[(0x78 - 0x10) / 8];
    uint32_t uiBusyCount;
    uint32_t aPreArray[3];
    BSTArray<HandleEntry, BSTSmallArrayHeapAllocator<48> > aEntries;
    int32_t iFirstBusy;

    __forceinline void Add(BSResource::TargetHandle&& amHandle, bool abBusy, BSFixedString&& amName) {
        if (!amHandle.pEntry) {
            return;
        }
        uint32_t uiIdx = aEntries.Add(HandleEntry(static_cast<BSResource::TargetHandle&&>(amHandle), static_cast<BSFixedString&&>(amName)));
        if (abBusy) {
            ++uiBusyCount;
            static_cast<HandleEntry*>(aEntries.GetData())[uiIdx].iNextBusy = iFirstBusy;
            iFirstBusy = static_cast<int32_t>(uiIdx);
        }
    }
};

namespace BSTextureDB {
class QueuedHandles : public BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 2> {
public:
    void AddRequest(const char* apName, bool ab1, bool ab2, uint32_t aui3, bool ab4, bool ab5, bool ab6);
};
}

void BSTextureDB::QueuedHandles::AddRequest(const char* apName, bool ab1, bool ab2, uint32_t aui3, bool ab4, bool ab5, bool ab6) {
    BSResource::TargetHandle hEntry;
    BSResource::ErrorCode eErr = BSTextureDB::Request(apName, hEntry, ab1, ab2, aui3, ucPriority, ab4, ab5, ab6);
    switch (eErr) {
    case BSResource::E_ERROR_NONE:
        Add(static_cast<BSResource::TargetHandle&&>(hEntry), false, BSFixedString(apName));
        break;
    case BSResource::E_ERROR_BUSY:
        Add(static_cast<BSResource::TargetHandle&&>(hEntry), true, BSFixedString(apName));
        break;
    default:
        break;
    }
}
}   // namespace f4m_141c97ef0

// @f4 0x141c984b0
// BSTextureDB::StreamerRequest   bstexturedb.cpp:355
namespace f4m_141c984c0 {
class BSFixedString {
    const char* data;

public:
    BSFixedString();
    ~BSFixedString();
};

class NiTexture;
template <class T> class NiPointer;

namespace BSResource {
enum ErrorCode { kNotFound = 1 };
struct FileID {
    unsigned int uiFile;
    unsigned int uiExt;
};
struct ID : FileID {
    unsigned int uiDir;
};

template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits {
    struct CArgs;
};
template <class T, class Args> class Entry;
template <class E, class DB> class RHandleType;
}

namespace BSGraphics {
struct TextureHeader {
    union {
        struct {
            uint16_t height;
            uint16_t width;
            uint8_t mipCount;
            uint8_t format;
            uint8_t flags;
            uint8_t tileMode;
        };
        uint64_t raw;
    };

    TextureHeader() : raw(0) {}
};
}

namespace BSTextureStreamer {
struct TextureDescHeader {
    BSResource::ID id;
    uint8_t dataFileIndex;
    uint8_t chunkCount;
    uint16_t chunkOffset;

    TextureDescHeader(unsigned short offset);
    ~TextureDescHeader();
};

struct ChunkDesc {
    uint64_t offset;
    uint32_t compressedSize;
    uint32_t uncompressedSize;
    uint16_t firstMip;
    uint16_t lastMip;

    ChunkDesc();
    ~ChunkDesc();
};

template <class Header> struct NativeDesc : TextureDescHeader {
    Header header;
    ChunkDesc chunks[4];
    BSFixedString name;

    NativeDesc() : TextureDescHeader(0)
    {
        chunkOffset = sizeof(TextureDescHeader) + sizeof(Header);
    }
};

typedef NativeDesc<BSGraphics::TextureHeader> TextureDesc;
bool GetDesc(const BSResource::ID& id, TextureDesc& desc);
}

namespace BSTextureDB {
struct DBTraits;
typedef BSResource::EntryDB<DBTraits> TextureDB;
typedef BSResource::EntryDBTraits<DBTraits, TextureDB> TextureTraits;
typedef BSResource::Entry<NiPointer<NiTexture>, TextureTraits::CArgs> TextureEntry;
typedef BSResource::RHandleType<TextureEntry, TextureDB> TextureHandle;

BSResource::ErrorCode StreamerRequestHelper(TextureHandle& handle, const BSTextureStreamer::TextureDesc& desc,
                                            const char* name, bool forceSRGB, unsigned int minLOD,
                                            unsigned int priority, bool allowDegrade);

// src: PC_PDB_2019 0x141c984c0
BSResource::ErrorCode StreamerRequest(TextureHandle& arHandle, const BSResource::ID& arID,
                                      bool abForceSRGB, unsigned int auiMinLOD,
                                      unsigned int auiPriority, bool aAllowDegrade)
{
    BSTextureStreamer::TextureDesc desc;
    BSResource::ErrorCode result = BSResource::kNotFound;
    if (BSTextureStreamer::GetDesc(arID, desc))
        result = StreamerRequestHelper(arHandle, desc, nullptr, abForceSRGB, auiMinLOD, auiPriority, aAllowDegrade);
    return result;
}
}
}   // namespace f4m_141c984c0

// @f4 0x141c99d00
// BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>::~NativeDesc<BSGraphics::TextureHeader>   bstexturestreamertypes.h:137
namespace f4m_141c99d10 {
// Binary header of a streamed texture.
namespace BSGraphics {
struct TextureHeader {
    uint64_t width;
    uint64_t height;
    uint64_t format;
};
}

// Fixed-capacity engine string.
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

namespace BSTextureStreamer {

// One chunk of a streamed texture.
class ChunkDesc {
public:
    ~ChunkDesc();
    uint64_t offset;
    uint64_t size;
    uint64_t data;
};

// Header shared by every texture descriptor.
class TextureDescHeader {
public:
    ~TextureDescHeader();
    uint64_t width;
    uint64_t height;
    uint64_t flags;
};

template <class T>
class NativeDesc : public TextureDescHeader {
public:
    ~NativeDesc() {}
    ChunkDesc chunks[4];
    BSFixedString name;
};

} // namespace BSTextureStreamer

template class BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>;
}   // namespace f4m_141c99d10

// @f4 0x141c9a710
// BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>,2>::Add   bsqueuedresourcecollection.h:150
namespace f4m_141c9a720 {
class NiTexture;
template <class T> class NiPointer { public: T* m_pObject; };
class BSFixedString {
public:
    const char* data;
    BSFixedString(BSFixedString&& arOther);
    ~BSFixedString();
};

namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase {
    uint64_t unk00;
};
struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};
template <class T, class ArgsT>
class Entry : public EntryBase {
public:
    T data;
};
template <class TraitsT>
class EntryDB;
template <class TraitsT, class DBT>
struct EntryDBTraits {
    struct CArgs {};
};
template <class EntryT>
class EntryQueue {
public:
    uint64_t unk00[3];
    void Push(EntryT* apEntry);
};
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline RHandleType(RHandleType&& arOther) : pEntry(arOther.pEntry) {
        arOther.pEntry = 0;
    }
    __forceinline ~RHandleType();
};

typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSTextureDB::DBTraits> > TargetHandle;

template <>
class EntryDB<BSTextureDB::DBTraits> {
public:
    uint8_t unk00[0x22700];
    EntryBucketQueue<TargetEntry, 64> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* DAT_1458d0800;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_1458d0800;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacityAndFlags;
    uint32_t unk04;
    union {
        void* pHeap;
        uint8_t aLocal[N];
    };
    __forceinline void* GetData() {
        if (uiCapacityAndFlags & 0x80000000u) {
            return aLocal;
        }
        return pHeap;
    }
};

template <class T, class AllocT>
class BSTArray : public AllocT {
public:
    uint32_t uiSize;
    uint32_t Add(T&& arVal);
};

template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;

        __forceinline HandleEntry(BSResource::TargetHandle&& amHandle, BSFixedString&& amName)
            : hEntry(static_cast<BSResource::TargetHandle&&>(amHandle))
            , kName(static_cast<BSFixedString&&>(amName))
            , iNextBusy(-1)
        {}
    };

    uint8_t unk00[0x78];
    uint32_t uiBusyCount;
    uint8_t unk7C[0x0c];
    BSTArray<HandleEntry, BSTSmallArrayHeapAllocator<48> > aEntries;
    int32_t iFirstBusy;

    void Add(BSResource::TargetHandle&& amHandle, bool abBusy, BSFixedString&& amName);
};

// src: PC_PDB_2019 0x141c9a720
template <>
void BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 2>::Add(
    BSResource::TargetHandle&& amHandle, bool abBusy, BSFixedString&& amName)
{
    if (!amHandle.pEntry) {
        return;
    }
    uint32_t uiIdx = aEntries.Add(HandleEntry(static_cast<BSResource::TargetHandle&&>(amHandle), static_cast<BSFixedString&&>(amName)));
    if (abBusy) {
        ++uiBusyCount;
        static_cast<HandleEntry*>(aEntries.GetData())[uiIdx].iNextBusy = iFirstBusy;
        iFirstBusy = static_cast<int32_t>(uiIdx);
    }
}
}   // namespace f4m_141c9a720

// @f4 0x141c9b040
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> > >::EmptyLoadQueue   bsresourceentrydb.h:976
namespace f4m_141c9b050 {
// src: PDB 1.10.155

class BSFixedString {
public:
    const char* data;
    BSFixedString();
    ~BSFixedString();
};

template <class T> class NiPointer { public: T* m_pObject; };
class NiTexture;
namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase {};

template <class DBTraitsT>
class EntryDB {};

template <class DBTraitsT, class EntryDBT>
struct EntryDBTraits {
    struct CArgs {
        uint64_t unk00;
        bool unk08;
        uint8_t unk09[7];
        BSFixedString name;
        __forceinline CArgs() : unk00(0), unk08(true) {}
    };
};

template <class DataT, class ArgsT>
class Entry : public EntryBase {};

template <class EntryT, class EntryDBT>
class RHandleType {};

template <class HandleT, unsigned int N>
class Streamer {
public:
    typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits>>::CArgs> EntryT;
    typedef EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits>>::CArgs ArgsT;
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
    typedef Entry<NiPointer<NiTexture>, typename TraitsT::CArgs> EntryT;
    uint8_t unk00[0x100];
    Streamer<RHandleType<EntryT, EntryDB<BSTextureDB::DBTraits>>, 1024> streamer;
    uint8_t unk101[140800 - 0x101];
    EntryBucketQueue<EntryT, 64> loadQueue;

    void EmptyLoadQueue_141c9b050();
};
}

template <>
void BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits>>>::EmptyLoadQueue_141c9b050() {
    typedef EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits>>::CArgs ArgsT;
    ArgsT args;
    while (EntryT* entry = streamer.PopBestRequest(args)) {
        if (EntryDBBaseUtil::TryFailEntryAction(entry) == EntryDBBaseUtil::kAction1) {
            loadQueue.Push(entry);
        }
    }
}
}   // namespace f4m_141c9b050

// @f4 0x141c9b4e0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,BSResource::Ent   bsresourcestreamer.h:598
namespace f4m_141c9b4f0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_141c9b4f0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_141c9b4f0 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_141c9b4f0* pLeft;
    StreamRequest_141c9b4f0* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_141c9b4f0** ppSlot;
    Entry_141c9b4f0* pEntry;
};

struct LightLock_141c9b4f0 {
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

struct AutoLightLock_141c9b4f0 {
    LightLock_141c9b4f0* pLock;
    explicit AutoLightLock_141c9b4f0(LightLock_141c9b4f0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_141c9b4f0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_141c9b4f0 {
    const char* pData;
    BSFixedString_141c9b4f0& operator=(const BSFixedString_141c9b4f0& rhs);
};

struct CArgs_141c9b4f0 {
    uint32_t f0;
    uint8_t b4;
    uint8_t b5;
    uint8_t b6;
    uint8_t b7;
    uint8_t b8;
    BSFixedString_141c9b4f0 str;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule(void* streamer, BSResource::StreamRequest_141c9b4f0** appDeadHead);
extern BSResource::StreamRequest_141c9b4f0* BSResource_Streamer_PruneHeadProcessed(void* streamer, BSResource::StreamRequest_141c9b4f0** appDeadHead);
extern void* BSFixedString_op_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove(BSResource::StreamRequest_141c9b4f0* pReq);
extern void BSResource_Streamer_ReleaseRequestList(void* streamer, BSResource::StreamRequest_141c9b4f0*& arpDeadHead);

inline BSResource::BSFixedString_141c9b4f0& BSResource::BSFixedString_141c9b4f0::operator=(const BSResource::BSFixedString_141c9b4f0& rhs) {
    BSFixedString_op_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_141c9b4f0 {
    uint8_t pad00[0x4000];
    StreamRequest_141c9b4f0 aRequests[1];
    uint8_t padMid[0x183c0];
    CArgs_141c9b4f0 aArgs[1024];
    LightLock_141c9b4f0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_141c9b4f0* pBestNode;
    StreamRequest_141c9b4f0* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_141c9b4f0* PopBestRequest(CArgs_141c9b4f0* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x141c9b4f0
Entry_141c9b4f0* Streamer_141c9b4f0::PopBestRequest(CArgs_141c9b4f0* apArgs) {
    Entry_141c9b4f0* pResult = 0;
    StreamRequest_141c9b4f0* pDeadHead = 0;

    BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead);
    do {
        {
            AutoLightLock_141c9b4f0 guard(kLock);
            StreamRequest_141c9b4f0* pReq = BSResource_Streamer_PruneHeadProcessed(this, &pDeadHead);
            if (pReq) {
                pResult = pReq->pEntry;
                *apArgs = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_141c9b4f0* right = pReq->pRight;
                    StreamRequest_141c9b4f0* cur = pReq;
                    StreamRequest_141c9b4f0* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_141c9b4f0* parent = (StreamRequest_141c9b4f0*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_141c9b4f0*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove(pReq);
                StreamRequest_141c9b4f0** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_141c9b4f0* oldHead = pDeadHead;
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
}   // namespace f4m_141c9b4f0

// @f4 0x141c9b6c0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> > >::PopIfSameOrBetter   bsresourceentrydb.h:947
namespace f4m_141c9b6d0 {
// Finds the entries registered under id in the list at +0x100 and offers each to BSResource_EntryDBBase_LoadEntryFromQueue until one is taken.
// Returns whether any entry was found.

// src: symbol map (destructor bound at 0x141b41e60)
class BSFixedString
{
public:
    ~BSFixedString();

    void* data;
};

void BSFixedString_ctor(BSFixedString* string);   // empty-string constructor (placeholder until shared)

struct SearchState
{
    SearchState() : current(NULL), first(true) { BSFixedString_ctor(&name); }

    void* current;         // 00
    bool first;            // 08
    BSFixedString name;    // 10
};

void* BSResource_Streamer_PopRequestIfSameOrBetter(void* list, uint32_t id, SearchState* state);

class Owner141c9b6d0
{
public:
    bool BSResource_EntryDBBase_LoadEntryFromQueue(void* entry, SearchState* state, bool flag);
    bool BSResource_EntryDBBase_PopIfSameOrBetter(uint32_t id, bool flag);

    char pad[0x100];
    char list[8];          // 100
};

bool Owner141c9b6d0::BSResource_EntryDBBase_PopIfSameOrBetter(uint32_t id, bool flag)
{
    SearchState state;
    void* entry = BSResource_Streamer_PopRequestIfSameOrBetter(list, id, &state);
    bool found = entry != NULL;
    if (found && !BSResource_EntryDBBase_LoadEntryFromQueue(entry, &state, flag))
    {
        while ((entry = BSResource_Streamer_PopRequestIfSameOrBetter(list, id, &state)) != NULL)
        {
            if (BSResource_EntryDBBase_LoadEntryFromQueue(entry, &state, flag))
                break;
        }
    }
    return found;
}
}   // namespace f4m_141c9b6d0

// @f4 0x141c9c0b0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,BSResource::Ent   bsresourcestreamer.h:460
namespace f4m_141c9c0c0 {
namespace BSStringPool { class Entry; }

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arOther);
    BSStringPool::Entry* pData;
};

class NiTexture;
template<class T> class NiPointer {
public:
    T* m_pObject;
};

namespace BSTextureDB {
    struct DBTraits {
        struct ArgsType {
            ArgsType(const ArgsType& arOther)
                : uiUnknown00(arOther.uiUnknown00), bUnknown04(arOther.bUnknown04), bUnknown05(arOther.bUnknown05),
                  bUnknown06(arOther.bUnknown06), bUnknown07(arOther.bUnknown07), bUnknown08(arOther.bUnknown08) {}

            unsigned int uiUnknown00;   // meaning unknown
            bool bUnknown04;            // meaning unknown
            bool bUnknown05;            // meaning unknown
            bool bUnknown06;            // meaning unknown
            bool bUnknown07;            // meaning unknown
            bool bUnknown08;            // meaning unknown
        };
    };
}

class FileStream {
public:
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual unsigned long long GetSize();     // guess
};

namespace BSResource {
    template<class Traits> class EntryDB;
    template<class Value, class Args> class Entry;

    template<class Traits, class DB> struct EntryDBTraits {
        struct CArgs {
            typename Traits::ArgsType Args;
            BSFixedString Name;
        };
    };

    typedef EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> > TextureTraits;

    template<class Value>
    class Entry<Value, TextureTraits::CArgs> {
    public:
        Value pValue;                      // meaning unknown
        unsigned long long uiUnknown08;    // meaning unknown
        FileStream* pStream;
    };

    template<class EntryType, class DB> class RHandleType {};
}

namespace BSResource {
    template<class Handle, unsigned int N> struct StreamerTraits {
        struct __declspec(align(64)) StreamRequest {
            long long iUnknown00;             // meaning unknown
            long long iUnknown08;             // meaning unknown
            unsigned long long uiUnknown10;   // meaning unknown
            unsigned long long uiUnknown18;   // meaning unknown
            unsigned long long uiUnknown20;   // meaning unknown
            unsigned long long uiUnknown28;   // meaning unknown
            unsigned long long uiUnknown30;   // meaning unknown
            void* pEntry;
        };
    };

    template<class Handle, unsigned int N> class Streamer;
}

namespace BSTLocklessQueue {
    template<class T, unsigned int N, unsigned int M> class PtrMultiProdCons {
    public:
        T* apTable[N];
        __declspec(align(128)) unsigned int uiUnknown0;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown1;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown2;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown3;   // meaning unknown

        T* Next();
        void Add(T* apItem);
    };

    template<class Ptr, class T, unsigned int N, unsigned int M> class ObjQueueBase {
    public:
        T aEntries[N];
        Ptr kFree;
        Ptr kUsed;
    };

    template<class T, unsigned int N, unsigned int M>
    class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, 2 * N, M>, T, N, M> {};
}

namespace BSResource {
    typedef RHandleType<Entry<NiPointer<NiTexture>, TextureTraits::CArgs>, EntryDB<BSTextureDB::DBTraits> > TextureHandle;

    template<>
    class __declspec(align(128)) Streamer<TextureHandle, 1024> {
    public:
        typedef StreamerTraits<TextureHandle, 1024>::StreamRequest StreamRequest;
        typedef TextureTraits::CArgs CArgs;

        bool Request(Entry<NiPointer<NiTexture>, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs);

        StreamRequest* pTableA[2048];
        BSTLocklessQueue::ObjMultiProdCons<StreamRequest, 1024, 0> Queue;
        CArgs CArgsA[1024];
        unsigned int SchedProtect;
        StreamRequest RescheduleSearchRequest;
        long IDGen;
        StreamRequest* pRoot;
        StreamRequest* pLowest;
        StreamRequest* pTombstone;
        unsigned int TableActive;
    };
}

// src: PC_PDB_2019 0x141c9c0c0
bool BSResource::Streamer<BSResource::TextureHandle, 1024>::Request(Entry<NiPointer<NiTexture>, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs)
{
    StreamRequest* pRequest = Queue.kUsed.Next();
    bool bResult = false;
    if (pRequest) {
        new (&CArgsA[static_cast<unsigned int>(pRequest - Queue.aEntries)]) CArgs(arArgs);

        unsigned int uiID = _InterlockedIncrement(&IDGen);
        unsigned long long uiSize = apEntry->pStream ? apEntry->pStream->GetSize() : 0;

        pRequest->pEntry = apEntry;
        pRequest->uiUnknown30 = 0;
        pRequest->iUnknown00 = (static_cast<unsigned long long>(aPriority) << 32) | (uiSize >> 32);
        pRequest->iUnknown08 = (uiSize << 32) | uiID;
        Queue.kFree.Add(pRequest);
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_141c9c0c0
